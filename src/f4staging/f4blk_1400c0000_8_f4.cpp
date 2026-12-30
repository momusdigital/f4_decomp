// src/f4staging/f4blk_1400c0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1400c86e0
namespace f4m_1400c86e0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The thread's memory context.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the allocations of its scope under one memory context.
class Unknown1400c86e0ContextScope {
public:
    explicit Unknown1400c86e0ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown1400c86e0ContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pAllocator(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    void* pAllocator;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1400c86e0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, const Unknown1400c86e0Functor& functor, uint32_t count, uint32_t itemSize);

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString members)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;

    const char* pData;
};

// The in-place buffer of a fixed-length string.  src: PC_PDB_2019 FixedLengthMemoryManagementPol<char,260>
struct Unknown1400c86e0Buffer {
    char Buffer[260];
};

// A string kept in a 260-character buffer.  src: PC_PDB_2019 BSStringT<char,260,FixedLengthMemoryManagementPol>
class Unknown1400c86e0String : public Unknown1400c86e0Buffer {
public:
    explicit Unknown1400c86e0String(const char* apString) : pString(nullptr), sLen(0), sMaxLen(0) { FUN_14003b0a0(apString, 0); }
    ~Unknown1400c86e0String()
    {
        if (pString) {
            pString = nullptr;
        }
    }

    // BSStringT<char,260,FixedLengthMemoryManagementPol>::Set  src: f4decomp_symbols.json
    bool FUN_14003b0a0(const char* apString, uint64_t auiMaxLen);

    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// A fixed-size string.  src: PC_PDB_2019 BSStaticStringT<260>
template <int N>
class BSStaticStringT : public Unknown1400c86e0String {
public:
    explicit BSStaticStringT(const char* apString) : Unknown1400c86e0String(apString) {}
    explicit BSStaticStringT(const BSFixedString& aString) : Unknown1400c86e0String(aString.QString()) {}
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x1400c86e0 (callee parameter type)
template <class T>
class BSScrapArray {
public:
    BSScrapArray() { FUN_141b10d00(&base); }
    ~BSScrapArray()
    {
        if (allocator.data) {
            T* item = static_cast<T*>(allocator.data);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown1400c86e0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(T));
    }

    template <class A0>
    void Add(A0 aP0)
    {
        Unknown1400c86e0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(allocator.data) + index) T(aP0);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() { this->iHandle = 0; }
    BSPointerHandle(const BSPointerHandle& other) { this->iHandle = other.iHandle; }
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        this->iHandle = other.iHandle;
        return *this;
    }
};

// src: PC_PDB_2019 (Actor::GetAnimationSex)
enum SEX {
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

// src: PC_PDB_2019 (CreateBackgroundSimpleManager parameter)
enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_MID = 3
};

// src: f4decomp_symbols.json (TESObjectREFR::GetHandle)
class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

// src: f4decomp_symbols.json (Actor members)
class Actor : public TESObjectREFR {
public:
    SEX GetAnimationSex() const;
    BSPointerHandle<Actor> GetActorHandle();
};

class PlayerCharacter : public Actor {
};

// The player.
extern PlayerCharacter* DAT_1459d6fd0;

// The behaviour graph of a race for one sex.  src: PC_PDB_2019 BGSBehaviorGraphModel (TESModel)
class BGSBehaviorGraphModel {
public:
    virtual ~BGSBehaviorGraphModel();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual const char* GetModel() const;

    BSFixedString cModel;
    void* pTexturesA;
    void* pMaterialsA;
    uint32_t* pAddonsA;
    uint8_t uiNumTextures;
    uint8_t uiNumTexturesSRGB;
    uint8_t uiNumAddons;
    uint8_t NumMaterials;
    uint8_t cFlags;
};

// src: PC_PDB_2019 TESRace (pBehaviorGraph at 0x2e8)
class TESRace {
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
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    BGSBehaviorGraphModel pBehaviorGraph[2];

