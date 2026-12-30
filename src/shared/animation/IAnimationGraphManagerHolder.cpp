// Functions of shared/animation/IAnimationGraphManagerHolder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <atomic>
#include "shared/DispatchObject.h"
#include "shared/FixedString.h"
#include "shared/Group.h"
#include "shared/ManagedObject.h"
#include "shared/NodeQueue.h"
#include "shared/Point3.h"
#include "shared/PointerEntry.h"
#include "shared/PolymorphicObject.h"
#include "shared/QueueNode.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/BSStaticStringT.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "NiAVObject.h"
#include "shared/NiQuaternion.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BSAnimationGraphChannel.h"
#include "types/ScrapHeap.h"
#include "enums/BSContainer.h"

// @f4 0x14081cd10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_IAnimationGraphManagerHolder_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool IAnimationGraphManagerHolder_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_IAnimationGraphManagerHolder_lambda_3917b636_operator_call

// @f4 0x14081cd60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_IAnimationGraphManagerHolder_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool IAnimationGraphManagerHolder_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_IAnimationGraphManagerHolder_lambda_4b841932_operator_call

// @f4 0x14081cdb0  shared/animation/IAnimationGraphManagerHolder.cpp:40
namespace ns_IAnimationGraphManagerHolder_HasAnimationGraphManager {
// src: reasoned name. A counted object handed back through an out parameter (count at +8, deleted at zero).
class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            delete this;
        }
    }

    long uiRefCount;  // 08
};

// src: reasoned name. The object asked (virtual slot 4 fills a counted pointer).
class IAnimationGraphManagerHolder {
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool Get(BSAnimationGraphManager** result);  // 04 (reasoned name)
public:
    bool HasAnimationGraphManager();
};

// src: reasoned name. Whether virtual slot 4 hands an object back; the object itself is released at once.
bool IAnimationGraphManagerHolder::HasAnimationGraphManager()
{
    BSAnimationGraphManager* spmanager = 0;
    bool found = Get(&spmanager);
    BSAnimationGraphManager* held = spmanager;
    if (held) {
        held->DecRef();
    }
    return found;
}
}   // namespace ns_IAnimationGraphManagerHolder_HasAnimationGraphManager

// @f4 0x14081d000  shared/animation/IAnimationGraphManagerHolder.cpp:402
namespace ns_IAnimationGraphManagerHolder_SaveAnimationGraphManager {
struct BSAnimationGraphManager
{
    virtual void unk00(int flags) = 0;

    long uiRefCount;
};

struct IAnimationGraphManagerHolder
{
    virtual void unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual void GetAnimationGraphManagerImpl(BSAnimationGraphManager** out);
};

struct IAnimationStreamWrite
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(bool* flag);
};

void BSAnimationGraphManager_Save(BSAnimationGraphManager* object, IAnimationStreamWrite* target, uint8_t flag);

bool IAnimationGraphManagerHolder_SaveAnimationGraphManager(IAnimationGraphManagerHolder* source, IAnimationStreamWrite& arWriteTo, bool abSaveClipInfo)
{
    BSAnimationGraphManager* spmanager = 0;
    source->GetAnimationGraphManagerImpl(&spmanager);

    bool result = false;
    if (spmanager != 0)
    {
        bool setFlag = true;
        arWriteTo.unk38(&setFlag);
        BSAnimationGraphManager_Save(spmanager, &arWriteTo, abSaveClipInfo);
        result = true;
    }
    else
    {
        bool setFlag = false;
        arWriteTo.unk38(&setFlag);
    }

    BSAnimationGraphManager* ref = spmanager;
    if (ref != 0 && _InterlockedDecrement(&ref->uiRefCount) == 0)
        ref->unk00(1);

    return result;
}
}   // namespace ns_IAnimationGraphManagerHolder_SaveAnimationGraphManager

// @f4 0x14081d0a0  shared/animation/IAnimationGraphManagerHolder.cpp:415
namespace ns_IAnimationGraphManagerHolder_SaveAnimationGraphManager_BSTSmartPointer {
class IAnimationStreamWrite
{
public:
    virtual ~IAnimationStreamWrite();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void Write(const bool& abValue);   // 0x38
};

class BSAnimationGraphManager
{
public:
    bool Save(IAnimationStreamWrite& arWriteTo, bool abSaveClipInfo) const;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefPolicy> class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    static bool SaveAnimationGraphManager(IAnimationStreamWrite& arWriteTo, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aspGraphManagerToSave, bool abSaveClipInfo);
};

// src: PC_PDB_2019 0x14081d0a0
bool IAnimationGraphManagerHolder::SaveAnimationGraphManager(IAnimationStreamWrite& arWriteTo, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aspGraphManagerToSave, bool abSaveClipInfo)
{
    bool bResult = false;
    if (aspGraphManagerToSave)
    {
        arWriteTo.Write(true);
        aspGraphManagerToSave->Save(arWriteTo, abSaveClipInfo);
        bResult = true;
    }
    else
    {
        arWriteTo.Write(false);
    }
    return bResult;
}
}   // namespace ns_IAnimationGraphManagerHolder_SaveAnimationGraphManager_BSTSmartPointer

// @f4 0x14081d120  shared/animation/IAnimationGraphManagerHolder.cpp:430
namespace ns_IAnimationGraphManagerHolder_LoadAnimationGraphManager {
struct BSAnimationGraphManager {
    virtual void Release(int flags) = 0;
    long uiRefCount;
};

struct ManagerStorage {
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
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
};

struct Holder {
    virtual void unk00() = 0;
    virtual void NotifyAnimationGraphImpl() = 0;
    virtual void EventSuccessfullyProcessed() = 0;
    virtual void ModifyInitialAnimationStateImpl(bool value) = 0;
    virtual void GetAnimationGraphManagerImpl(BSAnimationGraphManager** manager) = 0;
    virtual void SetAnimationGraphManagerImpl() = 0;
    virtual void PopulateGraphNodesToTarget() = 0;
    virtual void ConstructAnimationGraph() = 0;
    virtual void InitializeAnimationGraphVariables() = 0;
    virtual void SetupAnimEventSinks() = 0;
    virtual void DoFailedToLoadGraph() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0(BSAnimationGraphManager** manager) = 0;
    virtual void unkc8(BSAnimationGraphManager** manager) = 0;
};

struct IAnimationStreamRead {
    virtual void unk00() = 0;
    virtual void DoGetVersion() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40(bool* flag) = 0;
};

struct Functor {
    Holder* holder;
    bool changed;
};

bool BSAnimationGraphManager_Load(BSAnimationGraphManager* manager, IAnimationStreamRead* stream);
void BSAnimationGraphManager_ctor(BSAnimationGraphManager* manager);
void BSAnimationGraphManager_dtor(BSAnimationGraphManager* manager);
bool BSAnimationGraphManager_RevertManager(BSAnimationGraphManager* manager);
void BSAnimationGraphManager_ForEachAnimationGraph_ResetVariableFunctor(BSAnimationGraphManager* manager, Functor* functor);
bool BSAnimationGraphManager_Activate(BSAnimationGraphManager* manager);

class IAnimationStreamRead;

class IAnimationGraphManagerHolder {
public:
    virtual void v00() = 0;
    bool LoadAnimationGraphManager(IAnimationStreamRead& arReadFrom);
};

// src: PC_PDB_2019 0x14081d120
bool IAnimationGraphManagerHolder::LoadAnimationGraphManager(IAnimationStreamRead& arReadFrom)
{
    Holder* self = (Holder*)this;
    IAnimationStreamRead* arRead = (IAnimationStreamRead*)&arReadFrom;
    BSAnimationGraphManager* spmanager = 0;
    self->GetAnimationGraphManagerImpl(&spmanager);
    self->unkc0(&spmanager);

    bool flagOut = true;
    arRead->unk40(&flagOut);
    bool flag = flagOut;

    if (flag)
    {
        if (spmanager != 0)
        {
            BSAnimationGraphManager_Load(spmanager, arRead);
        }
        else
        {
            ManagerStorage manager;
            BSAnimationGraphManager_ctor((BSAnimationGraphManager*)&manager);
            BSAnimationGraphManager_Load((BSAnimationGraphManager*)&manager, arRead);
            BSAnimationGraphManager_dtor((BSAnimationGraphManager*)&manager);
        }
        flag = flagOut;
    }

    self->unkc8(&spmanager);

    if (!flag)
    {
        if (spmanager != 0 && BSAnimationGraphManager_RevertManager(spmanager))
        {
            Functor functor;
            functor.holder = self;
            functor.changed = true;
            BSAnimationGraphManager_ForEachAnimationGraph_ResetVariableFunctor(spmanager, &functor);
            if (functor.changed != flag && BSAnimationGraphManager_Activate(spmanager))
            {
                self->unkc0(&spmanager);
                self->ModifyInitialAnimationStateImpl(true);
            }
        }
    }

    BSAnimationGraphManager* sp = spmanager;
    if (sp)
    {
        if (_InterlockedDecrement(&sp->uiRefCount) != 0)
            return flagOut;
        sp->Release(1);
        return flagOut;
    }
    return flag;
    return flagOut;
}
}   // namespace ns_IAnimationGraphManagerHolder_LoadAnimationGraphManager

// @f4 0x14081d260  shared/animation/IAnimationGraphManagerHolder.cpp:445
namespace ns_IAnimationGraphManagerHolder_LoadAnimationGraphManager_BSTSmartPointer {
struct IAnimationStreamRead {
    virtual void unk00() = 0;
    virtual void DoGetVersion() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40(bool* flag) = 0;
};

struct BSAnimationGraphManager {
    uint8_t unk00[0xE0];
};

struct Holder {
    BSAnimationGraphManager* target;
};

void BSAnimationGraphManager_Load(BSAnimationGraphManager* target, IAnimationStreamRead* object);
void BSAnimationGraphManager_ctor(BSAnimationGraphManager* target);
void BSAnimationGraphManager_dtor(BSAnimationGraphManager* target);

bool IAnimationGraphManagerHolder_LoadAnimationGraphManager_BSTSmartPointer(IAnimationStreamRead& object, Holder* aspGraphManagerToLoad)
{
    bool flag = true;
    object.unk40(&flag);
    if (flag)
    {
        BSAnimationGraphManager* target = aspGraphManagerToLoad->target;
        if (target)
            BSAnimationGraphManager_Load(target, &object);
        else
        {
            BSAnimationGraphManager tempAnimManager;
            BSAnimationGraphManager_ctor(&tempAnimManager);
            BSAnimationGraphManager_Load(&tempAnimManager, &object);
            BSAnimationGraphManager_dtor(&tempAnimManager);
        }
    }
    return flag;
}
}   // namespace ns_IAnimationGraphManagerHolder_LoadAnimationGraphManager_BSTSmartPointer

// @f4 0x14081d2f0  shared/animation/IAnimationGraphManagerHolder.cpp:491
namespace ns_IAnimationGraphManagerHolder_RevertAnimationGraphManager {
// src: PC_PDB_2019 0x14081d2f0
// IAnimationGraphManagerHolder::RevertAnimationGraphManager impl

template <class T>
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    operator bool() const { return ptr != 0; }
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
};

struct Obj_1607e40;
unsigned char target(Obj_1607e40*);

class BSAnimationGraphManager {
public:
    long refCount_; // +0x8 (after the vtable pointer)
public:
    virtual void dtor(unsigned int) {}
    bool RevertManager();
    template <class F> void ForEachAnimationGraph(F& f);
};

struct ResetVariableFunctor {
    void* holder;
    bool result;
};

class IAnimationGraphManagerHolder {
public:
    virtual void vf00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void SetGraphCanRevertToDefaults(const bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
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
    virtual void vf80();
    virtual void vf88();
    virtual void vf90();
    virtual void vf98();
    virtual void vfa0();
    virtual void vfa8();
    virtual void PreUpdateAnimationGraphManager();
    virtual void PostUpdateAnimationGraphManager();
    virtual void SetAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    bool RevertAnimationGraphManager(const bool);
};

bool IAnimationGraphManagerHolder::RevertAnimationGraphManager(const bool abPerformModifyInitialAnimationStateC)
{
    bool bResult = true;
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmanager;
    if (GetAnimationGraphManagerImpl(spmanager)) {
        if (spmanager) {
            if (spmanager->RevertManager()) {
                ResetVariableFunctor f;
                f.holder = this;
                f.result = bResult;
                spmanager->ForEachAnimationGraph<ResetVariableFunctor>(f);
                if (f.result) {
                    if (target((Obj_1607e40*)spmanager.get())) {
                        if (abPerformModifyInitialAnimationStateC) {
                            SetAnimationGraphManager(spmanager);
                            SetGraphCanRevertToDefaults(true);
                        }
                    } else bResult = false;
                } else bResult = false;
            } else bResult = false;
        } else bResult = false;
    }
    BSAnimationGraphManager* p = spmanager.get();
    if (p) {
        if (_InterlockedDecrement(&p->refCount_) == 0)
            (*((void(__fastcall***)(BSAnimationGraphManager*, unsigned int))p))[0](p, 1);
    }
    return bResult;
}
}   // namespace ns_IAnimationGraphManagerHolder_RevertAnimationGraphManager

// @f4 0x14081d3c0  shared/animation/IAnimationGraphManagerHolder.cpp:268
namespace ns_IAnimationGraphManagerHolder_GetGraphVariable_BSFixedString {
void IAnimationGraphManagerHolder_GetGraphVariableHelper_NiPoint3();

void IAnimationGraphManagerHolder_GetGraphVariable_BSFixedString(void)
{
    IAnimationGraphManagerHolder_GetGraphVariableHelper_NiPoint3();
    return;
}
}   // namespace ns_IAnimationGraphManagerHolder_GetGraphVariable_BSFixedString

// @f4 0x14081d3d0  shared/animation/IAnimationGraphManagerHolder.cpp:276
void IAnimationGraphManagerHolder_SetGraphVariableHelper_bool(void* first, void* second, const uint8_t* value);  // takes the value by address

// src: reasoned name (one instance of a template). Passes the value to 0x14081fbe0 by address.
void IAnimationGraphManagerHolder_SetGraphVariable_bool(void* first, void* second, uint8_t value)
{
    IAnimationGraphManagerHolder_SetGraphVariableHelper_bool(first, second, &value);
}

// @f4 0x14081d3f0  shared/animation/IAnimationGraphManagerHolder.cpp:284
namespace ns_IAnimationGraphManagerHolder_SetGraphVariable_int {
class IAnimationGraphManagerHolder;
void IAnimationGraphManagerHolder_SetGraphVariableHelper_int(void* first, void* second, const uint32_t* value);  // takes the value by address

// src: reasoned name (one instance of a template). Passes the value to 0x14081f940 by address.
void IAnimationGraphManagerHolder_SetGraphVariable_int(IAnimationGraphManagerHolder* first, void* arVariable, uint32_t aiValue)
{
    IAnimationGraphManagerHolder_SetGraphVariableHelper_int(first, arVariable, &aiValue);
}
}   // namespace ns_IAnimationGraphManagerHolder_SetGraphVariable_int

