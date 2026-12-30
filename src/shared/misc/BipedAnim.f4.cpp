// Functions of shared/misc/BipedAnim in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "NiObject.h"
#include "OBJ_REFR.h"
#include "NiExtraData.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <new>
#include <xmmintrin.h>
#include "BSPointerHandle.h"
#include "NiPoint4.h"
#include "TESObjectREFR.h"
#include <cstdint>
#include "Setting.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/NiColorA.h"
#include "shared/ReferenceEffectController.h"
#include "shared/TESModel.h"
#include "NiAVObject.h"
#include "BSTArray_inst.h"
#include "BSExtraData.h"
#include "shared/HandleManager.h"
#include "IAnimationGraphManagerHolder.h"
#include "SEX.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BGSObjectInstance.h"
#include "NiObjectNET.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "types/TBO_InstanceData.h"
#include "types/BaseExtraList.h"
#include "types/NiRTTI.h"
#include "types/NiTimeController.h"
#include "types/NiNode.h"
#include "types/NiProperty.h"
#include "types/BSGeometry.h"
#include "types/BSTempEffect.h"
#include "types/BGSObjectInstanceExtra.h"
#include "types/ModelReferenceEffect.h"
#include "types/BGSLocation.h"
#include "types/TESObjectCELL.h"
#include "types/BGSInventoryItem.h"
#include "types/WeaponAnimationGraphManagerHolder.h"
#include "types/BSFadeNode.h"
#include "types/ExtraDataList.h"
#include "types/BGSKeyword.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSLines.h"
#include "types/bhkNPCollisionObject.h"
#include "types/bhkWorld.h"
#include "types/BSLight.h"
#include "enums/BIPED_OBJECT.h"
#include "enums/BSVisit.h"

// @f4 0x1401bd700  shared/misc/BipedAnim.cpp:209
namespace ns_BIPOBJECT_dtor {
class TESObjectARMA;
class BGSTextureSet;





// Instance data attached to an object instance; counted, deleted through its virtual destructor.
// src: PC_PDB_2019 (class name)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long refCount;
};

// Object held by a BIPOBJECT at 0x40; counted at 0x10, deleted through its virtual destructor.
// src: reasoned name
class WeaponAnimationGraphManagerHolder
{
public:
    virtual ~WeaponAnimationGraphManagerHolder();

    uint64_t unk08;
    long refCount;
};

// A counted pointer to an intrusively counted object.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            delete released;
        }
    }

    T* object;
};

// A form paired with its instance data.  src: PC_PDB_2019 (class name)
class BGSObjectInstance
{
public:
    TESForm* object;
    BSTSmartPointer<TBO_InstanceData> instanceData;
};


namespace BSModelDB
{
    // List of model handles kept alive by their owner.  src: PC_PDB_2019 (class name)
    class HandleListHead
    {
    public:
        ~HandleListHead() { Clear(); }

        // src: PC_PDB_2019 0x1401c85b0
        void Clear();

        void* head;
    };
}

// Owner of the effect queue reached through BSTSingletonSDMBase_pinstanceS_ProcessLists.  src: reasoned name
class TempEffectQueueOwner;

extern TempEffectQueueOwner* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// Queues the removal of a temporary effect.  src: reasoned description
void ProcessLists_RemoveTempEffect(TempEffectQueueOwner* owner, BSTempEffect* effect);

// One equipped biped object of an actor.  src: PC_PDB_2019 (class name)
struct BIPOBJECT
{
    ~BIPOBJECT();

    BGSObjectInstance parent;
    BGSObjectInstanceExtra* modExtra;
    TESObjectARMA* armorAddon;
    TESModel* part;
    BGSTextureSet* skinTexture;
    NiPointer<NiAVObject> partClone;
    BSModelDB::HandleListHead handleList;
    BSTSmartPointer<WeaponAnimationGraphManagerHolder> data40;
    NiPointer<BSTempEffect> tempEffect;
    bool skinned;
};

// src: PC_PDB_2019 0x1401bd700
BIPOBJECT::~BIPOBJECT()
{
    if (tempEffect) {
        ProcessLists_RemoveTempEffect(BSTSingletonSDMBase_pinstanceS_ProcessLists, tempEffect);
        tempEffect = 0;
    }
    delete modExtra;
}
}   // namespace ns_BIPOBJECT_dtor

// @f4 0x1401bd7d0  shared/misc/BipedAnim.cpp:255
namespace ns_BIPOBJECT_Clear {
inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class TESObjectARMA;
class BGSTextureSet;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    volatile long m_refCount;       // 0x08
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apForm, TBO_InstanceData* apData);
    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* p = pInstanceData;
        if (p && AtomicDecrement(&p->m_refCount) == 0)
            delete p;
    }

    TESForm* pForm;
    TBO_InstanceData* pInstanceData;
};





class WeaponAnimationGraphManagerHolder
{
public:
    virtual ~WeaponAnimationGraphManagerHolder();
    char pad08[8];
    volatile long m_uiRefCount;     // 0x10
};

struct HandleListHead { void* pHead; };

struct BIPOBJECT
{
    void Clear();

    BGSObjectInstance Parent;                           // 0x00
    BGSObjectInstanceExtra* pModExtra;                  // 0x10
    TESObjectARMA* pArmorAddon;                         // 0x18
    TESModel* pPart;                                    // 0x20
    BGSTextureSet* pSkinTexture;                        // 0x28
    NiPointer<NiAVObject> spPartClone;                  // 0x30
    HandleListHead HandleList;                          // 0x38
    WeaponAnimationGraphManagerHolder* spObjectGraphManager; // 0x40
    NiPointer<ModelReferenceEffect> spHitEffect;        // 0x48
    bool bSkinned;                                      // 0x50
};

// src: PC_PDB_2019 0x1401bd7d0
void BIPOBJECT::Clear()
{
    if (pModExtra)
    {
        delete pModExtra;
        pModExtra = 0;
    }
    {
        BGSObjectInstance empty(0, 0);
        Parent = empty;
    }
    pArmorAddon = 0;
    pPart = 0;
    pSkinTexture = 0;
    spPartClone = 0;
    if (WeaponAnimationGraphManagerHolder* p = spObjectGraphManager)
    {
        spObjectGraphManager = 0;
        if (AtomicDecrement(&p->m_uiRefCount) == 0)
            delete p;
    }
    spHitEffect = 0;
    bSkinned = false;
}
}   // namespace ns_BIPOBJECT_Clear

// @f4 0x1401bde30  shared/misc/BipedAnim.cpp:648
namespace ns_BipedAnim_RunBiped3DDetach {
class AIProcess;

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
    // A handle is copied member by member; with this constructor it is passed and returned through memory.
    BSPointerHandle(const BSPointerHandle& arHandle) { m_handle.m_handle = arHandle.m_handle.m_handle; }

    Handle m_handle;
};



// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    IAnimationGraphManagerHolder animationGraphManagerHolder;   // 48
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
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes: the first base sub-object of Actor after it starts at 110)
    uint64_t data_pObjectReference;                         // e0
    uint64_t unke8;                         // e8
    uint64_t pLoadedData;                         // f0
    uint64_t pInventoryList;                         // f8
    uint64_t spExtraList_pPtr;                        // 100
    uint64_t unk108;                        // 108
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t pPostUpdateDispelList;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t pSinksA_pBuffer;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t pPendingRegistersA_pBuffer;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t unk298;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t pPendingUnregistersA_pBuffer;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;               // 2d4
    NiPoint3 EditorLocCoord;                // 2d8
    NiPoint3 EditorLocRot;                  // 2e4
    TESForm* pEditorLocForm;                // 2f0
    BGSLocation* pEditorLocation;           // 2f8
    AIProcess* pCurrentProcess;             // 300
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    void RefreshClothExtraDataCache(const Actor& arActor);   // src: PC_PDB_2019 0x140e78fb0
};

// src: PC_PDB_2019 (NiAVObject)
// src: modding-community layout (the parent at 28; 3c virtual functions before the node's DetachChild, none of them
// used here)


// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns the reference a handle lookup returned and drops it when it goes out of scope)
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

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (ProcessLists)
class ProcessLists
{
public:
    // src: PC_PDB_2019 0x140f0de40
    void SuspendReferenceTempEffects(BSPointerHandle<TESObjectREFR> ahRef);
};

// src: PC_PDB_2019 0x1458cee98 (ProcessLists::pinstance)
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// src: PC_PDB_2019 (bhkWorld)
class bhkWorld
{
public:
    // src: PC_PDB_2019 0x141d70d60
    static bool RemoveObjects(NiAVObject* apObject, bool abRemoveFromWorld, bool abRecurse);
};

namespace BSClothUtils
{
    bool RemoveClothFromWorld(NiAVObject& arObject);   // src: PC_PDB_2019 0x141daaf90
}

namespace
{
    // src: PC_PDB_2019 (anonymous namespace RemoveDecalsFunctor)
    struct RemoveDecalsFunctor
    {
    };
}

// src: PC_PDB_2019 0x1401c7050 (BSVisit::TraverseScenegraphGeometries<RemoveDecalsFunctor>)
void BSVisit_TraverseScenegraphGeometries_RemoveDecalsFunctor(NiAVObject* apObject, RemoveDecalsFunctor& arFunctor);

// src: PC_PDB_2019 0x14081d450 (IAnimationGraphManagerHolder::Retarget3D)
bool IAnimationGraphManagerHolder_Retarget3D(IAnimationGraphManagerHolder* apHolder, bool abForce);

// src: PC_PDB_2019 (BipedAnim)
class BipedAnim
{
public:
    static void RunBiped3DDetach(BSPointerHandle<TESObjectREFR> ahOwner, NiAVObject* ap3D, bool abShouldRetarget3D);
};

// src: PC_PDB_2019 0x1401bde30
void BipedAnim::RunBiped3DDetach(BSPointerHandle<TESObjectREFR> ahOwner, NiAVObject* ap3D, bool abShouldRetarget3D)
{
    if (!ap3D)
        return;

    // Take the geometry out of the physics world, and strip its decals while it is still attached.
    bhkWorld::RemoveObjects(ap3D, true, true);
    if (ap3D->m_pkParent) {
        RemoveDecalsFunctor functor;
        BSVisit_TraverseScenegraphGeometries_RemoveDecalsFunctor(ap3D, functor);
    }
    // Stop the temporary effects playing on the owner.
    BSTSingletonSDMBase_pinstanceS_ProcessLists->SuspendReferenceTempEffects(ahOwner);

    // Find the owner.
    // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
    // destructor handed straight to the lookup compiles to different code.
    NiPointer<TESObjectREFR> splookup;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahOwner, splookup);
    BSScopedHandleRef<TESObjectREFR> spactorRef(splookup);

    // With an owner, its cloth leaves the world too.
    bool doRemoveDecals = false;
    if (spactorRef)
        doRemoveDecals = BSClothUtils::RemoveClothFromWorld(*ap3D);

    // Detach the geometry from its parent node.
    if (ap3D->m_pkParent)
        ap3D->m_pkParent->DetachChild(ap3D);

    if (spactorRef) {
        // Point the owner's animation graphs at its new 3D.
        if (abShouldRetarget3D)
            IAnimationGraphManagerHolder_Retarget3D(&spactorRef->animationGraphManagerHolder, true);
        // An actor whose cloth was removed refreshes its cloth data.
        if (doRemoveDecals) {
            // Q14: the actor cast is a conditional expression; an if that sets the pointer compiles to different code.
            Actor* pActor = spactorRef->cFormType == 0x41 ? static_cast<Actor*>(spactorRef.m_pObject) : 0;
            if (pActor && pActor->pCurrentProcess)
                pActor->pCurrentProcess->RefreshClothExtraDataCache(*pActor);
        }
    }
}
}   // namespace ns_BipedAnim_RunBiped3DDetach

// @f4 0x1401be6d0  shared/misc/BipedAnim.cpp:707
namespace ns_BipedAnim_InitNaked {
extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);

inline MemoryManager& GetMemoryManager()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return *reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
}

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	uint32_t uiHandle;
};




template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	__declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

class TESForm
{
public:
	virtual ~TESForm();

	uint64_t SourceFiles_pArray;
	uint64_t unk10;
	uint64_t unk18;
};

class TESBoundObject : public TESForm
{
public:
	uint8_t unk20[0x48];
};

class TESRace;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
	virtual void Unk001();
	virtual void Unk002();
	virtual void Unk003();
	virtual void Unk004();
	virtual void Unk005();
	virtual void Unk006();
	virtual void Unk007();
	virtual void Unk008();
	virtual void Unk009();
	virtual void Unk00A();
	virtual void Unk00B();
	virtual void Unk00C();
	virtual void Unk00D();
	virtual void Unk00E();
	virtual void Unk00F();
	virtual void Unk010();
	virtual void Unk011();
	virtual void Unk012();
	virtual void Unk013();
	virtual void Unk014();
	virtual void Unk015();
	virtual void Unk016();
	virtual void Unk017();
	virtual void Unk018();
	virtual void Unk019();
	virtual void Unk01A();
	virtual void Unk01B();
	virtual void Unk01C();
	virtual void Unk01D();
	virtual void Unk01E();
	virtual void Unk01F();
	virtual void Unk020();
	virtual void Unk021();
	virtual void Unk022();
	virtual void Unk023();
	virtual void Unk024();
	virtual void Unk025();
	virtual void Unk026();
	virtual void Unk027();
	virtual void Unk028();
	virtual void Unk029();
	virtual void Unk02A();
	virtual void Unk02B();
	virtual void Unk02C();
	virtual void Unk02D();
	virtual void Unk02E();
	virtual void Unk02F();
	virtual void Unk030();
	virtual void Unk031();
	virtual void Unk032();
	virtual void Unk033();
	virtual void Unk034();
	virtual void Unk035();
	virtual void Unk036();
	virtual void Unk037();
	virtual void Unk038();
	virtual void Unk039();
	virtual void Unk03A();
	virtual void Unk03B();
	virtual void Unk03C();
	virtual void Unk03D();
	virtual void Unk03E();
	virtual void Unk03F();
	virtual void Unk040();
	virtual void Unk041();
	virtual void Unk042();
	virtual void Unk043();
	virtual void Unk044();
	virtual void Unk045();
	virtual void Unk046();
	virtual void Unk047();
	virtual void Unk048();
	virtual void Unk049();
	virtual void Unk04A();
	virtual void Unk04B();
	virtual void Unk04C();
	virtual void Unk04D();
	virtual void Unk04E();
	virtual void Unk04F();
	virtual void Unk050();
	virtual void Unk051();
	virtual void Unk052();
	virtual void Unk053();
	virtual void Unk054();
	virtual void Unk055();
	virtual void Unk056();
	virtual void Unk057();
	virtual void Unk058();
	virtual void Unk059();
	virtual void Unk05A();
	virtual void Unk05B();
	virtual void Unk05C();
	virtual void Unk05D();
	virtual void Unk05E();
	virtual void Unk05F();
	virtual void Unk060();
	virtual void Unk061();
	virtual void Unk062();
	virtual void Unk063();
	virtual void Unk064();
	virtual void Unk065();
	virtual void Unk066();
	virtual void Unk067();
	virtual void Unk068();
	virtual void Unk069();
	virtual void Unk06A();
	virtual void Unk06B();
	virtual void Unk06C();
	virtual void Unk06D();
	virtual void Unk06E();
	virtual void Unk06F();
	virtual void Unk070();
	virtual void Unk071();
	virtual void Unk072();
	virtual void Unk073();
	virtual void Unk074();
	virtual void Unk075();
	virtual void Unk076();
	virtual void Unk077();
	virtual void Unk078();
	virtual void Unk079();
	virtual void Unk07A();
	virtual void Unk07B();
	virtual void Unk07C();
	virtual void Unk07D();
	virtual void Unk07E();
	virtual void Unk07F();
	virtual void Unk080();
	virtual void Unk081();
	virtual void Unk082();
	virtual void Unk083();
	virtual void Unk084();
	virtual void Unk085();
	virtual void Unk086();
	virtual void Unk087();
	virtual void Unk088();
	virtual void Unk089();
	virtual NiAVObject* Get3D(bool abFirstPerson) const;
	virtual NiAVObject* Get3D() const;
	virtual NiAVObject* GetFullyLoaded3D() const;
};

class TBO_InstanceData
{
public:
	virtual void DeleteThis(uint32_t auiFlags);

	void DecRef()
	{
		if (_InterlockedDecrement(&uiRefCount) == 0)
			DeleteThis(1);
	}

	volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Acquire(T* apObject) { apObject->IncRef(); }
	template <class T>
	static void Release(T* apObject) { apObject->DecRef(); }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer(T* apObject) : pObject(apObject)
	{
		if (pObject)
			pObject->IncRef();
	}
	~BSTSmartPointer()
	{
		if (pObject)
			pObject->DecRef();
	}

	T* pObject;
};

class BGSObjectInstance
{
public:
	BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

	TESForm* pObject;
	BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
	BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};


class BipedAnim;

class TESObjectARMO : public TESBoundObject
{
public:
	static void AddToBiped(const BGSObjectInstanceT<TESObjectARMO>& arArmor, TESRace* apRace, const BSTSmartPointer<BipedAnim>& arBiped, SEX aeSex, unsigned short ausRating);

	uint8_t unk68[0x23e];
	unsigned short usRating;
	uint8_t unk2a8[0x38];
};

struct BIPOBJECT
{
	~BIPOBJECT();
	BIPOBJECT& operator=(const BIPOBJECT& arObject);
	void Clear();

	TESForm* pParent;
	uint8_t SourceFiles_pArray[0x50];
};


class BipedAnim
{
public:
	~BipedAnim()
	{
		pRoot = 0;
		RemoveAllParts();
	}

	void IncRef() { _InterlockedIncrement(&uiRefCount); }
	void DecRef()
	{
		if (_InterlockedDecrement(&uiRefCount) == 0)
		{
			this->~BipedAnim();
			GetMemoryManager().Deallocate(this, false);
		}
	}

	void RemoveAllParts();
	void InitNaked(TESRace* apRace, TESObjectARMO* apSkin, SEX aeSex);

	volatile long uiRefCount;
	NiNode* pRoot;
	BIPOBJECT object[44];
	BIPOBJECT bufferedObjects[44];
	BSPointerHandle<TESObjectREFR> hActorRef;
};

// src: PC_PDB_2019 0x1401be6d0
void BipedAnim::InitNaked(TESRace* apRace, TESObjectARMO* apSkin, SEX aeSex)
{
	if (!apSkin)
		return;

	bool bBufferEmpty = true;
	for (int i = 0; i < 44; ++i)
	{
		if (bufferedObjects[i].pParent)
			bBufferEmpty = false;
	}

	NiPointer<TESObjectREFR> spactorRef;
	BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);
	if (spactorRef && spactorRef->GetFullyLoaded3D())
	{
		for (int i = 0; i < 44; ++i)
		{
			if (bBufferEmpty)
				bufferedObjects[i] = object[i];
			object[i].Clear();
		}
	}
	else
	{
		if (bBufferEmpty)
		{
			for (int i = 0; i < 44; ++i)
				bufferedObjects[i].Clear();
		}
		for (int i = 0; i < 44; ++i)
			object[i].Clear();
	}

	BSTSmartPointer<BipedAnim> apbipedAnim(this);
	TESObjectARMO::AddToBiped(BGSObjectInstanceT<TESObjectARMO>(apSkin, 0), apRace, apbipedAnim, aeSex, apSkin->usRating);
}
}   // namespace ns_BipedAnim_InitNaked

// @f4 0x1401becb0  shared/misc/BipedAnim.cpp:1508
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_BipedAnim_LoadBipedParts {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
class BipedAnim;
template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;
template<> class BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer(BipedAnim* apPtr);
    ~BSTSmartPointer();
    BipedAnim* pPtr;
};

class NiNode;
class NiAVObject;
class TESObjectREFR;
class Actor;
class PlayerCharacter;
class AIProcess;
class BipedAnim;
class TESNPC;
class TESRace;
class TESObjectARMA;
class BGSArtObject;
class BGSModelMaterialSwap;
class BSTempEffect;
class ModelReferenceEffect;
class TBO_InstanceData;
class TESObjectWEAP;
class TESObjectLIGH;
class TESAmmo;
class WeaponAnimationGraphManagerHolder;
struct BIPOBJECT;

template <class THandleObject, class THandleType = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public THandleType
{
public:
    BSPointerHandle(const BSPointerHandle& aRhs) { this->iBits = aRhs.iBits; }
};

enum BIPED_OBJECT
{
    BIPED_OBJECT_NONE = -1
};

enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

class NiCloningProcess;

class NiObject : public NiRefObject
{
public:
    virtual void GetRTTI();
    virtual void unknown018();
    virtual NiNode* IsNode();   // slot 4 (+0x20)
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(void* apData);   // slot 45 (+0x168)
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();

    NiObject* Clone(NiCloningProcess& arCloning);
};

class NiExtraDataContainer;
class NiObjectNET : public NiObject
{
public:

    BSFixedString m_kName;   // 0x10
    NiObject* m_spControllers;   // 0x18
    NiExtraDataContainer* pExtra;   // 0x20
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;   // 0x28
    NiTransform m_kLocal;   // 0x30
};

class NiNode : public NiAVObject
{
public:
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // slot 58 (+0x1d0)
};

extern const NiTransform NiTransform_IDENTITY;

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};


template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void* pHeap;
    Entry* pTable;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

extern const unsigned int BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
extern const unsigned int BSTScatterTableKernel_deadbeef_NiObject_bool_256;

// Q14: stand-in for the kernel's per-instantiation end-of-chain sentinel
template <class Entry>
struct ScatterTableSentinel;

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::entry_type entry_type;

    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiGood(0), pTerminator(ScatterTableSentinel<entry_type>::Get()) {}

    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    BSTScatterTableBase() { kAllocator.pTable = 0; }

protected:
    ~BSTScatterTableBase();

public:
    typename Traits::allocator_type kAllocator;
};

struct BSTScatterTableHeader
{
    void* unknown000;
};

template <class Key, class Value>
class BSTHashMapNiObject : public BSTScatterTableHeader, public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 256> >
{
};

template <>
struct ScatterTableSentinel<BSTScatterTableEntry<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage> >
{
    static BSTScatterTableEntry<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage>* Get() { return (BSTScatterTableEntry<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage>*)&BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256; }
};

template <>
struct ScatterTableSentinel<BSTScatterTableEntry<NiObject*, bool, BSTScatterTableDefaultKVStorage> >
{
    static BSTScatterTableEntry<NiObject*, bool, BSTScatterTableDefaultKVStorage>* Get() { return (BSTScatterTableEntry<NiObject*, bool, BSTScatterTableDefaultKVStorage>*)&BSTScatterTableKernel_deadbeef_NiObject_bool_256; }
};

extern unsigned int NiObjectNET_ms_eCopyType;
extern char NiObjectNET_ms_cAppendCharacter;

class NiCloningProcess
{
public:
    NiCloningProcess() : m_eCopyType(NiObjectNET_ms_eCopyType), m_cAppendChar(NiObjectNET_ms_cAppendCharacter) { m_kScale.z = 1.0f; m_kScale.y = 1.0f; m_kScale.x = 1.0f; }

    BSTHashMapNiObject<NiObject*, NiObject*> m_kCloneMap;   // 0x0
    BSTHashMapNiObject<NiObject*, bool> m_kProcessMap;   // 0x30
    unsigned int m_eCopyType;   // 0x60
    char m_cAppendChar;   // 0x64
    NiPoint3 m_kScale;   // 0x68
};

class TESModel
{
public:
    virtual ~TESModel();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual const char* GetModel() const;   // slot 7 (+0x38)
    virtual void SetModel();
    virtual BGSModelMaterialSwap* GetAsModelMaterialSwap();   // slot 9 (+0x48)

    BSFixedString cModel;   // 0x8
    void* pTextures;   // 0x10
    void* pMaterialSwaps;   // 0x18
    void* pFaceGenData;   // 0x20
    unsigned int uiTextureCount;   // 0x28
    unsigned char ucFlags;   // 0x2c
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance();

    TESForm* pObject;   // 0x0
    TBO_InstanceData* spInstanceData;   // 0x8
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

inline BGSObjectInstance::~BGSObjectInstance()
{
    TBO_InstanceData* p = spInstanceData;
    if (p && p->DecRef() == 0)
        delete p;
}

namespace BSResource
{
    struct EntryBase
    {
        uint64_t unk00;   // 0x0
        uint64_t unk08;   // 0x8
        uint64_t unk10;   // 0x10
        uint64_t unk18;   // 0x18
    };

    template <class T, class TArgs>
    struct Entry : EntryBase
    {
        T data;   // 0x20
    };

    template <class TEntry>
    class EntryQueue
    {
    public:
        void Push(TEntry* apEntry);

        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
    };

    class EntryDBBaseUtil
    {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
}

struct ModelEntryArgs
{
};
typedef BSResource::Entry<NiPointer<NiNode>, ModelEntryArgs> ModelEntry;

struct ModelEntryDB;
extern ModelEntryDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_EntryQueue_Push_NiNode(BSResource::EntryQueue<ModelEntry>* apQueue, ModelEntry* apEntry);
struct ModelEntryDB
{
    void Release(ModelEntry* arpEntry)
    {
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(arpEntry))
        {
            unsigned int uiBucket = uiQueueIndex + 511U;
            BSResource_EntryQueue_Push_NiNode(&aQueues[uiBucket % 512], arpEntry);
        }
    }
    ModelEntry* aEntryTable[0x110e0];   // 0x0
    BSResource::EntryQueue<ModelEntry> aQueues[512];   // 0x88700
    volatile unsigned int uiQueueIndex;   // 0x8b700 // Q14: volatile ring-buffer cursor.
};

// Q14: stand-in for the resource handle; releasing it queues the entry for the database
class ModelHandle
{
public:
    ModelHandle() : pEntry(0) {}
    ~ModelHandle()
    {
        ModelEntry* p = pEntry;
        if (p)
        {
            BSTSingletonSDMBase_pinstanceS_BSModelDB->Release(p);
        }
    }