    const char* GetBehaviorGraphProject(SEX aeSex) const { return pBehaviorGraph[aeSex].GetModel(); }
};

// src: f4decomp_symbols.json (AnimationSystemUtils::GetPotentialFirstPersonProject)
namespace AnimationSystemUtils {
bool GetPotentialFirstPersonProject(const char* apProjectName, BSFixedString& arFirstPersonProject);
}

// The empty string.
extern const char DAT_142c4bb83[];

// src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: PC_PDB_2019 SimpleAnimationGraphManagerHolder
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
protected:
    bool CreateBackgroundSimpleManager(const BSScrapArray<BSStaticStringT<260> >& arFiles, IO_TASK_PRIORITY aePriority);

public:
    void* spAnimationGraphManager;
    void* spLoadingTask;
};

// src: PC_PDB_2019 ExtraAnimGraphPreload
class ExtraAnimGraphPreload : public BSExtraData, public SimpleAnimationGraphManagerHolder {
public:
    bool LoadAnimGraphs(Actor& arActor, TESObjectREFR* apFurniture);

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
    BSPointerHandle<TESObjectREFR> hFurniture;
    bool bInitialGraphsSet;
    bool bFurnitureGraphSet;
    bool bUse;
    TESRace* pRace;
    BSPointerHandle<Actor> hActor;
    bool bTaskCompleted;
};

// Starts loading the race's behaviour graph for the actor's sex (and the first-person one for the player).
// src: PC_PDB_2019 0x1400c86e0
bool ExtraAnimGraphPreload::LoadAnimGraphs(Actor& arActor, TESObjectREFR* apFurniture)
{
    Unknown1400c86e0ContextScope scope(0x73);
    BSScrapArray<BSStaticStringT<260> > FilesA;
    FilesA.InitialReserve(2);
    const char* pProjectName;
    if (pRace) {
        pProjectName = pRace->GetBehaviorGraphProject(arActor.GetAnimationSex());
        if (pProjectName && *pProjectName) {
            FilesA.Add(pProjectName);
        }
    } else {
        pProjectName = DAT_142c4bb83;
    }
    if (&arActor == DAT_1459d6fd0) {
        BSFixedString firstPersonProject;
        AnimationSystemUtils::GetPotentialFirstPersonProject(pProjectName, firstPersonProject);
        FilesA.Add<const BSFixedString&>(firstPersonProject);
    }
    hActor = arActor.GetActorHandle();
    if (apFurniture) {
        hFurniture = apFurniture->GetHandle();
    }
    return CreateBackgroundSimpleManager(FilesA, IO_TASK_PRIORITY_MID);
}
}   // namespace f4m_1400c86e0

// @f4 0x1400c8a50
namespace f4m_1400c8a50 {
// Preloaded animation graphs: releases the weapon sub-graphs and requests them again for the actor's current weapons.

// The out-of-line constructor, destructor and first reservation of the array base (see BSTArray.h).
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : allocator(0), data(0), capacity(0) {}

    // src: PC_PDB_2019 0x141b114b0
    void Deallocate();

    void* allocator;  // src: reasoned name
    void* data;
    uint32_t capacity;
};

// src: PC_PDB_2019 (class name)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacity : 31;
    uint32_t local : 1;
};

// src: PC_PDB_2019 (class name)
template <uint32_t LOCAL_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* heapData;
        char localData[LOCAL_SIZE];
    };
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    explicit BSTArray(uint32_t reserveCount)
    {
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        FUN_141b10d50(this, functor, reserveCount, sizeof(T));
    }

    ~BSTArray()
    {
        if (this->data) {
            Allocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t reserveCount) : BSTArray<T, BSScrapArrayAllocator>(reserveCount) {}
};

// src: PC_PDB_2019 (class name)
template <class T, uint32_t LOCAL_COUNT>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * LOCAL_COUNT> > {
};

// src: PC_PDB_2019 (class key)
struct BSIntrusiveRefCounted {
    uint32_t DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;
};

// The reference-count policy of BSTSmartPointer.  src: PC_PDB_2019 (class key)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (object->DecRef() == 0) {
            object->DeleteThis(1);
        }
    }
};