// @f4 0x14081d410  shared/animation/IAnimationGraphManagerHolder.cpp:292
namespace ns_IAnimationGraphManagerHolder_SetGraphVariable_float {
class IAnimationGraphManagerHolder;
void IAnimationGraphManagerHolder_SetGraphVariableHelper_float(void* first, void* second, const float* value);  // takes the value by address

// src: reasoned name (one instance of a template). Passes the value to 0x14081f9e0 by address.
void IAnimationGraphManagerHolder_SetGraphVariable_float(IAnimationGraphManagerHolder* first, void* arVariable, float afValue)
{
    IAnimationGraphManagerHolder_SetGraphVariableHelper_float(first, arVariable, &afValue);
}
}   // namespace ns_IAnimationGraphManagerHolder_SetGraphVariable_float

// @f4 0x14081d430  shared/animation/IAnimationGraphManagerHolder.cpp:300
void IAnimationGraphManagerHolder_SetGraphVariableHelper_NiPoint3();

void IAnimationGraphManagerHolder_SetGraphVariable_NiPoint3(void)
{
    IAnimationGraphManagerHolder_SetGraphVariableHelper_NiPoint3();
    return;
}

// @f4 0x14081d440  shared/animation/IAnimationGraphManagerHolder.cpp:308
void IAnimationGraphManagerHolder_SetGraphVariableHelper_NiQuaternion();

void IAnimationGraphManagerHolder_SetGraphVariable_NiQuaternion(void)
{
    IAnimationGraphManagerHolder_SetGraphVariableHelper_NiQuaternion();
    return;
}

// @f4 0x14081d450  shared/animation/IAnimationGraphManagerHolder.cpp:315
namespace ns_IAnimationGraphManagerHolder_Retarget3D {
void IAnimationGraphManagerHolder_SetAnimationGraphTargets();

void IAnimationGraphManagerHolder_Retarget3D(void)
{
    IAnimationGraphManagerHolder_SetAnimationGraphTargets();
    return;
}
}   // namespace ns_IAnimationGraphManagerHolder_Retarget3D

// @f4 0x14081d460  shared/animation/IAnimationGraphManagerHolder.cpp:29
namespace ns_IAnimationGraphManagerHolder_ctor {
extern const char IAnimationGraphManagerHolder_vftable[];

DispatchObject* IAnimationGraphManagerHolder_ctor(DispatchObject* self)
{
    self->dispatch = IAnimationGraphManagerHolder_vftable;
    return self;
}
}   // namespace ns_IAnimationGraphManagerHolder_ctor

// @f4 0x14081d480  shared/animation/IAnimationGraphManagerHolder.cpp:34
namespace ns_IAnimationGraphManagerHolder_dtor {
// src: RTTI
class IAnimationGraphManagerHolder
{
public:
    IAnimationGraphManagerHolder() {}
    virtual ~IAnimationGraphManagerHolder();

    void IAnimationGraphManagerHolder_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_dtor()
{
    this->IAnimationGraphManagerHolder::IAnimationGraphManagerHolder();
}
}   // namespace ns_IAnimationGraphManagerHolder_dtor

// @f4 0x14081d4a0  shared/animation/IAnimationGraphManagerHolder.cpp:112
namespace ns_IAnimationGraphManagerHolder_InitializeGraph {
class UpdateArgument;

// src: reasoned name. An object updated through its virtuals at slots 8 and 9.
class IAnimationGraphManagerHolder {
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual void GetAnimationGraphManagerImpl();
    virtual void SetAnimationGraphManagerImpl();
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void Prepare();  // slot 0x8
    virtual void Apply(UpdateArgument* argument);  // slot 9

    void IAnimationGraphManagerHolder_InitializeGraph(UpdateArgument* argument);
};

// Prepares the object (slot 8), then applies the argument (slot 9).
void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_InitializeGraph(UpdateArgument* arspAnimationGraph)
{
    Prepare();
    Apply(arspAnimationGraph);
}
}   // namespace ns_IAnimationGraphManagerHolder_InitializeGraph

// @f4 0x14081d4e0  shared/animation/IAnimationGraphManagerHolder.cpp:122
namespace ns_IAnimationGraphManagerHolder_InitializeGraphManager {
class BSAnimationGraphChannel
{
public:
    virtual void Destroy(uint32_t flags);
    uint32_t uiRefCount;              // 0x08
};

class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    ScrapHeap* allocator;                // 0x00
    BSAnimationGraphChannel** data;    // 0x08
    uint32_t capacity;              // 0x10
};

struct ScrapArray
{
    BSScrapArrayAllocator alloc;    // 0x00
    BSTArrayBase base;              // 0x18
};

struct Target
{
    void* object;
};

class IAnimationGraphManagerHolder
{
public:
    virtual void v00(); virtual void NotifyAnimationGraphImpl(); virtual void EventSuccessfullyProcessed(); virtual void ModifyInitialAnimationStateImpl();
    virtual void GetAnimationGraphManagerImpl(); virtual void SetAnimationGraphManagerImpl(); virtual void PopulateGraphNodesToTarget(); virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables(); virtual void SetupAnimEventSinks(); virtual void DoFailedToLoadGraph();
    virtual bool Collect(ScrapArray* out);    // 0x58
    virtual void Finish(Target* target);      // 0x60

    void IAnimationGraphManagerHolder_InitializeGraphManager(Target* target);
};

void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize) throw();
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* a) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSAnimationGraphManager_RegisterChannels(void* object, ScrapArray* a);
void BSAnimationGraphManager_Activate(void* object);

void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_InitializeGraphManager(Target* arspGraphManager)
{
    if (arspGraphManager->object)
    {
        ScrapArray chanA;
        chanA.alloc.allocator = 0;
        chanA.alloc.data = 0;
        chanA.alloc.capacity = 0;
        BSTArrayBase_ctor(&chanA.base);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&chanA.alloc);
        BSTArrayBase_InitialReserve(&chanA.base, functor, 0x40, 8);
        if (Collect(&chanA) && arspGraphManager->object)
            BSAnimationGraphManager_RegisterChannels(arspGraphManager->object, &chanA);
        BSAnimationGraphManager_Activate(arspGraphManager->object);
        Finish(arspGraphManager);
        BSAnimationGraphChannel** p = chanA.alloc.data;
        if (p)
        {
            uint32_t n = chanA.base.size;
            if (n)
            {
                uint64_t k = n;
                do
                {
                    BSAnimationGraphChannel* o = *p;
                    if (o && _InterlockedDecrement((long*)&o->uiRefCount) == 0)
                        o->Destroy(1);
                    ++p;
                    --k;
                } while (k);
            }
            BSScrapArrayAllocator_Deallocate(&chanA.alloc);
            chanA.base.size = 0;
        }
        BSTArrayBase_dtor(&chanA.base);
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_InitializeGraphManager

// @f4 0x14081d7a0  shared/animation/IAnimationGraphManagerHolder.cpp:73
namespace ns_IAnimationGraphManagerHolder_CreateAnimationGraphManager_BSScrapArray {
extern __declspec(thread) unsigned etMemContextS;
extern const char str_empty[];
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned next) : previous(etMemContextS) { etMemContextS = next; }
  ~MemoryContext() { etMemContextS = previous; }
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  const T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};
class BShkbAnimationGraph {
public:
  virtual ~BShkbAnimationGraph();
  volatile long refCount;
  bool Init(const char *filename) { return InitImpl(filename); }

private:
  bool InitImpl(const char *);
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer(T *p = 0) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  BSTSmartPointer(const BSTSmartPointer &p) : ptr(p.ptr) {
    if (p.ptr)
      _InterlockedIncrement(&p.ptr->refCount);
  }
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
template <class T, class Alloc, unsigned N> class BSTObjectArena : public Alloc {
  struct Page {
    T values[N];
    Page *next;
  };
  Page *head;
  Page **appendLink;
  Page *tail;
  Page *freePages;
  T *back;
  T *front;

public:
  unsigned count;
  BSTObjectArena() : head(0), appendLink(&head), tail(0), freePages(0), back(0), front(0), count(0) {}
  ~BSTObjectArena();
  void Push(const T &value) {
    if (!tail || back == tail->values + N) {
      Page *page = freePages;
      if (page)
        freePages = page->next;
      else
        page = static_cast<Page *>(Allocate(sizeof(Page)));
      if (page) {
        page->next = 0;
        *appendLink = page;
        appendLink = &page->next;
      }
      tail = page;
      back = reinterpret_cast<T *>(page);
      if (!front)
        front = back;
    }
    ++count;
    T *entry = back++;
    new (entry) T(value);
  }
};
typedef BSTSmartPointer<BShkbAnimationGraph> GraphPointer;
typedef BSTObjectArena<GraphPointer, BSTObjectArenaScrapAlloc, 32> GraphArena;
class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager();
  volatile long refCount;
  char managerState[0xd4];
  BSAnimationGraphManager(const GraphArena &, int);
  static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
};
typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPointer;
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
  virtual bool NotifyAnimationGraphImpl(const BSFixedString &);
  virtual void EventSuccessfullyProcessed();
  virtual void ModifyInitialAnimationStateImpl(bool);
  virtual bool GetAnimationGraphManagerImpl(ManagerPointer &) const;
  virtual bool SetAnimationGraphManagerImpl(const ManagerPointer &);
  virtual bool PopulateGraphNodesToTarget(BSScrapArray<NiAVObject *> &) const;
  virtual bool ConstructAnimationGraph(GraphPointer &);
  virtual bool InitializeAnimationGraphVariables(const GraphPointer &) const;
  virtual bool SetupAnimEventSinks(const GraphPointer &);
  virtual void DoFailedToLoadGraph() const;
  virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel>> &);
  virtual void PostCreateAnimationGraphManager(ManagerPointer &);
  virtual void PostChangeAnimationManager(const ManagerPointer &, const ManagerPointer &);
  virtual bool ShouldUpdateAnimation();
  virtual unsigned GetGraphVariableCacheSize() const;

protected:
  void InitializeGraphManager(ManagerPointer &);
  bool CreateAnimationGraphManager(const BSScrapArray<BSStaticStringT<260>> &arProjectFilenameA) throw();
};
// src: PC_PDB_2019 0x14081d7a0
bool IAnimationGraphManagerHolder::CreateAnimationGraphManager(
    const BSScrapArray<BSStaticStringT<260>> &arProjectFilenameA) throw() {
  MemoryContext context(0x73);
  bool result = false;
  GraphArena spgraphA;
  bool initialized = false;
  for (unsigned i = 0; i < arProjectFilenameA.size; ++i) {
    const BSStaticStringT<260> &filename = arProjectFilenameA[i];
    GraphPointer spnewGraph;
    if (ConstructAnimationGraph(spnewGraph) && spnewGraph.ptr->Init(filename.c_str())) {
      InitializeAnimationGraphVariables(spnewGraph);
      SetupAnimEventSinks(spnewGraph);
      initialized = true;
    } else
      DoFailedToLoadGraph();
    if (spnewGraph.ptr)
      spgraphA.Push(spnewGraph);
  }
  if (initialized && spgraphA.count > 0) {
    ManagerPointer spnewAnimGraphManager(new BSAnimationGraphManager(spgraphA, GetGraphVariableCacheSize()));
    InitializeGraphManager(spnewAnimGraphManager);
    {
      ManagerPointer oldManager;
      GetAnimationGraphManagerImpl(oldManager);
      if (SetAnimationGraphManagerImpl(spnewAnimGraphManager) && spnewAnimGraphManager.ptr != oldManager.ptr)
        PostChangeAnimationManager(spnewAnimGraphManager, oldManager);
    }
    result = true;
  }
  return result;
}
}   // namespace ns_IAnimationGraphManagerHolder_CreateAnimationGraphManager_BSScrapArray

// @f4 0x14081daa0  shared/animation/IAnimationGraphManagerHolder.cpp:142
namespace ns_IAnimationGraphManagerHolder_SetAnimationGraphTargets {
// addr: 0x14081daa0
// src: reasoned from disassembly; PC_PDB_2019 0x14081daa0 (LocalIAnimationGraphManagerHolder::SetAnimationGraphTargets)


extern __declspec(thread) int etMemContextS;

void BSTArrayBase_ctor(BSTArrayBase* self);
void BSTArrayBase_dtor(BSTArrayBase* self);

struct ContextGuard
{
    ContextGuard(int ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    void Leave() { etMemContextS = saved; }
    int saved;
};

class LocalBSScrapArrayAllocator
{
public:
    // BSScrapArrayAllocator::Deallocate
    void BSScrapArrayAllocator_Deallocate();

    void* m_pHeap;
    void* m_pBlock;
    unsigned int m_uiCapacity;
};

template <class T>
class LocalBSScrapArray
{
public:
    LocalBSScrapArrayAllocator m_allocator;
    BSTArrayBase m_base;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            delete this;
    }

    volatile long m_uiRefCount;
};

class LocalBSAnimationGraphManager : public NiRefObject
{
public:
    // BSAnimationGraphManager::SetTargets
    bool BSAnimationGraphManager_SetTargets(const LocalBSScrapArray<NiAVObject*>& aTargets, bool abMapBonesC);
};

class IAnimationGraphManagerHolder
{
public:
    virtual void Unk_00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManager(LocalBSAnimationGraphManager*& apManager);
    virtual void SetAnimationGraphManagerImpl();
    virtual bool GetNodesToAnimate(LocalBSScrapArray<NiAVObject*>& aNodes);

    // IAnimationGraphManagerHolder::SetAnimationGraphTargets
    bool IAnimationGraphManagerHolder_SetAnimationGraphTargets(bool abMapBonesC);
};

bool IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_SetAnimationGraphTargets(bool abMapBonesC)
{
    bool result = false;
    LocalBSScrapArray<NiAVObject*> nodeToAnimateA;
    nodeToAnimateA.m_allocator.m_pHeap = 0;
    nodeToAnimateA.m_allocator.m_pBlock = 0;
    nodeToAnimateA.m_allocator.m_uiCapacity = 0;
    BSTArrayBase_ctor(&nodeToAnimateA.m_base);
    if (GetNodesToAnimate(nodeToAnimateA)) {
        ContextGuard guard(0x73);
        LocalBSAnimationGraphManager* spManager = 0;
        bool bSet = false;
        if (GetAnimationGraphManager(spManager))
            bSet = spManager->BSAnimationGraphManager_SetTargets(nodeToAnimateA, abMapBonesC);
        result = bSet;
        LocalBSAnimationGraphManager* pManager = spManager;
        if (pManager)
            pManager->DecRefCount();
        guard.Leave();
    }
    if (nodeToAnimateA.m_allocator.m_pBlock) {
        nodeToAnimateA.m_allocator.BSScrapArrayAllocator_Deallocate();
        nodeToAnimateA.m_base.size = 0;
    }
    BSTArrayBase_dtor(&nodeToAnimateA.m_base);
    return result;
}
}   // namespace ns_IAnimationGraphManagerHolder_SetAnimationGraphTargets