    ModelEntry* pEntry;
};

struct ArgsType
{
    unsigned int uiLODFadeMult;   // 0x0
    unsigned int uiTextureLoadLevel;   // 0x4
    unsigned char bPostProcess : 1;   // 0x8
    unsigned char bFaceGenModel : 1;
    unsigned char bCreateFadeNode : 1;
    unsigned char bLoadTextures : 1;
    unsigned char bErrorOnFail : 1;
    unsigned char bUseErrorMarker : 1;
};

int BSModelDB_Request(const char* apName, ModelHandle& arHandle, const ArgsType& arArgs, unsigned int auiPriority);
int BSModelDB_Demand_BSResource(const char* apName, ModelHandle& arHandle, const ArgsType& arArgs);

struct HandleListHead
{
    void* pHead;
};
void BSModelDB_HandleListHead_Add(HandleListHead* apList, ModelHandle& arHandle);

void IAnimationGraphManagerHolder_Retarget3D(IAnimationGraphManagerHolder* apHolder, bool abForce);

class WeaponAnimationGraphManagerHolder
{
public:
    virtual void unknown000();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual void GetAnimationGraphManagerImpl();
    virtual void SetAnimationGraphManagerImpl();
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables();
    virtual void SetupAnimEventSinks();
    virtual void DoFailedToLoadGraph();
    virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager();
    virtual void PostChangeAnimationManager();
    virtual void ShouldUpdateAnimation();
    virtual void GetGraphVariableCacheSize();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void PreUpdateAnimationGraphManager();
    virtual void PostUpdateAnimationGraphManager();
    virtual void PreLoadAnimationGraphManager();
    virtual void PostLoadAnimationGraphManager();
    virtual void SetManagerAsDependent();
    virtual void DetachWeaponManagerImpl(IAnimationGraphManagerHolder& arHolder);   // slot 27 (+0xd8)
};

struct WeaponGraphPointer
{
    WeaponAnimationGraphManagerHolder* pPtr;
};
void BSTSmartPointer_operator_assign_BipedAnim(WeaponGraphPointer* apDst, const WeaponGraphPointer& arSrc);

struct HitEffectPointer
{
    ModelReferenceEffect* pPtr;
};
void NiPointer_ModelReferenceEffect_operator_assign_BipedAnim_2(HitEffectPointer* apDst, ModelReferenceEffect* apEffect);

struct PartClonePointer
{
    NiAVObject* pPtr;
};
void NiPointer_NiAVObject_operator_assign_BGSObjectInstanceExtra(PartClonePointer* apDst, NiAVObject* apObject);

class BGSTextureSet;
struct BIPOBJECT
{
    BGSObjectInstance parent;   // 0x0
    TESForm* pPart;   // 0x10
    TESObjectARMA* pAddon;   // 0x18
    TESModel* pPartModel;   // 0x20
    BGSTextureSet* pSkinTexture;   // 0x28
    PartClonePointer spPartClone;   // 0x30
    HandleListHead kHandleList;   // 0x38
    WeaponGraphPointer spGraphManager;   // 0x40
    HitEffectPointer spHitEffect;   // 0x48
    bool bSkinned;   // 0x50
};
void BIPOBJECT_operator_assign(BIPOBJECT* apDst, const BIPOBJECT& arSrc);
void BIPOBJECT_Clear(BIPOBJECT* apObject);
void BIPOBJECT_SetModExtra(BIPOBJECT* apObject, const BGSObjectInstanceExtra* apExtra);

class TESObjectARMA : public TESForm
{
public:
    uint64_t unk020;   // 0x20
    uint64_t pFormRace;   // 0x28
    uint64_t unk030;   // 0x30
    uint64_t unk038;   // 0x38
    uint64_t unk040;   // 0x40
    uint64_t unk048;   // 0x48
    uint64_t unk050;   // 0x50
    uint64_t unk058;   // 0x58
    uint64_t unk060;   // 0x60
    uint64_t unk068;   // 0x68
    uint64_t unk070;   // 0x70
    uint64_t unk078;   // 0x78
    uint64_t unk080;   // 0x80
    uint64_t unk088;   // 0x88
    uint64_t unk090;   // 0x90
    uint64_t unk098;   // 0x98
    uint64_t unk0a0;   // 0xa0
    uint64_t unk0a8;   // 0xa8
    uint64_t unk0b0;   // 0xb0
    uint64_t unk0b8;   // 0xb8
    uint64_t unk0c0;   // 0xc0
    uint64_t unk0c8;   // 0xc8
    uint64_t unk0d0;   // 0xd0
    uint64_t unk0d8;   // 0xd8
    uint64_t unk0e0;   // 0xe0
    uint64_t unk0e8;   // 0xe8
    uint64_t unk0f0;   // 0xf0
    uint64_t unk0f8;   // 0xf8
    uint64_t unk100;   // 0x100
    uint64_t unk108;   // 0x108
    uint64_t unk110;   // 0x110
    uint64_t unk118;   // 0x118
    uint64_t unk120;   // 0x120
    uint64_t unk128;   // 0x128
    uint64_t unk130;   // 0x130
    uint64_t unk138;   // 0x138
    uint64_t unk140;   // 0x140
    uint64_t unk148;   // 0x148
    uint64_t unk150;   // 0x150
    uint64_t unk158;   // 0x158
    uint64_t unk160;   // 0x160
    uint64_t unk168;   // 0x168
    uint64_t unk170;   // 0x170
    uint64_t unk178;   // 0x178
    uint64_t unk180;   // 0x180
    uint64_t unk188;   // 0x188
    uint64_t unk190;   // 0x190
    uint64_t unk198;   // 0x198
    uint64_t unk1a0;   // 0x1a0
    uint64_t unk1a8;   // 0x1a8
    uint64_t unk1b0;   // 0x1b0
    uint64_t unk1b8;   // 0x1b8
    uint64_t unk1c0;   // 0x1c0
    uint64_t unk1c8;   // 0x1c8
    uint64_t unk1d0;   // 0x1d0
    uint64_t unk1d8;   // 0x1d8
    uint64_t unk1e0;   // 0x1e0
    uint64_t unk1e8;   // 0x1e8
    uint64_t AdditionalRaces_pBuffer;   // 0x1f0
    uint64_t unk1f8;   // 0x1f8
    uint64_t unk200;   // 0x200
    uint64_t pFootstepSet;   // 0x208
    BGSArtObject* pArtObject;   // 0x210
};

class TESObjectWEAP : public TESForm
{
public:
    uint64_t unk020;   // 0x20
    uint64_t unk028;   // 0x28
    uint64_t unk030;   // 0x30
    uint64_t ObjectTemplate_ItemA_pBuffer;   // 0x38
    uint64_t unk040;   // 0x40
    uint64_t unk048;   // 0x48
    uint64_t unk050;   // 0x50
    uint64_t PreviewTransform_pTransform;   // 0x58
    uint64_t SoundTagComponent;   // 0x60
    uint64_t unk068;   // 0x68
    uint64_t strFullName_StringData_pData;   // 0x70
    uint64_t unk078;   // 0x78
    uint64_t cModel_pData;   // 0x80
    uint64_t pTexturesA;   // 0x88
    uint64_t pMaterialsA;   // 0x90
    uint64_t pAddonsA;   // 0x98
    uint64_t unk0a0;   // 0xa0
    uint64_t pSwapForm;   // 0xa8
    uint64_t unk0b0;   // 0xb0
    uint64_t unk0b8;   // 0xb8
    uint64_t TextureName_pData;   // 0xc0
    uint64_t unk0c8;   // 0xc8
    uint64_t pFormEnchanting;   // 0xd0
    uint64_t unk0d8;   // 0xd8
    uint64_t unk0e0;   // 0xe0
    uint64_t pData;   // 0xe8
    uint64_t unk0f0;   // 0xf0
    uint64_t pEquipSlot;   // 0xf8
    uint64_t unk100;   // 0x100
    uint64_t unk108;   // 0x108
    uint64_t unk110;   // 0x110
    uint64_t Icon_TextureName_pData;   // 0x118
    uint64_t unk120;   // 0x120
    uint64_t pPickupSound;   // 0x128
    uint64_t pPutdownSound;   // 0x130
    uint64_t unk138;   // 0x138
    uint64_t pBlockBashImpactDataSet;   // 0x140
    uint64_t pAltBlockMaterialType;   // 0x148
    uint64_t unk150;   // 0x150
    uint64_t unk158;   // 0x158
    uint64_t pKeywordsA;   // 0x160
    uint64_t unk168;   // 0x168
    uint64_t unk170;   // 0x170
    uint64_t unk178;   // 0x178
    uint64_t unk180;   // 0x180
    uint64_t unk188;   // 0x188
    uint64_t pInstanceNamingRules;   // 0x190
    uint64_t unk198;   // 0x198
    uint64_t unk1a0;   // 0x1a0
    uint64_t WeaponData_pAttackSound;   // 0x1a8
    uint64_t WeaponData_pAttackSound2D;   // 0x1b0
    uint64_t WeaponData_pAttackLoop;   // 0x1b8
    uint64_t WeaponData_pAttackFailSound;   // 0x1c0
    uint64_t WeaponData_pIdleSound;   // 0x1c8
    uint64_t WeaponData_pEquipSound;   // 0x1d0
    uint64_t WeaponData_pUnEquipSound;   // 0x1d8
    uint64_t WeaponData_pFastEquipSound;   // 0x1e0
    uint64_t WeaponData_pBlockBashData;   // 0x1e8
    uint64_t WeaponData_pImpactDataSet;   // 0x1f0
    uint64_t WeaponData_pNPCAddAmmoList;   // 0x1f8
    uint64_t WeaponData_pAmmo;   // 0x200
    uint64_t WeaponData_pEquipSlot;   // 0x208
    uint64_t WeaponData_pEffect;   // 0x210
    uint64_t WeaponData_pKeywords;   // 0x218
    uint64_t WeaponData_pAimModel;   // 0x220
    uint64_t WeaponData_pZoomData;   // 0x228
    uint64_t WeaponData_pRangedData;   // 0x230
    uint64_t WeaponData_pEnchantments;   // 0x238
    uint64_t WeaponData_pMaterialSwapA;   // 0x240
    uint64_t WeaponData_pDamageTypesA;   // 0x248
    uint64_t WeaponData_pActorValuesA;   // 0x250
    uint64_t unk258;   // 0x258
    uint64_t unk260;   // 0x260
    uint64_t unk268;   // 0x268
    uint64_t unk270;   // 0x270
    uint64_t unk278;   // 0x278
    uint64_t unk280;   // 0x280
    uint64_t unk288;   // 0x288
    uint64_t unk290;   // 0x290
    uint64_t unk298;   // 0x298
    uint64_t unk2a0;   // 0x2a0
    uint64_t unk2a8;   // 0x2a8
    uint64_t unk2b0;   // 0x2b0
    uint64_t WeaponData_pSkill;   // 0x2b8
    uint64_t WeaponData_pResistance;   // 0x2c0
    unsigned char unk2c8;   // 0x2c8
    unsigned char unk2c9;   // 0x2c9
    unsigned char unk2ca;   // 0x2ca
    unsigned char unk2cb;   // 0x2cb
    unsigned char unk2cc;   // 0x2cc
    unsigned char unk2cd;   // 0x2cd
    unsigned char WeaponData_cAccuracyBonus;   // 0x2ce
    unsigned char cWeaponType;   // 0x2cf
};

class BGSBipedObjectForm
{
public:
    virtual void unknown000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual bool IsBipedObjectVisible(int aeBipedObject);   // slot 7 (+0x38)
};

class TESRace
{
public:
    uint64_t unk000;   // 0x0
    uint64_t SourceFiles_pArray;   // 0x8
    uint64_t unk010;   // 0x10
    uint64_t unk018;   // 0x18
    uint64_t unk020;   // 0x20
    uint64_t strFullName_StringData_pData;   // 0x28
    uint64_t unk030;   // 0x30
    uint64_t unk038;   // 0x38
    uint64_t unk040;   // 0x40
    uint64_t unk048;   // 0x48
    uint64_t pSpellData;   // 0x50
    uint64_t unk058;   // 0x58
    uint64_t pFormSkin;   // 0x60
    BGSBipedObjectForm kBipedObjects;   // 0x68
};

class TESNPC : public TESForm
{
public:
    SEX GetSex();

    uint64_t unk020;   // 0x20
    uint64_t unk028;   // 0x28
    uint64_t unk030;   // 0x30
    uint64_t ObjectTemplate_ItemA_pBuffer;   // 0x38
    uint64_t unk040;   // 0x40
    uint64_t unk048;   // 0x48
    uint64_t unk050;   // 0x50
    uint64_t PreviewTransform_pTransform;   // 0x58
    uint64_t SoundTagComponent;   // 0x60
    uint64_t unk068;   // 0x68
    uint64_t unk070;   // 0x70
    uint64_t unk078;   // 0x78
    uint64_t unk080;   // 0x80
    uint64_t pDeathItem;   // 0x88
    uint64_t pVoiceType;   // 0x90
    uint64_t pBaseTemplateForm;   // 0x98
    uint64_t ppTemplateFormA;   // 0xa0
    uint64_t pLegendChance;   // 0xa8
    uint64_t pLegendTemplate;   // 0xb0
    uint64_t FactionsA_pBuffer;   // 0xb8
    uint64_t unk0c0;   // 0xc0
    uint64_t unk0c8;   // 0xc8
    uint64_t unk0d0;   // 0xd0
    uint64_t pContainerObjectsA;   // 0xd8
    uint64_t unk0e0;   // 0xe0
    uint64_t unk0e8;   // 0xe8
    uint64_t pSpellData;   // 0xf0
    uint64_t unk0f8;   // 0xf8
    uint64_t unk100;   // 0x100
    uint64_t unk108;   // 0x108
    uint64_t AIPackList_listPackages_m_item;   // 0x110
    uint64_t AIPackList_listPackages_m_pkNext;   // 0x118
    uint64_t unk120;   // 0x120
    uint64_t strFullName_StringData_pData;   // 0x128
    uint64_t unk130;   // 0x130
    uint64_t unk138;   // 0x138
    uint64_t pData;   // 0x140
    uint64_t unk148;   // 0x148
    uint64_t pFormSkin;   // 0x150
    uint64_t unk158;   // 0x158
    uint64_t unk160;   // 0x160
    uint64_t pKeywordsA;   // 0x168
    uint64_t unk170;   // 0x170
    uint64_t unk178;   // 0x178
    uint64_t spAttackDataMap_m_pObject;   // 0x180
    uint64_t unk188;   // 0x188
    uint64_t pPerksA;   // 0x190
    uint64_t unk198;   // 0x198
    uint64_t unk1a0;   // 0x1a0
    uint64_t pProperties;   // 0x1a8
    uint64_t unk1b0;   // 0x1b0
    TESRace* pFormRace;   // 0x1b8
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
    friend class BipedAnim;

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
    virtual bool unknown470();   // slot 142 (+0x470)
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
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arInstance, BGSEquipIndex aEquipIndex);   // slot 165 (+0x528)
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
    virtual bool unknown600(bool abFlag);   // slot 192 (+0x600)

    void AttachTorch(TESObjectLIGH* apLight, BGSEquipIndex aEquipIndex);
    void AttachAmmo(TESAmmo* apAmmo, BGSEquipIndex aEquipIndex);

    uint64_t unk030;   // 0x30
    uint64_t unk038;   // 0x38
    uint64_t unk040;   // 0x40
    IAnimationGraphManagerHolder kGraphHolder;   // 0x48
    uint64_t unk050;   // 0x50
    uint64_t unk058;   // 0x58
    uint64_t unk060;   // 0x60
    uint64_t pSinksA_pBuffer;   // 0x68
    uint64_t unk070;   // 0x70
    uint64_t unk078;   // 0x78
    uint64_t pPendingRegistersA_pBuffer;   // 0x80
    uint64_t unk088;   // 0x88
    uint64_t unk090;   // 0x90
    uint64_t pPendingUnregistersA_pBuffer;   // 0x98
    uint64_t unk0a0;   // 0xa0
    uint64_t unk0a8;   // 0xa8
    uint64_t unk0b0;   // 0xb0
    uint64_t pParentCell;   // 0xb8
    uint64_t unk0c0;   // 0xc0
    uint64_t unk0c8;   // 0xc8
    uint64_t unk0d0;   // 0xd0
    uint64_t unk0d8;   // 0xd8
    TESNPC* pObjectReference;   // 0xe0
    uint64_t unk0e8;   // 0xe8
    uint64_t pLoadedData;   // 0xf0
    uint64_t pInventoryList;   // 0xf8
    uint64_t spExtraList_pPtr;   // 0x100
    uint64_t unk108;   // 0x108
    uint64_t unk110;   // 0x110
    uint64_t pPostUpdateDispelList;   // 0x118
    uint64_t unk120;   // 0x120

private:
    static TESObjectREFR* pPlayerRefr;
};
inline bool IsRefDeleted(const TESObjectREFR* apRef) { return ((apRef->iFormFlags >> 14) & 1) != 0; }
int TESObjectREFR_GetShieldObject(TESObjectREFR* apRef);
TESNPC* TESNPC_GetRootFaceNPC(TESNPC* apNPC);
void Actor_ScaleSkinBones(Actor* apActor, NiAVObject* apObject, const void* apScaleMap);
bool TESObjectREFR_AddMasterParticleAddonNodes(NiNode* apNode, bool abFlag);

class ActorState
{
public:
    virtual void unknown000();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource();
    virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles();
    virtual void DoGetLookingLocation();
    virtual void DoGetSprinting();
    virtual void DoIsHovering();
    virtual void SetWeaponMagicDrawn();
    virtual void SetWeaponState();
    virtual void DoSetSitSleepState();
    virtual int DoGetSitSleepState();   // slot 36 (+0x120)
};

class Actor : public TESObjectREFR
{
public:
    void HideShield(bool abHide);
    void ScaleSkinBones(NiAVObject* apObject, const void* apScaleMap);