// src: PC_PDB_2019 (class key)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}

    ~BSTSmartPointer()
    {
        if (pObject) {
            RefManager::Release(pObject);
        }
    }

    T* pObject;
};

struct BSAnimationGraphEvent;

// src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    // Slot 0, the deleting destructor; called with 1 to destroy and free.  src: reasoned name
    virtual void DeleteThis(uint32_t flags);
};

// src: PC_PDB_2019 (class name)
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
};

// src: PC_PDB_2019 (class name)
struct SubgraphHandle {
    uint64_t unk00;
};

// src: PC_PDB_2019 (class name)
struct SubgraphIdentifier {
    uint64_t unk00;
};

class Actor;
class TESRace;
class IKeywordFormBase;
class BSFixedString;

// src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple;

// src: PC_PDB_2019 (class name)
struct BSTObjectArenaHeapAlloc;

// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t PAGE_COUNT>
class BSTObjectArena {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

// src: PC_PDB_2019 (enum name)
enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_3 = 3
};

// src: PC_PDB_2019 (class name)
class BGSAnimationSubGraphDataSingleton {
public:
    // src: PC_PDB_2019 (enum name)
    enum Role {
        ROLE_1 = 1
    };
};

typedef BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32> IdleManagerRootArena;

namespace AnimationSystemUtils {
    // src: PC_PDB_2019 0x140803be0
    void ReleaseSubGraph(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspGraphManager, BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandleA);
}

namespace MiddleHighUtil {
    // src: PC_PDB_2019 0x140e85020
    void AddActorWeaponsToTargetKeywords(const Actor& arActor, BSScrapArray<const IKeywordFormBase*>& arTargetA);
}

namespace BGSAnimationSystemUtils {
    // src: PC_PDB_2019 0x140f91c10
    bool RequestAnimationSubGraph(const Actor& arActorC, const TESRace& arRaceC, const BSAnimationGraphManager& arAnimationGraphManager,
                                  const BGSAnimationSubGraphDataSingleton::Role& areRole, const BSScrapArray<const IKeywordFormBase*>& arTargetA,
                                  const IO_TASK_PRIORITY& arePriorityC, BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandleA,
                                  BSTSmallArray<SubgraphIdentifier, 2>& arSubGraphIDA, IdleManagerRootArena* apIdleManagerRootsA);
}

// src: PC_PDB_2019 (class name)
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    // src: modding community
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspManager) const;
};

// src: PC_PDB_2019 (class name)
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
public:
    uint64_t unk08;
    uint64_t unk10;
};

// src: PC_PDB_2019 (class name)
class ExtraAnimGraphPreload : public BSExtraData, public SimpleAnimationGraphManagerHolder {
public:
    void ReloadWeaponGraph(Actor& arActor);

    BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator> subgraphHandles;  // 30
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    IdleManagerRootArena idleManagerRoots;  // 80
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    BSTSmallArray<SubgraphIdentifier, 2> subgraphIDs;  // 110
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    TESRace* race;  // 158
    uint32_t unk160;
    bool weaponGraphLoaded;  // 164
};

// src: PC_PDB_2019 0x1400c8a50
void ExtraAnimGraphPreload::ReloadWeaponGraph(Actor& arActor)
{
    if (weaponGraphLoaded) {
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spManager;
        if (GetAnimationGraphManagerImpl(spManager)) {
            AnimationSystemUtils::ReleaseSubGraph(spManager, subgraphHandles[2]);
            BSScrapArray<const IKeywordFormBase*> targetKeywords(2);
            MiddleHighUtil::AddActorWeaponsToTargetKeywords(arActor, targetKeywords);
            IO_TASK_PRIORITY priority = IO_TASK_PRIORITY_3;
            BGSAnimationSubGraphDataSingleton::Role role = BGSAnimationSubGraphDataSingleton::ROLE_1;
            BGSAnimationSystemUtils::RequestAnimationSubGraph(arActor, *race, *spManager.pObject, role, targetKeywords, priority,
                                                              subgraphHandles[2], subgraphIDs, &idleManagerRoots);
        }
    }
}
}   // namespace f4m_1400c8a50