// @f4 0x14081dd10  shared/animation/IAnimationGraphManagerHolder.cpp:168
namespace ns_IAnimationGraphManagerHolder_SetAnimationGraphTargets_BSScrapArray {
// The per-thread flag this call raises.  src: reasoned name
extern "C" __declspec(thread) int32_t etMemContextS;

// The refcounted result object.  src: reasoned name
class BSAnimationGraphManager
{
public:
    virtual void DeleteThis(uint32_t uiFlags);  // 0x00
    uint32_t uiRefCount;                      // 0x08
};

// Holds the saved thread flag.  src: reasoned name
struct FlagSave
{
    uint32_t m_uiSaved;
};

// The object that produces the result.  src: reasoned name
class IAnimationGraphManagerHolder
{
public:
    virtual void Slot0();                       // 0x00
    virtual void NotifyAnimationGraphImpl();                       // 0x08
    virtual void EventSuccessfullyProcessed();                       // 0x10
    virtual void ModifyInitialAnimationStateImpl();                       // 0x18
    virtual bool GetResult(void** ppResult);    // 0x20
public:
    bool SetAnimationGraphTargets(void* pArg, bool bFlag);
};

// Processes the produced result.  src: reasoned name
extern "C" bool BSAnimationGraphManager_SetTargets(void* pResult, void* pArg, bool bFlag);

// Drops one reference to the result.  src: reasoned name
inline void ReleaseResult(BSAnimationGraphManager* pResult)
{
    if (pResult != NULL && _InterlockedDecrement((long*)&pResult->uiRefCount) == 0)
        pResult->DeleteThis(1);
}

// Collects the result and runs the handler under the thread flag.  src: reasoned name
bool IAnimationGraphManagerHolder::SetAnimationGraphTargets(void* arNodeToAnimateA, bool abMapBonesC)
{
    bool bHandled = false;
    FlagSave kSave;
    kSave.m_uiSaved = etMemContextS;
    etMemContextS = 0x73;
    void* spheldManager = NULL;
    if (GetResult(&spheldManager))
        bHandled = BSAnimationGraphManager_SetTargets(spheldManager, arNodeToAnimateA, abMapBonesC);

    ReleaseResult((BSAnimationGraphManager*)spheldManager);

    etMemContextS = kSave.m_uiSaved;
    return bHandled;
}
}   // namespace ns_IAnimationGraphManagerHolder_SetAnimationGraphTargets_BSScrapArray

// @f4 0x14081ddc0  shared/animation/IAnimationGraphManagerHolder.cpp:320
struct RefCountedHandle
{
    virtual void unk00(int flags);
    long refCount;
};

struct DataSource
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(RefCountedHandle** out);
    virtual bool unk28(RefCountedHandle** out);
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68(RefCountedHandle** first, RefCountedHandle** second);
};

static inline void ReleaseHandle(RefCountedHandle* handle)
{
    if (handle && _InterlockedDecrement(&handle->refCount) == 0)
        handle->unk00(1);
}

void IAnimationGraphManagerHolder_ClearAnimationGraphManager(DataSource* source)
{
    RefCountedHandle* first;
    RefCountedHandle* second;
    second = 0;
    first = 0;

    source->unk20(&first);

    if (source->unk28(&second) && second != first)
        source->unk68(&second, &first);

    ReleaseHandle(first);
    ReleaseHandle(second);
}

// @f4 0x14081de60  shared/animation/IAnimationGraphManagerHolder.cpp:353
namespace ns_IAnimationGraphManagerHolder_SetAnimationGraphManager {
// addr: 0x14081de60
// src: reasoned; PC_PDB_2019 0x14081de60 (IAnimationGraphManagerHolder::SetAnimationGraphManager)

struct BSAnimationGraphManager
{
    virtual void DeleteThis(int flags);

    volatile long refCount;
};

class IAnimationGraphManagerHolder
{
public:
    virtual void V00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager*& aspOut);
    virtual bool SetAnimationGraphManagerImpl(BSAnimationGraphManager*& aspIn);
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables();
    virtual void SetupAnimEventSinks();
    virtual void DoFailedToLoadGraph();
    virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager();
    virtual void PostChangeAnimationManager(BSAnimationGraphManager*& aspNew, BSAnimationGraphManager*& aspOld);

    bool IAnimationGraphManagerHolder_SetAnimationGraphManager(BSAnimationGraphManager*& aspAnimGraphMgr);
};

bool IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_SetAnimationGraphManager(BSAnimationGraphManager*& aspAnimGraphMgr)
{
    BSAnimationGraphManager* spoldManager = 0;
    GetAnimationGraphManagerImpl(spoldManager);
    const bool result = SetAnimationGraphManagerImpl(aspAnimGraphMgr);
    if (result && aspAnimGraphMgr != spoldManager)
        PostChangeAnimationManager(aspAnimGraphMgr, spoldManager);
    if (BSAnimationGraphManager* p = spoldManager)
    {
        if (_InterlockedDecrement(&p->refCount) == 0)
            p->DeleteThis(1);
    }
    return result;
}
}   // namespace ns_IAnimationGraphManagerHolder_SetAnimationGraphManager

// @f4 0x14081e050  shared/animation/IAnimationGraphManagerHolder.cpp:589
// Does nothing (an empty override or callback).
void IAnimationGraphManagerHolder_EventSuccessfullyProcessed()
{
}

// @f4 0x14081e060  shared/animation/IAnimationGraphManagerHolder.cpp:583
// Does nothing (an empty override or callback).
void IAnimationGraphManagerHolder_ModifyInitialAnimationStateImpl()
{
}

// @f4 0x14081e070  shared/animation/IAnimationGraphManagerHolder.cpp:506
namespace ns_IAnimationGraphManagerHolder_CreateAnimationGraph {
class BShkbAnimationGraph;
class BSAnimationGraphManager;
class BSFixedString;
template<class T> class BSScrapArray;
struct BSTSmartPointerIntrusiveRefCount;

template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return ptr; }

private:
    T* ptr;
};


class BShkbAnimationGraph
{
    friend class IAnimationGraphManagerHolder;
    bool InitImpl(const char* projectName);
};

class IAnimationGraphManagerHolder
{
    typedef BSTSmartPointer<BShkbAnimationGraph> GraphPtr;
    typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPtr;

protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& eventName);
    virtual void EventSuccessfullyProcessed();
    virtual void EventNotProcessed();
    virtual bool GetAnimationGraphManagerImpl(ManagerPtr& manager) const = 0;
    virtual bool SetAnimationGraphManagerImpl(const ManagerPtr& manager) = 0;
    virtual bool PopulateGraphNodesToTarget(BSScrapArray<NiAVObject*>& nodes) const;
    virtual bool ConstructAnimationGraph(GraphPtr& graph) = 0;
    virtual void PostCreateAnimationGraphManager(ManagerPtr& manager);
    virtual bool SetupAnimEventSinks(const GraphPtr& graph);
    virtual void OnAnimationGraphCreationFailed();

private:
    bool CreateAnimationGraph(const BSStaticStringT<260>& projectName, GraphPtr& graph);
};

// src: PC_PDB_2019 0x14081e070
bool IAnimationGraphManagerHolder::CreateAnimationGraph(const BSStaticStringT<260>& arProjectFilename, GraphPtr& aspGraph)
{
    const bool initialized = ConstructAnimationGraph(aspGraph) && aspGraph->InitImpl(arProjectFilename.c_str());
    if (!initialized)
        OnAnimationGraphCreationFailed();
    return initialized;
}
}   // namespace ns_IAnimationGraphManagerHolder_CreateAnimationGraph

// @f4 0x14081e0f0  shared/animation/IAnimationGraphManagerHolder.cpp:522
namespace ns_IAnimationGraphManagerHolder_PopulateGraphNodesToTarget {
class ExtraAnimGraphPreload;

bool IAnimationGraphManagerHolder_PopulateGraphNodesToTarget(const ExtraAnimGraphPreload*)
{
    return false;
}
}   // namespace ns_IAnimationGraphManagerHolder_PopulateGraphNodesToTarget

// @f4 0x14081e100  shared/animation/IAnimationGraphManagerHolder.cpp:531
namespace ns_IAnimationGraphManagerHolder_InitializeAnimationGraphVariables {
class ExtraAnimGraphPreload;

bool IAnimationGraphManagerHolder_InitializeAnimationGraphVariables(const ExtraAnimGraphPreload*)
{
    return true;
}
}   // namespace ns_IAnimationGraphManagerHolder_InitializeAnimationGraphVariables

// @f4 0x14081e110  shared/animation/IAnimationGraphManagerHolder.cpp:540
namespace ns_IAnimationGraphManagerHolder_SetupAnimEventSinks {
class ExtraAnimGraphPreload;

bool IAnimationGraphManagerHolder_SetupAnimEventSinks(const ExtraAnimGraphPreload*)
{
    return true;
}
}   // namespace ns_IAnimationGraphManagerHolder_SetupAnimEventSinks

// @f4 0x14081e120  shared/animation/IAnimationGraphManagerHolder.cpp:547
// Does nothing (an empty override or callback).
void IAnimationGraphManagerHolder_DoFailedToLoadGraph()
{
}

// @f4 0x14081e130  shared/animation/IAnimationGraphManagerHolder.cpp:554
namespace ns_IAnimationGraphManagerHolder_CreateAnimationChannels {
class ExtraAnimGraphPreload;

bool IAnimationGraphManagerHolder_CreateAnimationChannels(const ExtraAnimGraphPreload*)
{
    return false;
}
}   // namespace ns_IAnimationGraphManagerHolder_CreateAnimationChannels

// @f4 0x14081e140  shared/animation/IAnimationGraphManagerHolder.cpp:563
namespace ns_IAnimationGraphManagerHolder_SetupAnimationChannels {
class IAnimationGraphManagerHolder;
class HeldTarget;

// src: reasoned name. A holder of a target object.
struct TargetHolder {
    HeldTarget* target;  // 00
};

bool BSAnimationGraphManager_RegisterChannels(HeldTarget* target, void* argument);  // the test on the target

// src: reasoned name (one instance of a functor template; the first parameter is unused). Runs the test on the held
// target with the argument; false without one.
bool IAnimationGraphManagerHolder_SetupAnimationChannels(const IAnimationGraphManagerHolder* owner, TargetHolder* aspAnimGraphMgr, void* arChannelA)
{
    if (aspAnimGraphMgr->target) {
        return BSAnimationGraphManager_RegisterChannels(aspAnimGraphMgr->target, arChannelA);
    }
    return false;
}
}   // namespace ns_IAnimationGraphManagerHolder_SetupAnimationChannels

// @f4 0x14081e160  shared/animation/IAnimationGraphManagerHolder.cpp:576
// Does nothing (an empty override or callback).
void IAnimationGraphManagerHolder_PostCreateAnimationGraphManager()
{
}

// @f4 0x14081e170  shared/animation/IAnimationGraphManagerHolder.cpp:597
// Does nothing (an empty override or callback).
void IAnimationGraphManagerHolder_PostChangeAnimationManager()
{
}

// @f4 0x14081e180  shared/animation/IAnimationGraphManagerHolder.cpp:604
namespace ns_IAnimationGraphManagerHolder_ShouldUpdateAnimation {
class ExtraAnimGraphPreload;

bool IAnimationGraphManagerHolder_ShouldUpdateAnimation(const ExtraAnimGraphPreload*)
{
    return true;
}
}   // namespace ns_IAnimationGraphManagerHolder_ShouldUpdateAnimation

// @f4 0x14081e190  shared/animation/IAnimationGraphManagerHolder.cpp:610
class TESObjectREFR;

int IAnimationGraphManagerHolder_GetGraphVariableCacheSize(const TESObjectREFR*)
{
    return 0;
}

// @f4 0x14081e1a0  shared/animation/IAnimationGraphManagerHolder.cpp:202
namespace ns_IAnimationGraphManagerHolder_GetGraphVariableImpl_BSFixedString_bool {
void IAnimationGraphManagerHolder_GetGraphVariableHelper_bool();

void IAnimationGraphManagerHolder_GetGraphVariableImpl_BSFixedString_bool(void)
{
    IAnimationGraphManagerHolder_GetGraphVariableHelper_bool();
    return;
}
}   // namespace ns_IAnimationGraphManagerHolder_GetGraphVariableImpl_BSFixedString_bool

// @f4 0x14081e1b0  shared/animation/IAnimationGraphManagerHolder.cpp:212
namespace ns_IAnimationGraphManagerHolder_GetGraphVariableImpl_BSFixedString_int {
void IAnimationGraphManagerHolder_GetGraphVariableHelper_int();

void IAnimationGraphManagerHolder_GetGraphVariableImpl_BSFixedString_int(void)
{
    IAnimationGraphManagerHolder_GetGraphVariableHelper_int();
    return;
}
}   // namespace ns_IAnimationGraphManagerHolder_GetGraphVariableImpl_BSFixedString_int

// @f4 0x14081e1c0  shared/animation/IAnimationGraphManagerHolder.cpp:222
void IAnimationGraphManagerHolder_GetGraphVariableHelper_float();

void IAnimationGraphManagerHolder_GetGraphVariableImpl_BSFixedString_float(void)
{
    IAnimationGraphManagerHolder_GetGraphVariableHelper_float();
    return;
}

// @f4 0x14081e1d0  shared/animation/IAnimationGraphManagerHolder.cpp:255
namespace ns_IAnimationGraphManagerHolder_GetGraphVariableImpl_uint_int {
class ExtraAnimGraphPreload;

bool IAnimationGraphManagerHolder_GetGraphVariableImpl_uint_int(const ExtraAnimGraphPreload*)
{
    return false;
}
}   // namespace ns_IAnimationGraphManagerHolder_GetGraphVariableImpl_uint_int

// @f4 0x14081e1e0  shared/animation/IAnimationGraphManagerHolder.cpp:243
namespace ns_IAnimationGraphManagerHolder_GetGraphVariableImpl_uint_bool {
class ExtraAnimGraphPreload;

bool IAnimationGraphManagerHolder_GetGraphVariableImpl_uint_bool(const ExtraAnimGraphPreload*)
{
    return false;
}
}   // namespace ns_IAnimationGraphManagerHolder_GetGraphVariableImpl_uint_bool

// @f4 0x14081e1f0  shared/animation/IAnimationGraphManagerHolder.cpp:231
namespace ns_IAnimationGraphManagerHolder_GetGraphVariableImpl_uint_float {
class ExtraAnimGraphPreload;

bool IAnimationGraphManagerHolder_GetGraphVariableImpl_uint_float(const ExtraAnimGraphPreload*)
{
    return false;
}
}   // namespace ns_IAnimationGraphManagerHolder_GetGraphVariableImpl_uint_float

// @f4 0x14081e200  shared/animation/IAnimationGraphManagerHolder.cpp:670
// Does nothing (an empty override or callback).
void IAnimationGraphManagerHolder_PreUpdateAnimationGraphManager()
{
}

// @f4 0x14081e210  shared/animation/IAnimationGraphManagerHolder.cpp:675
// Does nothing (an empty override or callback).
void IAnimationGraphManagerHolder_PostUpdateAnimationGraphManager()
{
}

// @f4 0x14081e220  shared/animation/IAnimationGraphManagerHolder.cpp:680
// Does nothing (an empty override or callback).
void IAnimationGraphManagerHolder_PreLoadAnimationGraphManager()
{
}

// @f4 0x14081e230  shared/animation/IAnimationGraphManagerHolder.cpp:685
// Does nothing (an empty override or callback).
void IAnimationGraphManagerHolder_PostLoadAnimationGraphManager()
{
}