    ActorState kState;   // 0x128
    uint64_t unk130;   // 0x130
    uint64_t unk138;   // 0x138
    uint64_t unk140;   // 0x140
    uint64_t unk148;   // 0x148
    uint64_t unk150;   // 0x150
    uint64_t unk158;   // 0x158
    uint64_t unk160;   // 0x160
    uint64_t unk168;   // 0x168
    uint64_t unk170;   // 0x170
    uint64_t unk178;   // 0x178
    uint64_t unk180;   // 0x180
    uint64_t unk188;   // 0x188
    uint64_t unk190;   // 0x190
    uint64_t unk198;   // 0x198
    uint64_t unk1a0;   // 0x1a0
    uint64_t unk1a8;   // 0x1a8
    uint64_t unk1b0;   // 0x1b0
    uint64_t unk1b8;   // 0x1b8
    uint64_t unk1c0;   // 0x1c0
    uint64_t unk1c8;   // 0x1c8
    uint64_t unk1d0;   // 0x1d0
    uint64_t unk1d8;   // 0x1d8
    uint64_t unk1e0;   // 0x1e0
    uint64_t unk1e8;   // 0x1e8
    uint64_t unk1f0;   // 0x1f0
    uint64_t unk1f8;   // 0x1f8
    uint64_t unk200;   // 0x200
    uint64_t unk208;   // 0x208
    uint64_t unk210;   // 0x210
    uint64_t unk218;   // 0x218
    uint64_t unk220;   // 0x220
    uint64_t pSinksA_pBuffer;   // 0x228
    uint64_t unk230;   // 0x230
    uint64_t unk238;   // 0x238
    uint64_t unk240;   // 0x240
    uint64_t unk248;   // 0x248
    uint64_t unk250;   // 0x250
    uint64_t unk258;   // 0x258
    uint64_t unk260;   // 0x260
    uint64_t unk268;   // 0x268
    uint64_t unk270;   // 0x270
    uint64_t unk278;   // 0x278
    uint64_t unk280;   // 0x280
    uint64_t unk288;   // 0x288
    uint64_t unk290;   // 0x290
    uint64_t pPendingRegistersA_pBuffer;   // 0x298
    uint64_t unk2a0;   // 0x2a0
    uint64_t unk2a8;   // 0x2a8
    uint64_t pPendingUnregistersA_pBuffer;   // 0x2b0
    uint64_t unk2b8;   // 0x2b8
    uint64_t unk2c0;   // 0x2c0
    uint64_t unk2c8;   // 0x2c8
    uint64_t unk2d0;   // 0x2d0
    uint64_t unk2d8;   // 0x2d8
    uint64_t unk2e0;   // 0x2e0
    uint64_t unk2e8;   // 0x2e8
    uint64_t pEditorLocForm;   // 0x2f0
    uint64_t pEditorLocation;   // 0x2f8
    AIProcess* pCurrentProcess;   // 0x300
    uint64_t pActorMover;   // 0x308
    uint64_t pSpeakingAnimArchType;   // 0x310
    uint64_t spMovementController_pPtr;   // 0x318
    uint64_t pInitialPackage;   // 0x320
    uint64_t pCombatController;   // 0x328
    uint64_t pVendorFaction;   // 0x330
    uint64_t AVStorage_BaseValuesA_pBuffer;   // 0x338
    uint64_t unk340;   // 0x340
    uint64_t unk348;   // 0x348
    uint64_t AVStorage_ModifiersA_pBuffer;   // 0x350
    uint64_t unk358;   // 0x358
    uint64_t unk360;   // 0x360
    uint64_t unk368;   // 0x368
    uint64_t pExclusiveBranch;   // 0x370
    uint64_t unk378;   // 0x378
    uint64_t unk380;   // 0x380
    uint64_t unk388;   // 0x388
    uint64_t unk390;   // 0x390
    uint64_t unk398;   // 0x398
    uint64_t unk3a0;   // 0x3a0
    uint64_t unk3a8;   // 0x3a8
    uint64_t unk3b0;   // 0x3b0
    uint64_t unk3b8;   // 0x3b8
    uint64_t unk3c0;   // 0x3c0
    uint64_t unk3c8;   // 0x3c8
    uint64_t unk3d0;   // 0x3d0
    uint64_t unk3d8;   // 0x3d8
    uint64_t unk3e0;   // 0x3e0
    uint64_t unk3e8;   // 0x3e8
    uint64_t unk3f0;   // 0x3f0
    uint64_t unk3f8;   // 0x3f8
    uint64_t unk400;   // 0x400
    uint64_t pCastPowerItems;   // 0x408
    uint64_t pSelectedPower;   // 0x410
    uint64_t pRace;   // 0x418
    uint64_t pPerks;   // 0x420
    uint64_t spBiped_pPtr;   // 0x428
    uint64_t unk430;   // 0x430
    uint64_t unk438;   // 0x438
    uint64_t unk440;   // 0x440
    uint64_t unk448;   // 0x448
    uint64_t unk450;   // 0x450
    uint64_t unk458;   // 0x458
    uint64_t unk460;   // 0x460
    uint64_t unk468;   // 0x468
    uint64_t unk470;   // 0x470
    uint64_t unk478;   // 0x478
    uint64_t unk480;   // 0x480
    uint64_t unk488;   // 0x488
    uint64_t unk490;   // 0x490
    uint64_t unk498;   // 0x498
    uint64_t unk4a0;   // 0x4a0
    uint64_t unk4a8;   // 0x4a8
    uint64_t unk4b0;   // 0x4b0
    uint64_t unk4b8;   // 0x4b8
    uint64_t unk4c0;   // 0x4c0
    uint64_t unk4c8;   // 0x4c8
    uint64_t unk4d0;   // 0x4d0
    uint64_t unk4d8;   // 0x4d8
    uint64_t unk4e0;   // 0x4e0
    uint64_t unk4e8;   // 0x4e8
    uint64_t unk4f0;   // 0x4f0
    uint64_t unk4f8;   // 0x4f8
    uint64_t unk500;   // 0x500
    uint64_t unk508;   // 0x508
    uint64_t unk510;   // 0x510
    uint64_t unk518;   // 0x518
    uint64_t unk520;   // 0x520
    uint64_t unk528;   // 0x528
    uint64_t unk530;   // 0x530
    uint64_t unk538;   // 0x538
    uint64_t unk540;   // 0x540
    uint64_t unk548;   // 0x548
    uint64_t unk550;   // 0x550
    uint64_t unk558;   // 0x558
    uint64_t unk560;   // 0x560
    uint64_t unk568;   // 0x568
    uint64_t unk570;   // 0x570
    uint64_t unk578;   // 0x578
    uint64_t unk580;   // 0x580
    uint64_t unk588;   // 0x588
    uint64_t unk590;   // 0x590
    uint64_t unk598;   // 0x598
    uint64_t unk5a0;   // 0x5a0
    uint64_t unk5a8;   // 0x5a8
    uint64_t unk5b0;   // 0x5b0
    uint64_t unk5b8;   // 0x5b8
    uint64_t unk5c0;   // 0x5c0
    uint64_t unk5c8;   // 0x5c8
    uint64_t unk5d0;   // 0x5d0
    uint64_t unk5d8;   // 0x5d8
    uint64_t unk5e0;   // 0x5e0
    uint64_t unk5e8;   // 0x5e8
    uint64_t unk5f0;   // 0x5f0
    uint64_t unk5f8;   // 0x5f8
    uint64_t unk600;   // 0x600
    uint64_t unk608;   // 0x608
    uint64_t unk610;   // 0x610
    uint64_t unk618;   // 0x618
    uint64_t unk620;   // 0x620
    uint64_t unk628;   // 0x628
    uint64_t unk630;   // 0x630
    uint64_t unk638;   // 0x638
    uint64_t unk640;   // 0x640
    uint64_t unk648;   // 0x648
    uint64_t unk650;   // 0x650
    uint64_t unk658;   // 0x658
    uint64_t unk660;   // 0x660
    uint64_t unk668;   // 0x668
    uint64_t unk670;   // 0x670
    uint64_t unk678;   // 0x678
    uint64_t unk680;   // 0x680
    uint64_t unk688;   // 0x688
    uint64_t unk690;   // 0x690
    uint64_t unk698;   // 0x698
    uint64_t unk6a0;   // 0x6a0
    uint64_t unk6a8;   // 0x6a8
    uint64_t unk6b0;   // 0x6b0
    uint64_t unk6b8;   // 0x6b8
    uint64_t unk6c0;   // 0x6c0
    uint64_t unk6c8;   // 0x6c8
    uint64_t unk6d0;   // 0x6d0
    uint64_t unk6d8;   // 0x6d8
    uint64_t unk6e0;   // 0x6e0
    uint64_t unk6e8;   // 0x6e8
    uint64_t unk6f0;   // 0x6f0
    uint64_t unk6f8;   // 0x6f8
    uint64_t unk700;   // 0x700
    uint64_t unk708;   // 0x708
    uint64_t unk710;   // 0x710
    uint64_t unk718;   // 0x718
    uint64_t unk720;   // 0x720
    uint64_t unk728;   // 0x728
    uint64_t unk730;   // 0x730
    uint64_t unk738;   // 0x738
    uint64_t unk740;   // 0x740
    uint64_t unk748;   // 0x748
    uint64_t unk750;   // 0x750
    uint64_t unk758;   // 0x758
    uint64_t unk760;   // 0x760
    uint64_t unk768;   // 0x768
    uint64_t unk770;   // 0x770
    uint64_t unk778;   // 0x778
    uint64_t unk780;   // 0x780
    uint64_t unk788;   // 0x788
    uint64_t unk790;   // 0x790
    uint64_t unk798;   // 0x798
    uint64_t unk7a0;   // 0x7a0
    uint64_t unk7a8;   // 0x7a8
    uint64_t unk7b0;   // 0x7b0
    uint64_t unk7b8;   // 0x7b8
    uint64_t unk7c0;   // 0x7c0
    uint64_t unk7c8;   // 0x7c8
    uint64_t unk7d0;   // 0x7d0
    uint64_t unk7d8;   // 0x7d8
    uint64_t unk7e0;   // 0x7e0
    uint64_t unk7e8;   // 0x7e8
    uint64_t unk7f0;   // 0x7f0
    uint64_t unk7f8;   // 0x7f8
    uint64_t unk800;   // 0x800
    uint64_t unk808;   // 0x808
    uint64_t unk810;   // 0x810
    uint64_t unk818;   // 0x818
    uint64_t unk820;   // 0x820
    uint64_t unk828;   // 0x828
    uint64_t unk830;   // 0x830
    uint64_t unk838;   // 0x838
    uint64_t unk840;   // 0x840
    uint64_t unk848;   // 0x848
    uint64_t unk850;   // 0x850
    uint64_t unk858;   // 0x858
    uint64_t unk860;   // 0x860
    uint64_t unk868;   // 0x868
    uint64_t unk870;   // 0x870
    uint64_t unk878;   // 0x878
    uint64_t unk880;   // 0x880
    uint64_t unk888;   // 0x888
    uint64_t unk890;   // 0x890
    uint64_t unk898;   // 0x898
    uint64_t unk8a0;   // 0x8a0
    uint64_t unk8a8;   // 0x8a8
    uint64_t unk8b0;   // 0x8b0
    uint64_t unk8b8;   // 0x8b8
    uint64_t unk8c0;   // 0x8c0
    uint64_t unk8c8;   // 0x8c8
    uint64_t unk8d0;   // 0x8d0
    uint64_t unk8d8;   // 0x8d8
    uint64_t unk8e0;   // 0x8e0
    uint64_t unk8e8;   // 0x8e8
    uint64_t unk8f0;   // 0x8f0
    uint64_t unk8f8;   // 0x8f8
    uint64_t unk900;   // 0x900
    uint64_t unk908;   // 0x908
    uint64_t unk910;   // 0x910
    uint64_t unk918;   // 0x918
    uint64_t unk920;   // 0x920
    uint64_t unk928;   // 0x928
    uint64_t unk930;   // 0x930
    uint64_t unk938;   // 0x938
    uint64_t unk940;   // 0x940
    uint64_t unk948;   // 0x948
    uint64_t unk950;   // 0x950
    uint64_t unk958;   // 0x958
    uint64_t unk960;   // 0x960
    uint64_t unk968;   // 0x968
    uint64_t unk970;   // 0x970
    uint64_t unk978;   // 0x978
    uint64_t unk980;   // 0x980
    uint64_t unk988;   // 0x988
    uint64_t unk990;   // 0x990
    uint64_t unk998;   // 0x998
    uint64_t unk9a0;   // 0x9a0
    uint64_t unk9a8;   // 0x9a8
    uint64_t unk9b0;   // 0x9b0
    uint64_t unk9b8;   // 0x9b8
    uint64_t unk9c0;   // 0x9c0
    uint64_t unk9c8;   // 0x9c8
    uint64_t unk9d0;   // 0x9d0
    uint64_t unk9d8;   // 0x9d8
    uint64_t unk9e0;   // 0x9e0
    uint64_t unk9e8;   // 0x9e8
    uint64_t unk9f0;   // 0x9f0
    uint64_t unk9f8;   // 0x9f8
    uint64_t unka00;   // 0xa00
    uint64_t unka08;   // 0xa08
    uint64_t unka10;   // 0xa10
    uint64_t unka18;   // 0xa18
    uint64_t unka20;   // 0xa20
    uint64_t unka28;   // 0xa28
    uint64_t unka30;   // 0xa30
    uint64_t unka38;   // 0xa38
    uint64_t unka40;   // 0xa40
    uint64_t unka48;   // 0xa48
    uint64_t unka50;   // 0xa50
    uint64_t unka58;   // 0xa58
    uint64_t unka60;   // 0xa60
    uint64_t unka68;   // 0xa68
    uint64_t unka70;   // 0xa70
    uint64_t unka78;   // 0xa78
    uint64_t unka80;   // 0xa80
    uint64_t unka88;   // 0xa88
    uint64_t unka90;   // 0xa90
    uint64_t unka98;   // 0xa98
    uint64_t unkaa0;   // 0xaa0
    uint64_t unkaa8;   // 0xaa8
    uint64_t unkab0;   // 0xab0
    uint64_t unkab8;   // 0xab8
    uint64_t unkac0;   // 0xac0
    uint64_t unkac8;   // 0xac8
    uint64_t unkad0;   // 0xad0
    uint64_t unkad8;   // 0xad8
    uint64_t unkae0;   // 0xae0
    uint64_t unkae8;   // 0xae8
    uint64_t unkaf0;   // 0xaf0
    uint64_t unkaf8;   // 0xaf8
    uint64_t unkb00;   // 0xb00
    uint64_t unkb08;   // 0xb08
    uint64_t unkb10;   // 0xb10
    uint64_t unkb18;   // 0xb18
    uint64_t unkb20;   // 0xb20
    uint64_t unkb28;   // 0xb28
    uint64_t unkb30;   // 0xb30
    uint64_t unkb38;   // 0xb38
    uint64_t unkb40;   // 0xb40
    uint64_t unkb48;   // 0xb48
    uint64_t unkb50;   // 0xb50
    uint64_t unkb58;   // 0xb58
    uint64_t unkb60;   // 0xb60
    uint64_t unkb68;   // 0xb68
    uint64_t unkb70;   // 0xb70
    uint64_t unkb78;   // 0xb78
    uint64_t unkb80;   // 0xb80
    uint64_t unkb88;   // 0xb88
    uint64_t unkb90;   // 0xb90
    uint64_t unkb98;   // 0xb98
    uint64_t unkba0;   // 0xba0
    uint64_t unkba8;   // 0xba8
    uint64_t unkbb0;   // 0xbb0
    uint64_t unkbb8;   // 0xbb8
    uint64_t unkbc0;   // 0xbc0
    uint64_t unkbc8;   // 0xbc8
    uint64_t unkbd0;   // 0xbd0
    uint64_t unkbd8;   // 0xbd8
    uint64_t unkbe0;   // 0xbe0
    uint64_t unkbe8;   // 0xbe8
    uint64_t unkbf0;   // 0xbf0
    uint64_t unkbf8;   // 0xbf8
    uint64_t unkc00;   // 0xc00
    uint64_t unkc08;   // 0xc08
    uint64_t unkc10;   // 0xc10
    uint64_t unkc18;   // 0xc18
    uint64_t unkc20;   // 0xc20
    uint64_t unkc28;   // 0xc28
    uint64_t unkc30;   // 0xc30
    uint64_t unkc38;   // 0xc38
    uint64_t unkc40;   // 0xc40
    uint64_t unkc48;   // 0xc48
    uint64_t unkc50;   // 0xc50
    uint64_t unkc58;   // 0xc58
    uint64_t unkc60;   // 0xc60
    uint64_t unkc68;   // 0xc68
    uint64_t unkc70;   // 0xc70
    uint64_t unkc78;   // 0xc78
    uint64_t unkc80;   // 0xc80
    uint64_t unkc88;   // 0xc88
    uint64_t unkc90;   // 0xc90
    uint64_t unkc98;   // 0xc98
    uint64_t unkca0;   // 0xca0
    uint64_t unkca8;   // 0xca8
    uint64_t unkcb0;   // 0xcb0
    uint64_t unkcb8;   // 0xcb8
    uint64_t unkcc0;   // 0xcc0
    uint64_t unkcc8;   // 0xcc8
    uint64_t unkcd0;   // 0xcd0
    uint64_t unkcd8;   // 0xcd8
    uint64_t unkce0;   // 0xce0
    uint64_t unkce8;   // 0xce8
    uint64_t unkcf0;   // 0xcf0
    uint64_t unkcf8;   // 0xcf8
    uint64_t unkd00;   // 0xd00
    uint64_t unkd08;   // 0xd08
    uint64_t unkd10;   // 0xd10
    uint64_t unkd18;   // 0xd18
    uint64_t unkd20;   // 0xd20
    uint64_t unkd28;   // 0xd28
    uint64_t unkd30;   // 0xd30
    uint64_t unkd38;   // 0xd38
    uint64_t unkd40;   // 0xd40
    uint64_t unkd48;   // 0xd48
    uint64_t unkd50;   // 0xd50
    uint64_t unkd58;   // 0xd58
    uint64_t unkd60;   // 0xd60
    uint64_t unkd68;   // 0xd68
    uint64_t unkd70;   // 0xd70
    uint64_t unkd78;   // 0xd78
    uint64_t unkd80;   // 0xd80
    uint64_t unkd88;   // 0xd88
    uint64_t unkd90;   // 0xd90
    uint64_t unkd98;   // 0xd98
    uint64_t unkda0;   // 0xda0
    uint64_t unkda8;   // 0xda8
    uint64_t unkdb0;   // 0xdb0
    uint64_t unkdb8;   // 0xdb8
    uint64_t unkdc0;   // 0xdc0
    uint64_t unkdc8;   // 0xdc8
    uint64_t unkdd0;   // 0xdd0
    uint64_t unkdd8;   // 0xdd8
    uint64_t unkde0;   // 0xde0
    uint64_t unkde8;   // 0xde8
    uint64_t unkdf0;   // 0xdf0
    unsigned char unkdf8;   // 0xdf8
    unsigned char unkdf9;   // 0xdf9
    unsigned char unkdfa;   // 0xdfa
    unsigned char unkdfb;   // 0xdfb
    unsigned char unkdfc;   // 0xdfc
    unsigned char unkdfd;   // 0xdfd
    unsigned char ucPlayerFlags;   // 0xdfe
};

class PlayerCharacter : public Actor
{
public:
    bool Is1stPersonBiped(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arspBiped);
};
extern PlayerCharacter* pPlayer_2;

class AIProcess
{
public:
    void RefreshClothExtraDataCache(const Actor& arActor);
    void ForceWeaponDrawnSheathed(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arspBiped, Actor* apActor, BIPED_OBJECT aeBipedObject);
};

class ProcessLists
{
public:
    BSTempEffect* FindBipedAnimHitEffect(BSPointerHandle<TESObjectREFR> ahActor, BGSArtObject* apArt);
};
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

ModelReferenceEffect* ReferenceEffect_InstantiateBipedAnimHitEffect(TESObjectREFR* apRef, BGSArtObject* apArt);

class TaskQueueInterface
{
public:
    void QueueAttachWeapon(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arInstance, BGSEquipIndex aEquipIndex);
    void QueueAttachTorch(Actor* apActor, TESObjectLIGH* apLight, BGSEquipIndex aEquipIndex);
    void QueueAttachAmmo(Actor* apActor, TESAmmo* apAmmo, BGSEquipIndex aEquipIndex);
};
extern TaskQueueInterface* TaskQueueInterface_pInstance;

extern __declspec(thread) Actor* TESObjectREFR_pBackgroundLoadingRef;
extern __declspec(thread) unsigned int ModelLoader_uiTextureLoadLevel;

struct GameSettingsFlags
{
    unsigned int bFlag0 : 1;
    unsigned int bFlag1 : 1;
    unsigned int bFlag2 : 1;
    unsigned int bFlag3 : 1;
    unsigned int bFlag4 : 1;
    unsigned int bFlag5 : 1;
    unsigned int bFlag6 : 1;
    unsigned int bFlag7 : 1;
    unsigned int bFlag8 : 1;
    unsigned int bFlag9 : 1;
    unsigned int bFlag10 : 1;
    unsigned int bFlag11 : 1;
    unsigned int bFlag12 : 1;
    unsigned int bFlag13 : 1;
    unsigned int bFlag14 : 1;
    unsigned int bFlag15 : 1;
    unsigned int bFlag16 : 1;
    unsigned int bFlag17 : 1;
    unsigned int bFlag18 : 1;
    unsigned int bFlag19 : 1;
    unsigned int bFlag20 : 1;
    unsigned int bFlag21 : 1;
    unsigned int bFlag22 : 1;
    unsigned int bFlag23 : 1;
    unsigned int bFlag24 : 1;
    unsigned int bFlag25 : 1;
    unsigned int bFlag26 : 1;
    unsigned int bFlag27 : 1;
    unsigned int bFlag28 : 1;
    unsigned int bFlag29 : 1;
    unsigned int bFlag30 : 1;
    unsigned int bFlag31 : 1;
};

struct GameSettingsView
{
    uint64_t unk000;   // 0x0
    uint64_t unk008;   // 0x8
    uint64_t unk010;   // 0x10
    uint64_t unk018;   // 0x18
    uint64_t unk020;   // 0x20
    uint64_t unk028;   // 0x28
    uint64_t unk030;   // 0x30
    uint64_t unk038;   // 0x38
    uint64_t unk040;   // 0x40
    uint64_t unk048;   // 0x48
    uint64_t unk050;   // 0x50
    uint64_t unk058;   // 0x58
    uint64_t unk060;   // 0x60
    uint64_t unk068;   // 0x68
    uint64_t unk070;   // 0x70
    uint64_t unk078;   // 0x78
    uint64_t unk080;   // 0x80
    uint64_t unk088;   // 0x88
    uint64_t unk090;   // 0x90
    uint64_t unk098;   // 0x98
    uint64_t unk0a0;   // 0xa0
    uint64_t unk0a8;   // 0xa8
    uint64_t unk0b0;   // 0xb0
    uint64_t unk0b8;   // 0xb8
    uint64_t unk0c0;   // 0xc0
    uint64_t unk0c8;   // 0xc8
    uint64_t unk0d0;   // 0xd0
    uint64_t unk0d8;   // 0xd8
    uint64_t unk0e0;   // 0xe0
    uint64_t unk0e8;   // 0xe8
    uint64_t unk0f0;   // 0xf0
    uint64_t unk0f8;   // 0xf8
    uint64_t unk100;   // 0x100
    uint64_t unk108;   // 0x108
    uint64_t unk110;   // 0x110
    uint64_t unk118;   // 0x118
    uint64_t unk120;   // 0x120
    uint64_t unk128;   // 0x128
    uint64_t unk130;   // 0x130
    uint64_t unk138;   // 0x138
    uint64_t unk140;   // 0x140
    uint64_t unk148;   // 0x148
    uint64_t unk150;   // 0x150
    uint64_t unk158;   // 0x158
    uint64_t unk160;   // 0x160
    uint64_t unk168;   // 0x168
    uint64_t unk170;   // 0x170
    uint64_t unk178;   // 0x178
    uint64_t unk180;   // 0x180
    uint64_t unk188;   // 0x188
    uint64_t unk190;   // 0x190
    uint64_t unk198;   // 0x198
    uint64_t unk1a0;   // 0x1a0
    uint64_t unk1a8;   // 0x1a8
    uint64_t unk1b0;   // 0x1b0
    uint64_t unk1b8;   // 0x1b8
    uint64_t unk1c0;   // 0x1c0
    uint64_t unk1c8;   // 0x1c8
    uint64_t unk1d0;   // 0x1d0
    uint64_t unk1d8;   // 0x1d8
    uint64_t unk1e0;   // 0x1e0
    uint64_t unk1e8;   // 0x1e8
    uint64_t unk1f0;   // 0x1f0
    uint64_t unk1f8;   // 0x1f8
    uint64_t unk200;   // 0x200
    uint64_t unk208;   // 0x208
    uint64_t unk210;   // 0x210
    uint64_t unk218;   // 0x218
    uint64_t unk220;   // 0x220
    uint64_t unk228;   // 0x228
    uint64_t unk230;   // 0x230
    uint64_t unk238;   // 0x238
    uint64_t unk240;   // 0x240
    uint64_t unk248;   // 0x248
    uint64_t unk250;   // 0x250
    uint64_t unk258;   // 0x258
    uint64_t unk260;   // 0x260
    uint64_t unk268;   // 0x268
    uint64_t unk270;   // 0x270
    uint64_t unk278;   // 0x278
    uint64_t unk280;   // 0x280
    uint64_t unk288;   // 0x288
    uint64_t unk290;   // 0x290
    uint64_t unk298;   // 0x298
    uint64_t unk2a0;   // 0x2a0
    uint64_t unk2a8;   // 0x2a8
    uint64_t unk2b0;   // 0x2b0
    uint64_t unk2b8;   // 0x2b8
    uint64_t unk2c0;   // 0x2c0
    uint64_t unk2c8;   // 0x2c8
    uint64_t unk2d0;   // 0x2d0
    uint64_t unk2d8;   // 0x2d8
    uint64_t unk2e0;   // 0x2e0
    uint64_t unk2e8;   // 0x2e8
    uint64_t unk2f0;   // 0x2f0
    uint64_t unk2f8;   // 0x2f8
    uint64_t unk300;   // 0x300
    uint64_t unk308;   // 0x308
    uint64_t unk310;   // 0x310
    uint64_t unk318;   // 0x318
    uint64_t unk320;   // 0x320
    uint64_t unk328;   // 0x328
    uint64_t unk330;   // 0x330
    uint64_t unk338;   // 0x338
    uint64_t unk340;   // 0x340
    uint64_t unk348;   // 0x348
    uint64_t unk350;   // 0x350
    uint64_t unk358;   // 0x358
    GameSettingsFlags kFlags;   // 0x360
};
extern GameSettingsView* pSaveLoadGame;

struct LoadStateView
{
    uint64_t unk000;   // 0x0
    uint64_t unk008;   // 0x8
    uint64_t unk010;   // 0x10
    uint64_t unk018;   // 0x18
    uint64_t unk020;   // 0x20
    uint64_t unk028;   // 0x28
    uint64_t unk030;   // 0x30
    uint64_t unk038;   // 0x38
    uint64_t unk040;   // 0x40
    uint64_t unk048;   // 0x48
    uint64_t unk050;   // 0x50
    uint64_t unk058;   // 0x58
    uint64_t unk060;   // 0x60
    uint64_t unk068;   // 0x68
    uint64_t unk070;   // 0x70
    uint64_t unk078;   // 0x78
    uint64_t unk080;   // 0x80
    uint64_t unk088;   // 0x88
    uint64_t unk090;   // 0x90
    uint64_t unk098;   // 0x98
    uint64_t unk0a0;   // 0xa0
    uint64_t unk0a8;   // 0xa8
    uint64_t unk0b0;   // 0xb0
    uint64_t unk0b8;   // 0xb8
    uint64_t unk0c0;   // 0xc0
    uint64_t unk0c8;   // 0xc8
    uint64_t unk0d0;   // 0xd0
    uint64_t unk0d8;   // 0xd8
    uint64_t unk0e0;   // 0xe0
    uint64_t unk0e8;   // 0xe8
    uint64_t unk0f0;   // 0xf0
    uint64_t unk0f8;   // 0xf8
    uint64_t unk100;   // 0x100
    uint64_t unk108;   // 0x108
    uint64_t unk110;   // 0x110
    uint64_t unk118;   // 0x118
    uint64_t unk120;   // 0x120
    uint64_t unk128;   // 0x128
    uint64_t unk130;   // 0x130
    uint64_t unk138;   // 0x138
    uint64_t unk140;   // 0x140
    uint64_t unk148;   // 0x148
    uint64_t unk150;   // 0x150
    uint64_t unk158;   // 0x158
    uint64_t unk160;   // 0x160
    uint64_t unk168;   // 0x168
    uint64_t unk170;   // 0x170
    uint64_t unk178;   // 0x178
    uint64_t unk180;   // 0x180
    uint64_t unk188;   // 0x188
    uint64_t unk190;   // 0x190
    uint64_t unk198;   // 0x198
    uint64_t unk1a0;   // 0x1a0
    uint64_t unk1a8;   // 0x1a8
    uint64_t unk1b0;   // 0x1b0
    uint64_t unk1b8;   // 0x1b8
    uint64_t unk1c0;   // 0x1c0
    uint64_t unk1c8;   // 0x1c8
    bool bLoading;   // 0x1d0
};
extern LoadStateView* appMain;
extern bool TES_bLoadingMenuOpen;
extern bool bBipedAnimUpdateSkins;

bool BSUtilities_HasMorpherController(NiObjectNET* apObject);
void NiObjectNET_SetName_2(NiObjectNET* apObject, const BSFixedString& arName);

namespace bhkWorld_
{
}
bool bhkWorld_SetMotion(NiAVObject* apObject, int aePreset, bool abA, bool abB, bool abC);
void BGSModelMaterialSwap_SwapMaterials_BGSMaterialSwap(NiAVObject* apObject, const BGSModelMaterialSwap* apSwap, const void* apMaterialSwap, const TBO_InstanceData* apData, void* apQueued);
const BGSObjectInstanceExtra* AttachModsForBipedObject(BIPED_OBJECT aeBipedObject, Actor& arActor, NiNode* apNode, const ArgsType& arArgs, bool abFirstPerson, const BGSObjectInstance& arInstance, HandleListHead* apList);
int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);

struct HandleEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObj;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        uint32_t bits = arHandle.iBits;
        if (bits)
        {
            uint32_t idx = bits & 0x1fffff;
            uint32_t age = bits & 0x3e00000;
            HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[idx];
            BSHandleRefObject* hobj = entry.pObj;
            T* ptr = hobj ? reinterpret_cast<T*>(reinterpret_cast<uint8_t*>(hobj) - 0x20) : 0;
            arspSmartPointerOut = ptr;
            if (!(entry.uiFlags & 0x4000000) || (entry.uiFlags & 0x3e00000) != age ||
                (arspSmartPointerOut->m_uiRefCount >> 11) != idx)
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
};

class BipedAnim : public BSIntrusiveRefCounted
{
public:
    ~BipedAnim();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void LoadBipedParts();
    void RemoveAllParts();
    void RemovePart(BIPOBJECT* apObject, bool abQueue);
    void HideShowBufferedSkin(NiAVObject* apObject, BIPED_OBJECT aeBipedObject, bool abFirstPerson);
    NiAVObject* ApplySkinnedObjects(NiNode* apNode, BIPED_OBJECT aeBipedObject, bool abFirstPerson);
    static void AttachToParent(NiNode* apRoot, NiNode* apNode, NiNode* apParent, BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arspBiped, BIPED_OBJECT aeBipedObject);
    static void AddAddonNodes(NiNode* apModel, NiNode* apNode, BIPED_OBJECT aeBipedObject, TESObjectREFR* apRef, BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arspBiped);

protected:
    void AdjustSkinComplexion(NiAVObject* apObject, BIPED_OBJECT aeBipedObject);

private:
    bool CreateAnimationGraphManagerHolder(BIPED_OBJECT aeBipedObject, TESObjectREFR& arRef);

public:
    NiNode* pRoot;   // 0x8
    BIPOBJECT object[44];   // 0x10
    BIPOBJECT bufferedObjects[44];   // 0xf30
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;   // 0x1e50
};

// Q14: stand-in for the cloth-refresh lambda the scene-graph walk calls (its operator() is out of line in the game)
struct ClothRefreshVisitor
{
    BipedAnim* pBiped;
    bool* pRefreshClothCache;
};
int BSVisit_TraverseScenegraphAVObjects_lambda_ba6f0b0c(NiAVObject* apObject, ClothRefreshVisitor& arVisitor);

inline BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BipedAnim* apPtr) : pPtr(apPtr)
{
    if (pPtr) _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
}
inline BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer()
{
    BipedAnim* p = pPtr;
    if (p && p->DecRef() == 0)
        delete p;
}
// src: PC_PDB_2019 0x1401becb0
void BipedAnim::LoadBipedParts()
{
    NiPointer<TESObjectREFR> spactorRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);
    if (!spactorRef)
        return;
    if (!pRoot)
        return;

    TESNPC* pNPC = spactorRef->pObjectReference;
    BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> spthis(this);

    Actor* pActor = spactorRef->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spactorRef)) : 0;
    bool bFirstPerson;
    if (spactorRef == pPlayer_2 && pPlayer_2->Is1stPersonBiped(spthis))
    {
        bFirstPerson = true;
        if (pPlayer_2->ucPlayerFlags & 0x20)
        {
            RemoveAllParts();
            return;
        }
    }
    else
    {
        bFirstPerson = false;
    }
    {
        bool bRetarget = false;
        bool refreshClothCache = false;
        for (int i = 0; i < 44; ++i)
        {
            if (object[i].pPartModel && bufferedObjects[i].spPartClone.pPtr && bufferedObjects[i].spPartClone.pPtr->m_pkParent
                && object[i].pPartModel == bufferedObjects[i].pPartModel
                && bufferedObjects[i].parent.pObject == object[i].parent.pObject
                && bufferedObjects[i].parent.spInstanceData == object[i].parent.spInstanceData)
            {
                bufferedObjects[i].pSkinTexture = object[i].pSkinTexture;
                BIPOBJECT_operator_assign(&object[i], bufferedObjects[i]);
                HideShowBufferedSkin(object[i].spPartClone.pPtr, (BIPED_OBJECT)i, bFirstPerson);
                BIPOBJECT_Clear(&bufferedObjects[i]);
                if (bBipedAnimUpdateSkins && object[i].spPartClone.pPtr)
                    AdjustSkinComplexion(object[i].spPartClone.pPtr, (BIPED_OBJECT)i);
                bool bFlag1 = (pSaveLoadGame->kFlags.bFlag1 != 0);
                if (object[i].pAddon && object[i].pAddon->pArtObject
                    && !bFlag1
                    && !pActor->unknown600(false))
                {
                    BGSArtObject* pArt = object[i].pAddon->pArtObject;
                    NiPointer_ModelReferenceEffect_operator_assign_BipedAnim_2(&object[i].spHitEffect, (ModelReferenceEffect*)BSTSingletonSDMBase_pinstanceS_ProcessLists->FindBipedAnimHitEffect(hActorRef, pArt));
                    if (!object[i].spHitEffect.pPtr)
                        { BGSArtObject* pArt2 = object[i].pAddon->pArtObject; NiPointer_ModelReferenceEffect_operator_assign_BipedAnim_2(&object[i].spHitEffect, ReferenceEffect_InstantiateBipedAnimHitEffect(pActor, pArt2)); }
                }
                continue;
            }

            if (bufferedObjects[i].spPartClone.pPtr)
            {
                RemovePart(&bufferedObjects[i], false);
            }
            else if (object[i].pPartModel && bufferedObjects[i].spGraphManager.pPtr
                && object[i].pPartModel == bufferedObjects[i].pPartModel
                && bufferedObjects[i].parent.pObject == object[i].parent.pObject
                && bufferedObjects[i].parent.spInstanceData == object[i].parent.spInstanceData)
            {
                BSTSmartPointer_operator_assign_BipedAnim(&object[i].spGraphManager, bufferedObjects[i].spGraphManager);
                BIPOBJECT_Clear(&bufferedObjects[i]);
            }
            else
            {
                if (bufferedObjects[i].spGraphManager.pPtr)
                    bufferedObjects[i].spGraphManager.pPtr->DetachWeaponManagerImpl(spactorRef->kGraphHolder);
                BIPOBJECT_Clear(&bufferedObjects[i]);
            }

            BGSEquipIndex equipIndex;
            equipIndex.uiIndex = i == TESObjectREFR_GetShieldObject(spactorRef);
            TESForm* pForm = object[i].parent.pObject;
            if (pForm && pForm->cFormType == 0x2b)
            {
                BGSObjectInstanceT<TESObjectWEAP> instance((TESObjectWEAP*)pForm, object[i].parent.spInstanceData);
                unsigned char cType = static_cast<TESObjectWEAP*>(instance.pObject)->cWeaponType;
                if (cType != 10 && cType != 11)
                {
                    if (pActor != TESObjectREFR_pBackgroundLoadingRef)
                        TaskQueueInterface_pInstance->QueueAttachWeapon(pActor, instance, equipIndex);
                    else
                        spactorRef->AttachWeapon(instance, equipIndex);
                }
                continue;
            }
            if (object[i].parent.pObject && object[i].parent.pObject->cFormType == 0x22)
            {
                if (pActor != TESObjectREFR_pBackgroundLoadingRef)
                    TaskQueueInterface_pInstance->QueueAttachTorch(pActor, (TESObjectLIGH*)pForm, equipIndex);
                else
                    spactorRef->AttachTorch((TESObjectLIGH*)pForm, equipIndex);
                continue;
            }
            if (i == 40 && pForm && pForm->cFormType == 0x2c)
            {
                if (pActor != TESObjectREFR_pBackgroundLoadingRef)
                    TaskQueueInterface_pInstance->QueueAttachAmmo(pActor, (TESAmmo*)pForm, equipIndex);
                else
                    spactorRef->AttachAmmo((TESAmmo*)pForm, equipIndex);
                continue;
            }

            if (!bFirstPerson || !pNPC || pNPC->pFormRace->kBipedObjects.IsBipedObjectVisible(i))
            {
                TESModel* pModel = object[i].pPartModel;
                if (pModel && object[i].parent.pObject && (object[i].parent.pObject->cFormType == 0x1d || object[i].parent.pObject->cFormType == 0x22) && pModel != (TESModel*)-1)
                {
                    if (!pModel->cModel.QLength())
                        continue;

                    NiPointer<NiNode> spNode;
                    unsigned int uiTexLevel = ModelLoader_uiTextureLoadLevel;
                    unsigned int bFaceGen = (object[i].pPartModel && (object[i].pPartModel->ucFlags & 1)) ? 1u : 0u;
                    ArgsType argstype;
                    argstype.uiLODFadeMult = 3;
                    argstype.uiTextureLoadLevel = uiTexLevel;
                    argstype.bPostProcess = false;
                    argstype.bFaceGenModel = bFaceGen;
                    argstype.bCreateFadeNode = true;
                    argstype.bLoadTextures = true;
                    argstype.bErrorOnFail = false;
                    argstype.bUseErrorMarker = true;
                    bool bDemand = true;
                    ModelHandle handle;
                    if (!TES_bLoadingMenuOpen && !appMain->bLoading && BSModelDB_Request(object[i].pPartModel->GetModel(), handle, argstype, 1) != 0)
                    {
                        if (bDemand && IsRefDeleted(spactorRef))
                            bDemand = false;
                    }
                    const char* pModelName = object[i].pPartModel->GetModel();
                    ModelHandle demandHandle;
                    if (bDemand)
                    {
                        int hres = BSModelDB_Demand_BSResource(pModelName, demandHandle, argstype);
                        if (hres == 0)
                        {
                            NiCloningProcess cloneData;
                            spNode = demandHandle.pEntry->data;
                            BSModelDB_HandleListHead_Add(&object[i].kHandleList, demandHandle);
                            pNPC = TESNPC_GetRootFaceNPC(pNPC);
                            char cfinalName[260];
                            uint32_t uiObjID = object[i].parent.pObject->iFormID;
                            uint32_t uiAddonID = object[i].pAddon->iFormID;
                            FormatTextBuffer(cfinalName, 260, "%s (%08X)[%d]/%s (%08X)", object[i].pAddon->GetFormEditorID(), uiAddonID, pNPC->GetSex(), object[i].parent.pObject->GetFormEditorID(), uiObjID);
                            if (!BSUtilities_HasMorpherController(spNode))
                            {
                                NiPointer<NiObject> spClone = spNode->Clone(cloneData);
                                if (spClone)
                                {
                                    NiNode* pNode = spClone->IsNode();
                                    if (pNode)
                                    {
                                        pNode->m_kLocal = NiTransform_IDENTITY;
                                        pNode->SetAppCulled(0);
                                        bhkWorld_SetMotion(pNode, 2, true, true, true);
                                        BGSModelMaterialSwap_SwapMaterials_BGSMaterialSwap(pNode, object[i].pPartModel ? object[i].pPartModel->GetAsModelMaterialSwap() : 0, 0, object[i].parent.spInstanceData, 0);
                                        NiAVObject* pAttached = ApplySkinnedObjects(pNode, (BIPED_OBJECT)i, bFirstPerson);
                                        if (pAttached || !object[i].bSkinned)
                                        {
                                            if (!pAttached)
                                            {
                                                pAttached = pNode;
                                                AttachToParent(pRoot, pNode, 0, spthis, (BIPED_OBJECT)i);
                                                if (spactorRef != TESObjectREFR::pPlayerRefr || (pPlayer_2->unknown470() ^ bFirstPerson) != 0)
                                                    TESObjectREFR_AddMasterParticleAddonNodes(pNode, false);
                                                if (i >= 32 && (i <= 39 || (unsigned int)(i - 41) <= 2) && pActor->pCurrentProcess)
                                                    pActor->pCurrentProcess->ForceWeaponDrawnSheathed(spthis, pActor, (BIPED_OBJECT)i);
                                            }
                                            NiObjectNET_SetName_2(pAttached, BSFixedString(cfinalName));
                                            AddAddonNodes(spNode, pNode, (BIPED_OBJECT)i, spactorRef, spthis);
                                            if (!object[i].bSkinned && pAttached->IsNode() && !pAttached->m_pkParent)
                                                pRoot->AttachChild(pAttached, true);
                                            bool bFlag2 = (pSaveLoadGame->kFlags.bFlag1 != 0);
                                            if (object[i].pAddon && object[i].pAddon->pArtObject
                                                && !bFlag2
                                                && !pActor->unknown600(false))
                                            {
                                                BGSArtObject* pArt = object[i].pAddon->pArtObject;
                                                NiPointer_ModelReferenceEffect_operator_assign_BipedAnim_2(&object[i].spHitEffect, (ModelReferenceEffect*)BSTSingletonSDMBase_pinstanceS_ProcessLists->FindBipedAnimHitEffect(hActorRef, pArt));
                                                if (!object[i].spHitEffect.pPtr)
                                                    { BGSArtObject* pArt2 = object[i].pAddon->pArtObject; NiPointer_ModelReferenceEffect_operator_assign_BipedAnim_2(&object[i].spHitEffect, ReferenceEffect_InstantiateBipedAnimHitEffect(pActor, pArt2)); }
                                            }
                                            if (object[i].parent.pObject && object[i].parent.pObject->IsBoundObject())
                                                BIPOBJECT_SetModExtra(&object[i], AttachModsForBipedObject((BIPED_OBJECT)i, *pActor, pAttached->IsNode(), argstype, bFirstPerson, object[i].parent, &object[i].kHandleList));
                                            NiPointer_NiAVObject_operator_assign_BGSObjectInstanceExtra(&object[i].spPartClone, pAttached);
                                            CreateAnimationGraphManagerHolder((BIPED_OBJECT)i, *spactorRef);
                                            if (!refreshClothCache)
                                            {
                                                ClothRefreshVisitor kVisitor = { this, &refreshClothCache };
                                                BSVisit_TraverseScenegraphAVObjects_lambda_ba6f0b0c(pAttached, kVisitor);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }

            bRetarget = bRetarget || (((unsigned int)(i - 32) <= 7 || i == 41) && object[i].spPartClone.pPtr);
        }

        if (bRetarget)
            IAnimationGraphManagerHolder_Retarget3D(&spactorRef->kGraphHolder, true);
        if (refreshClothCache && pActor && pActor->pCurrentProcess)
            pActor->pCurrentProcess->RefreshClothExtraDataCache(*pActor);

        int iShield = TESObjectREFR_GetShieldObject(spactorRef);
        if (iShield != -1 && object[iShield].spPartClone.pPtr && object[iShield].parent.pObject && object[iShield].parent.pObject->cFormType == 0x1d && pActor->kState.DoGetSitSleepState())
            pActor->HideShield(true);
        Actor_ScaleSkinBones(pActor, 0, 0);
    }

}
}   // namespace ns_BipedAnim_LoadBipedParts
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

// @f4 0x1401bfa40  shared/misc/BipedAnim.cpp:1359
namespace ns_BipedAnim_QueueBipedParts {
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 0 };

class QueuedFile {
public:
  virtual ~QueuedFile();
  void QueueMe();

  char queueState[0x28];
  volatile long refCount;
  char queueTail[0x2c];
};

struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p) {
      unsigned remaining = _InterlockedDecrement(&p->refCount);
      if (!remaining)
        delete p;
    }
  }
  T *operator->() const { return ptr; }
  T *ptr;
};

class TESModel {
public:
  char modelState[0x2c];
  unsigned char flags;
};

struct BSModelDB {
  struct DBTraits {
    struct ArgsType {
      int lod;
      unsigned loadLevel;
      unsigned char prepareAfterLoad : 1, faceGenModel : 1, useErrorMarker : 1,
          performProcess : 1, createFadeNode : 1, loadTextures : 1;
      ArgsType(int aLod = 0, unsigned aLoadLevel = 0, bool aPrepare = true,
               bool aFaceGen = false, bool aErrorMarker = true,
               bool aProcess = true, bool aFade = false, bool aTextures = true)
          : lod(aLod), loadLevel(aLoadLevel), prepareAfterLoad(aPrepare),
            faceGenModel(aFaceGen), useErrorMarker(aErrorMarker),
            performProcess(aProcess), createFadeNode(aFade),
            loadTextures(aTextures) {}
    };
  };
};

namespace TESModelDB {
class TESQueuedHandles : public QueuedFile {
public:
  void AddRequest(TESModel *apTESModel,
                  const BSModelDB::DBTraits::ArgsType &arArgs);
};
} // namespace TESModelDB

namespace BSTextureDB {
class QueuedHandles : public QueuedFile {};
} // namespace BSTextureDB

template <class T> class BSAutoQueuedResourceCollection {
public:
  BSAutoQueuedResourceCollection(QueuedFile *aParent, unsigned priority)
      : spHandles(), parent(aParent), flags(priority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spHandles.ptr)
      spHandles.ptr->QueueMe();
  }
  const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> &operator->();
  BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spHandles;
  QueuedFile *parent;
  unsigned flags;
};

class Actor;
class BGSInventoryInterface;
class BGSObjectInstance;
class FindEquippedExtraDataFunctor;
class QueuedFile;
class TESBipedModelForm;
class TESForm;
class TESModel;
class TESObjectARMA;
class TESObjectREFR;
struct QueueData;
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void *aHandle, void *spSmartPointerOut);
extern void TESModel_QueueTextures(TESModel const *self, void *arQueuedTask,
                          unsigned int auiLoadLevel);
extern int Actor_GetSex(Actor const *self);
extern class TESModel *TESObjectARMA_GetFacebonesTESModel(TESObjectARMA *self, int aSex);
extern class TESBipedModelForm *TESBipedModelForm_GetFormAsBipedModel(class TESForm *apForm);
extern int BSModelDB_QueuedHandles_AddRequest(void *self, char const *apNameText, void *arArgs);
extern class BGSInventoryItem const *
BGSInventoryInterface_RequestInventoryItem(BGSInventoryInterface const *self,
              unsigned int const &arHandleID);
extern int BGSInventoryItem_ForEachStack_FindEquippedExtraDataFunctor(BGSInventoryItem const *self,
                         class FindEquippedExtraDataFunctor &arFunctor);
extern unsigned int BGSObjectInstanceExtra_Queue_QueueData(BGSObjectInstanceExtra const *self,
                                  struct QueueData const &arData);
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *instanceData;
  ~BGSObjectInstance() {
    TBO_InstanceData *data = instanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
};
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
};
class RefHandle {
public:
  unsigned id;
  RefHandle(const RefHandle &r) : id(r.id) {}
};
class TESObjectREFR {
public:
  char formData[0x1a];
  unsigned char formType;
  NiRefObject handle;
  char refData[0xb0];
  TESForm *base;
  BGSObjectInstance GetEquippedObject(int bodyPart, int formType) const;
  RefHandle GetHandle();
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x330];
  struct Race {
    char raceData[0x1d8];
    unsigned flags;
    bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
  } *race;
};
struct ActorPointer {
  TESObjectREFR *ptr;
  ActorPointer() : ptr(0) {}
  explicit ActorPointer(unsigned &handle) {
    ActorPointer resolved;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&handle, &resolved);
    ptr = resolved.ptr;
    resolved.ptr = 0;
  }
  ~ActorPointer() {
    if (ptr) {
      NiRefObject *handle = &ptr->handle;
      unsigned remaining = _InterlockedDecrement(&handle->m_uiRefCount);
      if (!(remaining & 0x3ff))
        handle->DeleteThis();
    }
  }
};
class TESObjectARMA {
public:
  char addonState[0x210];
  class BGSArtObjectBase {
    char boundObjectAndKeywords[0x88];
  };
  class BGSArtObject : public BGSArtObjectBase, public TESModel{} * artObject;
};
class TESBipedModelForm {
  struct Constraint;
  struct Methods {
    void *component[7];
    const char *(*GetPath)(Constraint *);
  };
  struct Constraint {
    Methods *methods;
  };

public:
  char bipedData[0xd8];
  Constraint constraint;
  const char *GetConstraint() {
    return constraint.methods->GetPath(&constraint);
  }
};
class InventoryHandle;
extern void InventoryInterface_Handle_ctor_TESBoundObject(InventoryHandle *, const RefHandle &, TESForm *);
extern void InventoryInterface_Handle_dtor(InventoryHandle *);
class InventoryHandle {
public:
  unsigned id;
  InventoryHandle(const RefHandle &actor, TESForm *item) {
    InventoryInterface_Handle_ctor_TESBoundObject(this, actor, item);
  }
  ~InventoryHandle() { InventoryInterface_Handle_dtor(this); }
};
class FindEquippedExtraDataFunctor {
public:
  BGSObjectInstanceExtra *found;
  unsigned index;
  unsigned char type;
};
struct QueueData {
  TESObjectREFR *actor;
  QueuedFile *parent;
  BSModelDB::DBTraits::ArgsType *args;
  unsigned index;
};
extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern __declspec(thread) unsigned ModelLoader_uiTextureLoadLevel;
class QueuedReference : public QueuedFile {};
struct BIPOBJECT {
  BGSObjectInstance parent;
  BGSObjectInstanceExtra* modExtra;
  TESObjectARMA *armorAddon;
  TESModel *part;
  char objectState[0x30];
};
class BipedAnim {
public:
  long refCount;
  NiNode* pRoot;
  BIPOBJECT object[44], bufferedObjects[44];
  unsigned hActorRef;
  void QueueBipedParts(IO_TASK_PRIORITY aePriority, QueuedReference *apParent);
};

// src: PC_PDB_2019 0x1401bfa40
void BipedAnim::QueueBipedParts(IO_TASK_PRIORITY aePriority,
                                QueuedReference *apParent) {
  ActorPointer spactorRef(hActorRef);
  TESObjectREFR *const &reference = spactorRef.ptr;
  if (!reference || !reference->base)
    return;
  unsigned loadLevel = ModelLoader_uiTextureLoadLevel;
  BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles> queuedtex(
      apParent, aePriority);
  BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> queued(
      apParent, aePriority);
  for (int i = 0; i < 44; ++i) {
    BIPOBJECT &slot = object[i];
    TESModel *modelPart = slot.part;
    if (!modelPart || !slot.parent.object ||
        slot.parent.object->formType == 105 ||
        modelPart == reinterpret_cast<TESModel *>(-1LL))
      continue;
    bool face = (modelPart->flags & 1) != 0;
    TESModel_QueueTextures(modelPart, &queuedtex, loadLevel);
    BSModelDB::DBTraits::ArgsType args(3, 0, false, face, true, true,
                                       slot.parent.object->formType == 43,
                                       true);
    queued->AddRequest(slot.part, args);
    Actor *actor =
        reference->formType == 65 ? static_cast<Actor *>(reference) : 0;
    if (face && actor->race->HasFlag(18) && slot.armorAddon) {
      TESModel *model = TESObjectARMA_GetFacebonesTESModel(slot.armorAddon, Actor_GetSex(actor));
      if (model)
        queued->AddRequest(model, args);
    }
    TESObjectARMA::BGSArtObject *art =
        slot.armorAddon ? slot.armorAddon->artObject : 0;
    if (art)
      queued->AddRequest(art, args);
    TESBipedModelForm *biped = TESBipedModelForm_GetFormAsBipedModel(slot.parent.object);
    if (biped) {
      const char *path = biped->GetConstraint();
      if (*path)
        BSModelDB_QueuedHandles_AddRequest(queued.operator->().ptr, path, &args);
    }
    InventoryHandle hitem(reference->GetHandle(),
                          reference->GetEquippedObject(i, NO_FORM).object);
    const BGSInventoryItem *item = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, hitem.id);
    if (item) {
      FindEquippedExtraDataFunctor findExtra = {0, 0, 0x35};
      BGSInventoryItem_ForEachStack_FindEquippedExtraDataFunctor(item, findExtra);
      if (findExtra.found) {
        QueueData qd = {reference, apParent, &args, 0};
        BGSObjectInstanceExtra_Queue_QueueData(findExtra.found, qd);
      }
    }
  }
}
}   // namespace ns_BipedAnim_QueueBipedParts

// @f4 0x1401bfdb0  shared/misc/BipedAnim.cpp:3022
namespace ns_BipedAnim_LoadBipedAnimationGraphs {



class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long iRefCount;

    void IncRefCount()
    {
        _InterlockedIncrement(&iRefCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&iRefCount) & 0x3FF) == 0)
        {
            DeleteThis();
        }
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <typename T>
class NiPointer
{
public:
    T* pObject;

    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
        {
            pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            T* pOld = pObject;
            pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return pObject; }
    T& operator*() const { return *pObject; }
};

template <int Bits, int Shift>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <typename T, typename Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

struct HandleEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


template <typename T, typename Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.uiHandle;
        if (uiHandle != 0)
        {
            uint32_t uiIndex = uiHandle & 0x1FFFFF;
            uint32_t uiAge = uiHandle & 0x3E00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            BSHandleRefObject* pObj = rEntry.pObject;
            arSmartPointer = pObj ? static_cast<T*>(pObj) : 0;
            uint32_t uiEntryFlags = rEntry.uiFlags;
            if ((uiEntryFlags & 0x04000000) && (uiEntryFlags & 0x3E00000) == uiAge)
            {
                if ((static_cast<uint32_t>(arSmartPointer.pObject->iRefCount) >> 11) == uiIndex)
                {
                    return arSmartPointer != 0;
                }
            }
            arHandle.uiHandle = 0;
            arSmartPointer = 0;
            return arSmartPointer != 0;
        }
        arSmartPointer = 0;
        return arSmartPointer != 0;
    }
};

enum BIPED_OBJECT
{
    kBipedObjectCount = 44
};

struct BIPOBJECT
{
    uint64_t Parent_pObject;
    uint64_t Parent_spInstanceData_pPtr;
    uint64_t pModExtra;
    uint64_t pArmorAddon;
    uint64_t pPart;
    uint64_t pSkinTexture;
    uint64_t spPartClone_m_pObject;
    uint64_t HandleList_pHead;
    WeaponAnimationGraphManagerHolder* pAnimGraphHolder;
    uint64_t spHitEffect_m_pObject;
    uint64_t unk50;
};

class BipedAnim : public BSIntrusiveRefCounted
{
public:
    uint32_t uiPad04;
    NiNode* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    BSPointerHandle<TESObjectREFR> hActorRef;

private:
    bool CreateAnimationGraphManagerHolder(BIPED_OBJECT aeSlot, TESObjectREFR& arRef);

public:
    void LoadBipedAnimationGraphs();
};

// src: PC_PDB_2019 0x1401bfdb0
void BipedAnim::LoadBipedAnimationGraphs()
{
    NiPointer<TESObjectREFR> sprefr;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, sprefr);
    for (uint32_t i = 0; i < kBipedObjectCount; ++i)
    {
        if (!sprefr)
        {
            break;
        }
        if (!object[i].pAnimGraphHolder)
        {
            CreateAnimationGraphManagerHolder(static_cast<BIPED_OBJECT>(i), *sprefr);
        }
    }
    sprefr = 0;
}
}   // namespace ns_BipedAnim_LoadBipedAnimationGraphs