// @f4 0x14081e240  shared/animation/IAnimationGraphManagerHolder.cpp:692
namespace ns_IAnimationGraphManagerHolder_RevertAnimationGraphManager_BSTSmartPointer {
// addr: 0x14081e240
// src: reasoned from disassembly; PC_PDB_2019 0x14081e240 (IAnimationGraphManagerHolder::RevertAnimationGraphManager)

class IAnimationGraphManagerHolder;

// ResetVariableFunctor
struct LocalResetVariableFunctor
{
    IAnimationGraphManagerHolder* pHolder;
    bool bSuccess;
};

class LocalBSAnimationGraphManager
{
public:
    // BSAnimationGraphManager::RevertManager
    bool BSAnimationGraphManager_RevertManager();
    // BSAnimationGraphManager::ForEachAnimationGraph<ResetVariableFunctor>
    void BSAnimationGraphManager_ForEachAnimationGraph_ResetVariableFunctor(LocalResetVariableFunctor& arFunctor);
    // BSAnimationGraphManager::Activate
    bool BSAnimationGraphManager_Activate();
};

template <class T> class BSTSmartPointer
{
public:
    T* pPtr;
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void SetAnimationGraphManagerActive(bool abActive);
    virtual void GetAnimationGraphManagerImpl(); virtual void SetAnimationGraphManagerImpl(); virtual void PopulateGraphNodesToTarget(); virtual void ConstructAnimationGraph(); virtual void InitializeAnimationGraphVariables();
    virtual void SetupAnimEventSinks(); virtual void DoFailedToLoadGraph(); virtual void CreateAnimationChannels(); virtual void PostCreateAnimationGraphManager(); virtual void PostChangeAnimationManager();
    virtual void ShouldUpdateAnimation(); virtual void GetGraphVariableCacheSize(); virtual void Unk_16(); virtual void Unk_17(); virtual void Unk_18();
    virtual void Unk_19(); virtual void Unk_20(); virtual void Unk_21(); virtual void PreUpdateAnimationGraphManager(); virtual void PostUpdateAnimationGraphManager();
    virtual void ModifyInitialAnimationState(BSTSmartPointer<LocalBSAnimationGraphManager>& aspAnimGraphMgr);

    // IAnimationGraphManagerHolder::RevertAnimationGraphManager
    bool IAnimationGraphManagerHolder_RevertAnimationGraphManager_BSTSmartPointer(BSTSmartPointer<LocalBSAnimationGraphManager>& aspAnimGraphMgr, bool abPerformModifyInitialAnimationStateC);
};

bool IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_RevertAnimationGraphManager_BSTSmartPointer(BSTSmartPointer<LocalBSAnimationGraphManager>& aspAnimGraphMgr, bool abPerformModifyInitialAnimationStateC)
{
    bool bResult = aspAnimGraphMgr && aspAnimGraphMgr->BSAnimationGraphManager_RevertManager();
    if (bResult)
    {
        LocalResetVariableFunctor myresetFunctor = { this, true };
        aspAnimGraphMgr->BSAnimationGraphManager_ForEachAnimationGraph_ResetVariableFunctor(myresetFunctor);
        bResult = myresetFunctor.bSuccess && aspAnimGraphMgr->BSAnimationGraphManager_Activate();
        if (bResult && abPerformModifyInitialAnimationStateC)
        {
            ModifyInitialAnimationState(aspAnimGraphMgr);
            SetAnimationGraphManagerActive(true);
        }
    }
    return bResult;
}
}   // namespace ns_IAnimationGraphManagerHolder_RevertAnimationGraphManager_BSTSmartPointer

// @f4 0x14081e2e0  shared/animation/IAnimationGraphManagerHolder.cpp:716
extern "C" void* IAnimationGraphManagerLoadingTask_vftable_QueuedFile;
extern "C" void* IAnimationGraphManagerLoadingTask_vftable_BSResource;
extern "C" void BShkbHkxDB_QueuedHandles_dtor(void* self);

extern "C" void IAnimationGraphManagerLoadingTask_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &IAnimationGraphManagerLoadingTask_vftable_QueuedFile;
    *reinterpret_cast<void**>(p + 0x60) = &IAnimationGraphManagerLoadingTask_vftable_BSResource;
    int32_t count = 1;
    uint8_t* q = p + 0x418;
    do {
        q -= 0x118;
        if (*reinterpret_cast<void**>(q) != nullptr) {
            *reinterpret_cast<void**>(q) = nullptr;
        }
        --count;
    } while (count >= 0);
    BShkbHkxDB_QueuedHandles_dtor(self);
}

// @f4 0x14081e770  shared/animation/IAnimationGraphManagerHolder.cpp:818
extern "C" void* pIOManager_2;
extern "C" void IOManager_CancelTask(void* self, void* obj, uint32_t flags);

struct IAnimationGraphManagerLoadingTask_CancelLoadingTask_Struct {
    uint8_t unk000[0x310];
    long unk310;
};

extern "C" void IAnimationGraphManagerLoadingTask_CancelLoadingTask(IAnimationGraphManagerLoadingTask_CancelLoadingTask_Struct* self)
{
    if (self->unk310 == 0) {
        if (_InterlockedCompareExchange(&self->unk310, 4, 0) == 0) {
            IOManager_CancelTask(pIOManager_2, self, 0);
            return;
        }
    }
    if (self->unk310 == 1) {
        _InterlockedCompareExchange(&self->unk310, 4, 1);
    }
}

// @f4 0x14081e7c0  shared/animation/IAnimationGraphManagerHolder.cpp:725
namespace ns_IAnimationGraphManagerLoadingTask_ctor_char {
extern "C" {
extern uint8_t IAnimationGraphManagerLoadingTask_vftable_QueuedFile;
extern uint8_t IAnimationGraphManagerLoadingTask_vftable_BSResource;
void BShkbHkxDB_QueuedHandles_ctor(void* object, uint32_t value, uint32_t flags);
void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(void* sub, void* context, uint32_t flags);
}

struct Sub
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
    void* unk108;
    uint32_t unk110;
    uint32_t unk114;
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
    void* unk220;
    uint32_t unk228;
    uint32_t unk22c;
};

struct IAnimationGraphManagerLoadingTask
{
    void* unk000;
    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t spParent;
    uint64_t pChildren;
    uint64_t unk058;
    void* unk060;
    uint64_t unk068;
    uint64_t pNext;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t HandlesA_ExtendedBuffer_Core_Buffer;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t pArg;
    uint64_t pCallback;
    Sub sub;
    uint32_t uiState;
};

IAnimationGraphManagerLoadingTask* IAnimationGraphManagerLoadingTask_ctor_char(IAnimationGraphManagerLoadingTask* task, void* apProjectFilename, uint32_t aePriority)
{
    BShkbHkxDB_QueuedHandles_ctor(task, aePriority, 0);
    Sub* sub = &task->sub;
    task->unk000 = &IAnimationGraphManagerLoadingTask_vftable_QueuedFile;
    task->unk060 = &IAnimationGraphManagerLoadingTask_vftable_BSResource;
    sub->unk108 = 0;
    sub->unk110 = 0;
    sub->unk220 = 0;
    sub->unk228 = 0;
    task->uiState = 0;
    BSStringT_char_260_FixedLengthMemoryManagementPol_Set(sub, apProjectFilename, 0);
    return task;
}
}   // namespace ns_IAnimationGraphManagerLoadingTask_ctor_char

// @f4 0x14081e840  shared/animation/IAnimationGraphManagerHolder.cpp:735
namespace ns_IAnimationGraphManagerLoadingTask_ctor_BSScrapArray {
// addr: 0x14081e840
// src: RTTI, PC_PDB_2019 0x14081e840

extern void* IAnimationGraphManagerLoadingTask_vftable_QueuedFile[];
extern void* IAnimationGraphManagerLoadingTask_vftable_BSResource[];

enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_LOW = 0,
    IO_TASK_PRIORITY_NORMAL = 1,
    IO_TASK_PRIORITY_HIGH = 2
};

struct QueuedFile;

struct BSStaticStringT260 {
    char buffer[264];
    char* pString;
    uint32_t usLen;
    uint32_t pad;

    BSStaticStringT260() throw() : pString(0), usLen(0) {}
    const char* c_str() const throw() { return pString ? pString : ""; }
};

bool BSStringT_char_260_FixedLengthMemoryManagementPol_Set(BSStaticStringT260* apThis, const char* apText, size_t aLength) throw();

struct BSScrapArrayString {
    void* pAllocator;
    BSStaticStringT260* pData;
    uint32_t uiCapacity;
    uint32_t pad14;
    uint32_t uiSize;

    uint32_t GetSize() const throw() { return uiSize; }
    const BSStaticStringT260& operator[](uint32_t i) const throw() { return pData[i]; }
};

struct QueuedHandles;
QueuedHandles* BShkbHkxDB_QueuedHandles_ctor(QueuedHandles* apThis, IO_TASK_PRIORITY aePriority, QueuedFile* apFile) throw();

struct QueuedHandles {
    void** vftable;
    char pad08[0x58];
    void** vftablePostFlushNotify;
    char pad68[0x78];

    QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apFile) throw() { BShkbHkxDB_QueuedHandles_ctor(this, aePriority, apFile); }
};

struct IAnimationGraphManagerLoadingTaskBase : QueuedHandles {
    IAnimationGraphManagerLoadingTaskBase(IO_TASK_PRIORITY aePriority) throw() : QueuedHandles(aePriority, 0)
    {
        vftable = IAnimationGraphManagerLoadingTask_vftable_QueuedFile;
        vftablePostFlushNotify = IAnimationGraphManagerLoadingTask_vftable_BSResource;
    }
};

struct IAnimationGraphManagerLoadingTask : IAnimationGraphManagerLoadingTaskBase {
    BSStaticStringT260 ProjectFilenameA[2];
    uint32_t uiState;
    uint32_t pad314;

    IAnimationGraphManagerLoadingTask(const BSScrapArrayString& arProjectFilenameA, IO_TASK_PRIORITY aePriority) throw();
};

IAnimationGraphManagerLoadingTask::IAnimationGraphManagerLoadingTask(const BSScrapArrayString& arProjectFilenameA, IO_TASK_PRIORITY aePriority) throw()
    : IAnimationGraphManagerLoadingTaskBase(aePriority), uiState(0)
{
    uint32_t uiCount = 2;
    if (arProjectFilenameA.GetSize() < uiCount)
        uiCount = arProjectFilenameA.GetSize();
    for (uint32_t i = 0; i < uiCount; ++i)
        BSStringT_char_260_FixedLengthMemoryManagementPol_Set(&ProjectFilenameA[i], arProjectFilenameA[i].c_str(), 0);
}
}   // namespace ns_IAnimationGraphManagerLoadingTask_ctor_BSScrapArray

// @f4 0x14081e920  shared/animation/IAnimationGraphManagerHolder.cpp:750
namespace ns_IAnimationGraphManagerLoadingTask_ctor_uint {
// One graph name slot: a 0x118-byte record whose last fields are a name and a count.
struct GraphSlot {
    uint64_t unk00[33];
    const char* name;      // 0x108
    uint32_t count;        // 0x110
};

struct IAnimationGraphManagerLoadingTask {
    void* vtable;                  // 0x00
    uint8_t unk08[0x58];
    void* flushVtable;             // 0x60
    uint8_t unk68[0x78];
    GraphSlot slots[2];  // 0xe0
    uint32_t uiState;               // 0x310
};

extern void* IAnimationGraphManagerLoadingTask_vftable_QueuedFile[];
extern void* IAnimationGraphManagerLoadingTask_vftable_BSResource[];

void BShkbHkxDB_QueuedHandles_ctor(IAnimationGraphManagerLoadingTask* task, uint32_t arg, uint32_t zero);
void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(GraphSlot* slot, const char* name, uint32_t zero);

// IAnimationGraphManagerLoadingTask constructor.  src: RTTI
IAnimationGraphManagerLoadingTask* IAnimationGraphManagerLoadingTask_ctor_uint(IAnimationGraphManagerLoadingTask* task, GraphSlot* apProjectFilenameA,
                                         uint32_t auiCount, uint32_t aePriority)
{
    BShkbHkxDB_QueuedHandles_ctor(task, aePriority, 0);
    GraphSlot* slot = task->slots;
    task->vtable = IAnimationGraphManagerLoadingTask_vftable_QueuedFile;
    task->flushVtable = IAnimationGraphManagerLoadingTask_vftable_BSResource;
    slot[0].name = 0;
    slot[0].count = 0;
    slot[1].name = 0;
    slot[1].count = 0;
    task->uiState = 0;
    uint32_t n = auiCount < 2 ? auiCount : 2;
    for (uint32_t i = 0; i < n; ++i) {
        const char* name = apProjectFilenameA->name;
        BSStringT_char_260_FixedLengthMemoryManagementPol_Set(slot, name ? name : "", 0);
        ++slot;
        ++apProjectFilenameA;
    }
    return task;
}
}   // namespace ns_IAnimationGraphManagerLoadingTask_ctor_uint

// @f4 0x14081e9f0  shared/animation/IAnimationGraphManagerHolder.cpp:758
namespace ns_IAnimationGraphManagerLoadingTask_SetDefaultTargets {
void IAnimationGraphManagerHolder_SetAnimationGraphTargets(void* object, bool flag);  // the follow-up

// src: reasoned name. Gives virtual slot 22's answer.
class IAnimationGraphManagerLoadingTask {
public:
    virtual void Unk00();
    virtual void GetDescription();
    virtual void Run();
    virtual void Finish();
    virtual void Cancel();
    virtual void Process();
    virtual void PostProcess();
    virtual void Requeue();
    virtual void GenerateKey();
    virtual void TryCompleteTask();
    virtual void DoOnQueueMe();
    virtual void DoOnChildrenFinished();
    virtual void DoOnTaskFinished();
    virtual void DoOnCanceled();
    virtual void DoOnCollectionFinished();
    virtual void DoRequestHandles();
    virtual void DoRegisterPostFlush();
    virtual void DoClearHandles();
    virtual void DoOnRequeue();
    virtual void DoGetBusyHandleCount();
    virtual void DoForceLoad();
    virtual void OnErrorImpl();
    virtual void* Get();  // 16 (reasoned name)
public:
    void SetDefaultTargets();
};

// src: reasoned name. Passes what virtual slot 22 gives to 0x14081daa0 with true.
void IAnimationGraphManagerLoadingTask::SetDefaultTargets()
{
    IAnimationGraphManagerHolder_SetAnimationGraphTargets(Get(), true);
}
}   // namespace ns_IAnimationGraphManagerLoadingTask_SetDefaultTargets

// @f4 0x14081ead0  shared/animation/IAnimationGraphManagerHolder.cpp:834
struct LockedObject
{
    uint8_t unk000[0x310];
    uint32_t lock;
};

extern void* BSTSingletonSDMBase_pinstanceS_ModelLoader;

void BackgroundProcessThread_AddTask(void* manager, LockedObject* object);