// @f4 0x1401bfee0  shared/misc/BipedAnim.cpp:767
namespace ns_BipedAnim_SetBipedWeapon {
class BipedAnim;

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


// src: PC_PDB_2019 (TBO_InstanceData)
class TBO_InstanceData;

// src: PC_PDB_2019 (BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    T* pObject;                 // 00
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();         // 00
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void Virtual05(); virtual void Virtual06(); virtual void InitializeData(); virtual void ClearData();
    virtual void Load(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void CheckSaveGame();
    virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void GetDangerous();
    virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap();
    virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void IsMagicItem();
    virtual void IsWater(); virtual void Virtual32(); virtual void Virtual33(); virtual void GetRefCount();
    virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData();
    virtual void GetFormEditorIDLength(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate();
    virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();

    TESFileArray* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: PC_PDB_2019 (TESBoundObject; 0x68 bytes)
class TESBoundObject : public TESForm
{
public:
    // src: PC_PDB_2019 (the bounds and the rest of TESBoundObject, 20 to 68)
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    uint64_t unk30;                 // 30
    uint64_t ObjectTemplate_ItemA_pBuffer;                 // 38
    uint64_t unk40;                 // 40
    uint64_t unk48;                 // 48
    uint64_t unk50;                 // 50
    uint64_t PreviewTransform_pTransform;                 // 58
    uint64_t SoundTagComponent;                 // 60
};

// src: PC_PDB_2019 (TESFullName; 0x10 bytes)
class TESFullName
{
public:
    virtual ~TESFullName();

    void* fullName;             // 08  BSFixedString
};

// src: PC_PDB_2019 (TESObjectWEAP: TESBoundObject at 0, TESFullName at 68, BGSModelMaterialSwap at 78)
// src: modding-community layout (the animation type at 2cf, the first-person model at 2d0)
class TESObjectWEAP : public TESBoundObject, public TESFullName, public TESModel
{
public:
    // src: PC_PDB_2019 (the rest of BGSModelMaterialSwap, the other base sub-objects and the weapon data, 80 to 2c8)
    uint64_t cModel_pData;                 // 80
    uint64_t pTexturesA;                 // 88
    uint64_t pMaterialsA;                 // 90
    uint64_t pAddonsA;                 // 98
    uint64_t unka0;                 // a0
    uint64_t pSwapForm;                 // a8
    uint64_t unkb0;                 // b0
    uint64_t unkb8;                 // b8
    uint64_t TextureName_pData;                 // c0
    uint64_t unkc8;                 // c8
    uint64_t pFormEnchanting;                 // d0
    uint64_t unkd8;                 // d8
    uint64_t unke0;                 // e0
    uint64_t pData;                 // e8
    uint64_t unkf0;                 // f0
    uint64_t pEquipSlot;                 // f8
    uint64_t unk100;                // 100
    uint64_t unk108;                // 108
    uint64_t unk110;                // 110
    uint64_t Icon_TextureName_pData;                // 118
    uint64_t unk120;                // 120
    uint64_t pPickupSound;                // 128
    uint64_t pPutdownSound;                // 130
    uint64_t unk138;                // 138
    uint64_t pBlockBashImpactDataSet;                // 140
    uint64_t pAltBlockMaterialType;                // 148
    uint64_t unk150;                // 150
    uint64_t unk158;                // 158
    uint64_t pKeywordsA;                // 160
    uint64_t unk168;                // 168
    uint64_t unk170;                // 170
    uint64_t unk178;                // 178
    uint64_t unk180;                // 180
    uint64_t unk188;                // 188
    uint64_t pInstanceNamingRules;                // 190
    uint64_t unk198;                // 198
    uint64_t unk1a0;                // 1a0
    uint64_t WeaponData_pAttackSound;                // 1a8
    uint64_t WeaponData_pAttackSound2D;                // 1b0
    uint64_t WeaponData_pAttackLoop;                // 1b8
    uint64_t WeaponData_pAttackFailSound;                // 1c0
    uint64_t WeaponData_pIdleSound;                // 1c8
    uint64_t WeaponData_pEquipSound;                // 1d0
    uint64_t WeaponData_pUnEquipSound;                // 1d8
    uint64_t WeaponData_pFastEquipSound;                // 1e0
    uint64_t WeaponData_pBlockBashData;                // 1e8
    uint64_t WeaponData_pImpactDataSet;                // 1f0
    uint64_t WeaponData_pNPCAddAmmoList;                // 1f8
    uint64_t WeaponData_pAmmo;                // 200
    uint64_t WeaponData_pEquipSlot;                // 208
    uint64_t WeaponData_pEffect;                // 210
    uint64_t WeaponData_pKeywords;                // 218
    uint64_t WeaponData_pAimModel;                // 220
    uint64_t WeaponData_pZoomData;                // 228
    uint64_t WeaponData_pRangedData;                // 230
    uint64_t WeaponData_pEnchantments;                // 238
    uint64_t WeaponData_pMaterialSwapA;                // 240
    uint64_t WeaponData_pDamageTypesA;                // 248
    uint64_t WeaponData_pActorValuesA;                // 250
    uint64_t unk258;                // 258
    uint64_t unk260;                // 260
    uint64_t unk268;                // 268
    uint64_t unk270;                // 270
    uint64_t unk278;                // 278
    uint64_t unk280;                // 280
    uint64_t unk288;                // 288
    uint64_t unk290;                // 290
    uint64_t unk298;                // 298
    uint64_t unk2a0;                // 2a0
    uint64_t unk2a8;                // 2a8
    uint64_t unk2b0;                // 2b0
    uint64_t WeaponData_pSkill;                // 2b8
    uint64_t WeaponData_pResistance;                // 2c0
    uint32_t unk2c8;                        // 2c8
    uint16_t WeaponData_usRank;                        // 2cc
    uint8_t WeaponData_cAccuracyBonus;                         // 2ce
    int8_t animationType;                   // 2cf
    TESModel* firstPersonModel;             // 2d0
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
// src: reasoned name (virtual slot a1 returns the biped of the first- or third-person 3D, as the bound
// PlayerCharacter::GetBiped(bool) does)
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
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0();
    virtual const BSTSmartPointer<BipedAnim>& GetBiped(bool abFirstPerson) const;   // a1
};

// src: RTTI (PlayerCharacter, a TESObjectREFR through Actor)
class PlayerCharacter : public TESObjectREFR
{
};

// src: reasoned name (the player character)
extern PlayerCharacter* pPlayer_2;
// src: reasoned name (set while the biped keeps its current parts)
extern bool bSkipRemovePart;

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns the reference a handle lookup returned and drops it when it goes out of scope)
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

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (BGSObjectInstance: the object, then a counted pointer to its instance data)
class BGSObjectInstance
{
public:
    // src: PC_PDB_2019 0x1402f7c20
    BGSObjectInstance& operator=(const BGSObjectInstance& arInstance);

    TESForm* pObject;                       // 00
    TBO_InstanceData* spInstanceData;       // 08
};

// src: PC_PDB_2019 (BGSObjectInstanceT<TESObjectWEAP>)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

// src: PC_PDB_2019 (BIPOBJECT; 0x58 bytes)
// src: modding-community layout (the part's model at 20, the attached 3D at 30)
class TESObjectARMA;
class BGSTextureSet;
struct BIPOBJECT
{
    BGSObjectInstance parent;               // 00
    BGSObjectInstanceExtra* modExtra;                         // 10
    TESObjectARMA* armorAddon;                       // 18
    TESModel* part;                         // 20
    BGSTextureSet* skinTexture;                      // 28
    NiAVObject* partClone;                  // 30
    uint64_t HandleList_pHead;                         // 38
    uint64_t spObjectGraphManager_pPtr;                         // 40
    uint64_t spHitEffect_m_pObject;                         // 48
    uint64_t unk50;                         // 50
};


// src: PC_PDB_2019 (BIPED_OBJECT)
enum BIPED_OBJECT
{
    // src: reasoned name (no biped slot)
    BIPED_OBJECT_NONE = -1
};

// src: PC_PDB_2019 (BipedAnim)
class BipedAnim
{
public:
    // src: PC_PDB_2019 0x1401bdf50
    void RemovePart(BIPOBJECT* apObject, bool abQueueDetach);
    // src: PC_PDB_2019 0x1401c2dd0
    static BIPED_OBJECT GetBipedObject(TESObjectREFR* apRef, TESForm* apObject, BGSEquipIndex aEquipIndex);
    void SetBipedWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);

    long refCount;                                  // 00  BSIntrusiveRefCounted
    NiNode* pRoot;                                    // 08
    BIPOBJECT object[44];                           // 10
    BIPOBJECT bufferedObjects[44];                  // f30
    BSPointerHandle<TESObjectREFR> hActorRef;       // 1e50
};

// src: PC_PDB_2019 0x1401bfee0
void BipedAnim::SetBipedWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex)
{
    // Only a weapon with an animation type is shown on the biped.
    if (arWeapon.pObject && arWeapon.pObject->formType == 0x2b &&
        static_cast<TESObjectWEAP*>(arWeapon.pObject)->animationType > -1) {
        // Find the actor that owns this biped.
        // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
        // destructor handed straight to the lookup compiles to different code.
        NiPointer<TESObjectREFR> splookup;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, splookup);
        BSScopedHandleRef<TESObjectREFR> spactorRef(splookup);
        if (spactorRef) {
            // The biped slot the weapon goes to for this equip index.
            BIPED_OBJECT eSlot = GetBipedObject(spactorRef, arWeapon.pObject, aEquipIndex);
            if (eSlot != BIPED_OBJECT_NONE) {
                // Nothing to do when the slot already shows this weapon instance with its 3D attached.
                // Q14: the slot's instance is named by a reference for the two compares; indexing the slot there, or
                // naming the whole slot by a reference, gives other register roles.
                BGSObjectInstance& rParent = object[eSlot].parent;
                if (rParent.pObject != arWeapon.pObject ||
                    rParent.spInstanceData != arWeapon.spInstanceData || !object[eSlot].partClone) {
                    // Take the old part off unless the biped keeps its parts.
                    if (!bSkipRemovePart)
                        RemovePart(&object[eSlot], true);
                    // The weapon's own model, or its first-person model on the player's bipeds.
                    TESModel* pModel = static_cast<TESObjectWEAP*>(arWeapon.pObject);
                    if (pPlayer_2->GetBiped(true).pObject == this ||
                        pPlayer_2->GetBiped(false).pObject == this) {
                        TESModel* pFirstPerson = static_cast<TESObjectWEAP*>(arWeapon.pObject)->firstPersonModel;
                        if (pFirstPerson)
                            pModel = pFirstPerson;
                    }
                    // Put the weapon into the slot.
                    object[eSlot].parent = arWeapon;
                    object[eSlot].part = pModel;
                }
            }
        }
    }
}
}   // namespace ns_BipedAnim_SetBipedWeapon

// @f4 0x1401c0640  shared/misc/BipedAnim.cpp:3145
namespace ns_BipedAnim_ClearDroppedWeapons {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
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
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }
    float x, y, z;
};

class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arPoint)
    {
        Set(arPoint.x, arPoint.y, arPoint.z, arPoint.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    float x, y, z, w;
};

class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& arMat)
    {
        for (int i = 0; i < 3; ++i)
            m_pEntry[i] = arMat.m_pEntry[i];
        return *this;
    }
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

extern const NiPoint3 NiPoint3_ZERO;   // all-zero point
extern const NiMatrix3 NiMatrix3_IDENTITY;  // identity rotation

struct hknpMotionPropertiesId
{
    enum Preset
    {
        kPresetHeldStill = 2   // reasoned name: the part is held still, not simulated
    };
};

class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSMultiBoundNode;
class BSGeometry;
class bhkNPCollisionObject;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    // Name is a guess: null in NiCollisionObject, returns this in bhkNPCollisionObject.
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
};

class NiCollisionObject : public NiObject
{
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    void SetMotionType(hknpMotionPropertiesId::Preset aePreset) const;
};

class NiObjectNET : public NiObject
{
public:
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    uint64_t uiUnknownB0;   // meaning unknown (world bound, previous world transform)
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    NiPointer<NiCollisionObject> m_spCollisionObject;
};

class TESFile;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

int TESObjectREFR_GetShieldObject(TESObjectREFR*); // TESObjectREFR::GetPipboyObject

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
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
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
            {
                ahHandle.uiHandle = 0;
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

class TBO_InstanceData;
struct BIPOBJECT
{
    BGSObjectInstance item;
    BGSObjectInstanceExtra* pInstanceExtra; // name is a guess
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    NiPointer<NiAVObject> spPart3D; // name is a guess: the 3D of the equipped part
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    unsigned char uiUnknown50; // meaning unknown
};


class BipedAnim : public BSIntrusiveRefCounted
{
public:
    void ClearDroppedWeapons();
    NiNode* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    BSPointerHandle<TESObjectREFR> hActorRef;
};

// src: PC_PDB_2019 0x1401c0640
void BipedAnim::ClearDroppedWeapons()
{
    NiPointer<TESObjectREFR> spactorRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);
    if (spactorRef)
    {
        int iPipboy = TESObjectREFR_GetShieldObject(spactorRef);
        if (iPipboy != -1 && iPipboy <= 32 && object[iPipboy].spPart3D)
        {
            NiCollisionObject* pCollision = object[iPipboy].spPart3D->m_spCollisionObject;
            if (pCollision)
            {
                bhkNPCollisionObject* pNPCollision = pCollision->IsbhkNPCollisionObject();
                if (pNPCollision)
                    pNPCollision->SetMotionType(hknpMotionPropertiesId::kPresetHeldStill);
            }
            object[iPipboy].spPart3D->m_kLocal.m_Translate = NiPoint3_ZERO;
            object[iPipboy].spPart3D->m_kLocal.m_Rotate = NiMatrix3_IDENTITY;
        }
    }
    for (int i = 32; i < 40; ++i)
    {
        if (object[i].spPart3D)
        {
            NiCollisionObject* pCollision = object[i].spPart3D->m_spCollisionObject;
            if (pCollision)
            {
                bhkNPCollisionObject* pNPCollision = pCollision->IsbhkNPCollisionObject();
                if (pNPCollision)
                    pNPCollision->SetMotionType(hknpMotionPropertiesId::kPresetHeldStill);
            }
            object[i].spPart3D->m_kLocal.m_Translate = NiPoint3_ZERO;
            object[i].spPart3D->m_kLocal.m_Rotate = NiMatrix3_IDENTITY;
        }
    }
}
}   // namespace ns_BipedAnim_ClearDroppedWeapons

// @f4 0x1401c0960  shared/misc/BipedAnim.cpp:973
namespace ns_BipedAnim_SetBipedAmmo {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};



class TESObjectREFR;


// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount: the count kept in the object)
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld)
            RefManager::Release(pOld);
    }

    T* pObject;
};

// src: PC_PDB_2019 (BGSObjectInstance: a form and its instance data)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance& operator=(const BGSObjectInstance& arInstance);

    TESForm* pObject;                                  // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;  // 0x08
};

class TESModel;

// src: PC_PDB_2019 (BIPOBJECT, 88 bytes: the part's object at 0x00 and its model at 0x20)
struct BIPOBJECT
{
    BGSObjectInstance parent;   // 0x00
    char cData10[0x20 - 0x10];
    TESModel* pPart;            // 0x20: part
    char cData28[0x58 - 0x28];
};


// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20, the extra data at 0x100)
class TESObjectREFR
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cReferenceData[0x100 - 0x30];
    ExtraDataList* pExtraList;            // 0x100: spExtraList
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};


// src: PC_PDB_2019 (TESModel, BGSModelMaterialSwap: 64 bytes)
class TESModel
{
public:
    virtual ~TESModel();

    char cModelData[0x40 - 8];
};

class BGSModelMaterialSwap : public TESModel
{
};

// src: PC_PDB_2019 (BGSKeywordForm: slot 1 tests a keyword for an instance)
class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;   // slot 1

    char cKeywordData[0x20 - 8];
};

// src: PC_PDB_2019 (TESAmmo, 432 bytes: form type 0x2c; its BGSModelMaterialSwap base at 0x78, BGSKeywordForm base at 0x138)
class TESAmmo
{
public:
    char cFormData[0x1a];
    unsigned char cFormType;                      // 0x1a
    char cAmmoData1B[0x78 - 0x1b];
    BGSModelMaterialSwap kModelMaterialSwap;      // 0x78
    char cAmmoDataB8[0x138 - 0xb8];
    BGSKeywordForm kKeywordForm;                  // 0x138
};

extern bool bSkipRemovePart;
extern BGSKeyword* AmmoWornKeyword_pForm;   // the keyword the ammo needs to show on the biped

enum BIPED_OBJECT
{
    BIPED_OBJECT_AMMO = 40
};


// src: PC_PDB_2019 (BipedAnim, 7768 bytes)
class BipedAnim
{
public:
    void SetBipedAmmo(TESAmmo* apAmmo);
    void RemovePart(BIPOBJECT* apPart, bool abQueue) throw();

    unsigned int uiRefCount;                    // 0x00: BSIntrusiveRefCounted
    NiNode* pRoot;                              // 0x08
    BIPOBJECT object[44];                       // 0x10
    BIPOBJECT bufferedObjects[44];              // 0xf30
    BSPointerHandle<TESObjectREFR> hActorRef;   // 0x1e50
};

// Puts the ammo on the biped's ammo slot when the actor's weapon instance has the ammo keyword.
// src: PC_PDB_2019 0x1401c0960
void BipedAnim::SetBipedAmmo(TESAmmo* apAmmo)
{
    if (apAmmo && apAmmo->cFormType == 0x2c)
    {
        if (!bSkipRemovePart)
            RemovePart(&object[BIPED_OBJECT_AMMO], true);
        NiPointer<TESObjectREFR> spactorRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);
        BGSKeyword* pKeyword = AmmoWornKeyword_pForm;
        if (pKeyword && spactorRef)
        {
            TBO_InstanceData* pInstanceData = spactorRef->pExtraList->GetInstanceData();
            if (apAmmo->kKeywordForm.HasKeyword(pKeyword, pInstanceData))
            {
                {
                    const BGSObjectInstance kAmmo(reinterpret_cast<TESForm*>(apAmmo), 0);
                    object[BIPED_OBJECT_AMMO].parent = kAmmo;
                }
                object[BIPED_OBJECT_AMMO].pPart = &apAmmo->kModelMaterialSwap;
            }
        }
    }
}
}   // namespace ns_BipedAnim_SetBipedAmmo

// @f4 0x1401c0d00  shared/misc/BipedAnim.cpp:1043
namespace ns_BipedAnim_SetBipedTorch {
class TESModel {
public:
  char modelData[0x20];
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
      DeleteThis();
  }
};
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[2];
  unsigned char formType;
  char formPad[5];
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &h) : value(h.value) {}
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  T *operator->() const { return ptr; }
  T &operator*() const { return *ptr; }
  operator T *() const { return ptr; }
  NiPointer &operator=(T *apObject) {
    T *pold = ptr;
    if (pold != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->refCount);
      ptr = apObject;
      if (pold)
        pold->Release();
    }
    return *this;
  }
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut);
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex) {
      aHandle.value = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}


class TESObjectLIGH : public TESForm {
public:
  char lightState[0x68 - 0x20];
  TESModel model;
  char weaponState[0x2cf - 0x88];
  signed char animationType;
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refs;
};
class BGSObjectInstance {
public:
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
  BGSObjectInstance &operator=(const BGSObjectInstance &arCopy);
  ~BGSObjectInstance() {
    TBO_InstanceData *data = instanceData;
    if (data && !_InterlockedDecrement(&data->refs))
      delete data;
  }
  TESForm *object;
  TBO_InstanceData *instanceData;
};
class BGSEquipIndex {
public:
  unsigned index;
};
class TESObjectARMA;
class BGSTextureSet;
struct BIPOBJECT {
  BGSObjectInstance parent;
  BGSObjectInstanceExtra* modExtra;
  TESObjectARMA* armorAddon;
  TESModel *part;
  BGSTextureSet* skinTexture;
  char partData[0x28];
};
class BipedAnim {
public:
  long refCount;
  NiNode* pRoot;
  BIPOBJECT object[44], bufferedObjects[44];
  BSPointerHandle<TESObjectREFR> hActorRef;
  void RemovePart(BIPOBJECT *apObj, bool abQueue3DTasks);
  void SetBipedTorch(TESObjectLIGH *apTorch, BGSEquipIndex aEquipIndex);
};
extern int TESObjectREFR_GetShieldObject(TESObjectREFR *self);
extern int weaponToBipedObject[];
extern bool bSkipRemovePart;

// src: PC_PDB_2019 0x1401c0d00
void BipedAnim::SetBipedTorch(TESObjectLIGH *apTorch, BGSEquipIndex aEquipIndex) {
  if (!apTorch || apTorch->formType != 34)
    return;
  NiPointer<TESObjectREFR> spactorRef;
  BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);
  if (!spactorRef)
    return;
  int slot;
  if (apTorch->formType != 43)
    slot = aEquipIndex.index > 0 ? TESObjectREFR_GetShieldObject(spactorRef) : 32;
  else
    slot = aEquipIndex.index > 0 ? TESObjectREFR_GetShieldObject(spactorRef) : weaponToBipedObject[apTorch->animationType];
  if (slot == -1)
    return;
  if (!bSkipRemovePart)
    RemovePart(&object[slot], true);
  {
    BGSObjectInstance instance(apTorch, 0);
    object[slot].parent = instance;
  }
  object[slot].part = &apTorch->model;
}
}   // namespace ns_BipedAnim_SetBipedTorch

// @f4 0x1401c12c0  shared/misc/BipedAnim.cpp:1065
namespace ns_BipedAnim_RemoveBipedTorch {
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

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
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

    T* m_pObject;
};

extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

class NiNode;
class NiLight;
class NiRTTI;
class NiAVObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class TESFile;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    void SetLight(NiLight*, BSLight*);
};

int TESObjectREFR_GetShieldObject(TESObjectREFR*); // TESObjectREFR::GetPipboyObject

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
    // Inline in the engine header; the game keeps an out-of-line copy of it per type (0x14000ab60 for TESObjectREFR).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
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
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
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

class TBO_InstanceData;
struct BIPOBJECT
{
    BGSObjectInstance item;
    BGSObjectInstanceExtra* pModExtra;
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    NiPointer<NiAVObject> pPartClone; // name is a guess
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    unsigned char uiUnknown50; // meaning unknown
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

class BipedAnim : public BSIntrusiveRefCounted
{
public:
    void DecRefCount()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
        {
            this->~BipedAnim();
            MemoryManager::GetSingleton().Deallocate(this, false);
        }
    }
    ~BipedAnim();
    void RemovePart(BIPOBJECT*, bool);
    void RemoveBipedTorch(BGSEquipIndex);
    NiNode* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    BSPointerHandle<TESObjectREFR> hActorRef;
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* p) : pPtr(p)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRefCount();
    }
    T* pPtr;
};

class PlayerCharacter
{
public:
    bool Is1stPersonBiped(const BSTSmartPointer<BipedAnim>&);
    void SetLightPointer(BSLight*, bool);
};
class ShadowSceneNode
{
public:
    void FindAndCullLight(NiNode*, bool, bool);
};

extern ShadowSceneNode* BSShaderManager_St;
extern bool bSkipRemovePart;
extern PlayerCharacter* pPlayer_2;
extern BSPointerHandle<TESObjectREFR> hPlayer_2;

// src: PC_PDB_2019 0x1401c12c0
void BipedAnim::RemoveBipedTorch(BGSEquipIndex aEquipIndex)
{
    NiPointer<TESObjectREFR> spactorRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);
    if (!spactorRef)
        return;
    int slot = aEquipIndex.uiIndex > 0 ? TESObjectREFR_GetShieldObject(spactorRef) : 32;
    if (slot == -1)
        return;
    if (object[slot].pPartClone)
    {
        ShadowSceneNode* pScene = BSShaderManager_St;
        pScene->FindAndCullLight(object[slot].pPartClone->IsNode(), true, true);
        spactorRef->SetLight(0, 0);
    }
    if (!bSkipRemovePart)
        RemovePart(&object[slot], true);
    if (hActorRef.uiHandle == hPlayer_2.uiHandle)
    {
        BSTSmartPointer<BipedAnim> spthis(this);
        PlayerCharacter* pPlayer = pPlayer_2;
        pPlayer->SetLightPointer(0, pPlayer->Is1stPersonBiped(spthis));
    }
}
}   // namespace ns_BipedAnim_RemoveBipedTorch

// @f4 0x1401c1440  shared/misc/BipedAnim.cpp:1178
namespace ns_BipedAnim_GetTorchObject {
// src: PC_PDB_2019 0x1401c1440 (function name, parameter names, local name)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumerator names, enumerator values, bases and
// layouts of the stand-in types; untouched ranges are gaps named by their offset)


// src: PDB 1.10.155 (Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructor from a pointer, the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* pPtr;
};

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, QIndex and QAge)
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};


// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex)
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

// src: PDB 1.10.155 (member, the default constructor and the one from a pointer, the destructor, the assignment from a pointer, the conversion,
// operator->, getPtr, Acquire and Release)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    NiPointer(TObject* apObject) : m_pObject(apObject) { Acquire(apObject); }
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

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }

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

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class NiNode;
class TBO_InstanceData;
class BGSTextureSet;
class TESObjectARMA;
class BGSObjectInstanceExtra;
class ModelReferenceEffect;
class WeaponAnimationGraphManagerHolder;

// src: PDB 1.10.155 (enumerators used here, their values)
enum BIPED_OBJECT
{
    BO_NONE = -1,
    BIPED_OBJECT_EDITOR_COUNT = 0x20,
    BO_WEAPON_HAND = 0x20,
    BIPED_OBJECT_COUNT = 0x2c
};

// src: PDB 1.10.155 (member, QIndex; the size, 0x4)
class BGSEquipIndex
{
public:
    unsigned int QIndex() const { return uiIndex; }

    unsigned int uiIndex;
};

// src: PDB 1.10.155 (bases, TESObjectREFR_GetShieldObject for GetShieldObject with its return; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // TESObjectREFR::GetShieldObject (src: PDB 1.10.155, with its return): the shared map does not name this copy
    BIPED_OBJECT TESObjectREFR_GetShieldObject();

    unsigned char unknown030[0xe0];
};

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters, in both overloads); GetSmartPointer as the
// engine's header defines it, with the bodies of the game's own copies of these instances (0x14000ab60 and
// 0x14000ac90): the handle's entry gives the object, kept only while the entry is in use, of the handle's age, and
// still names that entry; the non-const overload also clears a stale handle, the const overload only clears the
// smart pointer
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<TESObjectREFR>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = rentry.spPointer.getPtr();
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                aHandle = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }

    static bool GetSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<TESObjectREFR>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<TESObjectREFR*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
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
};

// src: PDB 1.10.155 (the base, the constructors from a handle, in both overloads)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }

    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
};



namespace BSModelDB
{
    // src: PDB 1.10.155 (member; the size, 0x8)
    class HandleListHead
    {
    public:
        class HandleList;

        HandleList* pHead;
    };
}

// src: PDB 1.10.155 (members; the size, 0x10)
class BGSObjectInstance
{
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PDB 1.10.155 (members and their offsets, the destructor; the size, 0x58)
struct BIPOBJECT
{
    ~BIPOBJECT();

    BGSObjectInstance Parent;
    BGSObjectInstanceExtra* pModExtra;
    TESObjectARMA* pArmorAddon;
    TESModel* pPart;
    BGSTextureSet* pSkinTexture;
    NiPointer<NiAVObject> spPartClone;
    BSModelDB::HandleListHead HandleList;
    BSTSmartPointer<WeaponAnimationGraphManagerHolder, BSTSmartPointerIntrusiveRefCount> spObjectGraphManager;
    NiPointer<ModelReferenceEffect> spHitEffect;
    bool bSkinned;
    unsigned char unknown051[0x7];
};

// src: PDB 1.10.155 (base, members and their offsets, GetTorchObject and its parameters; the size, 0x1e58)
class BipedAnim : public BSIntrusiveRefCounted
{
public:
    void GetTorchObject(BGSEquipIndex aEquipIndex, NiPointer<NiAVObject>& arspTorch) const;

    NiNode* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;
};

// src: PC_PDB_2019 0x1401c1440
void BipedAnim::GetTorchObject(BGSEquipIndex aEquipIndex, NiPointer<NiAVObject>& arspTorch) const
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spactorRef(hActorRef);
    if (!spactorRef)
    {
        arspTorch = (NiAVObject*)0;
        return;
    }

    BIPED_OBJECT eBipObject;
    if (aEquipIndex.QIndex() > 0)
    {
        eBipObject = spactorRef->TESObjectREFR_GetShieldObject();
        if (eBipObject == BO_NONE)
        {
            arspTorch = (NiAVObject*)0;
            return;
        }
    }
    else
        eBipObject = BO_WEAPON_HAND;

    arspTorch = object[eBipObject].Parent.pObject && object[eBipObject].Parent.pObject->cFormType == 0x22   // LIGH_ID
        ? NiPointer<NiAVObject>(object[eBipObject].spPartClone)
        : NiPointer<NiAVObject>();
}
}   // namespace ns_BipedAnim_GetTorchObject

// @f4 0x1401c2e60  shared/misc/BipedAnim.cpp:1870
namespace ns_BipedAnim_ApplySkinnedObjects {
// src: PC_PDB_2019 0x1401c2e60 (function name, parameter names, local names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumerator names, enumerator values, bases, layouts
// and template arguments of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

class TESObjectREFR;
class HandleManager;


// src: PDB 1.10.155 (struct template, the reference-count policy)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (member)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, QIndex and QAge)
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the assignment from a value)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle& operator=(unsigned int aiBits)
    {
        this->iBits = aiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex)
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

// src: PDB 1.10.155 (member, the default constructor and the one from a pointer, the destructor, the assignment from a pointer, the conversion,
// operator->, getPtr, operator!= with its parameter, Acquire and Release)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TObject* apObject) : m_pObject(apObject) { Acquire(apObject); }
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

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (bases; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    unsigned char unknown030[0xe0];
};

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the body of the game's own copy of this instance (0x14000ab60): the handle's entry gives the object,
// kept only while the entry is in use, of the handle's age, and still names that entry; a stale entry clears the handle
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<TESObjectREFR>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<TESObjectREFR*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                aHandle = 0;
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

// src: PDB 1.10.155 (the base, the constructor from a handle)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
};

namespace BSVisit
{
    // src: PDB 1.10.155 (enumeration BSVisit::BSVisitControl)
    enum BSVisitControl
    {
        Continue = 0,
        Stop = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (members)
class NiRTTI
{
private:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

template <class T>
class NiTNewInterface;

// src: PDB 1.10.155 (members, the destructor)
template <class T, class TStorage>
class NiTArray
{
public:
    virtual ~NiTArray();

protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155 (base)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

class NiAVObject;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class NiTriStrips;
class BSTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
class NiCullingProcess;

// src: PDB 1.10.155 (base over the shared NiRefObject, the destructor, virtual slots 2 to 39 with their parameters
// (the IsNode pair in descending slot order))
class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();
};


class NiTimeController;

// src: PDB 1.10.155 (base, the destructor, PrependController, GetExtraData, AddExtraData, RemoveExtraData and their
// parameters; the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    virtual ~NiObjectNET();

    void PrependController(NiTimeController* pkControl);
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;
    bool AddExtraData(NiExtraData* pkExtra);
    bool RemoveExtraData(const BSFixedString& kKey);

    unsigned char unknown010[0x18];
};

// src: PDB 1.10.155 (member, GetBit and its parameter)
template <class T, class Owner>
class NiTFlags
{
public:
    bool GetBit(T aMask) const { return (Flags & aMask) != 0; }

    T Flags;
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 40 to 57 with their parameters, TOP_FADENODE, m_pkParent,
// m_uFlags, GetParent, QTopFadeNode, IsTopFadeNode; the size, 0x120); the flag's value is read from the bit the game's
// code tests (the PDB gives only its declaration)
class NiAVObject : public NiObjectNET
{
public:
    static const unsigned __int64 TOP_FADENODE = 0x4000;

    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    NiNode* GetParent() { return m_pkParent; }
    bool QTopFadeNode() const { return m_uFlags.GetBit(TOP_FADENODE); }
    BSFadeNode* IsTopFadeNode() { return QTopFadeNode() ? IsFadeNode() : 0; }

    NiNode* m_pkParent;
    unsigned char unknown030[0xd8];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned char unknown110[0x10];
};

namespace BSContainer
{
    // src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class lambda_8a2b0c07a04a53207c7c700ccae44fb2;

// src: PDB 1.10.155 (base, the destructor, virtual slots 58 to 66 with their parameters (overload pairs in descending
// slot order), m_kChildren; the size, 0x140)
class NiNode : public NiAVObject
{
public:
    virtual ~NiNode();
    virtual void AttachChild(NiAVObject*, bool);
    virtual void InsertChildAt(unsigned int, NiAVObject*);
    virtual void DetachChild(NiAVObject*);
    virtual void DetachChild(NiAVObject*, NiPointer<NiAVObject>&);
    virtual void DetachChildAt(unsigned int);
    virtual void DetachChildAt(unsigned int, NiPointer<NiAVObject>&);
    virtual void SetAt(unsigned int, NiAVObject*);
    virtual void SetAt(unsigned int, NiAVObject*, NiPointer<NiAVObject>&);
    virtual void UpdateUpwardPass(NiUpdateData&);

    // NiNode::ForEachChild<lambda_8a2b0c07a04a53207c7c700ccae44fb2> (src: PDB 1.10.155, with its parameter): an instance
    // over the lambda type that the shared map does not name
    BSContainer::ForEachResult ForEachChild(const lambda_8a2b0c07a04a53207c7c700ccae44fb2& aFunctor) const;

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned char unknown138[0x8];
};

// src: PDB 1.10.155 (base; the size, 0x1c0)
class BSFadeNode : public NiNode
{
public:
    unsigned char unknown140[0x80];
};

// src: PDB 1.10.155 (base, the destructor; the size, 0x48)
class NiTimeController : public NiObject
{
public:
    virtual ~NiTimeController();

    unsigned char unknown010[0x38];
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 40 to 42 with their parameters; the size, 0x10)
class NiAVObjectPalette : public NiObject
{
public:
    virtual ~NiAVObjectPalette();
    virtual NiAVObject* GetAVObject(const BSFixedString&) = 0;
    virtual void SetAVObject(const BSFixedString&, NiAVObject*) = 0;
    virtual void ResetAndFillFromScenegraph();
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 40 to 44 with their parameters; the size, 0x48)
class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
public:
    virtual ~NiDefaultAVObjectPalette();
    virtual NiAVObject* GetAVObject(const BSFixedString&);
    virtual void SetAVObject(const BSFixedString&, NiAVObject*);
    virtual void SetScene(NiAVObject*);
    virtual NiAVObject* GetScene();
    virtual void ResetAndFillFromScenegraph();

    unsigned char unknown010[0x38];
};

// src: PDB 1.10.155 (base, the destructor, GetNiControllerManager and its parameter, m_spObjectPalette,
// GetObjectPalette; the size, 0xc8)
class NiControllerManager : public NiTimeController
{
public:
    virtual ~NiControllerManager();

    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
    NiAVObjectPalette* GetObjectPalette() const { return m_spObjectPalette; }

    unsigned char unknown048[0x78];
    NiPointer<NiAVObjectPalette> m_spObjectPalette;
};

// BSBehaviorGraphExtraData::TagS (src: PDB 1.10.155), a static the shared map does not name
extern const BSFixedString BSBehaviorGraphExtraData_TagS;

// src: PDB 1.10.155 (base, QTag; the size, 0x28)
class BSBehaviorGraphExtraData : public NiExtraData
{
public:
    static const BSFixedString& QTag() { return BSBehaviorGraphExtraData_TagS; }

    unsigned char unknown018[0x10];
};

// BSClothExtraData::ExtraDataStr (src: PDB 1.10.155), a static the shared map does not name
extern const BSFixedString BSClothExtraData_ExtraDataStr;

// src: PDB 1.10.155 (base, the destructor, QExtraDataStr; the size, 0x80)
class BSClothExtraData : public NiExtraData
{
public:
    virtual ~BSClothExtraData();

    static const BSFixedString& QExtraDataStr() { return BSClothExtraData_ExtraDataStr; }

    unsigned char unknown018[0x68];
};

// BSConnectPoint::Parents::TagS (src: PDB 1.10.155), a static the shared map does not name
extern const BSFixedString BSConnectPoint_Parents_TagS;

namespace BSConnectPoint
{
// src: PDB 1.10.155 (base, the default constructor, Add, Tag, FindWritable and their parameters; the size, 0x30)
class Parents : public NiExtraData
{
public:
    Parents();

    void Add(const Parents& arAddParents);

    static const BSFixedString& Tag() { return BSConnectPoint_Parents_TagS; }
    static Parents* FindWritable(const NiAVObject* apObject)
    {
        if (apObject)
            return static_cast<Parents*>(apObject->GetExtraData(Tag()));
        return 0;
    }

    unsigned char unknown018[0x18];
};
}

// src: PDB 1.10.155 (enumerators used here, their values)
enum BIPED_OBJECT
{
    BO_NONE = -1,
    BIPED_OBJECT_COUNT = 0x2c
};


class TESModel;
class BGSTextureSet;
class TESObjectARMA;
class ModelReferenceEffect;
class WeaponAnimationGraphManagerHolder;

// src: PDB 1.10.155 (base, the virtual destructor)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};



namespace BSModelDB
{
// src: PDB 1.10.155 (member)
class HandleListHead
{
public:
    struct HandleList;

    HandleList* pHead;
};
}

// src: PDB 1.10.155 (members, the destructor)
struct BIPOBJECT
{
    ~BIPOBJECT();

    BGSObjectInstance Parent;
    BGSObjectInstanceExtra* pModExtra;
    TESObjectARMA* pArmorAddon;
    TESModel* pPart;
    BGSTextureSet* pSkinTexture;
    NiPointer<NiAVObject> spPartClone;
    BSModelDB::HandleListHead HandleList;
    BSTSmartPointer<WeaponAnimationGraphManagerHolder, BSTSmartPointerIntrusiveRefCount> spObjectGraphManager;
    NiPointer<ModelReferenceEffect> spHitEffect;
    bool bSkinned;
};


// src: PDB 1.10.155 (base, members, the destructor, FindSkinnedNode, ApplySkinnedObjects, AttachSkinnedObject and their
// parameters)
class BipedAnim : public BSIntrusiveRefCounted
{
public:
    ~BipedAnim();

    static bool FindSkinnedNode(NiAVObject* apAVObject);
    NiAVObject* ApplySkinnedObjects(NiNode* apClone, BIPED_OBJECT aeBipedObject, bool abFirstPerson);

protected:
    NiAVObject* AttachSkinnedObject(NiNode* apNode, NiNode* apParentNode, BIPED_OBJECT aeBipedObject, bool abFirstPerson);

public:
    NiNode* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BipedAnim::FindSkinnedNode.
// src: PDB 1.10.155 (its class key, the capture bretVal, the constructor and the call operator's declaration); the
// closure only carries the capture here: its call operator is inlined into the instance below
class lambda_bf3ef7aab69c4ec82789f7803a8defc9
{
public:
    lambda_bf3ef7aab69c4ec82789f7803a8defc9(bool& _BretVal) : bretVal(_BretVal) {}
    BSVisit::BSVisitControl operator()(NiAVObject* apObject) const;

    bool& bretVal;
};

// BSVisit::TraverseScenegraphAVObjects<lambda_bf3ef7aab69c4ec82789f7803a8defc9> (src: PDB 1.10.155, with its
// parameters): an instance over the lambda type that the shared map does not name
BSVisit::BSVisitControl BSVisit_TraverseScenegraphAVObjects_lambda_bf3ef7aa(NiAVObject* apAVObject, const lambda_bf3ef7aab69c4ec82789f7803a8defc9& visitor);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BipedAnim::ApplySkinnedObjects.
// src: PDB 1.10.155 (its class key, the captures pskinObj, __this, aeBipedObject and abFirstPerson, the constructor and the call
// operator's declaration); the closure only carries the captures here: its call operator is inlined into the instance NiNode
// declares above
class lambda_8a2b0c07a04a53207c7c700ccae44fb2
{
public:
    lambda_8a2b0c07a04a53207c7c700ccae44fb2(NiAVObject*& _PskinObj, BipedAnim* _This, BIPED_OBJECT& _AeBipedObject,
                                            bool& _AbFirstPerson)
        : pskinObj(_PskinObj), __this(_This), aeBipedObject(_AeBipedObject), abFirstPerson(_AbFirstPerson) {}
    BSContainer::ForEachResult operator()(NiAVObject* apObject) const;

    NiAVObject*& pskinObj;
    BipedAnim* __this;
    BIPED_OBJECT& aeBipedObject;
    bool& abFirstPerson;
};

// src: PDB 1.10.155 (FindSkinnedNode, its parameter and its local bretVal; its own copy, which the shared map does not
// name, is the same code)
bool BipedAnim::FindSkinnedNode(NiAVObject* apAVObject)
{
    bool bretVal = false;
    BSVisit_TraverseScenegraphAVObjects_lambda_bf3ef7aa(apAVObject, lambda_bf3ef7aab69c4ec82789f7803a8defc9(bretVal));
    return bretVal;
}

// src: PC_PDB_2019 0x1401c2e60
NiAVObject* BipedAnim::ApplySkinnedObjects(NiNode* apClone, BIPED_OBJECT aeBipedObject, bool abFirstPerson)
{
    if (!apClone)
        return 0;

    const bool bskinned = FindSkinnedNode(apClone);
    if (aeBipedObject != BO_NONE)
        object[aeBipedObject].bSkinned = bskinned;

    NiAVObject* presult = apClone;   // Q14: the result, kept for the bytes (the PDB lists no such local)
    if (pRoot)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spactorRef(hActorRef);
        if (spactorRef)
        {
            BSFadeNode* pfadeNode = apClone->IsTopFadeNode();
            NiAVObject* pskinnedClone;   // Q14: the skinned object, kept for the bytes (the PDB lists no such local)
            if (bskinned)
            {
                NiPointer<NiNode> spskeleton;
                if (pRoot && pRoot->GetParent())
                {
                    spskeleton = pRoot->GetParent();
                    if (!spskeleton->IsTopFadeNode())
                        spskeleton = spskeleton->GetParent();
                }

                NiAVObject* pskinObj = 0;
                if (pfadeNode)
                    pfadeNode->ForEachChild(lambda_8a2b0c07a04a53207c7c700ccae44fb2(pskinObj, this, aeBipedObject, abFirstPerson));
                else
                    pskinObj = AttachSkinnedObject(apClone, spskeleton, aeBipedObject, abFirstPerson);

                pskinnedClone = pskinObj;
                if (pskinnedClone != apClone)
                {
                    if (pskinnedClone)
                    {
                        NiControllerManager* pcontrollerManager = NiControllerManager::GetNiControllerManager(apClone);
                        if (pcontrollerManager)
                        {
                            pskinnedClone->PrependController(pcontrollerManager);
                            NiDefaultAVObjectPalette* ppalette =
                                static_cast<NiDefaultAVObjectPalette*>(pcontrollerManager->GetObjectPalette());
                            if (ppalette)
                                ppalette->SetScene(pskinnedClone);
                        }

                        NiExtraData* pbehaviorGraph = apClone->GetExtraData(BSBehaviorGraphExtraData::QTag());
                        if (pbehaviorGraph)
                            pskinnedClone->AddExtraData(pbehaviorGraph);

                        BSConnectPoint::Parents* pcloneParents = BSConnectPoint::Parents::FindWritable(apClone);
                        if (pcloneParents)
                        {
                            BSConnectPoint::Parents* pskinParents = BSConnectPoint::Parents::FindWritable(pskinnedClone);
                            if (!pskinParents)
                            {
                                pskinnedClone->AddExtraData(pcloneParents);
                            }
                            else
                            {
                                BSConnectPoint::Parents* pparents = new BSConnectPoint::Parents();
                                pparents->Add(*pskinParents);
                                pparents->Add(*pcloneParents);
                                pskinnedClone->RemoveExtraData(BSConnectPoint::Parents::Tag());
                                pskinnedClone->AddExtraData(pparents);
                            }
                        }

                        NiPointer<BSClothExtraData> spclothData =
                            static_cast<BSClothExtraData*>(apClone->GetExtraData(BSClothExtraData::QExtraDataStr()));
                        if (spclothData != 0)
                        {
                            apClone->RemoveExtraData(BSClothExtraData::QExtraDataStr());
                            pskinnedClone->AddExtraData(spclothData);
                        }
                    }

                    apClone->IncRefCount();
                    apClone->DecRefCount();
                }
            }
            else
            {
                pskinnedClone = 0;
            }
            presult = pskinnedClone;
        }
    }
    return presult;
}
}   // namespace ns_BipedAnim_ApplySkinnedObjects

// @f4 0x1401c3240  shared/misc/BipedAnim.cpp:3552
#pragma push_macro("VSLOT")
namespace ns_BipedAnim_InitHavok {
#define VSLOT(n) virtual void VirtualSlot##n();

// src: PC_PDB_2019 0x1401c3240


namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

class hknpBSWorld
{
public:
    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead
};

class bhkWorld
{
public:
    uint8_t pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class bhkAutoWorldMark
{
public:
    enum MarkType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Mark()
    {
        if (eMark == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->markForWrite();
    }

    bhkAutoWorldMark(bhkWorld* apWorld, MarkType aeMark) : eMark(aeMark)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Mark();
            }
            else
                pWorld = 0;
        }
        else
        {
            pWorld = 0;
            eMark = kNone;
        }
    }

    ~bhkAutoWorldMark()
    {
        if (pWorld)
        {
            if (eMark == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    MarkType eMark;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};



extern unsigned int BSUntypedPointerHandle_21_5_hNull;   // invalid handle

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iHandle(BSUntypedPointerHandle_21_5_hNull) {}
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // noalias: the caller keeps the smart pointer in a register after this call (NOALIAS-ON-ADDRESS-TAKER recipe)
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

enum BIPED_OBJECT
{
    BIPED_OBJECT_NONE = -1
};

class CFilter
{
public:
    CFilter() {}
    CFilter(unsigned int auiFilter) : uiFilter(auiFilter) {}
    unsigned short GetSystemGroup() const { return (unsigned short)(uiFilter >> 16); }

    unsigned int uiFilter;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BIPED_OBJECT GetShieldObject() const;   // GetPipboyObject

    uint8_t pad030[0xb8 - 0x30];
    TESObjectCELL* pParentCell;   // B8
};

class Actor : public TESObjectREFR
{
public:
    bool GetMount(NiPointer<Actor>& arMount) const;
    CFilter GetCollisionFilter() const;
};

class BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

struct InitHavokClosure
{
    InitHavokClosure(bhkWorld* apWorld, CFilter aFilter) : pWorld(apWorld), kFilter(aFilter) {}
    bhkWorld* pWorld;
    CFilter kFilter;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_1de7ca08(NiAVObject* apObject, const InitHavokClosure& arClosure);   // BSVisit::TraverseScenegraphNPCollision<lambda>

class BipedAnim
{
public:
    static void InitHavok(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& apBiped, BIPED_OBJECT aeBipedObject, NiAVObject* ap3d);

    BSPointerHandle<TESObjectREFR> GetActorRef() const { return ActorRef; }

    uint8_t pad0000[0x1e50];
    BSPointerHandle<TESObjectREFR> ActorRef;   // 1E50
};

void BipedAnim::InitHavok(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& apBiped, BIPED_OBJECT aeBipedObject, NiAVObject* ap3d)
{
    if (bhkUtilFunctions::FindFirstCollisionObject(ap3d))
    {
        bool bWeapon = false;
        switch (aeBipedObject)
        {
        case BO_WEAPON_HAND: case BO_WEAPON_SWORD: case BO_WEAPON_DAGGER: case BO_WEAPON_AXE: case BO_WEAPON_MACE: case BO_WEAPON_TWO_HAND_MELEE: case BO_WEAPON_BOW: case BO_WEAPON_STAFF:
        case BO_WEAPON_GUN: case BO_WEAPON_GRENADE: case BO_WEAPON_MINE:
            bWeapon = true;
            break;
        default:
            break;
        }

        NiPointer<TESObjectREFR> spactorRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR>(), spactorRef);

        bool bPipboy = false;
        if (apBiped)
        {
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(apBiped->GetActorRef(), spactorRef);
            if (spactorRef)
            {
                BIPED_OBJECT ePipboyObject = spactorRef->GetShieldObject();
                if (aeBipedObject != BIPED_OBJECT_NONE && aeBipedObject == ePipboyObject)
                    bPipboy = true;
            }
        }
        int iQuality = bPipboy ? 18 : (bWeapon ? 20 : 0);

        if (spactorRef)
        {
            TESObjectCELL* pCell = spactorRef->pParentCell;
            if (pCell)
            {
                bhkWorld* pWorld = pCell->GetHavokWorld();
                if (pWorld)
                {
                    bhkAutoWorldMark mark(pWorld, bhkAutoWorldMark::kWrite);
                    unsigned int uiGroup = 0;
                    Actor* pActor = spactorRef->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spactorRef)) : 0;
                    NiPointer<Actor> spmount;
                    if (pActor)
                    {
                        if (pActor->GetMount(spmount))
                            uiGroup = spmount->GetCollisionFilter().GetSystemGroup();
                        else
                            uiGroup = pActor->GetCollisionFilter().GetSystemGroup();
                    }
                    BSVisit_TraverseScenegraphNPCollision_lambda_1de7ca08(ap3d, InitHavokClosure(pWorld, CFilter((iQuality << 8) | 8 | (uiGroup << 16))));
                }
            }
        }
    }
}
}   // namespace ns_BipedAnim_InitHavok
#pragma pop_macro("VSLOT")

// @f4 0x1401c3a10  shared/misc/BipedAnim.cpp:2016
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BipedAnim_AttachSkinnedObject {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiNode;
class NiAVObject;
class BSGeometry;
class BSTriShape;
class TESObjectREFR;
class TESObjectCELL;
class TESNPC;
class AIProcess;
class Actor;
class BSClothExtraData;
class BipedAnim;
class hclBSWorld;
class TESObjectARMA;
struct BIPOBJECT;

template <class THandleObject, class THandleType = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public THandleType
{
public:
    BSPointerHandle(const BSPointerHandle& aRhs) { this->iBits = aRhs.iBits; }
};

enum BIPED_OBJECT
{
    BIPED_OBJECT_NONE = -1
};

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1
    };
}

namespace BSContainer
{
    enum ForEachResult
    {
        FOREACH_STOP = 0,
        FOREACH_CONTINUE = 1
    };
}


template <class TElement, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayAllocatorFunctor<TAllocator> AllocatorFunctor;

    explicit BSTArray(uint32_t auiCount)
    {
        InitialReserve(AllocatorFunctor(this), auiCount, sizeof(TElement));
    }
    ~BSTArray()
    {
        TElement* pItems = static_cast<TElement*>(this->QBuffer());
        if (pItems)
        {
            uint32_t uiSize = size;
            for (uint32_t uiIndex = 0; uiIndex < uiSize; ++uiIndex)
                pItems[uiIndex].~TElement();
            this->Deallocate();
            size = 0;
        }
    }
    template <class TItem>
    void Add(const TItem& arItem)
    {
        uint32_t uiIndex = AddUninitialized(AllocatorFunctor(this), this->QAllocSize(), sizeof(TElement));
        if (uiIndex != uint32_t(-1))
            new (static_cast<TElement*>(this->QBuffer()) + uiIndex) TElement(arItem);
    }
    TElement* begin() { TElement* pBegin = 0; if (size) pBegin = static_cast<TElement*>(this->QBuffer()); return pBegin; }
    TElement* end() { TElement* pEnd = 0; if (size) pEnd = static_cast<TElement*>(this->QBuffer()) + size; return pEnd; }
    template <class TFunctor>
    BSContainer::ForEachResult ForEach(TFunctor& arFunctor)
    {
        TElement* pIter = begin();
        TElement* pEnd = end();
        for (; pIter != pEnd; ++pIter)
        {
            if (arFunctor(*pIter) != BSContainer::FOREACH_CONTINUE)
                return BSContainer::FOREACH_STOP;
        }
        return BSContainer::FOREACH_CONTINUE;
    }
};

template <class TElement>
class BSScrapArray : public BSTArray<TElement, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiCount) : BSTArray<TElement, BSScrapArrayAllocator>(auiCount) {}
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0x10, true); }
    static void operator delete(void* pvMem);

    virtual void GetRTTI();   // slot 2 (+0x10)
    virtual void unknown018();   // slot 3 (+0x18)
    virtual NiNode* IsNode();   // slot 4 (+0x20)
    virtual void IsSwitchNode();   // slot 5 (+0x28)
    virtual void IsFadeNode();   // slot 6 (+0x30)
    virtual void IsMultiBoundNode();   // slot 7 (+0x38)
    virtual BSGeometry* IsGeometry();   // slot 8 (+0x40)
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;   // 0x10
    NiObject* m_spControllers;   // 0x18
    NiExtraDataContainer* pExtra;   // 0x20
};


class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;   // 0x28
    NiTransform m_kLocal;   // 0x30
    NiTransform m_kWorld;   // 0x70
    NiBound m_kWorldBound;   // 0xb0
    NiTransform m_kPreviousWorld;   // 0xc0
    NiObject* m_spCollisionObject;   // 0x100
    uint64_t m_uFlags;   // 0x108
    uint64_t uiUserData;   // 0x110
    float fFadeAmount;   // 0x118
    unsigned char eMultType;   // 0x11c
    unsigned char cMeshLODFadingLevel;   // 0x11d
    unsigned char ucCurrentMeshLODLevel;   // 0x11e
    unsigned char ucPreviousMeshLODLevel;   // 0x11f
};

template <class TNiTArrayElement, class TNiTArrayAllocator>
class NiTArray
{
public:
    virtual ~NiTArray();

    void Compact();
    // Q14: Gamebryo NiTArray::UpdateSize form
    void UpdateSize()
    {
        while (m_usSize > 0)
        {
            if (m_pBase[m_usSize - 1] != TNiTArrayElement(0))
                break;
            m_usSize--;
        }
    }
    unsigned int GetSize() const { return m_usSize; }
    TNiTArrayElement& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    TNiTArrayElement* m_pBase;   // 0x8
    unsigned short m_usMaxSize;   // 0x10
    unsigned short m_usSize;   // 0x12
    unsigned short m_usESize;   // 0x14
    unsigned short m_usGrowBy;   // 0x16
};

template <class TNewElement>
class NiTNewInterface
{
};

template <class TNiTObjectArrayElement>
class NiTObjectArray : public NiTArray<TNiTObjectArrayElement, NiTNewInterface<TNiTObjectArrayElement> >
{
};

class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int uiChildArraySize);

    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // slot 58 (+0x1d0)
    virtual void InsertChildAt();   // slot 59 (+0x1d8)
    virtual void unknown1e0();   // slot 60 (+0x1e0)
    virtual void DetachChild(NiAVObject* apChild);   // slot 61 (+0x1e8)

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
    unsigned int DirtyState;   // 0x138
    float fMeshLODFadeAmount;   // 0x13c
};

namespace BSSkin
{
    class Instance : public NiObject
    {
    public:
        BSTArray<NiAVObject*, BSTArrayHeapAllocator> Bones;   // 0x10
        BSTArray<NiTransform*, BSTArrayHeapAllocator> WorldTransforms;   // 0x28
        void* spSkinData;   // 0x40
        NiAVObject* pRootParent;   // 0x48
    };
}

class BSGeometry : public NiAVObject
{
public:
    NiBound kModelBound;   // 0x120
    NiObject* spEffectState;   // 0x130
    NiObject* spShaderProperty;   // 0x138
    BSSkin::Instance* spSkinInstance;   // 0x140
};

class BSTriShape : public BSGeometry
{
};

class TESModel
{
public:
    virtual ~TESModel();   // slot 0 (+0x0)
    virtual void GetFormComponentType();   // slot 1 (+0x8)
    virtual void InitializeDataComponent();   // slot 2 (+0x10)
    virtual void ClearDataComponent();   // slot 3 (+0x18)
    virtual void InitComponent();   // slot 4 (+0x20)
    virtual void unknown028();   // slot 5 (+0x28)
    virtual void unknown030();   // slot 6 (+0x30)
    virtual const char* GetModel() const;   // slot 7 (+0x38)

    BSFixedString cModel;   // 0x8
    void* pTextures;   // 0x10
    void* pMaterialSwaps;   // 0x18
    void* pFaceGenData;   // 0x20
    unsigned int uiTextureCount;   // 0x28
    unsigned char ucFlags;   // 0x2c
};

class TBO_InstanceData;
struct BIPOBJECT
{
    TESForm* pParent;   // 0x0
    TBO_InstanceData* pInstanceData;   // 0x8
    TESForm* pPart;   // 0x10
    TESObjectARMA* pAddon;   // 0x18
    TESModel* pPartModel;   // 0x20
    NiAVObject* pPartClone;   // 0x28
    NiAVObject* pModExtra;   // 0x30
    void* pHitEffect;   // 0x38
    uint64_t spObjectGraphManager_pPtr;   // 0x40
    uint64_t spHitEffect_m_pObject;   // 0x48
    uint64_t unk50;   // 0x50
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    void GetTransform(NiTransform& arTransform) const;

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
    virtual bool unknown750(unsigned int auiFlag);   // slot 234 (+0x750)

    uint64_t unk030;   // 0x30
    uint64_t unk038;   // 0x38
    uint64_t unk040;   // 0x40
    uint64_t unk048;   // 0x48
    uint64_t unk050;   // 0x50
    uint64_t unk058;   // 0x58
    uint64_t unk060;   // 0x60
    uint64_t pSinksA_pBuffer;   // 0x68
    uint64_t unk070;   // 0x70
    uint64_t unk078;   // 0x78
    uint64_t pPendingRegistersA_pBuffer;   // 0x80
    uint64_t unk088;   // 0x88
    uint64_t unk090;   // 0x90
    uint64_t pPendingUnregistersA_pBuffer;   // 0x98
    uint64_t unk0a0;   // 0xa0
    uint64_t unk0a8;   // 0xa8
    uint64_t unk0b0;   // 0xb0
    TESObjectCELL* pParentCell;   // 0xb8
};