void IAnimationGraphManagerLoadingTask_DoOnCollectionFinished(LockedObject* object)
{
    if (object->lock == 0 &&
        _InterlockedCompareExchange((long*)&object->lock, 1, 0) == 0)
    {
        void* manager = *(void**)((uint8_t*)BSTSingletonSDMBase_pinstanceS_ModelLoader + 0x1300);
        BackgroundProcessThread_AddTask(manager, object);
    }
}

// @f4 0x14081eb10  shared/animation/IAnimationGraphManagerHolder.cpp:843
// Does nothing (an empty override or callback).
void IAnimationGraphManagerLoadingTask_ReportTaskFinished()
{
}

// @f4 0x14081eb20  shared/animation/IAnimationGraphManagerHolder.cpp:382
void* IAnimationGraphManagerHolder_lambda_181c3e48_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x14081eb30  shared/animation/IAnimationGraphManagerHolder.cpp:379
namespace ns_IAnimationGraphManagerHolder_lambda_181c3e48_operator_call {
class IAnimationGraphManagerHolder
{
public:
    virtual void v00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual void GetAnimationGraphManagerImpl();
    virtual void SetAnimationGraphManagerImpl();
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void Begin();
    virtual void Apply(void* arg);
};

struct Wrapper
{
    IAnimationGraphManagerHolder* target;   // 0x00
};

int IAnimationGraphManagerHolder_lambda_181c3e48_operator_call(Wrapper* self, void* arspAnimationGraph)
{
    IAnimationGraphManagerHolder* t = self->target;
    t->Begin();
    t->Apply(arspAnimationGraph);
    return BSContainer::Continue;
}
}   // namespace ns_IAnimationGraphManagerHolder_lambda_181c3e48_operator_call

// @f4 0x14081eb80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_IAnimationGraphManagerHolder_lambda_f09aa8c3_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool IAnimationGraphManagerHolder_lambda_f09aa8c3_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_IAnimationGraphManagerHolder_lambda_f09aa8c3_operator_call

// @f4 0x14081ec10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_IAnimationGraphManagerHolder_lambda_f385ba4e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool IAnimationGraphManagerHolder_lambda_f385ba4e_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_IAnimationGraphManagerHolder_lambda_f385ba4e_operator_call

// @f4 0x14081ec60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_IAnimationGraphManagerHolder_lambda_f385ba4e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool IAnimationGraphManagerHolder_lambda_f385ba4e_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_IAnimationGraphManagerHolder_lambda_f385ba4e_helper_func_cdecl

// @f4 0x14081eef0  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_NiPoint3 {
// The thread's memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Takes the lock for the current thread (re-entrant).
void BSSpinLock_Lock(BSSpinLock* lock, const char* owner);

// What each element is tested against, and whether any element passed.
struct ElementQuery {
    void* unk00;   // 00
    Point3 point;  // 08
    bool found;    // 14
};

struct Element;
// Tests one element against the query at the point.
bool BShkbAnimationGraph_SetVariableImpl_NiPoint3(Element* element, ElementQuery* query, Point3* point);

class BShkbAnimationGraph;
struct BSAnimationGraphManager {
    void* unk00;       // 00
    void* unk08;       // 08
    void* spBoundChannelA_pBuffer;       // 10
    void* unk18;       // 18
    void* unk20;       // 20
    void* spBumpedChannelA_pBuffer;       // 28
    void* unk30;       // 30
    void* unk38;       // 38
    uint32_t elementCapacity;  // 40: the top bit is set while the elements are stored inline
    union {
        Element** heapElements;
        Element* localElements[1];
    } elementStorage;          // 48
    uint32_t spGraphA_iSize;     // 50
    uint32_t unk54;            // 54
    void* spSubManagersA_pBuffer;       // 58
    void* unk60;       // 60
    void* unk68;       // 68
    void* EventQueueA_pBuffer;       // 70
    void* unk78;       // 78
    void* unk80;       // 80
    void* VariableCache_VariableCacheA_pBuffer;       // 88
    void* unk90;       // 90
    void* unk98;       // 98
    void* VariableCache_VariableQuickLookupA_pBuffer;       // A0
    void* unkA8;       // A8
    void* unkB0;       // B0
    void* VariableCache_rLock;       // B8
    BShkbAnimationGraph* VariableCache_spGraphToCacheFor;       // C0
    BSSpinLock elementLock;    // C8

    void BSAnimationGraphManager_ForEachAnimationGraph_NiPoint3(ElementQuery* query);
};

// The memory context saved on entry, put back on exit.
struct MemoryContextScope {
    uint32_t savedContext;
};

// The lock held for the whole walk, released on exit.
struct SpinLockScope {
    BSSpinLock* lock;
};

// Tests every element against the query under the owner's lock; query->found becomes true if any element passes.
void BSAnimationGraphManager::BSAnimationGraphManager_ForEachAnimationGraph_NiPoint3(ElementQuery* arFunctor)
{
    MemoryContextScope contextScope = { etMemContextS };
    etMemContextS = 0x73;
    SpinLockScope locker = { &elementLock };
    BSSpinLock_Lock(locker.lock, NULL);
    for (uint32_t i = 0; i < spGraphA_iSize; ++i) {
        Element** elements =
            (elementCapacity & 0x80000000) ? elementStorage.localElements : elementStorage.heapElements;
        Element* element = elements[i];
        if (element) {
            arFunctor->found = BShkbAnimationGraph_SetVariableImpl_NiPoint3(element, arFunctor, &arFunctor->point) || arFunctor->found;
        }
    }
    // Releases the lock: the last release clears the owner before dropping the count.
    BSSpinLock* lock = locker.lock;
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    etMemContextS = contextScope.savedContext;
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_NiPoint3

// @f4 0x14081f000  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_NiQuaternion {
extern unsigned tls_index;                     // _tls_index
extern "C" __declspec(thread) int etMemContextS;   // thread-local allocation tag

extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const void* id);  // BSSpinLock::Lock  // src: PDB 1.10.155
extern "C" char BShkbAnimationGraph_SetVariableImpl_NiQuaternion(void* graph, const void* name, const void* value); // BShkbAnimationGraph::SetVariableImpl  // src: PDB 1.10.155


struct SetGraphVariableFunctor {       // src: PDB 1.10.155
    BSFixedString VariableName;        // 0x00
    NiQuaternion Variable;             // 0x08
    bool bSuccessful;                  // 0x18
};

struct GraphArray {
    uint32_t flags;                    // 0x00
    uint32_t pad;                      // 0x04
    union {
        void** pExternal;              // 0x08
        void* internal[1];             // 0x08
    } buffer;
    uint32_t size;                     // 0x10
};

struct BSAnimationGraphManager {       // src: PDB 1.10.155
    uint8_t pad0[0x40];
    GraphArray spGraphA;               // 0x40
    uint8_t pad1[0x70];                // 0x58 .. 0xc8
    BSSpinLock slUpdateLock;           // 0xc8
    void ForEachAnimationGraph(SetGraphVariableFunctor* functor);
};

// Saves the thread-local allocation tag on entry.
struct TagGuard {
    int saved;
    TagGuard() : saved(etMemContextS) { etMemContextS = 0x73; }
};

// Holds the manager's update lock.
struct LockHolder {
    BSSpinLock* lock;
    LockHolder(BSAnimationGraphManager* manager) : lock(&manager->slUpdateLock) {}
};

// BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::SetGraphVariableFunctor<NiQuaternion> >  // src: PDB 1.10.155
void BSAnimationGraphManager::ForEachAnimationGraph(SetGraphVariableFunctor* arFunctor)
{
    TagGuard guard;
    LockHolder holder(this);
    BSSpinLock_Lock(holder.lock, nullptr);

    for (unsigned int i = 0; i < spGraphA.size; ++i)
    {
        void** buffer = &spGraphA.buffer.internal[0];
        if (!(spGraphA.flags & 0x80000000u))
            buffer = spGraphA.buffer.pExternal;

        void* graph = buffer[i];
        if (graph != nullptr)
        {
            arFunctor->bSuccessful = BShkbAnimationGraph_SetVariableImpl_NiQuaternion(graph, &arFunctor->VariableName, &arFunctor->Variable) || arFunctor->bSuccessful;
        }
    }

    if (holder.lock != nullptr)
    {
        long lockCount = (long)holder.lock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            holder.lock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&holder.lock->lockCount, last, lockCount);
            etMemContextS = guard.saved;
            return;
        }
        _InterlockedDecrement((long*)&holder.lock->lockCount);
    }

    etMemContextS = guard.saved;
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_NiQuaternion

// @f4 0x14081f110  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_bool {
extern unsigned tls_index;                     // _tls_index
extern "C" __declspec(thread) int etMemContextS;   // thread-local allocation tag

extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const void* id);  // BSSpinLock::Lock
extern "C" char BShkbAnimationGraph_SetVariableImpl_bool(void* graph, const void* name, bool value); // BShkbAnimationGraph::SetVariableImpl

namespace AnimationSystemUtils {

template <class T>
struct SetGraphVariableFunctor {       // src: PDB 1.10.155
    BSFixedString VariableName;        // 0x00
    T Variable;                        // 0x08
    bool bSuccessful;                  // 0x09
};

}

struct GraphArray {
    uint32_t flags;                    // 0x00
    uint32_t pad;                      // 0x04
    union {
        void** pExternal;              // 0x08
        void* internal[1];             // 0x08
    } buffer;
    uint32_t size;                     // 0x10
};

// Saves the thread-local allocation tag on entry.
struct TagGuard {
    int saved;
    TagGuard() : saved(etMemContextS) { etMemContextS = 0x73; }
};

// Holds the manager's update lock.
struct LockHolder {
    BSSpinLock* lock;
    LockHolder(BSSpinLock* p) : lock(p) {}
};

struct BSAnimationGraphManager {       // src: PDB 1.10.155
    uint8_t pad0[0x40];
    GraphArray spGraphA;               // 0x40
    uint8_t pad1[0x70];                // 0x58 .. 0xc8
    BSSpinLock slUpdateLock;           // 0xc8

    // BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::SetGraphVariableFunctor<bool> >  // src: PC_PDB_2019 0x14081f110
    template <class T>
    void ForEachAnimationGraph(AnimationSystemUtils::SetGraphVariableFunctor<T>& arFunctor)
    {
        TagGuard guard;
        LockHolder holder(&slUpdateLock);
        BSSpinLock_Lock(holder.lock, nullptr);

        for (unsigned int i = 0; i < spGraphA.size; ++i)
        {
            void** buffer = &spGraphA.buffer.internal[0];
            if (!(spGraphA.flags & 0x80000000u))
                buffer = spGraphA.buffer.pExternal;

            void* graph = buffer[i];
            if (graph != nullptr)
            {
                arFunctor.bSuccessful = BShkbAnimationGraph_SetVariableImpl_bool(graph, &arFunctor.VariableName, arFunctor.Variable) || arFunctor.bSuccessful;
            }
        }

        if (holder.lock != nullptr)
        {
            long lockCount = (long)holder.lock->lockCount;
            long last = lockCount - 1;
            if (last == 0)
            {
                holder.lock->owningThread = (unsigned)last;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&holder.lock->lockCount, last, lockCount);
                etMemContextS = guard.saved;
                return;
            }
            _InterlockedDecrement((long*)&holder.lock->lockCount);
        }

        etMemContextS = guard.saved;
    }
};

template void BSAnimationGraphManager::ForEachAnimationGraph<bool>(AnimationSystemUtils::SetGraphVariableFunctor<bool>& arFunctor);
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_bool

// @f4 0x14081f220  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_ResetVariableFunctor {
// src: PC_PDB_2019 0x14081f220
// BSAnimationGraphManager::ForEachAnimationGraph<ResetVariableFunctor> (Shared/Animation/IAnimationGraphManagerHolder.cpp):
// under the update lock and the animation memory context, re-initialises the variables of every behaviour graph and
// records whether all of them succeeded.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BShkbAnimationGraph;
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PC_PDB_2019 (IAnimationGraphManagerHolder; slot 8 re-initialises a graph's variables)
class IAnimationGraphManagerHolder
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual bool InitializeAnimationGraphVariables(const BSTSmartPointer<BShkbAnimationGraph>& arspGraph) const;
};

// src: PC_PDB_2019 (ResetVariableFunctor)
struct ResetVariableFunctor
{
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph>& arspGraph)
    {
        bSuccessful = rHolder.InitializeAnimationGraphVariables(arspGraph) && bSuccessful;
        return BSContainer::kContinue;
    }

    const IAnimationGraphManagerHolder& rHolder;   // 00
    bool bSuccessful;                              // 08

private:
    ResetVariableFunctor& operator=(const ResetVariableFunctor&);
};

// src: PC_PDB_2019 (BSAnimationGraphManager)
class BSAnimationGraphManager
{
public:
    // ForEachAnimationGraph<ResetVariableFunctor>
    void ForEachAnimationGraph(ResetVariableFunctor& arFunctor) throw();

    uint64_t vtable;                    // 00 BSTEventSink<BSAnimationGraphEvent>
    uint32_t refCount;                  // 08 BSIntrusiveRefCounted
    uint32_t pad0C;
    uint8_t spBoundChannelA[0x18];      // 10
    uint8_t spBumpedChannelA[0x18];     // 28
    uint32_t spGraphCapacity;           // 40 BSTSmallArray: high bit set = local storage
    uint32_t pad44;
    BSTSmartPointer<BShkbAnimationGraph>* spGraphData;   // 48 heap pointer, or the local element
    uint32_t spGraphSize;               // 50
    uint32_t pad54;
    uint8_t spSubManagersA[0x18];       // 58
    uint8_t EventQueueA[0x18];          // 70
    uint8_t VariableCache[0x40];        // 88
    BSSpinLock slUpdateLock;            // c8
    BSSpinLock slDependentManagerLock;  // d0
    uint32_t uiActiveGraph;             // d8
    uint32_t uiGenerateDepth;           // dc
};

void BSAnimationGraphManager::ForEachAnimationGraph(ResetVariableFunctor& arFunctor) throw()
{
    MemoryContextScope context(0x73);
    BSAutoLock<BSSpinLock> locker(slUpdateLock);
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; i < spGraphSize && result == BSContainer::kContinue; ++i)
    {
        BSTSmartPointer<BShkbAnimationGraph>* graphs = (spGraphCapacity & 0x80000000)
            ? reinterpret_cast<BSTSmartPointer<BShkbAnimationGraph>*>(&spGraphData) : spGraphData;
        result = arFunctor(graphs[i]);
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_ResetVariableFunctor

// @f4 0x14081f320  bsanimation/BSAnimationGraphManager.h:170
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_181c3e48 {
extern unsigned tls_index;                     // _tls_index
extern "C" __declspec(thread) int etMemContextS;   // thread-local allocation tag

extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const void* id);  // BSSpinLock::Lock  // src: PDB 1.10.155

class BShkbAnimationGraph;
struct BSAnimationGraphManager;
class BSAnimationGraphChannel;
template <class T> class BSTSmartPointer;
template <class T> class BSScrapArray;

// The animation-graph half of TESObjectREFR; slot 0x11 reads a graph variable as bool.  src: CommonLibF4 (TESObjectREFRs.h)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();                                                                       // 00
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& a_eventName);                                       // 01
    virtual void EventSuccessfullyProcessed();                                                                     // 02
    virtual void ModifyInitialAnimationStateImpl(const bool a_bModify);                                            // 03
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& a_animGraphMgr) const;     // 04
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager>& a_animGraphMgr);     // 05
    virtual bool PopulateGraphNodesToTarget(BSScrapArray<NiAVObject*>& a_nodesToAnimate) const;                    // 06
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph>& a_animGraph);                       // 07
    virtual bool InitializeAnimationGraphVariables(const BSTSmartPointer<BShkbAnimationGraph>& a_newGraph) const;  // 08
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph>& a_newGraph);                      // 09
    virtual void DoFailedToLoadGraph() const;                                                                      // 0A
    virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel>>& a_channels);      // 0B
    virtual void PostCreateAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& a_animGraphMgr);        // 0C
    virtual void PostChangeAnimationManager(const BSTSmartPointer<BSAnimationGraphManager>& a_newAnimGraphMgr,
        const BSTSmartPointer<BSAnimationGraphManager>& a_oldAnimGraphMgr);                                        // 0D
    virtual bool ShouldUpdateAnimation();                                                                          // 0E
    virtual unsigned int GetGraphVariableCacheSize() const;                                                        // 0F
    virtual bool GetGraphVariableImpl(unsigned int a_graphVarID, bool& a_out) const;                               // 11
    virtual bool GetGraphVariableImpl(unsigned int a_graphVarID, float& a_out) const;                              // 10
};

template <class T>
class BSTSmartPointer
{
public:
    T* pObject;  // 0x00
};

// The graphs of one manager, as a small array with one inline slot.  src: PDB 1.10.155
struct SpGraphArray
{
    uint32_t flags;                                                  // 0x00
    uint32_t pad;                                                    // 0x04
    union {
        void** pExternal;             // 0x08
        void* internal[1];            // 0x08
    } buffer;
    uint32_t size;                                                   // 0x10
    uint32_t pad2;                                                   // 0x14
};

struct BSAnimationGraphManager        // src: PDB 1.10.155
{
    uint8_t pad0[0x40];
    SpGraphArray spGraphA;           // 0x40
    uint8_t pad1[0x70];              // 0x58 .. 0xc8
    BSSpinLock slUpdateLock;         // 0xc8
};

// ForEachAnimationGraph's functor: captures the holder whose graphs are re-initialized.  src: PC_PDB_2019
struct SetAndReinitializeGraphManagerFunctor
{
    IAnimationGraphManagerHolder* holder;  // 0x00
};

// Saves the thread-local allocation tag on entry.
struct TagGuard
{
    int saved;
    TagGuard() : saved(etMemContextS) { etMemContextS = 0x73; }
};

// Holds the manager's update lock.
struct LockHolder
{
    BSSpinLock* lock;
    LockHolder(BSAnimationGraphManager* manager) : lock(&manager->slUpdateLock) {}
};

void BSAnimationGraphManager_ForEachAnimationGraph_lambda_181c3e48(BSAnimationGraphManager* self, const SetAndReinitializeGraphManagerFunctor* arFunctorC)
{
    TagGuard guard;
    LockHolder holder(self);
    BSSpinLock_Lock(holder.lock, nullptr);

    for (unsigned int i = 0; i < self->spGraphA.size; ++i)
    {
        BSTSmartPointer<BShkbAnimationGraph>* graphs =
            (BSTSmartPointer<BShkbAnimationGraph>*)self->spGraphA.buffer.internal;
        if (!(self->spGraphA.flags & 0x80000000u))
            graphs = (BSTSmartPointer<BShkbAnimationGraph>*)self->spGraphA.buffer.pExternal;

        IAnimationGraphManagerHolder* graphHolder = arFunctorC->holder;
        graphHolder->InitializeAnimationGraphVariables(graphs[i]);
        graphHolder->SetupAnimEventSinks(graphs[i]);
    }

    if (holder.lock != nullptr)
    {
        long lockCount = (long)holder.lock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            holder.lock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&holder.lock->lockCount, last, lockCount);
            etMemContextS = guard.saved;
            return;
        }
        _InterlockedDecrement((long*)&holder.lock->lockCount);
    }

    etMemContextS = guard.saved;
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_181c3e48

// @f4 0x14081f440  shared/animation/IAnimationGraphManagerHolder.cpp:641
namespace ns_IAnimationGraphManagerHolder_GetGraphVariableHelper_int {
// src: reasoned name from the shape (a reference-counted engine object whose release is
// inlined; slot 0 of its vtable frees the object when the count reaches zero).

class NiRefObject
{
public:
    virtual void Delete(int flags); // 0x00

    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            Delete(1);
    }

private:
    long m_uiRefCount; // 0x08
};

struct VisitArgs
{
    void* target;  // 0x00
    void* data;    // 0x08
    bool result;   // 0x10
};

void BSAnimationGraphManager_VisitActiveGraph_GetGraphVariableFunctor_int(void* object, VisitArgs* args);

class IAnimationGraphManagerHolder
{
public:
    virtual void Unk_00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool Get(NiRefObject** out);
};

bool IAnimationGraphManagerHolder_GetGraphVariableHelper_int(IAnimationGraphManagerHolder* self, void* arVariable, void* arOut)
{
    bool result = false;
    NiRefObject* object = 0;
    if (self->Get(&object))
    {
        VisitArgs getVariableFunctor = { arVariable, arOut, false };
        BSAnimationGraphManager_VisitActiveGraph_GetGraphVariableFunctor_int(object, &getVariableFunctor);
        result = getVariableFunctor.result;
    }
    if (object)
        object->DecRefCount();
    return result;
}
}   // namespace ns_IAnimationGraphManagerHolder_GetGraphVariableHelper_int

// @f4 0x14081f4c0  shared/animation/IAnimationGraphManagerHolder.cpp:641
namespace ns_IAnimationGraphManagerHolder_GetGraphVariableHelper_float {
// Forward declarations

struct IAnimationGraphManagerHolder
{
    void* _vftable;
};

struct BSAnimationGraphManager
{
    void* _vftable;
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    BSAnimationGraphManager* pPtr;
};

struct GetGraphVariableFunctor_float
{
    const BSFixedString* rVariableName;
    float* rVariable;
    char bSuccessful;
};

// VisitActiveGraph<GetGraphVariableFunctor<float>> // src: PDB 1.10.155
void BSAnimationGraphManager_VisitActiveGraph_GetGraphVariableFunctor_float(BSAnimationGraphManager* pManager, GetGraphVariableFunctor_float* pFunctor);

// IAnimationGraphManagerHolder::GetGraphVariableHelper<float> // src: PDB 1.10.155
char __fastcall IAnimationGraphManagerHolder_GetGraphVariableHelper_float(
    IAnimationGraphManagerHolder* thisPtr,
    const BSFixedString* arVariable,
    float* arOut)
{
    void** vftable = (void**)thisPtr->_vftable;
    char bSuccessful = 0;
    BSTSmartPointerIntrusiveRefCount spmanager;
    spmanager.pPtr = nullptr;

    if (((char(*)(IAnimationGraphManagerHolder*, BSTSmartPointerIntrusiveRefCount*))vftable[0x20 / 8])(thisPtr, &spmanager))
    {
        GetGraphVariableFunctor_float getVariableFunctor;
        getVariableFunctor.rVariableName = arVariable;
        getVariableFunctor.rVariable = arOut;
        getVariableFunctor.bSuccessful = 0;
        BSAnimationGraphManager_VisitActiveGraph_GetGraphVariableFunctor_float(spmanager.pPtr, &getVariableFunctor);
        bSuccessful = getVariableFunctor.bSuccessful;
    }

    BSAnimationGraphManager* pPtr = spmanager.pPtr;
    if (pPtr != nullptr && _InterlockedDecrement(&pPtr->refCount) == 0)
    {
        void** pVtbl = (void**)pPtr->_vftable;
        ((void(*)(BSAnimationGraphManager*, int))pVtbl[0])(pPtr, 1);
    }

    return bSuccessful;
}
}   // namespace ns_IAnimationGraphManagerHolder_GetGraphVariableHelper_float

// @f4 0x14081f540  shared/animation/IAnimationGraphManagerHolder.cpp:641
namespace ns_IAnimationGraphManagerHolder_GetGraphVariableHelper_NiPoint3 {
// src: reasoned name from the shape (a reference-counted engine object whose release is
// inlined; slot 0 of its vtable frees the object when the count reaches zero).

class NiRefObject
{
public:
    virtual void Delete(int flags); // 0x00

    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            Delete(1);
    }

private:
    long m_uiRefCount; // 0x08
};

struct VisitArgs
{
    void* target;  // 0x00
    void* data;    // 0x08
    bool result;   // 0x10
};

void BSAnimationGraphManager_VisitActiveGraph_GetGraphVariableFunctor(void* object, VisitArgs* args);

class IAnimationGraphManagerHolder
{
public:
    virtual void Unk_00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool Get(NiRefObject** out);
};

bool IAnimationGraphManagerHolder_GetGraphVariableHelper_NiPoint3(IAnimationGraphManagerHolder* self, void* arVariable, void* arOut)
{
    bool result = false;
    NiRefObject* object = 0;
    if (self->Get(&object))
    {
        VisitArgs getVariableFunctor = { arVariable, arOut, false };
        BSAnimationGraphManager_VisitActiveGraph_GetGraphVariableFunctor(object, &getVariableFunctor);
        result = getVariableFunctor.result;
    }
    if (object)
        object->DecRefCount();
    return result;
}
}   // namespace ns_IAnimationGraphManagerHolder_GetGraphVariableHelper_NiPoint3

// @f4 0x14081f5c0  shared/animation/IAnimationGraphManagerHolder.cpp:641
namespace ns_IAnimationGraphManagerHolder_GetGraphVariableHelper_bool {
// src: reasoned name from the shape (a reference-counted engine object whose release is
// inlined; slot 0 of its vtable frees the object when the count reaches zero).

class NiRefObject
{
public:
    virtual void Delete(int flags); // 0x00

    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            Delete(1);
    }

private:
    long m_uiRefCount; // 0x08
};

struct VisitArgs
{
    void* target;  // 0x00
    void* data;    // 0x08
    bool result;   // 0x10
};

void BSAnimationGraphManager_VisitActiveGraph_GetGraphVariableFunctor_bool(void* object, VisitArgs* args);

class IAnimationGraphManagerHolder
{
public:
    virtual void Unk_00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool Get(NiRefObject** out);
};

bool IAnimationGraphManagerHolder_GetGraphVariableHelper_bool(IAnimationGraphManagerHolder* self, void* arVariable, void* arOut)
{
    bool result = false;
    NiRefObject* object = 0;
    if (self->Get(&object))
    {
        VisitArgs getVariableFunctor = { arVariable, arOut, false };
        BSAnimationGraphManager_VisitActiveGraph_GetGraphVariableFunctor_bool(object, &getVariableFunctor);
        result = getVariableFunctor.result;
    }
    if (object)
        object->DecRefCount();
    return result;
}
}   // namespace ns_IAnimationGraphManagerHolder_GetGraphVariableHelper_bool

// @f4 0x14081f720  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_f09aa8c3 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void*, void*, uint32_t);
}
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

struct Element {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item {
    char pad[0xc];
    uint32_t state;
};

uint32_t BSQueuedResourceCollection_ProcessBusyHandles_lambda_f09aa8c3(Group* self, uint32_t* aFunctor)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element* d1 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d2 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, item2, *aFunctor);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d3 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element* d4 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_f09aa8c3

// @f4 0x14081f840  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_f385ba4e {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

struct Slot {
    RefTarget* target;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t next;
    uint32_t field_14;
};

struct SlotArray {
    uint32_t capacity;
    Slot* heapSlots;

    Slot* at(uint32_t index)
    {
        Slot* base = (capacity & 0x80000000) ? reinterpret_cast<Slot*>(&heapSlots) : heapSlots;
        return base + index;
    }
};

struct SlotTable {
    uint8_t field_00[0x78];
    int32_t count;
    uint8_t field_7c[0xc];
    SlotArray slots;
    uint8_t field_98[0x30];
    uint32_t firstUsed;
};

extern char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* owner, RefTarget* target);

// Releases every used slot of the table in chain order and returns the remaining count.
int BSQueuedResourceCollection_ProcessBusyHandles_lambda_f385ba4e(SlotTable* table)
{
    uint32_t& head = table->firstUsed;
    uint32_t index = head;
    if (index != 0xffffffff) {
        do {
            RefTarget* first = table->slots.at(index)->target;
            if (first) {
                uint32_t firstKind = first->flags & 0x70000000;
                if (firstKind == 0x10000000 || firstKind == 0x20000000) {
                    RefTarget* target = table->slots.at(index)->target;
                    char* owner = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
                    uint32_t kind = target->flags & 0x70000000;
                    if (kind == 0x10000000 || kind == 0x20000000) {
                        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(owner + 0x100, target);
                        target->flags;
                    }
                }
            }
            index = table->slots.at(index)->next;
            head = index;
            --table->count;
        } while (index != 0xffffffff);
    }
    return table->count;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_f385ba4e

// @f4 0x14081f940  shared/animation/IAnimationGraphManagerHolder.cpp:657
namespace ns_IAnimationGraphManagerHolder_SetGraphVariableHelper_int {
struct BSAnimationGraphManager
{
    virtual ~BSAnimationGraphManager();
    long uiRefCount;
};

struct StoreHandle
{
    BSAnimationGraphManager* store;

    StoreHandle() : store(0) {}

    void Release()
    {
        BSAnimationGraphManager* object = store;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
        {
            delete object;
        }
    }
};

struct NameLookup
{
    const void* name;
    uint32_t key;
    bool found;
};

void BSFixedString_ctor_2(const void** name, const char* text);
void BSFixedString_dtor(const void** name);
void BSAnimationGraphManager_ForEachAnimationGraph_int(BSAnimationGraphManager* store, NameLookup* lookup);

struct IAnimationGraphManagerHolder
{
    virtual ~IAnimationGraphManagerHolder();
    virtual void Read();
    virtual void Write();
    virtual void Flush();
    virtual bool GetStore(StoreHandle& handle);

    bool IAnimationGraphManagerHolder_SetGraphVariableHelper_int(const char* name, const uint32_t& key);
};

bool IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_SetGraphVariableHelper_int(const char* arVariable, const uint32_t& arValue)
{
    bool found = false;
    StoreHandle spmanager;
    if (GetStore(spmanager))
    {
        NameLookup setFunctor;
        BSFixedString_ctor_2(&setFunctor.name, arVariable);
        setFunctor.key = arValue;
        setFunctor.found = true;
        BSAnimationGraphManager_ForEachAnimationGraph_int(spmanager.store, &setFunctor);
        found = setFunctor.found;
        BSFixedString_dtor(&setFunctor.name);
    }
    spmanager.Release();
    return found;
}
}   // namespace ns_IAnimationGraphManagerHolder_SetGraphVariableHelper_int

// @f4 0x14081fc90  bsanimation/BSAnimationGraphManager.h:183
namespace ns_BSAnimationGraphManager_VisitActiveGraph_GetGraphVariableFunctor_int {
struct SceneObject;
struct ObjectQuery;

struct QueryState
{
    ObjectQuery* query;
    void* arguments;
    bool found;
};

struct BSSpinLock
{
    uint32_t OwningThread;
    volatile long depth;
};

struct ObjectArray
{
    uint32_t capacity;
    union
    {
        SceneObject** heap;
        SceneObject* local[1];
    } storage;
    uint32_t size;

    SceneObject* Get(uint32_t index) const
    {
        if (index >= size)
            return 0;
        SceneObject* const* entries = capacity & 0x80000000 ? storage.local : storage.heap;
        return entries[index];
    }
};

struct BSAnimationGraphManager
{
    uint8_t sceneHeader[0x40];
    ObjectArray spGraphA;
    uint8_t sceneState[0x70];
    BSSpinLock slUpdateLock;
    uint64_t slDependentManagerLock;
    uint32_t uiActiveGraph;
};

extern __declspec(thread) int32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);
bool BShkbAnimationGraph_GetVariableImpl_int(SceneObject* object, ObjectQuery* query, void* arguments);

struct AllocationScope
{
    int32_t previous;

    void Enter(int32_t next)
    {
        previous = etMemContextS;
        etMemContextS = next;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

struct QueryLockScope
{
    BSSpinLock* lock;

    void Enter(BSSpinLock* target)
    {
        lock = target;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            long depth = lock->depth;
            long remaining = depth - 1;
            if (remaining == 0)
            {
                lock->OwningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->depth, remaining, depth);
            }
            else
                _InterlockedDecrement(&lock->depth);
        }
    }
};

void BSAnimationGraphManager_VisitActiveGraph_GetGraphVariableFunctor_int(BSAnimationGraphManager* scene, QueryState* arFunctorC)
{
    AllocationScope allocation;
    allocation.Enter(0x73);
    QueryLockScope scope;
    scope.Enter(&scene->slUpdateLock);
    SceneObject* object = scene->spGraphA.Get(scene->uiActiveGraph);
    if (object)
        arFunctorC->found = BShkbAnimationGraph_GetVariableImpl_int(object, arFunctorC->query, arFunctorC->arguments);
    scope.Leave();
    allocation.Leave();
}
}   // namespace ns_BSAnimationGraphManager_VisitActiveGraph_GetGraphVariableFunctor_int