class AIProcess
{
public:
    BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>* GetBoneScaleMap(Actor& arActor, bool abFirstPerson, NiAVObject* apObject) const;
    void RefreshClothExtraDataCache(const Actor& arActor);
};

class Actor : public TESObjectREFR
{
public:
    TESNPC* GetNPC() const;
    int GetSex() const;

    uint64_t unk0c0;   // 0xc0
    uint64_t unk0c8;   // 0xc8
    uint64_t unk0d0;   // 0xd0
    uint64_t unk0d8;   // 0xd8
    uint64_t data_pObjectReference;   // 0xe0
    uint64_t unk0e8;   // 0xe8
    uint64_t pLoadedData;   // 0xf0
    uint64_t pInventoryList;   // 0xf8
    uint64_t spExtraList_pPtr;   // 0x100
    uint64_t unk108;   // 0x108
    uint64_t unk110;   // 0x110
    uint64_t pPostUpdateDispelList;   // 0x118
    uint64_t unk120;   // 0x120
    uint64_t unk128;   // 0x128
    uint64_t unk130;   // 0x130
    uint64_t unk138;   // 0x138
    uint64_t unk140;   // 0x140
    uint64_t unk148;   // 0x148
    uint64_t unk150;   // 0x150
    uint64_t unk158;   // 0x158
    uint64_t unk160;   // 0x160
    uint64_t unk168;   // 0x168
    uint64_t unk170;   // 0x170
    uint64_t pSinksA_pBuffer;   // 0x178
    uint64_t unk180;   // 0x180
    uint64_t unk188;   // 0x188
    uint64_t unk190;   // 0x190
    uint64_t unk198;   // 0x198
    uint64_t unk1a0;   // 0x1a0
    uint64_t unk1a8;   // 0x1a8
    uint64_t unk1b0;   // 0x1b0
    uint64_t unk1b8;   // 0x1b8
    uint64_t unk1c0;   // 0x1c0
    uint64_t unk1c8;   // 0x1c8
    uint64_t unk1d0;   // 0x1d0
    uint64_t unk1d8;   // 0x1d8
    uint64_t unk1e0;   // 0x1e0
    uint64_t unk1e8;   // 0x1e8
    uint64_t unk1f0;   // 0x1f0
    uint64_t unk1f8;   // 0x1f8
    uint64_t pPendingUnregistersA_pBuffer;   // 0x200
    uint64_t unk208;   // 0x208
    uint64_t unk210;   // 0x210
    uint64_t unk218;   // 0x218
    uint64_t unk220;   // 0x220
    uint64_t unk228;   // 0x228
    uint64_t unk230;   // 0x230
    uint64_t unk238;   // 0x238
    uint64_t pPendingRegistersA_pBuffer;   // 0x240
    uint64_t unk248;   // 0x248
    uint64_t unk250;   // 0x250
    uint64_t unk258;   // 0x258
    uint64_t unk260;   // 0x260
    uint64_t unk268;   // 0x268
    uint64_t unk270;   // 0x270
    uint64_t unk278;   // 0x278
    uint64_t unk280;   // 0x280
    uint64_t unk288;   // 0x288
    uint64_t unk290;   // 0x290
    uint64_t unk298;   // 0x298
    uint64_t unk2a0;   // 0x2a0
    uint64_t unk2a8;   // 0x2a8
    uint64_t unk2b0;   // 0x2b0
    uint64_t unk2b8;   // 0x2b8
    uint64_t unk2c0;   // 0x2c0
    uint64_t unk2c8;   // 0x2c8
    uint64_t unk2d0;   // 0x2d0
    uint64_t unk2d8;   // 0x2d8
    uint64_t unk2e0;   // 0x2e0
    uint64_t unk2e8;   // 0x2e8
    uint64_t pEditorLocForm;   // 0x2f0
    uint64_t pEditorLocation;   // 0x2f8
    AIProcess* pCurrentProcess;   // 0x300
};

class TESObjectARMA
{
public:
    TESModel* GetFacebonesTESModel(int aeSex);
};

NiNode* DemandFaceBonesModel(const char* apModelName);
extern BSSpinLock sPartsCriticalSection;
extern const float real_3f800000;

class TESNPC
{
public:
    void ScaleFaceBones(NiAVObject* apObject, bool abScale) const;
    void BakeChargenMorphs(NiNode* apNode, NiNode* apFaceBones, const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>* apBoneScaleMap);
};

class bhkWorld
{
public:
    uint64_t unk000;   // 0x0
    uint64_t unk008;   // 0x8
    uint64_t spTaskQueue_m_pntr;   // 0x10
    uint64_t StepListenerA_pBuffer;   // 0x18
    uint64_t unk020;   // 0x20
    uint64_t unk028;   // 0x28
    uint64_t spBehaviorInterface_m_pntr;   // 0x30
    uint64_t unk038;   // 0x38
    uint64_t unk040;   // 0x40
    uint64_t unk048;   // 0x48
    uint64_t unk050;   // 0x50
    uint64_t unk058;   // 0x58
    uint64_t spWorldNP_m_pntr;   // 0x60
    uint64_t unk068;   // 0x68
    uint64_t CharProxyManager_pDeferredReleaseColObjs;   // 0x70
    uint64_t CharProxyManager_ProxyControllersA_pBuffer;   // 0x78
    uint64_t unk080;   // 0x80
    uint64_t unk088;   // 0x88
    uint64_t unk090;   // 0x90
    uint64_t unk098;   // 0x98
    uint64_t unk0a0;   // 0xa0
    uint64_t CharProxyManager_mProxyControllerIndex_pTerminator;   // 0xa8
    uint64_t unk0b0;   // 0xb0
    uint64_t CharProxyManager_mProxyControllerIndex_pTable;   // 0xb8
    uint64_t CharProxyManager_DeferredCommandsA_pBuffer;   // 0xc0
    uint64_t unk0c8;   // 0xc8
    uint64_t unk0d0;   // 0xd0
    uint64_t unk0d8;   // 0xd8
    uint64_t CharRigidBodyManager_pDeferredReleaseColObjs;   // 0xe0
    uint64_t CharRigidBodyManager_RigidBodyControllersA_pBuffer;   // 0xe8
    uint64_t unk0f0;   // 0xf0
    uint64_t unk0f8;   // 0xf8
    uint64_t unk100;   // 0x100
    uint64_t unk108;   // 0x108
    uint64_t unk110;   // 0x110
    uint64_t CharRigidBodyManager_mRigidBodyControllerIndex_pTerminator;   // 0x118
    uint64_t unk120;   // 0x120
    uint64_t CharRigidBodyManager_mRigidBodyControllerIndex_pTable;   // 0x128
    uint64_t CharRigidBodyManager_DeferredCommandsA_pBuffer;   // 0x130
    uint64_t unk138;   // 0x138
    uint64_t unk140;   // 0x140
    hclBSWorld* pClothWorld;   // 0x148
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class BSClothExtraData
{
public:
    void SetWorld(hclBSWorld* apWorld);
};

namespace BSClothUtils
{
    BSClothExtraData* CreateClothFor3d(NiAVObject& arObject, const char* apName, const NiTransform& arTransform, NiAVObject* apSkeleton);
}

class BGSDismembermentManager
{
public:
    void AddFinalizeDismembermentObject(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahActor, NiAVObject* apObject, bool abA, bool abB);
};
extern BGSDismembermentManager* BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager;
extern const char str_empty[];

template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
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

template <class TManagerObject, class TManager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: proven handle-lookup body made visible so the caller knows the out-pointer does not escape
    static bool GetSmartPointer(BSPointerHandle<TManagerObject, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<TManagerObject>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<TManagerObject*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return static_cast<TManagerObject*>(spSmartPointerOut) != 0;
    }
};

class DoAdjustSkinComplexion
{
public:
    DoAdjustSkinComplexion(BIPED_OBJECT aeBipedObject, BIPOBJECT* apObjects, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahActor)
        : eBipedObject(aeBipedObject), pObjects(apObjects), hActor(ahActor)
    {
    }
    BSVisit::BSVisitControl operator()(NiAVObject* apObject);

    BIPED_OBJECT eBipedObject;   // 0x0
    BIPOBJECT* pObjects;   // 0x8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor;   // 0x10
};

namespace BSVisit
{
    // Q14: the template's body, inlined at its first level as the game does
    template <class TFunctor>
    BSVisitControl TraverseScenegraphGeometries(NiAVObject* apObject, TFunctor& arFunctor)
    {
        BSVisitControl eResult = BSVISIT_CONTINUE;
        if (apObject)
        {
            BSGeometry* pGeometry = apObject->IsGeometry();
            if (pGeometry)
                return arFunctor(pGeometry);
            NiNode* pNode = apObject->IsNode();
            if (pNode)
            {
                unsigned int uiSize = pNode->m_kChildren.GetSize();
                for (unsigned int i = 0; i < uiSize; ++i)
                {
                    if (eResult == BSVISIT_STOP)
                        break;
                    eResult = TraverseScenegraphGeometries(pNode->m_kChildren.GetAt(i), arFunctor);
                }
            }
        }
        return eResult;
    }
}

struct FaceBoneFlagVisitor
{
};

struct BoneScaleVisitor
{
    TESNPC* pNPC;
    BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>* pBoneScaleMap;
};

BSVisit::BSVisitControl BSVisit_TraverseScenegraphGeometries_lambda_46f8217d(NiAVObject* apObject, FaceBoneFlagVisitor& arFunctor);
BSVisit::BSVisitControl BSVisit_TraverseScenegraphGeometries_lambda_08be9c43(NiAVObject* apObject, BoneScaleVisitor& arFunctor);

class BipedAnim : public BSIntrusiveRefCounted
{
public:
    NiAVObject* AttachSkinnedObject(NiNode* apNode, NiNode* apParentNode, BIPED_OBJECT aeBipedObject, bool abFirstPerson);
    void LoadFaceBonesModel(BIPED_OBJECT aeBipedObject, NiPointer<NiNode>& arspFaceBones);
    void HideShowSkinParts(BSTriShape* apShape, BIPED_OBJECT aeBipedObject, bool abFirstPerson);

    NiNode* pRoot;   // 0x8
    BIPOBJECT object[44];   // 0x10
    BIPOBJECT bufferedObjects[44];   // 0xf30
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;   // 0x1e50
};

// Q14: stand-in for the lambda the bone walk calls (its operator() is out of line in the game)
struct BoneBinder
{
    BSContainer::ForEachResult BipedAnim_lambda_626d7614_operator_call(NiAVObject*& arpBone);
    BSContainer::ForEachResult operator()(NiAVObject*& arpBone) { return BipedAnim_lambda_626d7614_operator_call(arpBone); }

    BipedAnim* pBiped;
    BSSkin::Instance** ppskin;
    unsigned int* puiBone;
};

// Q14: stand-in body for the same-unit loader defined ahead of the target (the game's is out of line); it only
// assigns the out-pointer
void BipedAnim::LoadFaceBonesModel(BIPED_OBJECT aeBipedObject, NiPointer<NiNode>& arspFaceBones)
{
    arspFaceBones = 0;
    sPartsCriticalSection.Lock();
    TESObjectARMA* pAddon = object[aeBipedObject].pAddon;
    if (pAddon)
    {
        NiPointer<TESObjectREFR> spactorRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);
        if (spactorRef)
        {
            Actor* pActor = spactorRef->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spactorRef)) : 0;
            if (pActor)
            {
                TESModel* pModel = pAddon->GetFacebonesTESModel(pActor->GetSex());
                if (pModel)
                    arspFaceBones = DemandFaceBonesModel(pModel->GetModel());
            }
        }
    }
    sPartsCriticalSection.Unlock();
}

// src: PC_PDB_2019 0x1401c3a10
NiAVObject* BipedAnim::AttachSkinnedObject(NiNode* apNode, NiNode* apParentNode, BIPED_OBJECT aeBipedObject, bool abFirstPerson)
{
    NiAVObject* pResult = 0;
    NiNode* pAttachNode = apParentNode;
    NiPointer<TESObjectREFR> spactorRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);
    if (!spactorRef)
        return 0;

    apNode->m_kChildren.Compact();
    apNode->m_kChildren.UpdateSize();

    Actor* pActor = spactorRef->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spactorRef)) : 0;
    if (aeBipedObject != BO_NONE && object[aeBipedObject].pPartModel && (object[aeBipedObject].pPartModel->ucFlags & 1) && pActor)
    {
        NiPointer<NiNode> spfaceBones;
        LoadFaceBonesModel(aeBipedObject, spfaceBones);
        if (spfaceBones)
        {
            TESNPC* pNPC = pActor->GetNPC();
            BSVisit_TraverseScenegraphGeometries_lambda_46f8217d(spfaceBones, FaceBoneFlagVisitor());
            pNPC->ScaleFaceBones(spfaceBones, true);
            pNPC->BakeChargenMorphs(apNode, spfaceBones, 0);
            AIProcess* pProcess = pActor->pCurrentProcess;
            if (pProcess)
            {
                BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>* pBoneScaleMap = pProcess->GetBoneScaleMap(*pActor, false, 0);
                if (!pBoneScaleMap)
                    pBoneScaleMap = pProcess->GetBoneScaleMap(*pActor, true, 0);
                if (pBoneScaleMap)
                {
                    BoneScaleVisitor kScaleVisitor = { pNPC, pBoneScaleMap };
                    BSVisit_TraverseScenegraphGeometries_lambda_08be9c43(apNode, kScaleVisitor);
                }
            }
        }
    }

    NiNode* pSkeleton = pRoot;
    const char* pName = (aeBipedObject != BO_NONE && object[aeBipedObject].pPartModel) ? object[aeBipedObject].pPartModel->GetModel() : str_empty;
    NiTransform actorTransf;
    actorTransf.m_fScale = real_3f800000;
    spactorRef->GetTransform(actorTransf);
    bool bClothCreated = false;
    BSClothExtraData* pCloth = BSClothUtils::CreateClothFor3d(*apNode, pName, actorTransf, pSkeleton);
    if (pCloth)
    {
        bClothCreated = true;
        TESObjectCELL* pCell = spactorRef->pParentCell;
        if (pCell)
        {
            bhkWorld* pWorld = pCell->GetHavokWorld();
            if (pWorld)
                pCloth->SetWorld(pWorld->pClothWorld);
        }
    }

    apNode->m_kLocal.m_Translate = NiPoint3::ZERO;
    unsigned short usSkinned = 0;
    for (unsigned int i = 0; usSkinned < 2 && i < apNode->m_kChildren.GetSize(); ++i)
    {
        NiAVObject* pChild = apNode->m_kChildren.GetAt(i);
        if (pChild)
        {
            BSGeometry* pGeometry = pChild->IsGeometry();
            if (pGeometry && pGeometry->spSkinInstance)
                ++usSkinned;
        }
    }

    if (apParentNode && usSkinned >= 2)
    {
        pAttachNode = new NiNode(0);
        apParentNode->AttachChild(pAttachNode, true);
        pResult = pAttachNode;
    }

    BSScrapArray<NiPointer<NiAVObject> > TempBoneArray(apNode->m_kChildren.GetSize());
    for (unsigned int i = 0; i < apNode->m_kChildren.GetSize(); ++i)
    {
        NiAVObject* pChild = apNode->m_kChildren.GetAt(i);
        if (pChild && !pChild->IsGeometry())
        {
            TempBoneArray.Add(pChild);
            apNode->DetachChild(pChild);
            continue;
        }

        DoAdjustSkinComplexion m(aeBipedObject, object, hActorRef);
        BSVisit::TraverseScenegraphGeometries(pChild, m);
        BSSkin::Instance* pskin = pChild ? static_cast<BSGeometry*>(pChild)->spSkinInstance : 0;
        if (pskin)
        {
            if (!pResult)
                pResult = pChild;
            unsigned int uiBone = 0;
            BoneBinder kBinder = { this, &pskin, &uiBone };
            pskin->Bones.ForEach(kBinder);
            if (pAttachNode)
            {
                if (pActor && pActor->unknown750(0x800))
                    BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager->AddFinalizeDismembermentObject(hActorRef, pChild, false, false);
                pskin->pRootParent = apParentNode;
                pAttachNode->AttachChild(pChild, true);
            }
            HideShowSkinParts(static_cast<BSTriShape*>(pChild), aeBipedObject, abFirstPerson);
        }
    }

    if (bClothCreated && pActor && pActor->pCurrentProcess)
        pActor->pCurrentProcess->RefreshClothExtraDataCache(*pActor);

    apNode->m_kChildren.Compact();
    apNode->m_kChildren.UpdateSize();
    return pResult;
}
}   // namespace ns_BipedAnim_AttachSkinnedObject
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x1401c4840  shared/misc/BipedAnim.cpp:169
namespace ns_BipedAnim_lambda_46f8217d_operator_call {

struct Ref
{
    uint8_t unk000[0x10];
    uint8_t name[0x130]; // 0x10
    void*   unk140;      // 0x140
};

BSFixedString StripFaceBonesName(const void* name);
void          NiObjectNET_SetName_2(Ref* ref, const BSFixedString& name);

struct Object
{
    int BipedAnim_lambda_46f8217d_operator_call(Ref* ref);
};

int Object::BipedAnim_lambda_46f8217d_operator_call(Ref* apGeom)
{
    if (apGeom && apGeom->unk140)
    {
        NiObjectNET_SetName_2(apGeom, StripFaceBonesName(apGeom->name));
    }
    return BSVisit::Continue;
}
}   // namespace ns_BipedAnim_lambda_46f8217d_operator_call

// @f4 0x1401c4890  shared/misc/BipedAnim.cpp:178
namespace ns_BipedAnim_lambda_46f8217d_helper_func_cdecl {

struct BSGeometry
{
    uint8_t unk000[0x10];
    uint8_t name[0x130]; // 0x10
    void*   spSkinInstance;      // 0x140
};

BSFixedString StripFaceBonesName(const void* name);
void          NiObjectNET_SetName_2(BSGeometry* ref, const BSFixedString& name);

int BipedAnim_lambda_46f8217d_helper_func_cdecl(BSGeometry* apGeom)
{
    if (apGeom && apGeom->spSkinInstance)
    {
        NiObjectNET_SetName_2(apGeom, StripFaceBonesName(apGeom->name));
    }
    return BSVisit::Continue;
}
}   // namespace ns_BipedAnim_lambda_46f8217d_helper_func_cdecl

// @f4 0x1401c4cd0  shared/misc/BipedAnim.cpp:1461
namespace ns_AttachModsForBipedObject {
enum BIPED_OBJECT { BIPED_OBJECT_NONE = -1 };
enum ENUM_FORM_ID { kNONE = 0 };

class BGSInventoryInterface;
class TESObjectREFR;
struct BSModelDB {
  struct DBTraits {
    struct ArgsType;
  };
  class HandleListHead;
};

class TESBoundObject {
public:
  virtual ~TESBoundObject();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Unk05();
  virtual void Unk06();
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
  virtual bool IsBoundObject() const;
  bool IsBound() const throw() { return IsBoundObject(); }
};

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  virtual void GetKeywordData();
  virtual void DeleteKeywordData();
  virtual void CreateKeywordData();
  virtual void GetBlockBashData();
  virtual void DeleteBlockBashData();
  virtual void CreateBlockBashData();
  virtual void GetEnchantmentArray();
  virtual void DeleteEnchantmentArray();
  virtual void CreateEnchantmentArray();
  virtual void GetMaterialSwapArray();
  virtual void DeleteMaterialSwapArray();
  virtual void CreateMaterialSwapArray();
  virtual void GetWeight();
  virtual void GetValue();
  virtual void GetHealth();
  virtual void GetColorRemappingIndex();
  virtual void PostAttach3D(NiAVObject *apObj3D, TESObjectREFR *apRef) const;
  void PostAttach(NiAVObject *apObj3D, TESObjectREFR *apRef) const throw() { PostAttach3D(apObj3D, apRef); }
  long refCount;
};

class BGSObjectInstance {
public:
  TESBoundObject *object;
  TBO_InstanceData *instanceData;
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *data = instanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
};

class FindEquippedExtraDataFunctor {
public:
  const BGSObjectInstanceExtra *found;
  unsigned index;
  unsigned char type;
};

extern bhkWorld *TESObjectCELL_GetbhkWorld(TESObjectCELL const *self) throw();
extern unsigned int BGSObjectInstanceExtra_LoadAndAttach3D(BGSObjectInstanceExtra const *self, NiNode *apParent, BSModelDB::DBTraits::ArgsType const &arArgs, TESObjectREFR *apOwnerRef, BSModelDB::HandleListHead *apHandleList, bool abFirstPerson, TBO_InstanceData const *apOverrideInstanceData, bool aForceHiResLOD) throw();
extern void TESObjectREFR_InitModHavok(bhkWorld *apWorld, NiAVObject *apRoot, BGSObjectInstanceExtra const *apExtra, bool) throw();
extern BGSInventoryItem const *BGSInventoryInterface_RequestInventoryItem(BGSInventoryInterface const *self, unsigned int const &arHandleID) throw();
extern int BGSInventoryItem_ForEachStack_FindEquippedExtraDataFunctor(BGSInventoryItem const *self, FindEquippedExtraDataFunctor &arFunctor) throw();
extern TBO_InstanceData *BGSInventoryItem_GetInstanceData(BGSInventoryItem const *self, unsigned int auiStackID) throw();

class RefHandle {
public:
  unsigned id;
  RefHandle(const RefHandle &r) throw() : id(r.id) {}
};

class TESObjectREFR {
public:
  char refData[0xb8];
  TESObjectCELL *parentCell;
  BGSObjectInstance GetEquippedObject(BIPED_OBJECT aeBodyPart, ENUM_FORM_ID aeFormType) const throw();
  RefHandle GetHandle() throw();
};
class Actor : public TESObjectREFR {};

class InventoryHandle;
extern void InventoryInterface_Handle_ctor_TESBoundObject(InventoryHandle *, const RefHandle &, TESBoundObject *) throw();
extern void InventoryInterface_Handle_dtor(InventoryHandle *) throw();
class InventoryHandle {
public:
  unsigned id;
  InventoryHandle(const RefHandle &actor, TESBoundObject *item) throw() { InventoryInterface_Handle_ctor_TESBoundObject(this, actor, item); }
  ~InventoryHandle() throw() { InventoryInterface_Handle_dtor(this); }
};

extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern __declspec(thread) TESObjectREFR *TESObjectREFR_pBackgroundLoadingRef;

// src: PC_PDB_2019 0x1401c4cd0
const BGSObjectInstanceExtra *AttachModsForBipedObject(BIPED_OBJECT aePart, Actor &arActor, NiNode *apAttachNode, const BSModelDB::DBTraits::ArgsType &arArgs, bool abFirstPerson, const BGSObjectInstance &arObjectInstance, BSModelDB::HandleListHead *apHandleList) {
  const BGSObjectInstanceExtra *result = 0;
  if (apAttachNode) {
    TESBoundObject *object = arObjectInstance.object && arObjectInstance.object->IsBound()
                                 ? arObjectInstance.object
                                 : arActor.GetEquippedObject(aePart, kNONE).object;
    InventoryHandle hitem(arActor.GetHandle(), object);
    const BGSInventoryItem *item = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, hitem.id);
    if (item) {
      FindEquippedExtraDataFunctor findExtra = {0, 0, 0x35};
      BGSInventoryItem_ForEachStack_FindEquippedExtraDataFunctor(item, findExtra);
      const BGSObjectInstanceExtra *extra = findExtra.found;
      if (extra) {
        result = extra;
        TBO_InstanceData *instance = arObjectInstance.instanceData;
        if (!instance)
          instance = BGSInventoryItem_GetInstanceData(item, findExtra.index);
        BGSObjectInstanceExtra_LoadAndAttach3D(extra, apAttachNode, arArgs, &arActor, apHandleList, abFirstPerson, instance, false);
        if (instance)
          instance->PostAttach(apAttachNode, &arActor);
        if (&arActor != TESObjectREFR_pBackgroundLoadingRef) {
          bhkWorld *world = 0;
          if (arActor.parentCell)
            world = TESObjectCELL_GetbhkWorld(arActor.parentCell);
          TESObjectREFR_InitModHavok(world, apAttachNode, extra, false);
        }
      }
    }
  }
  return result;
}
}   // namespace ns_AttachModsForBipedObject

// @f4 0x1401c4fc0  shared/misc/BipedAnim.cpp:2151
namespace ns_BipedAnim_lambda_626d7614_operator_call {
// BipedAnim_lambda_626d7614_operator_call: per-bone callback that resolves an attach bone by name in the flattened bone tree and records
// its object and world transform; a missing bone is reported to the root.

namespace BSContainer {
    enum ForEachResult {
        STOP = 0,
        CONTINUE = 1
    };
}



extern const NiTransform NiTransform_IDENTITY;


class NiObject : public NiRefObject {
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_name;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_spExtra;
};


class NiAVObject : public NiObjectNET {
public:
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void HandleMissingAttachBone(NiAVObject* apBone, bool abWarn);

    NiNode* m_pkParent;
    NiTransform m_local;
    NiTransform m_world;
    NiBound m_kWorldBound;
    NiTransform m_previousWorld;
    NiCollisionObject* m_spCollisionObject;
    unsigned long long m_flags;
};

class NiNode : public NiAVObject {
public:
    void* m_pChildrenVTable;
    void* m_pChildrenBase;
    unsigned short m_usChildrenSize;
    unsigned short m_usChildrenESize;
    unsigned short m_usChildrenTSize;
    unsigned short m_usChildrenGrowBy;
    void* m_pExtraNodeData128;
    void* m_pExtraNodeData130;
    void* m_pExtraNodeData138;
};

class BSFlattenedBoneTree : public NiNode {
public:
    struct BoneEntry {
        NiTransform m_local;
        NiTransform m_world;
        short m_sParentIndex;
        short m_sChildIndex;
        short m_sNextIndex;
        short m_sFlags;
        NiPointer<NiAVObject> m_spNode;
        BSFixedString m_name;
        void* m_pUserData;
    };

    static bool GetBoneByName(NiAVObject* apRoot, const BSFixedString& arName, class BSFlattenedBoneRef& arFoundBone);

    unsigned int m_uiNumBones;
    unsigned int m_uiBonePad;
    BoneEntry* m_pBones;
};

class BSFlattenedBoneRef {
public:
    BSFlattenedBoneRef() : spTree(NULL), iBoneIndex(-1) {}

    const NiTransform& GetWorldTransform() const {
        const NiTransform* pTransform = &NiTransform_IDENTITY;
        if (spTree) {
            if (iBoneIndex >= 0) {
                const BSFlattenedBoneTree::BoneEntry& rEntry = spTree->m_pBones[iBoneIndex];
                pTransform = rEntry.m_spNode ? &rEntry.m_spNode->m_world : &rEntry.m_world;
            } else {
                pTransform = &spTree->m_world;
            }
        }
        return *pTransform;
    }