// @f4 0x1408200a0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_NiAVObject_ctor_uint {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSScrapArray_NiAVObject_ctor_uint(ScrapArray8* array, uint32_t auiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, auiReserveSize, 8);
    return array;
}
}   // namespace ns_BSScrapArray_NiAVObject_ctor_uint

// @f4 0x140820110  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_ctor_BSAnimationGraphChannel {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSScrapArray_ctor_BSAnimationGraphChannel(ScrapArray8* array, uint32_t auiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, auiReserveSize, 8);
    return array;
}
}   // namespace ns_BSScrapArray_ctor_BSAnimationGraphChannel

// @f4 0x140820180  bscore/BSTArray.inl:56
namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_ctor_uint {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSTArray_NiAVObject_BSScrapArrayAllocator_ctor_uint(ScrapArray8* array, uint32_t aiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, aiReserveSize, 8);
    return array;
}
}   // namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_ctor_uint

// @f4 0x1408201f0  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSTArray_ctor_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(ScrapArray8* array, uint32_t aiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, aiReserveSize, 8);
    return array;
}
}   // namespace ns_BSTArray_ctor_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator

// @f4 0x140820260  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BShkbAnimationGraph(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BShkbAnimationGraph

// @f4 0x140820330  shared/animation/AnimationSystemUtils.h:208
namespace ns_AnimationSystemUtils_SetGraphVariableFunctor_int_ctor {
// src: reasoned name. A named value: the name part, then an optional 32-bit value (+0x8, flag +0xc).
struct NamedOptionalValue_8 {
    char name[0x8];   // 00
    uint32_t value;    // 8
    bool present;      // c
};

void BSFixedString_ctor_2(void* name, const void* source);  // builds the name part

// src: reasoned name (a constructor, written out). Builds the name and takes the value; returns the object.
NamedOptionalValue_8* AnimationSystemUtils_SetGraphVariableFunctor_int_ctor(NamedOptionalValue_8* object, const void* arVariableName, const uint32_t* arVariable)
{
    BSFixedString_ctor_2(object->name, arVariableName);
    uint32_t taken = *arVariable;
    object->present = true;
    object->value = taken;
    return object;
}
}   // namespace ns_AnimationSystemUtils_SetGraphVariableFunctor_int_ctor

// @f4 0x140820360  shared/animation/AnimationSystemUtils.h:208
namespace ns_AnimationSystemUtils_SetGraphVariableFunctor_float_ctor {
// src: reasoned name. A named value: the name part, then an optional 32-bit value (+0x8, flag +0xc).
struct NamedOptionalValue_8 {
    char name[0x8];   // 00
    uint32_t value;    // 8
    bool present;      // c
};

void BSFixedString_ctor_2(void* name, const void* source);  // builds the name part

// src: reasoned name (a constructor, written out). Builds the name and takes the value; returns the object.
NamedOptionalValue_8* AnimationSystemUtils_SetGraphVariableFunctor_float_ctor(NamedOptionalValue_8* object, const void* arVariableName, const uint32_t* arVariable)
{
    BSFixedString_ctor_2(object->name, arVariableName);
    uint32_t taken = *arVariable;
    object->present = true;
    object->value = taken;
    return object;
}
}   // namespace ns_AnimationSystemUtils_SetGraphVariableFunctor_float_ctor

// @f4 0x140820390  shared/animation/AnimationSystemUtils.h:208
namespace ns_AnimationSystemUtils_SetGraphVariableFunctor_NiPoint3_ctor {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);


struct Result {
    BSFixedString str;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint8_t unk14;
};

extern "C" Result* AnimationSystemUtils_SetGraphVariableFunctor_NiPoint3_ctor(Result* self, const void* arVariableName, const uint32_t* arVariable)
{
    BSFixedString_ctor_2(&self->str, arVariableName);
    self->unk08 = arVariable[0];
    self->unk0c = arVariable[1];
    self->unk10 = arVariable[2];
    self->unk14 = 1;
    return self;
}
}   // namespace ns_AnimationSystemUtils_SetGraphVariableFunctor_NiPoint3_ctor