    NiPointer<BSFlattenedBoneTree> spTree;
    int iBoneIndex;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};

struct BoneAttachData {
    void* m_pUnk00;
    void* m_pUnk08;
    BSTArray<NiAVObject*> m_kBoneObjects;
    BSTArray<const NiTransform*> m_kTransforms;
};

// The object the bones are looked up under (only its root is used here).
struct AttachBoneOwner {
    void* m_pUnk00;
    NiAVObject* m_pRoot;
};

struct AttachBoneClosure {
    AttachBoneOwner* m_pOwner;
    BoneAttachData** m_ppData;
    uint32_t* m_pIndex;
};

inline void SetBoneEntry(BoneAttachData* pData, uint32_t uiIndex, NiAVObject* pObj) {
    pData->m_kBoneObjects[uiIndex] = pObj;
    pData->m_kTransforms[uiIndex] = pObj ? &pObj->m_world : NULL;
}

// src: PC_PDB_2019 0x1401c4fc0
BSContainer::ForEachResult BipedAnim_lambda_626d7614_operator_call(AttachBoneClosure* pThis, const NiPointer<NiAVObject>& apBone) {
    BSFlattenedBoneRef foundBone;
    if (BSFlattenedBoneTree::GetBoneByName(pThis->m_pOwner->m_pRoot, apBone->m_name, foundBone)) {
        if (foundBone.iBoneIndex < 0) {
            SetBoneEntry(*pThis->m_ppData, *pThis->m_pIndex, foundBone.spTree);
        } else {
            SetBoneEntry(*pThis->m_ppData, *pThis->m_pIndex, NULL);
            (*pThis->m_ppData)->m_kTransforms[*pThis->m_pIndex] = &foundBone.GetWorldTransform();
        }
    } else {
        if (NiAVObject* pRoot = pThis->m_pOwner->m_pRoot)
            pRoot->HandleMissingAttachBone(apBone, true);
    }
    ++(*pThis->m_pIndex);
    return BSContainer::CONTINUE;
}
}   // namespace ns_BipedAnim_lambda_626d7614_operator_call

// @f4 0x1401c51e0  shared/misc/BipedAnim.cpp:2447
namespace ns_BipedAnim_lambda_85d514ab_operator_call {
template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};


// src: reasoned (NiTransform::IDENTITY)
extern const NiTransform NiTransform_IDENTITY;

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;           // 0x10
    unsigned char unk18[0x58];
};

class NiAVObject : public NiObjectNET
{
public:
    NiTransform m_kWorld;            // 0x70
};

class NiNode : public NiAVObject
{
};

// src: PC_PDB_2019 BSFlattenedBoneTree::BoneData (0xa0 bytes)
struct FlattenedBone
{
    unsigned char unk00[0x40];
    NiTransform kWorld;              // 0x40
    unsigned char unk80[0x8];
    NiAVObject* spGBNode;               // 0x88
    unsigned char unk90[0x10];
};

class BSFlattenedBoneRef;

class BSFlattenedBoneTree : public NiNode
{
public:
    static bool GetBoneByName(NiAVObject* apRoot, const BSFixedString& arName, BSFlattenedBoneRef& arBoneRef);

    unsigned char unkb0[0x98];
    FlattenedBone* pBones;   // 0x148

    // src: reasoned (the transform twin of GetBoneWorldTranslate 0x140e0d6c0)
    const NiTransform& GetBoneWorldTransform(int aiBone) const
    {
        const FlattenedBone& kBone = pBones[aiBone];
        return kBone.spGBNode ? kBone.spGBNode->m_kWorld : kBone.kWorld;
    }
};

class BSFlattenedBoneRef
{
public:
    BSFlattenedBoneRef() : spBaseObj(0), iBone(-1) {}

    // compiles to its kept copy 0x1401750e0
    const NiTransform& GetWorldTransform() const
    {
        const NiTransform* pkWorld = &NiTransform_IDENTITY;
        if (spBaseObj)
        {
            if (iBone >= 0)
                pkWorld = &static_cast<BSFlattenedBoneTree*>(spBaseObj.m_pObject)->GetBoneWorldTransform(iBone);
            else
                pkWorld = &spBaseObj->m_kWorld;
        }
        return *pkWorld;
    }

    NiPointer<NiAVObject> spBaseObj;
    int iBone;
};

namespace BSSkin
{
    // src: PC_PDB_2019 BSSkin::Instance (bones and their world transforms)
    class Instance : public NiObject
    {
    public:
        void SetBone(unsigned int auiIndex, NiAVObject* apBone)
        {
            kBonesA[auiIndex] = apBone;
            kWorldTransformsA[auiIndex] = apBone ? &apBone->m_kWorld : 0;
        }

        BSTArray<NiAVObject*> kBonesA;                     // 0x10
        BSTArray<const NiTransform*> kWorldTransformsA;    // 0x28
    };
}

namespace BSContainer
{
    // src: reasoned (the engine's ForEach result: an int-sized enum, kContinue = 1)
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

// The biped's bone-binding lambda (captures the root, the skin instance and the running index by reference).
struct lambda_85d514ab1754718b91a3565984871ead
{
    NiAVObject*& rpRoot;
    BSSkin::Instance*& rpSkin;
    unsigned int& ruiIndex;

    BSContainer::ForEachResult operator()(NiAVObject* const& apBone) const;
};

// src: PC_PDB_2019 0x1401c51e0
BSContainer::ForEachResult lambda_85d514ab1754718b91a3565984871ead::operator()(NiAVObject* const& apBone) const
{
    if (apBone)
    {
        BSFlattenedBoneRef foundBone;
        if (BSFlattenedBoneTree::GetBoneByName(rpRoot, apBone->m_kName, foundBone))
        {
            if (foundBone.iBone < 0)
                rpSkin->SetBone(ruiIndex, foundBone.spBaseObj);
            else
            {
                rpSkin->SetBone(ruiIndex, 0);
                rpSkin->kWorldTransformsA[ruiIndex] = &foundBone.GetWorldTransform();
            }
        }
        else
            rpSkin->SetBone(ruiIndex, rpRoot);
    }
    ++ruiIndex;
    return BSContainer::kContinue;
}
}   // namespace ns_BipedAnim_lambda_85d514ab_operator_call

// @f4 0x1401c5350  shared/misc/BipedAnim.cpp:2592
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_BipedAnim_lambda_91cfe80c_operator_call {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

namespace DirectX {
struct XMVECTORI32 {
    union { int i[4]; __m128 v; };
    operator __m128() const { return v; }
};
extern const XMVECTORI32 g_XMMask3;
extern const XMVECTORI32 g_XMMaskW;
}

struct RotationRows {
    __m128 x, y, z;

    __forceinline __m128 rotate(__m128 point) const {
        RotationRows weighted;
        weighted.x = _mm_mul_ps(_mm_shuffle_ps(point, point, 0), x);
        weighted.y = _mm_mul_ps(_mm_shuffle_ps(point, point, 0x55), y);
        weighted.z = _mm_mul_ps(_mm_shuffle_ps(point, point, 0xaa), z);
        return _mm_add_ps(_mm_add_ps(weighted.y, weighted.x), weighted.z);
    }

    // Read a packed translation while the independent row products are in flight.
    __forceinline __m128 rotateAndLoad(__m128 point, const float* translation, __m128& offset) const {
        RotationRows weighted;
        weighted.x = _mm_mul_ps(_mm_shuffle_ps(point, point, 0), x);
        offset = _mm_load_ps(translation);
        weighted.y = _mm_mul_ps(_mm_shuffle_ps(point, point, 0x55), y);
        weighted.z = _mm_mul_ps(_mm_shuffle_ps(point, point, 0xaa), z);
        return _mm_add_ps(_mm_add_ps(weighted.y, weighted.x), weighted.z);
    }
};

// The member receives the result address between the two operands and returns it.
// @f4-second-body 0x1401a0d00
NiTransform* NiTransform_operator_mul_BGSInteractionUtils(const NiTransform* self, NiTransform* result, const NiTransform& arxform) {
    RotationRows rotation;
    __m128 origin;
    RotationRows rhs;
    __m128 offsetPoint;
    rotation.x = _mm_load_ps(self->m_Rotate.m_pEntry[0].m_pt);
    rotation.z = _mm_load_ps(self->m_Rotate.m_pEntry[2].m_pt);
    rotation.y = _mm_load_ps(self->m_Rotate.m_pEntry[1].m_pt);
    rhs.x = _mm_load_ps(arxform.m_Rotate.m_pEntry[0].m_pt);
    rhs.y = _mm_load_ps(arxform.m_Rotate.m_pEntry[1].m_pt);
    RotationRows out;
    out.x = rotation.rotateAndLoad(rhs.x, &self->m_Translate.x, origin);
    out.y = rotation.rotate(rhs.y);
    rhs.z = _mm_load_ps(arxform.m_Rotate.m_pEntry[2].m_pt);
    out.z = rotation.rotateAndLoad(rhs.z, &arxform.m_Translate.x, offsetPoint);
    __m128 dx = _mm_mul_ps(rotation.x, _mm_shuffle_ps(offsetPoint, offsetPoint, 0));
    __m128 dy = _mm_mul_ps(rotation.y, _mm_shuffle_ps(offsetPoint, offsetPoint, 0x55));
    __m128 dz = _mm_mul_ps(rotation.z, _mm_shuffle_ps(offsetPoint, offsetPoint, 0xaa));
    __m128 shifted = _mm_add_ps(_mm_add_ps(dy, dx), dz);
    __m128 xyz = _mm_and_ps(shifted, DirectX::g_XMMask3);
    __m128 w = _mm_and_ps(DirectX::g_XMMaskW, offsetPoint);
    __m128 scale = _mm_shuffle_ps(origin, origin, 0xff);
    __m128 translation = _mm_and_ps(DirectX::g_XMMask3, origin);
    __m128 composed = _mm_add_ps(_mm_mul_ps(_mm_or_ps(xyz, w), scale), translation);
    _mm_store_ps(result->m_Rotate.m_pEntry[0].m_pt, out.x);
    _mm_store_ps(result->m_Rotate.m_pEntry[1].m_pt, out.y);
    _mm_store_ps(result->m_Rotate.m_pEntry[2].m_pt, out.z);
    result->m_fScale = 1.0f;
    _mm_store_ps(&result->m_Translate.x, composed);
    return result;
}

extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;

static inline __m128 Rotate(const NiMatrix3 &rotation, __m128 v) {
    __m128 y = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[1].m_pt), _mm_shuffle_ps(v, v, 0x55));
    __m128 x = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[0].m_pt), _mm_shuffle_ps(v, v, 0));
    __m128 z = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[2].m_pt), _mm_shuffle_ps(v, v, 0xaa));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}

struct TransposePairs {
    __m128 abLow;
    __m128 abHigh;
    __m128 cdLow;
    __m128 cdHigh;
};

static inline void InvertTransform(NiTransform &dest, const NiTransform &world) {
    TransposePairs pairs;
    const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
    __m128 a = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
    __m128 b = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
    __m128 c = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
    pairs.abLow = _mm_shuffle_ps(a, b, 0x44);
    pairs.abHigh = _mm_shuffle_ps(a, b, 0xee);
    pairs.cdLow = _mm_shuffle_ps(c, fourth, 0x44);
    // The fourth lane of the translation holds the uniform scale.
    __m128 translation = _mm_load_ps(&world.m_Translate.x);
    pairs.cdHigh = _mm_shuffle_ps(c, fourth, 0xee);
    NiMatrix3 &rotation = dest.m_Rotate;
    __m128 negative = _mm_sub_ps(_mm_setzero_ps(), translation);
    _mm_store_ps(rotation.m_pEntry[0].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0x88));
    _mm_store_ps(rotation.m_pEntry[1].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0xdd));
    _mm_store_ps(rotation.m_pEntry[2].m_pt, _mm_shuffle_ps(pairs.abHigh, pairs.cdHigh, 0x88));
    __m128 reciprocal =
      _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(translation, translation, 0xff));
    __m128 offset = Rotate(rotation, negative);
    offset = _mm_mul_ps(offset, reciprocal);
    // Exchange x and w to insert the inverse scale in the low lane.
    offset = _mm_shuffle_ps(offset, offset, 0x27);
    offset = _mm_move_ss(offset, reciprocal);
    _mm_store_ps(&dest.m_Translate.x, _mm_shuffle_ps(offset, offset, 0x27));
}

class NiObjectNET : public NiRefObject {
public:
    BSFixedString name;
    char controllerAndExtraData[0x30 - 0x18];
};

class NiAVObject : public NiObjectNET {
public:
    NiTransform local;
    NiTransform world;
};

class NiNode : public NiAVObject {
public:
    NiNode(unsigned);
};

extern void NiObjectNET_SetName(NiObjectNET* self, BSFixedString&& amName);

class BSFlattenedBoneRef {
public:
    NiAVObject* bone;
    int index;
    BSFlattenedBoneRef() : bone(0), index(-1) {}
    ~BSFlattenedBoneRef()
    {
        NiAVObject* p = bone;
        if (p) {
            p->DecRefCount();
        }
    }
};

class BSFlattenedBoneTree {
public:
    static bool GetBoneByName(NiAVObject* apRoot, const BSFixedString& arName, BSFlattenedBoneRef& arOutRef);
};

struct Closure {
    NiAVObject** root;
    NiAVObject** otherRoot;
    int* count;
};

// The unnamed callback receives its captures first and a reference to the bone pointer second.
// src: PC_PDB_2019 0x1401c5350
int BipedAnim_lambda_91cfe80c_operator_call(Closure* self, NiAVObject*& apBone)
{
    if (apBone) {
        BSFlattenedBoneRef foundBone;
        if (!BSFlattenedBoneTree::GetBoneByName(*self->root, apBone->name, foundBone) &&
            BSFlattenedBoneTree::GetBoneByName(*self->otherRoot, apBone->name, foundBone)) {
            NiTransform colObjTransfInv;
            colObjTransfInv.m_fScale = 1.0f;
            InvertTransform(colObjTransfInv, (*self->root)->world);
            NiTransform limbTransfLS;
            NiTransform_operator_mul_BGSInteractionUtils(&colObjTransfInv, &limbTransfLS, foundBone.bone->world);
            void* mem = MemoryManager::Instance().Allocate(0x140, 16, true);
            NiNode* node = mem ? new (mem) NiNode(0) : 0;
            node->local = limbTransfLS;
            NiObjectNET_SetName(node, static_cast<BSFixedString&&>(apBone->name));
            void** vt = *reinterpret_cast<void***>(*self->root);
            reinterpret_cast<void (*)(NiAVObject*, NiNode*, bool)>(vt[0x3a])(*self->root, node, true);
        }
    }
    ++*self->count;
    return true;
}
}   // namespace ns_BipedAnim_lambda_91cfe80c_operator_call
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

// @f4 0x1401c66a0  shared/misc/BGSInventoryItem.h:256
namespace ns_BGSInventoryItem_ForEachStack_FindEquippedExtraDataFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A form.  src: RTTI

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI

// One piece of extra data.  src: RTTI


// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB, name)
struct BSAutoReadLock {
    BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};


// src: RTTI
class ExtraDataList {
public:
    // ExtraDataList::GetByType: the extra data of one type, read under the list's lock.  src: modding community
    // (CommonLibF4, name)
    BSExtraData* GetByType(uint8_t type)
    {
        BSAutoReadLock locker(&lock);
        return list.GetExtraData(type);
    }

    uint8_t pad00[0x8];
    BaseExtraList list;     // src: reasoned (+0x8)
    BSReadWriteLock lock;   // src: reasoned (+0x20)
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        int32_t count;         // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)
    };

    template <class F>
    BSContainer::ForEachResult ForEachStack(F& functor);
    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// Finds extra data of one type on the equipped stack.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
struct FindEquippedExtraDataFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        if ((stack.flags & 7) != 0) {
            found = stack.extra->GetByType(type);
            return BSContainer::kStop;
        }
        ++stackIndex;
        return BSContainer::kContinue;
    }

    BSExtraData* found;
    int32_t stackIndex;  // src: reasoned (+0x8)
    uint8_t type;        // src: reasoned (+0xc)
};

// Calls the functor on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<FindEquippedExtraDataFunctor>(FindEquippedExtraDataFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_FindEquippedExtraDataFunctor

// @f4 0x1401c6740  game/magic/ReferenceEffect.h:84
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_ReferenceEffect_InstantiateBipedAnimHitEffect {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

class BGSArtObject;
class TESEffectShader;


template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apPtr);
};

class OwnedController : public ReferenceEffectController
{
public:
    OwnedController(TESObjectREFR* apRefObject, BGSArtObject* apArt)
        : pShader(0),
          pArt(apArt)
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > h =
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(0);
        hFacingTarget = h;
        SetTargetReference(apRefObject);
        UpdateAttachRootOverride();
    }

    static void* operator new(size_t size)
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    virtual ~OwnedController();

protected:
    void UpdateAttachRootOverride();

private:
    void SetTargetReference(TESObjectREFR* apTarget);

    TESEffectShader* pShader;
    BGSArtObject* pArt;
    NiPointer<NiAVObject> spAttachRootOverride;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFacingTarget;
};

class ReferenceEffect
{
public:
    virtual ~ReferenceEffect();
    static bool InitializeBipedAnimHitEffect(ReferenceEffect* apEffect);

    template <class TArt, class TEffect>
    static TEffect* InstantiateBipedAnimHitEffect(TESObjectREFR* apRefObject, TArt* apArt);

    char pad_08[0x48 - 0x8];
};

class ModelReferenceEffect : public ReferenceEffect
{
public:
    ModelReferenceEffect(ReferenceEffectController& arController);

    static void* operator new(size_t size)
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    char pad_48[0xd8 - 0x48];
};

// src: PC_PDB_2019 0x1401c6740
template <class TArt, class TEffect>
TEffect* ReferenceEffect::InstantiateBipedAnimHitEffect(TESObjectREFR* apRefObject, TArt* apArt)
{
    OwnedController* pController = new OwnedController(apRefObject, apArt);
    TEffect* pEffect = new TEffect(*pController);
    TEffect* pResult = pEffect;
    if (!ReferenceEffect::InitializeBipedAnimHitEffect(pEffect))
    {
        delete pEffect;
        pResult = 0;
    }
    return pResult;
}

template ModelReferenceEffect* ReferenceEffect::InstantiateBipedAnimHitEffect<BGSArtObject, ModelReferenceEffect>(
    TESObjectREFR*, BGSArtObject*);
}   // namespace ns_ReferenceEffect_InstantiateBipedAnimHitEffect
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x1401c7c10  shared/misc/BipedAnim.cpp:2918
namespace ns_DoAdjustSkinComplexion_operator_call {
class BSTextureSet;
class BSShaderData;
class TESNPC;
class NiTexture;
class BSLightingShaderMaterialBase;
class BSLightingShaderProperty;

namespace BGSCharacterTint {
    class Entry;
}

namespace BSVisit {
    enum BSVisitControl
    {
        BS_CONTINUE = 0,
        BS_SKIP = 1,
        BS_STOP = 2
    };
}


template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    // Q14: noalias models link-time knowledge that GetSmartPointer does not retain &arSmartPointer
    static __declspec(noalias) bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arSmartPointer);
};

class NiTexture : public NiRefObject
{
};



class BSLightingShaderMaterialBase
{
public:
    void LoadTextureSet(const char* apTextureFile, BSTextureSet* apTextureSet, bool abUseTextureSet);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    NiPointer<NiTexture> spDiffuseTexture;          // +0x48
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    NiColorA kBodyTintColor;                        // +0xc0
};

class BSShaderProperty : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;          // +0x10 (slot 2)

    void SetFlag(unsigned int auiFlag, bool abSet);
    bool QFlag(unsigned int auiFlag) const { return (ulFlags & (1ULL << auiFlag)) > 0; }

    BSFixedString m_kName;                          // +0x10
    NiTimeController* m_spControllers;              // +0x18
    NiExtraData* m_ppkExtra;                        // +0x20
    uint64_t unk28;                                 // +0x28
    uint64_t ulFlags;                               // +0x30
    uint64_t unk38, unk40, unk48, unk50;            // +0x38..+0x57
    BSLightingShaderMaterialBase* pMaterial;        // +0x58
};

class BSLightingShaderProperty : public BSShaderProperty
{
public:
    void MakeValidForRendering(BSGeometry* apGeometry);
};

class BSShaderData
{
public:
    void ApplyWetnessMaterialData(BSLightingShaderProperty* apProperty);
};

class BGSTextureSet
{
public:
    BSTextureSet* GetAsShaderTextureSet();

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70;
    BSFixedString cMaterialName;                    // +0x78
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168;
    BSShaderData MaterialData;                      // +0x170
};

class TESNPC
{
public:
    void CalculateBodyTintColor(
        NiColorA& arColor,
        BGSCharacterTint::Entry* apTintEntries,
        bool abTintMask,
        bool abBodyTint);
};

struct BIPOBJECT
{
    uint64_t unk00, unk08, unk10, unk18, unk20;
    BGSTextureSet* pSkinTexture;                    // +0x28
    uint64_t unk30, unk38, unk40, unk48, unk50;
};

enum BIPED_OBJECT
{
    BO_NONE = -1
};

class DoAdjustSkinComplexion
{
public:
    BSVisit::BSVisitControl operator()(NiAVObject* apAVObject);

    BIPED_OBJECT eBipObj;                           // +0x0
    BIPOBJECT* pBipObj;                             // +0x8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;   // +0x10
};

extern "C" NiPointer<NiTexture> BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;
extern "C" NiRTTI BSLightingShaderProperty_ms_RTTI;

TESNPC* TESNPC_GetRootFaceNPC(TESNPC* apNPC);

// src: PC_PDB_2019 0x1401c7c10
BSVisit::BSVisitControl DoAdjustSkinComplexion::operator()(NiAVObject* apAVObject)
{
    BSGeometry* pGeometry = apAVObject->IsGeometry();
    if (pGeometry)
    {
        NiProperty* pProp = pGeometry->spProperties[1];
        BSLightingShaderProperty* pLightingProperty =
            (pProp && pProp->GetRTTI() == &BSLightingShaderProperty_ms_RTTI)
                ? reinterpret_cast<BSLightingShaderProperty*>(pProp)
                : 0;
        if (!pLightingProperty)
            return BSVisit::BS_CONTINUE;

        NiPointer<TESObjectREFR> spactorRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);
        if (!spactorRef)
            return BSVisit::BS_CONTINUE;

        TESBoundObject* pBaseObject = spactorRef->data.pObjectReference;
        TESNPC* pRootFaceNPC = TESNPC_GetRootFaceNPC(reinterpret_cast<TESNPC*>(pBaseObject));
        if (pLightingProperty->QFlag(21))
        {
            BSLightingShaderMaterialBase* pMaterial = pLightingProperty->pMaterial;
            pRootFaceNPC->CalculateBodyTintColor(pMaterial->kBodyTintColor, 0, false, false);
            if (eBipObj != BO_NONE)
            {
                BGSTextureSet* pSkinTexture = pBipObj[eBipObj].pSkinTexture;
                if (pSkinTexture)
                {
                    pMaterial->spDiffuseTexture = BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;
                    pMaterial->LoadTextureSet(0, pSkinTexture->GetAsShaderTextureSet(), true);
                    if (pSkinTexture->cMaterialName.QLength())
                        pSkinTexture->MaterialData.ApplyWetnessMaterialData(pLightingProperty);
                    pLightingProperty->MakeValidForRendering(pGeometry);
                }
            }
        }
        else if (pLightingProperty->QFlag(10))
        {
            pLightingProperty->SetFlag(10, false);
            pLightingProperty->MakeValidForRendering(pGeometry);
        }
    }
    return BSVisit::BS_CONTINUE;
}
}   // namespace ns_DoAdjustSkinComplexion_operator_call

// @f4 0x1401c7db0  shared/misc/BipedAnim.cpp:1326

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    explicit ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct Obj01c7db0 {
    void* ptr0;
    uint32_t cnt8;
    uint8_t b_c;
};

struct Inner18 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Arg2 {
    uint8_t unk00[0x18];
    Inner18* obj18;
    uint32_t unk20;
    uint32_t flags24;
};

extern void* BaseExtraList_GetExtraData(void* sub, uint8_t key);

// src: PC_PDB_2019 0x1401c7db0
uint32_t LocalFn(Obj01c7db0* self, Arg2* a2) {
    if (a2->flags24 & 7) {
        uint8_t k = self->b_c;
        Inner18* o = a2->obj18;
        void* p;
        {
            ScopedReadLock guard(&o->lock20);
            p = BaseExtraList_GetExtraData(o->sub8, k);
        }
        self->ptr0 = p;
        return 0;
    }
    self->cnt8++;
    return 1;
}

// @f4 0x1401c80e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_Add {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
class BGSObjectInstance {
public:
    // src: PC_PDB_2019
    BGSObjectInstance(const BGSObjectInstance& other);

    uint64_t pObject;
    uint64_t spInstanceData_pPtr;
};

// src: PC_PDB_2019 0x1401c80e0
template <>
uint32_t BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>::Add(const BGSObjectInstance& aValue)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSObjectInstance));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BGSObjectInstance*>(data) + index) BGSObjectInstance(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_Add

// @f4 0x1429af810  shared/misc/BipedAnim.cpp:115
namespace ns_init_sHandToHandIcon {
// src: PC_PDB_2019 0x1429af810: sHandToHandIcon. One definition, two functions: its dynamic initializer 0x1429af810 and its atexit
// destructor 0x142b59b20.
SettingT<GameSettingCollection> sHandToHandIcon("sHandToHandIcon", "Icons\\Weapons\\HandToHand.dds");
}   // namespace ns_init_sHandToHandIcon

// @f4 0x142b59ae0
// src: PC_PDB_2019 0x1429af720: fBodyMorphWeaponAdjustMult. One definition, two functions: its dynamic initializer 0x1429af720 and its atexit
// destructor 0x142b59ae0.
SettingT<GameSettingCollection> fBodyMorphWeaponAdjustMult("fBodyMorphWeaponAdjustMult", 0.5f);

// @f4 0x142b59b20
namespace ns_atexit_sHandToHandIcon {
// src: PC_PDB_2019 0x1429af810: sHandToHandIcon. One definition, two functions: its dynamic initializer 0x1429af810 and its atexit
// destructor 0x142b59b20.
SettingT<GameSettingCollection> sHandToHandIcon("sHandToHandIcon", "Icons\\Weapons\\HandToHand.dds");
}   // namespace ns_atexit_sHandToHandIcon