// @f4 0x1408203d0  shared/animation/AnimationSystemUtils.h:208
namespace ns_AnimationSystemUtils_SetGraphVariableFunctor_NiQuaternion_ctor {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct AnimationSystemUtils_SetGraphVariableFunctor_NiQuaternion_ctor_Struct {
    BSFixedString name;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" AnimationSystemUtils_SetGraphVariableFunctor_NiQuaternion_ctor_Struct* AnimationSystemUtils_SetGraphVariableFunctor_NiQuaternion_ctor(AnimationSystemUtils_SetGraphVariableFunctor_NiQuaternion_ctor_Struct* self, const BSFixedString* arVariableName, const uint32_t* arVariable)
{
    BSFixedString_ctor_2(&self->name, arVariableName);
    self->unk08 = arVariable[0];
    self->unk0c = arVariable[1];
    self->unk10 = arVariable[2];
    self->unk14 = arVariable[3];
    self->unk18 = 1;
    return self;
}
}   // namespace ns_AnimationSystemUtils_SetGraphVariableFunctor_NiQuaternion_ctor

// @f4 0x140820410  shared/animation/AnimationSystemUtils.h:208
namespace ns_AnimationSystemUtils_SetGraphVariableFunctor_bool_ctor {
// src: reasoned name. A name followed by an optional byte (+8, flag +9).
struct NamedOptionalByte {
    void* name;    // 00
    uint8_t value; // 08
    bool present;  // 09
};

void BSFixedString_ctor_2(void* name, const void* source);  // builds the name

// src: reasoned name (a constructor, written out). Builds the name and takes the byte; returns the object.
NamedOptionalByte* AnimationSystemUtils_SetGraphVariableFunctor_bool_ctor(NamedOptionalByte* object, const void* arVariableName, const uint8_t* arVariable)
{
    BSFixedString_ctor_2(&object->name, arVariableName);
    uint8_t taken = *arVariable;
    object->present = true;
    object->value = taken;
    return object;
}
}   // namespace ns_AnimationSystemUtils_SetGraphVariableFunctor_bool_ctor

// @f4 0x140820490  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator {
// A refcounted object: vtable at +0, refcount at +8.
struct BSAnimationGraphChannel {
    virtual void Release(int flags);
    long uiRefCount;
};

// The owning structure: an 8-byte lock, then the heap allocator block, then the element count.
struct BSTRefArray {
    BSSpinLock lock;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern void BSScrapArrayAllocator_Deallocate(BSTRefArray* array);
extern void* BSTArrayBase_dtor(void* sizeField);

void* BSTArray_dtor_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(BSTRefArray* self)
{
    BSAnimationGraphChannel** data = static_cast<BSAnimationGraphChannel**>(self->allocator.data);
    if (data) {
        unsigned int count = self->base.size;
        if (count != 0) {
            BSAnimationGraphChannel** it = data;
            size_t n = count;
            do {
                BSAnimationGraphChannel* object = *it;
                if (object && _InterlockedDecrement(&object->uiRefCount) == 0) {
                    object->Release(1);
                }
                ++it;
            } while (--n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        self->base.size = 0;
    }
    return BSTArrayBase_dtor(&self->base.size);
}
}   // namespace ns_BSTArray_dtor_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator

// @f4 0x140820500  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct BShkbAnimationGraph {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct Item {
    BShkbAnimationGraph* ptr;

    ~Item() {
        BShkbAnimationGraph* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Releases queued reference-counted object pointers and frees active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BShkbAnimationGraph

// @f4 0x1408206d0  shared/animation/IAnimationGraphManagerHolder.cpp:623
namespace ns_GetGraphVariableFunctor_int_operator_call {
class TestedObject;

// src: reasoned name. A functor holding two arguments and the last answer.
struct TestWithArgsFunctor {
    void* first;   // 00
    void* second;  // 08
    bool result;   // 10
};

bool BShkbAnimationGraph_GetVariableImpl_int(TestedObject* object, void* first, void* second);  // the test

// src: reasoned name (one instance of a functor template). Tests the object with the stored arguments when there
// is one and keeps the answer.
void GetGraphVariableFunctor_int_operator_call(TestWithArgsFunctor* functor, TestedObject** aspGraph)
{
    if (*aspGraph) {
        functor->result = BShkbAnimationGraph_GetVariableImpl_int(*aspGraph, functor->first, functor->second);
    }
}
}   // namespace ns_GetGraphVariableFunctor_int_operator_call

// @f4 0x140820700  shared/animation/IAnimationGraphManagerHolder.cpp:623
namespace ns_GetGraphVariableFunctor_float_operator_call {
class TestedObject;

// src: reasoned name. A functor holding two arguments and the last answer.
struct TestWithArgsFunctor {
    void* first;   // 00
    void* second;  // 08
    bool result;   // 10
};

bool BShkbAnimationGraph_GetVariableImpl_float(TestedObject* object, void* first, void* second);  // the test

// src: reasoned name (one instance of a functor template). Tests the object with the stored arguments when there
// is one and keeps the answer.
void GetGraphVariableFunctor_float_operator_call(TestWithArgsFunctor* functor, TestedObject** aspGraph)
{
    if (*aspGraph) {
        functor->result = BShkbAnimationGraph_GetVariableImpl_float(*aspGraph, functor->first, functor->second);
    }
}
}   // namespace ns_GetGraphVariableFunctor_float_operator_call

// @f4 0x140820730  shared/animation/IAnimationGraphManagerHolder.cpp:623
namespace ns_GetGraphVariableFunctor_NiPoint3_operator_call {
class TestedObject;

// src: reasoned name. A functor holding two arguments and the last answer.
struct TestWithArgsFunctor {
    void* first;   // 00
    void* second;  // 08
    bool result;   // 10
};

bool BShkbAnimationGraph_GetVariableImpl_NiPoint3(TestedObject* object, void* first, void* second);  // the test

// src: reasoned name (one instance of a functor template). Tests the object with the stored arguments when there
// is one and keeps the answer.
void GetGraphVariableFunctor_NiPoint3_operator_call(TestWithArgsFunctor* functor, TestedObject** aspGraph)
{
    if (*aspGraph) {
        functor->result = BShkbAnimationGraph_GetVariableImpl_NiPoint3(*aspGraph, functor->first, functor->second);
    }
}
}   // namespace ns_GetGraphVariableFunctor_NiPoint3_operator_call

// @f4 0x140820760  shared/animation/IAnimationGraphManagerHolder.cpp:623
namespace ns_GetGraphVariableFunctor_bool_operator_call {
class TestedObject;

// src: reasoned name. A functor holding two arguments and the last answer.
struct TestWithArgsFunctor {
    void* first;   // 00
    void* second;  // 08
    bool result;   // 10
};

bool BShkbAnimationGraph_GetVariableImpl_bool(TestedObject* object, void* first, void* second);  // the test

// src: reasoned name (one instance of a functor template). Tests the object with the stored arguments when there
// is one and keeps the answer.
void GetGraphVariableFunctor_bool_operator_call(TestWithArgsFunctor* functor, TestedObject** aspGraph)
{
    if (*aspGraph) {
        functor->result = BShkbAnimationGraph_GetVariableImpl_bool(*aspGraph, functor->first, functor->second);
    }
}
}   // namespace ns_GetGraphVariableFunctor_bool_operator_call

// @f4 0x140820790  shared/animation/AnimationSystemUtils.h:211
struct Source;
struct Check;

bool BShkbAnimationGraph_SetVariableImpl_int(Source* source, Check* check, uint32_t value); // tests the source

struct Check
{
    uint32_t AnimationSystemUtils_SetGraphVariableFunctor_int_operator_call(Source* const* source);

    uint64_t unk00;
    uint32_t value;  // 0x08
    bool     passed; // 0x0C
};

// Records whether any source passed so far; always returns 1.
uint32_t Check::AnimationSystemUtils_SetGraphVariableFunctor_int_operator_call(Source* const* source)
{
    if (*source)
    {
        passed = BShkbAnimationGraph_SetVariableImpl_int(*source, this, value) || passed;
    }
    return 1;
}

// @f4 0x1408207e0  shared/animation/AnimationSystemUtils.h:211
namespace ns_AnimationSystemUtils_SetGraphVariableFunctor_float_operator_call {
struct Target;
struct TargetCheck;
bool BShkbAnimationGraph_SetVariableImpl_float(Target* target, TargetCheck* check, float range);

struct TargetCheck {
    uint32_t AnimationSystemUtils_SetGraphVariableFunctor_float_operator_call(Target** target);

    uint64_t unk00;
    float range;
    bool found;
};

// Updates the found flag for the target; always continues.
uint32_t TargetCheck::AnimationSystemUtils_SetGraphVariableFunctor_float_operator_call(Target** aspGraph) {
    Target* current = *aspGraph;
    if (current) {
        found = BShkbAnimationGraph_SetVariableImpl_float(current, this, range) || found;
    }
    return BSContainer::Continue;
}
}   // namespace ns_AnimationSystemUtils_SetGraphVariableFunctor_float_operator_call

// @f4 0x140820830  shared/animation/AnimationSystemUtils.h:211
namespace ns_AnimationSystemUtils_SetGraphVariableFunctor_NiPoint3_operator_call {
class TestedElement;

// src: reasoned name. A visitor: what the test fills at +8 and whether any element passed, at +0x14.
struct AccumulatingVisitor {
    void* unk00;      // 00
    char result[0xc]; // 08
    bool any;         // 14
};

bool BShkbAnimationGraph_SetVariableImpl_NiPoint3(TestedElement* element, AccumulatingVisitor* visitor, void* result);  // the test

// src: reasoned name (one instance of a visitor template). Runs the test on every element and remembers whether any
// passed; always asks for the next one.
uint32_t AnimationSystemUtils_SetGraphVariableFunctor_NiPoint3_operator_call(AccumulatingVisitor* visitor, TestedElement** aspGraph)
{
    if (*aspGraph) {
        visitor->any = BShkbAnimationGraph_SetVariableImpl_NiPoint3(*aspGraph, visitor, visitor->result) || visitor->any;
    }
    return BSContainer::Continue;
}
}   // namespace ns_AnimationSystemUtils_SetGraphVariableFunctor_NiPoint3_operator_call

// @f4 0x140820880  shared/animation/AnimationSystemUtils.h:211
namespace ns_AnimationSystemUtils_SetGraphVariableFunctor_NiQuaternion_operator_call {
extern "C" bool BShkbAnimationGraph_SetVariableImpl_NiQuaternion(void* a1, void* a2, void* a3);

struct WorkItem
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    bool flag18;
};

int AnimationSystemUtils_SetGraphVariableFunctor_NiQuaternion_operator_call(WorkItem* item, void** aspGraph)
{
    if (*aspGraph)
        item->flag18 = BShkbAnimationGraph_SetVariableImpl_NiQuaternion(*aspGraph, item, &item->unk08) || item->flag18;
    return BSContainer::Continue;
}
}   // namespace ns_AnimationSystemUtils_SetGraphVariableFunctor_NiQuaternion_operator_call

// @f4 0x1408208d0  shared/animation/AnimationSystemUtils.h:211
namespace ns_AnimationSystemUtils_SetGraphVariableFunctor_bool_operator_call {
struct AnimationGraph;

bool BShkbAnimationGraph_SetVariableImpl_bool(AnimationGraph* graph, const FixedString& eventName, bool immediate);

struct AnimationEventVisitor
{
    FixedString eventName;
    bool immediate;
    bool handled;

    uint32_t AnimationSystemUtils_SetGraphVariableFunctor_bool_operator_call(AnimationGraph* const& graph);
};

uint32_t AnimationEventVisitor::AnimationSystemUtils_SetGraphVariableFunctor_bool_operator_call(AnimationGraph* const& aspGraph)
{
    if (aspGraph)
        handled = BShkbAnimationGraph_SetVariableImpl_bool(aspGraph, eventName, immediate) || handled;
    return BSContainer::Continue;
}
}   // namespace ns_AnimationSystemUtils_SetGraphVariableFunctor_bool_operator_call

// @f4 0x140820920  shared/animation/IAnimationGraphManagerHolder.cpp:471
// src: reasoned name. An object asked a yes/no question (vtable slot 8).
class AskedObject {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual bool Ask();  // 40
};

// src: reasoned name. A visitor: the object asked and a running "all" answer.
struct AllAnswersVisitor {
    AskedObject* object;  // 00
    bool all;             // 08
};

// src: reasoned name (one instance of a visitor template). Keeps the answer true only while the object says yes;
// always asks for the next one.
uint32_t ResetVariableFunctor_operator_call(AllAnswersVisitor* visitor)
{
    visitor->all = visitor->object->Ask() && visitor->all;
    return 1;
}

// @f4 0x140820970
namespace ns_BSTSmartPointer_scalar_deleting_dtor_BSAnimationGraphChannel {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class BSAnimationGraphChannel {
public:
    virtual ~BSAnimationGraphChannel();

    long uiRefCount;  // 08
};

// src: modding community (BSTSmartPointer with the intrusive reference count: one counted reference)
struct IntrusiveCountedPointer {
    BSAnimationGraphChannel* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one intrusively counted
// reference, written out). Drops the reference, deleting the object when it was the last, and returns the holder's
// memory to the engine heap when bit 0 of flags is set.
IntrusiveCountedPointer* BSTSmartPointer_scalar_deleting_dtor_BSAnimationGraphChannel(IntrusiveCountedPointer* holder, uint32_t flags)
{
    BSAnimationGraphChannel* object = holder->object;
    if (object && _InterlockedDecrement(&object->uiRefCount) == 0) {
        delete object;
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_BSAnimationGraphChannel

// @f4 0x1408209e0
namespace ns_BSTSmartPointer_scalar_deleting_dtor_BShkbAnimationGraph {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class BShkbAnimationGraph {
public:
    virtual ~BShkbAnimationGraph();

    long uiRefCount;  // 08
};

// src: modding community (BSTSmartPointer with the intrusive reference count: one counted reference)
struct IntrusiveCountedPointer {
    BShkbAnimationGraph* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one intrusively counted
// reference, written out). Drops the reference, deleting the object when it was the last, and returns the holder's
// memory to the engine heap when bit 0 of flags is set.
IntrusiveCountedPointer* BSTSmartPointer_scalar_deleting_dtor_BShkbAnimationGraph(IntrusiveCountedPointer* holder, uint32_t flags)
{
    BShkbAnimationGraph* object = holder->object;
    if (object && _InterlockedDecrement(&object->uiRefCount) == 0) {
        delete object;
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_BShkbAnimationGraph

// @f4 0x140820a50
namespace ns_IAnimationGraphManagerHolder_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IAnimationGraphManagerHolder_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IAnimationGraphManagerHolder_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IAnimationGraphManagerHolder_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_IAnimationGraphManagerHolder_scalar_deleting_dtor

// @f4 0x140820aa0
namespace ns_IAnimationGraphManagerLoadingTask_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* m60; // +0x60
    uint8_t pad68[0x3b0];
    unsigned char m418; // +0x418
};

struct Object2
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IAnimationGraphManagerLoadingTask_vftable_QueuedFile[];
extern unsigned char IAnimationGraphManagerLoadingTask_vftable_BSResource[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BShkbHkxDB_QueuedHandles_dtor(void*, int, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* IAnimationGraphManagerLoadingTask_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = IAnimationGraphManagerLoadingTask_vftable_QueuedFile;
    apArg1->m60 = IAnimationGraphManagerLoadingTask_vftable_BSResource;
    int cur = 1;
    void* cur2 = &apArg1->m418;
    do
    {
        Object2* sub = (Object2*)((uint8_t*)cur2 - 0x118);
        if (sub->m0 != 0)
        {
            sub->m0 = 0;
        }
        cur = cur - 1;
        cur2 = sub;
    } while ((cur) >= 0);
    BShkbHkxDB_QueuedHandles_dtor(apArg1, apArg2, cur);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_IAnimationGraphManagerLoadingTask_scalar_deleting_dtor

// @f4 0x140820b40  bscore/BSTArray.inl:602
namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_Add_IAnimationGraphManagerHolder {
// The allocator state of a scrap-heap array: the heap, the block and how many elements fit.
class BSScrapArrayAllocator
{
public:
    ScrapHeap* scratchHeap;       // 0x00
    PointerEntry* entries;   // 0x08
    uint32_t capacity;       // 0x10
};

// The array object: the allocator state followed by the element count.
struct PointerArray
{
    BSScrapArrayAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x18
};

// Appends a copy of `entry`, growing the array first when it is full, and returns its index.
uint32_t BSTArray_NiAVObject_BSScrapArrayAllocator_Add_IAnimationGraphManagerHolder(PointerArray* array, const PointerEntry& amValue)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(amValue));
    PointerEntry* slot = array->storage.entries + index;
    new (slot) PointerEntry(amValue);
    return index;
}
}   // namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_Add_IAnimationGraphManagerHolder

// @f4 0x140820ba0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_BShkbAnimationGraph_BSTSmartPointerIntrusiveRefCount {
char* BSTObjectArena_Reserve_BShkbAnimationGraph();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_Add_BShkbAnimationGraph_BSTSmartPointerIntrusiveRefCount(char* self, char* arElem)
{
    char* result1 = BSTObjectArena_Reserve_BShkbAnimationGraph();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arElem);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arElem);
        if (value3 != 0) {
            long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
        }
    }
    uint32_t value6 = *reinterpret_cast<uint32_t*>((self + 0x38));
    uint32_t value7 = value6 - 1;
    return value7;
}
}   // namespace ns_BSTObjectArena_Add_BShkbAnimationGraph_BSTSmartPointerIntrusiveRefCount

// @f4 0x140820be0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator {

// A reference-counted object deleted through its virtual destructor.
class BSAnimationGraphChannel {
public:
    virtual ~BSAnimationGraphChannel();

    volatile long refCount;
};

// A BSTArray of smart pointers on the scrap heap.
struct RefObjectScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSScrapArrayAllocator_Deallocate(RefObjectScrapArray* array);  // frees the allocator's block

// src: reasoned name (releases every item, optionally frees the block, and empties the array)
void BSTArray_Clear_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(RefObjectScrapArray* array, bool abFreeMemory)
{
    BSAnimationGraphChannel** entry = static_cast<BSAnimationGraphChannel**>(array->allocator.data);
    if (entry) {
        if (array->base.size) {
            uint64_t remaining = array->base.size;
            do {
                BSAnimationGraphChannel* object = *entry;
                if (object && _InterlockedDecrement(&object->refCount) == 0)
                    delete object;
                ++entry;
            } while (--remaining);
        }
        if (abFreeMemory)
            BSScrapArrayAllocator_Deallocate(array);
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator

// @f4 0x140820c60  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct BShkbAnimationGraph {
    virtual ~BShkbAnimationGraph();
    long uiRefCount;

    void DecRef() {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            delete this;
        }
    }
};

struct Item {
    BShkbAnimationGraph* ptr;

    ~Item() {
        BShkbAnimationGraph* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining smart-pointer items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph

// @f4 0x140820dc0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_BSTSmartPointerIntrusiveRefCount {
// src: reasoned name. A counted object (count at +8), deleted through its virtual destructor at zero.
class BShkbAnimationGraph {
public:
    virtual ~BShkbAnimationGraph();
    long uiRefCount;  // 08
};

// src: reasoned name. A stack of counted pointers kept in 0x100-byte blocks: the block at +8, the top at +0x30 and
// the count at +0x38.
struct CountedPointerStack0 {
    void* unk00;                  // 00
    char* block;                  // 08
    char unk10[0x20];
    BShkbAnimationGraph** top;  // 30
    uint32_t count;               // 38
};

void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_BSTSmartPointerIntrusiveRefCount(CountedPointerStack0* stack, bool flag);  // moves to the next block

// src: reasoned name (one instance of a pop template). Drops the top pointer's reference, steps past it (moving to
// the next block at the end of this one) and counts one entry less.
void BSTObjectArena_ClearFront_BShkbAnimationGraph_BSTSmartPointerIntrusiveRefCount(CountedPointerStack0* stack, bool abFreeMemory)
{
    BShkbAnimationGraph* object = *stack->top;
    if (object && _InterlockedDecrement(&object->uiRefCount) == 0) {
        delete object;
    }
    ++stack->top;
    if (reinterpret_cast<char*>(stack->top) >= stack->block + 0x100) {
        BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_BSTSmartPointerIntrusiveRefCount(stack, abFreeMemory);
    }
    --stack->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_BSTSmartPointerIntrusiveRefCount

// @f4 0x140820e20  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator {
// src: modding community (NiRefObject: virtual destructor, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08
};

// src: modding community (NiPointer: drops its reference when it goes away)
class NiPointer {
public:
    ~NiPointer()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    NiRefObject* object;
};

// src: reasoned name. An array of NiPointers whose block sits at +8.
class NiPointerArray {
public:
    void BSTArray_DestructItems_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(uint32_t start, uint32_t count);

    void* unk00;      // 00
    NiPointer* data;  // 08
};

// Destroys count pointers from index start, dropping their references.
void NiPointerArray::BSTArray_DestructItems_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(uint32_t aiStartIndex, uint32_t aiCount)
{
    NiPointer* item = data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        item[i].~NiPointer();
    }
}
}   // namespace ns_BSTArray_DestructItems_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator

// @f4 0x140820e80  bscore/BSTArray.inl:1486
namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_NiAVObject_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_NiAVObject_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_InitialReserve

// @f4 0x140820ec0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_InitialReserve_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator

// @f4 0x140820f60  bscore/BSTObjectArena.h:105
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_BSTSmartPointerIntrusiveRefCount(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}

// @f4 0x140820fe0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BShkbAnimationGraph {
// src: reasoned name. The allocator embedded at the start of the pool; 0x141b138a0 is its Allocate(size).
class EmbeddedPoolHeap {
public:
    void* BSTObjectArenaScrapAlloc_Allocate(size_t size);

    void* unk00;  // 00
};

// src: reasoned name. One pool block: 32 items of 8 bytes, then the link to the next block.
struct PoolBlock8 {
    char items[0x100];  // 000
    PoolBlock8* next;   // 100
};

// src: reasoned name. A pool of 8-byte items carved out of linked blocks.
struct ItemPool8 {
    EmbeddedPoolHeap heap;    // 00
    void* unk08;              // 08
    PoolBlock8** tail;        // 10  link field of the last block
    PoolBlock8* current;      // 18  block items are taken from
    PoolBlock8* freeBlocks;   // 20  blocks to reuse
    char* cursor;             // 28  next free item in the current block
    PoolBlock8* first;        // 30
    uint32_t count;           // 38
};

// src: reasoned name (one instance of a block-pool template). Returns room for one more item, starting a new
// block (reused or from the embedded allocator) when the current one is full.
void* BSTObjectArena_Reserve_BShkbAnimationGraph(ItemPool8* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 0x100) {
        PoolBlock8* block = pool->freeBlocks;
        if (block) {
            pool->freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock8*>(pool->heap.BSTObjectArenaScrapAlloc_Allocate(sizeof(PoolBlock8)));
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    char* item = pool->cursor;
    ++pool->count;
    pool->cursor = item + 8;
    return item;
}
}   // namespace ns_BSTObjectArena_Reserve_BShkbAnimationGraph

// @f4 0x142a6ca50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_IAnimationGraphManagerHolder {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_IAnimationGraphManagerHolder;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_IAnimationGraphManagerHolder(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_IAnimationGraphManagerHolder);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_IAnimationGraphManagerHolder

// @f4 0x142a6ca60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_IAnimationGraphManagerHolder {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_IAnimationGraphManagerHolder;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_IAnimationGraphManagerHolder(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_IAnimationGraphManagerHolder);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_IAnimationGraphManagerHolder

// @f4 0x142a6ca70  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_IAnimationGraphManagerHolder[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_IAnimationGraphManagerHolder()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_IAnimationGraphManagerHolder, 0);
}

// @f4 0x142bc2af0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_IAnimationGraphManagerHolder {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_IAnimationGraphManagerHolder()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_IAnimationGraphManagerHolder

// @f4 0x142bc2b00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_IAnimationGraphManagerHolder {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_IAnimationGraphManagerHolder()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_IAnimationGraphManagerHolder
