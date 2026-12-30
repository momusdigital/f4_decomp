// Functions of game/script/BGSGameScriptObjectBindPolicy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <string.h>
#include "BSScrapArray.h"
#include "NiObject.h"
#include <atomic>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTScatterTableScrapAllocator.h"
#include "shared/DatabaseHandles.h"
#include "shared/EntryManager.h"
#include "shared/FixedString.h"
#include "shared/HandleEntry.h"
#include "shared/HandleOwner.h"
#include "shared/HandleRefObject.h"
#include "shared/HashMap.h"
#include "shared/HashNode.h"
#include "shared/InitObject.h"
#include "shared/KeyReference.h"
#include "shared/ManagedObject.h"
#include "shared/MessageObject.h"
#include "shared/RefCountedBlock.h"
#include "shared/ScatterTable.h"
#include "shared/StringHandle.h"
#include "BSTArray_inst.h"
#include "shared/HashTable.h"
#include "shared/NoOpFunctor.h"
#include "shared/BSStorage.h"
#include "types/ScrapHeap.h"
#include "types/ExtraDataList.h"
#include "TESForm.h"
#include "enums/BSContainer.h"
#include "types/TESActorBaseData.h"

// @f4 0x14131be20  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSGameScriptObjectBindPolicy_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x14131be40  bsmain/BSModelDB.h:365
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool BGSGameScriptObjectBindPolicy_lambda_3763db3e_operator_call(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}

// @f4 0x14131be80  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSGameScriptObjectBindPolicy_lambda_fe69b2fa_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x14131beb0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSGameScriptObjectBindPolicy_lambda_fe69b2fa_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x14131c310  game/script/BGSGameScriptObjectBindPolicy.cpp:692
namespace ns_GameScript_ObjectBindPolicy_StartSaveLoad {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct ObjectBindPolicy {
    uint8_t unk00[0x50];
    BSSpinLock lock;
    uint8_t flag58;
    uint8_t flag59;
    void StartSaveLoad();
};

void ObjectBindPolicy::StartSaveLoad() {
    LockGuard guard(&lock);
    flag58 = 0;
    flag59 = 1;
}
}   // namespace ns_GameScript_ObjectBindPolicy_StartSaveLoad

// @f4 0x14131c370  game/script/BGSGameScriptObjectBindPolicy.cpp:703
namespace ns_GameScript_ObjectBindPolicy_EndSaveLoad {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct ObjectBindPolicy {
    uint8_t unk00[0x50];
    BSSpinLock lock;
    uint8_t flag58;
    uint8_t flag59;
    void EndSaveLoad();
};

extern "C" void GameScript_ObjectBindPolicy_ResolveScriptProperties(ObjectBindPolicy* self);

void ObjectBindPolicy::EndSaveLoad() {
    LockGuard guard(&lock);
    flag59 = 0;
    GameScript_ObjectBindPolicy_ResolveScriptProperties(this);
}
}   // namespace ns_GameScript_ObjectBindPolicy_EndSaveLoad

// @f4 0x14131c3d0  game/script/BGSGameScriptObjectBindPolicy.cpp:711
namespace ns_GameScript_ObjectBindPolicy_ResetAllScripts {
// BSTScatterTableEntry<unsigned __int64, unsigned __int64, BSTSetKeyValuePolicy>  // src: PDB 1.10.155
struct ObjectBindEntry {
    unsigned __int64 Item;                 // 00
    ObjectBindEntry* pNext;       // 08
};

// BSTSet<unsigned __int64, BSTScatterTableDefaultHashPolicy>  // src: PDB 1.10.155
struct InitiallyLoadedObjects {
    char pad00[0x0C];
    unsigned int uiSize;                   // 0C
    char pad10[0x18];
    ObjectBindEntry* pTable;      // 28
};

// GameScript::ObjectBindPolicy::InitScripts  // src: PDB 1.10.155
extern void GameScript_ObjectBindPolicy_InitScripts(void* aThis, unsigned __int64 aItem) throw();

namespace GameScript {

// src: PC_PDB_2019 0x14131c3d0
class ObjectBindPolicy {
public:
    void ResetAllScripts();

private:
    char base00[0x50];
    BSSpinLock kQueueLock;                                  // 50
    bool bResolveCalled;                                    // 58
    bool bIgnoringClear;                                    // 59
    bool bInitialLoadDone;                                  // 5A
    char pad5B[5];
    char kQueuedObjects[0x30];                              // 60
    char kQueuedAliases[0x18];                              // 90
    InitiallyLoadedObjects kInitiallyLoadedObjects; // A8
};

} // namespace GameScript

// src: PC_PDB_2019 0x14131c3d0
void GameScript::ObjectBindPolicy::ResetAllScripts()
{
    BSAutoLock<BSSpinLock> guard(kQueueLock);

    ObjectBindEntry* pTable = kInitiallyLoadedObjects.pTable;
    ObjectBindEntry* current = nullptr;
    ObjectBindEntry* scanEnd = nullptr;
    ObjectBindEntry* end;

    if (pTable != nullptr) {
        current = kInitiallyLoadedObjects.pTable;
        scanEnd = &pTable[kInitiallyLoadedObjects.uiSize];
        while (current < scanEnd ? current->pNext == nullptr : false)
            ++current;
    }
    if (kInitiallyLoadedObjects.pTable != nullptr)
        end = &pTable[kInitiallyLoadedObjects.uiSize];
    else
        end = nullptr;

    while (current != end) {
        GameScript_ObjectBindPolicy_InitScripts(this, current->Item);
        do
            ++current;
        while (current < scanEnd && current->pNext == nullptr);
    }
}
}   // namespace ns_GameScript_ObjectBindPolicy_ResetAllScripts

// @f4 0x14131c580  game/script/BGSGameScriptObjectBindPolicy.cpp:733
namespace ns_GameScript_ObjectBindPolicy_ResolveNPCTemplate {
// BSScript::ObjectBindPolicy::ResolveNPCTemplate
// src: PDB 1.10.155

struct BSTSmartPointerIntrusiveRefCount;

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

extern void* GameScript_GetScriptedNPCBase(void* a_form);
extern void MemoryManager_UpdateInitState(char* a_manager, unsigned int* a_flags);
extern void MemoryManager_Deallocate(void* a_manager, void* a_memory, bool a_flag);
extern void BSTArrayBase_ctor(void* a_base);
extern void BSTArrayBase_dtor(void* a_base);

class BSFixedString {
public:
    ~BSFixedString();

private:
    void* m_data;
};

class NamedEntryList {
public:
    void Clear();
};


class BSScrapArrayAllocator {
public:
    void Deallocate();
};

class IObjectHandlePolicy;

class IVirtualMachine {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual IObjectHandlePolicy* GetLookupManager();
};

class IObjectHandlePolicy {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual uint64_t GetObjectHandle(uint32_t a_type, TESForm* a_form);
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual TESForm* LookupForm(uint32_t a_type, uint64_t a_handle);
};

namespace BSScript {

class BoundScript : public NamedEntryList {
public:
    long refCount;
    int32_t unk04;
    BSFixedString name;
};

}  // namespace BSScript

template <class T, class TRefCountPolicy>
class BSTSmartPointer {
public:
    T* m_ptr;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator {
public:
    BSScrapArray() : m_unk00(0), m_data(0), m_capacity(0) { BSTArrayBase_ctor(&m_base); }

    void* m_unk00;
    T* m_data;
    uint32_t m_capacity;
    uint32_t m_unk14;
    BSTArrayBase m_base;
};

namespace BSScript {

class ObjectBindPolicy {
public:
    void GetBoundInfoDiff(uint64_t a_handle,
        BSScrapArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>>& a_diff) const;
    void AddBoundInfo(uint64_t a_handle,
        const BSScrapArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>>& a_diff);

    void* m_unk00;
    void* m_unk08;
};

}  // namespace BSScript

void GameScript_ObjectBindPolicy_ResolveNPCTemplate(BSScript::ObjectBindPolicy* a_self, uint64_t auiNPCHandle)
{
    typedef BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> BoundScriptPointer;
    typedef BSScrapArray<BoundScriptPointer> BoundScriptArray;

    IVirtualMachine* lookup = static_cast<IVirtualMachine*>(a_self->m_unk08);
    IObjectHandlePolicy* manager = lookup->GetLookupManager();
    TESForm* form = manager->LookupForm(0x2D, auiNPCHandle);
    if (!form)
        return;
    if (form->IsCreated())
        return;
    TESForm* base = static_cast<TESForm*>(GameScript_GetScriptedNPCBase(form));
    if (!base)
        return;
    if (base == form)
        return;

    uint64_t baseHandle = manager->GetObjectHandle(0x2D, base);
    BoundScriptArray kboundInfo;
    a_self->GetBoundInfoDiff(baseHandle, kboundInfo);
    a_self->AddBoundInfo(auiNPCHandle, kboundInfo);

    BoundScriptPointer* p = kboundInfo.m_data;
    if (p) {
        if (kboundInfo.m_base.size) {
            uint64_t n = kboundInfo.m_base.size;
            do {
                BSScript::BoundScript* object = p->m_ptr;
                if (object) {
                    if (_InterlockedDecrement(&object->refCount) == 0) {
                        object->Clear();
                        object->name.~BSFixedString();
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
                    }
                }
                ++p;
            } while (--n);
        }
        kboundInfo.Deallocate();
        kboundInfo.m_base.size = 0;
    }
    BSTArrayBase_dtor(&kboundInfo.m_base);
}
}   // namespace ns_GameScript_ObjectBindPolicy_ResolveNPCTemplate

// @f4 0x14131c7c0  game/script/BGSGameScriptObjectBindPolicy.cpp:769
namespace ns_GameScript_ObjectBindPolicy_EnsureBaseDataLoaded {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager* self, void* apMem, bool abAlignmentRequired) throw();
extern void BSTArrayBase_ctor(BSTArrayBase* self) throw();
extern void BSTArrayBase_dtor(BSTArrayBase* self) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase* self, void* arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize) throw();
extern void BSScript_BoundScript_ClearProperties(void* self) throw();

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* data;
};

class BSScrapArrayAllocator {
public:
    void Deallocate() throw();
    ScrapHeap* pAllocator;
    void* data;
    uint32_t capacity;
};

struct ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() throw() {
        pAllocator = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    ~BSScrapArray() throw() {
        if (data) {
            T* p = static_cast<T*>(data);
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i)
                p[i].~T();
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    void reserve(uint32_t auiSize) {
        ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, &functor, auiSize, sizeof(T));
    }
    void push_back(const T& item) throw() {
        ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject) throw() { _InterlockedIncrement(&apObject->refCount); }
    template <class T>
    static void Release(T* apObject) throw() {
        if (apObject && _InterlockedDecrement(&apObject->refCount) == 0)
            delete apObject;
    }
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pObject(other.pObject) {
        if (pObject)
            RefCount::Acquire(pObject);
    }
    ~BSTSmartPointer() throw() {
        RefCount::Release(pObject);
    }
    T* get() const { return pObject; }
    operator bool() const { return pObject != 0; }
    T* pObject;
};

namespace BSScript {
class BoundScript {
public:
    ~BoundScript() throw() { BSScript_BoundScript_ClearProperties(this); }
    static void operator delete(void* p) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
    }
    volatile long refCount;
    BSFixedString sClassName;
};

class MergedBoundScript {
public:
    MergedBoundScript(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arChild) : spChildScript(arChild) {}
    ~MergedBoundScript() throw() {}
    BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> spChildScript;
    BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> spParentScript;
};

class IObjectHandlePolicy {
public:
    virtual void Unk00();
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle);
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 auiHandle);
};

class IVirtualMachine {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

class ObjectBindPolicy {
public:
    virtual ~ObjectBindPolicy();
    IVirtualMachine* pVM;
};
}

class TESForm {
public:
    uint8_t pad00[0x14];
    uint32_t formID;
};

namespace GameScript {
class FragmentSystem {
public:
    bool GetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>& arBoundScript) const throw();
};

class ObjectBindPolicy : public BSScript::ObjectBindPolicy {
public:
    void InitScripts(unsigned __int64 auiCObjHandle) throw();
protected:
    virtual void EnsureBaseDataLoaded(unsigned __int64 auiCObjHandle);
private:
    void InitScriptsImpl(unsigned __int64 auiObject, const BSScrapArray<BSScript::MergedBoundScript>& aBoundInfoA, bool abCreateIfNecessary) throw();
};
}

class GameVM {
public:
    uint8_t pad00[0x368];
    GameScript::FragmentSystem fragmentSystem;
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

// src: PC_PDB_2019 0x14131c7c0
void GameScript::ObjectBindPolicy::EnsureBaseDataLoaded(unsigned __int64 auiCObjHandle)
{
    InitScripts(auiCObjHandle);
    BSScript::IObjectHandlePolicy* pHandlePolicy = pVM->GetObjectHandlePolicy();
    if (pHandlePolicy->HandleIsType(0, auiCObjHandle)) {
        TESForm* pForm = static_cast<TESForm*>(pHandlePolicy->GetObjectForHandle(0, auiCObjHandle));
        if (pForm) {
            BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> pfragmentBindInfo;
            if (BSTSingletonSDMBase_pinstanceS_GameVM->fragmentSystem.GetFragmentBoundInfo(pForm->formID, pfragmentBindInfo) && pfragmentBindInfo) {
                BSScrapArray<BSScript::MergedBoundScript> fragmentScriptA;
                fragmentScriptA.reserve(1);
                fragmentScriptA.push_back(BSScript::MergedBoundScript(pfragmentBindInfo));
                InitScriptsImpl(auiCObjHandle, fragmentScriptA, false);
            }
        }
    }
}
}   // namespace ns_GameScript_ObjectBindPolicy_EnsureBaseDataLoaded

// @f4 0x14131c9c0  game/script/BGSGameScriptObjectBindPolicy.cpp:798
namespace ns_GameScript_ObjectBindPolicy_ObjectNoLongerNeeded {
// rewrite: w16 (insights R1880)

// src: PC_PDB_2019 0x14131c9c0 (declaration types; members are read and written at byte offsets)

extern uint8_t GameScript_UniqueIDCompareFunctor_vftable[];
extern uint8_t GameScript_RemoveUniqueIDAndRefrFunctor_vftable[];
bool GameScript_IsInContainer_RefrOrInventoryObj(uint8_t*);
uint8_t* GameScript_RefrOrInventoryObj_ctor_uint64(uint8_t*, uint64_t);
void TESForm_SetFormRetainsID(uint8_t*, bool);
void TESObjectREFR_FindAndWriteStackDataForInventoryItem(uint8_t*, uint8_t*, uint8_t*, bool);

void GameScript_ObjectBindPolicy_ObjectNoLongerNeeded(uint8_t* self, uint64_t aCObjHandle)
{
    uint64_t cleanItem[2];
    uint64_t findUniqueID[2];
    uint64_t refr[3];
    bool refrOrInventoryObj;
    uint64_t t1;
    GameScript_RefrOrInventoryObj_ctor_uint64(((uint8_t*)refr), aCObjHandle);
    if ((*(uint64_t*)(refr) != (uint64_t)0)) {
        TESForm_SetFormRetainsID((uint8_t*)*(uint64_t*)(refr), false);
    }
    refrOrInventoryObj = GameScript_IsInContainer_RefrOrInventoryObj(((uint8_t*)refr));
    if (((uint8_t)refrOrInventoryObj != (uint8_t)0x0)) {
        t1 = *(uint64_t*)((uint8_t*)refr + 0x8);
        *(uint64_t*)(findUniqueID) = (uint64_t)GameScript_UniqueIDCompareFunctor_vftable;
        *(uint16_t*)((uint8_t*)findUniqueID + 0x8) = (uint16_t)*(uint16_t*)((uint8_t*)refr + 0x10);
        *(uint64_t*)(cleanItem) = (uint64_t)GameScript_RemoveUniqueIDAndRefrFunctor_vftable;
        *(uint8_t*)((uint8_t*)cleanItem + 0x8) = (uint8_t)0x0; *(uint8_t*)(((uint8_t*)cleanItem + 0x8) + 1) = (uint8_t)0x0;
        TESObjectREFR_FindAndWriteStackDataForInventoryItem((uint8_t*)t1, ((uint8_t*)findUniqueID), ((uint8_t*)cleanItem), false);
    }
}
}   // namespace ns_GameScript_ObjectBindPolicy_ObjectNoLongerNeeded

// @f4 0x14131d0b0  game/script/BGSGameScriptObjectBindPolicy.cpp:933
namespace ns_GameScript_ObjectBindPolicy_PostBindObject {
extern "C" void* TESForm_SetFormRetainsID(void* self, uint8_t flag);

struct VTable {
    uint64_t unk_field_1[12];
    void* (__fastcall* func60)(void* self, uint32_t size, void* arg);
};

struct VTable2 {
    uint64_t unk_field_2[51];
    void* (__fastcall* func198)(void* self);
};

struct ObjectBindPolicy {
    uint64_t unk00;
    void* inner;
};

extern "C" void* GameScript_ObjectBindPolicy_PostBindObject(ObjectBindPolicy* self, void* aCObjHandle)
{
    void* inner = self->inner;
    VTable2* vt2 = *reinterpret_cast<VTable2**>(inner);
    void* obj = vt2->func198(inner);
    VTable* vt = *reinterpret_cast<VTable**>(obj);
    void* result = vt->func60(obj, 0x40, aCObjHandle);
    if (result != nullptr) {
        return TESForm_SetFormRetainsID(result, 1);
    }
    return nullptr;
}
}   // namespace ns_GameScript_ObjectBindPolicy_PostBindObject

// @f4 0x14131d100  game/script/BGSGameScriptObjectBindPolicy.cpp:954
namespace ns_GameScript_ObjectBindPolicy_ReadExtraInfo {
extern const char str_Extra_bind_data_version_too_old_Must_be[];

// BSScript::IObjectHandlePolicy  // src: PDB 1.10.155
struct IObjectHandlePolicy
{
    virtual void pad0() = 0;
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) = 0;
    virtual void pad2() = 0;
    virtual void pad3() = 0;
    virtual void pad4() = 0;
    virtual void pad5() = 0;
    virtual void pad6() = 0;
    virtual void pad7() = 0;
    virtual void pad8() = 0;
    virtual void pad9() = 0;
    virtual void pad10() = 0;
    virtual void pad11() = 0;
    virtual const void *GetObjectForHandle(unsigned int auiType, unsigned __int64 auiHandle) = 0;
};

// BSScript::IVirtualMachine  // src: PDB 1.10.155
struct IVirtualMachine
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual IObjectHandlePolicy *GetObjectHandlePolicy() = 0;
};


// GameScript::ObjectBindPolicy  // src: PDB 1.10.155
struct ObjectBindPolicy
{
    void *vftable;
    IVirtualMachine *pVM;
};

struct ObjectExtraData
{
    char pad00[0x14];
    unsigned int fragmentId;
    char pad18[2];
    unsigned char fragmentKind;
};

extern void GameScript_ObjectBindPolicy_ReadQuestFragmentExtraInfo(ObjectBindPolicy *, unsigned int, unsigned char, const void *, unsigned __int16, BSStorage *);
extern void GameScript_ObjectBindPolicy_ReadAliases(ObjectBindPolicy *, const void *, unsigned __int16, BSStorage *);
extern void GameScript_ObjectBindPolicy_ReadTopicInfoFragmentExtraInfo(ObjectBindPolicy *, unsigned int, unsigned char, const void *, unsigned __int16, BSStorage *);
extern void GameScript_ObjectBindPolicy_ReadSceneFragmentExtraInfo(ObjectBindPolicy *, unsigned int, unsigned char, const void *, unsigned __int16, BSStorage *);
extern void GameScript_ObjectBindPolicy_ReadPackageFragmentExtraInfo(ObjectBindPolicy *, unsigned int, unsigned char, const void *, unsigned __int16, BSStorage *);
extern void GameScript_ObjectBindPolicy_ReadPerkFragmentExtraInfo(ObjectBindPolicy *, unsigned int, unsigned char, const void *, unsigned __int16, BSStorage *);
extern void GameScript_ObjectBindPolicy_ReadTerminalFragmentExtraInfo(ObjectBindPolicy *, unsigned int, unsigned char, const void *, unsigned __int16, BSStorage *);
extern void BSScript_IVirtualMachine_PostErrorToLogger_char_60_BGSGameScriptObjectBindPolicy(IVirtualMachine *, const char *, unsigned int);

// GameScript::ObjectBindPolicy::ReadExtraInfo  // src: PDB 1.10.155
void GameScript_ObjectBindPolicy_ReadExtraInfo(ObjectBindPolicy *aThis, unsigned __int64 auiCObjHandle,
                   unsigned __int16 ausHandleVersion, const void *akHandleReaderWriter,
                   BSStorage *akStorage)
{
    IObjectHandlePolicy *policy = aThis->pVM->GetObjectHandlePolicy();
    if (!policy->HandleIsType(0, auiCObjHandle))
        return;

    const ObjectExtraData *object = (const ObjectExtraData *)policy->GetObjectForHandle(0, auiCObjHandle);
    if (!object)
        return;

    unsigned int fragmentId = object->fragmentId;
    unsigned char fragmentKind = object->fragmentKind;
    unsigned char version;

    if (fragmentKind == 'P')
    {
        if (akStorage->Read(1, &version) == 0 && version >= 2)
        {
            GameScript_ObjectBindPolicy_ReadQuestFragmentExtraInfo(aThis, fragmentId, version, akHandleReaderWriter, ausHandleVersion, akStorage);
            GameScript_ObjectBindPolicy_ReadAliases(aThis, akHandleReaderWriter, ausHandleVersion, akStorage);
        }
        else
            BSScript_IVirtualMachine_PostErrorToLogger_char_60_BGSGameScriptObjectBindPolicy(aThis->pVM, str_Extra_bind_data_version_too_old_Must_be, 2);
    }
    else if (fragmentKind == 'O')
    {
        if (akStorage->Read(1, &version) == 0 && version >= 2)
            GameScript_ObjectBindPolicy_ReadTopicInfoFragmentExtraInfo(aThis, fragmentId, version, akHandleReaderWriter, ausHandleVersion, akStorage);
        else
            BSScript_IVirtualMachine_PostErrorToLogger_char_60_BGSGameScriptObjectBindPolicy(aThis->pVM, str_Extra_bind_data_version_too_old_Must_be, 2);
    }
    else if (fragmentKind == '~')
    {
        if (akStorage->Read(1, &version) == 0 && version >= 2)
            GameScript_ObjectBindPolicy_ReadSceneFragmentExtraInfo(aThis, fragmentId, version, akHandleReaderWriter, ausHandleVersion, akStorage);
        else
            BSScript_IVirtualMachine_PostErrorToLogger_char_60_BGSGameScriptObjectBindPolicy(aThis->pVM, str_Extra_bind_data_version_too_old_Must_be, 2);
    }
    else if (fragmentKind == 'R')
    {
        if (akStorage->Read(1, &version) == 0 && version >= 2)
            GameScript_ObjectBindPolicy_ReadPackageFragmentExtraInfo(aThis, fragmentId, version, akHandleReaderWriter, ausHandleVersion, akStorage);
        else
            BSScript_IVirtualMachine_PostErrorToLogger_char_60_BGSGameScriptObjectBindPolicy(aThis->pVM, str_Extra_bind_data_version_too_old_Must_be, 2);
    }
    else if (fragmentKind == '_')
    {
        if (akStorage->Read(1, &version) == 0 && version >= 2)
            GameScript_ObjectBindPolicy_ReadPerkFragmentExtraInfo(aThis, fragmentId, version, akHandleReaderWriter, ausHandleVersion, akStorage);
        else
            BSScript_IVirtualMachine_PostErrorToLogger_char_60_BGSGameScriptObjectBindPolicy(aThis->pVM, str_Extra_bind_data_version_too_old_Must_be, 2);
    }
    else if (fragmentKind == '7')
    {
        unsigned char terminalVersion = 0;
        if (akStorage->Read(1, &version) == 0)
            terminalVersion = version;
        GameScript_ObjectBindPolicy_ReadTerminalFragmentExtraInfo(aThis, fragmentId, terminalVersion, akHandleReaderWriter, ausHandleVersion, akStorage);
    }
}
}   // namespace ns_GameScript_ObjectBindPolicy_ReadExtraInfo

// @f4 0x14131d380  game/script/BGSGameScriptObjectBindPolicy.cpp:1030
namespace ns_GameScript_ObjectBindPolicy_IsIgnoringClear {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct ObjectBindPolicy {
    uint8_t unk00[0x50];
    BSSpinLock lock;
    uint8_t flag58;
    bool flag59;
};

bool GameScript_ObjectBindPolicy_IsIgnoringClear(ObjectBindPolicy* self) {
    LockGuard guard(&self->lock);
    return self->flag59;
}
}   // namespace ns_GameScript_ObjectBindPolicy_IsIgnoringClear

// @f4 0x14131d3e0  game/script/BGSGameScriptObjectBindPolicy.cpp:1190
namespace ns_GameScript_ObjectBindPolicy_ResolveProperties_BoundScript {
// src: PC_PDB_2019 0x14131d3e0

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_Variable;
void MemoryManager_UpdateInitState(void* allocator, uint32_t* initState);
void* MemoryManager_GetThreadScrapHeap(void* memoryManager);
void BSTScatterTableBase_dtor_Variable(void* table);
}

struct PropertyMap
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* sentinel;
    void* scrapHeap;
    uint64_t entries;
};

struct IVMObjectBindInterface
{
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();
    virtual void slot18();
    virtual void slot20();
    virtual void slot28();
    virtual void slot30();
    virtual void slot38();
    virtual void slot40();
    virtual void slot48();
    virtual void Resolve(void* object, PropertyMap* properties, uint32_t nonConvertedCount, bool initValues);
};

struct ObjectBindPolicy
{
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();
    virtual void slot18();
    virtual void slot20();
    virtual void slot28();
    virtual void slot30();
    virtual void slot38();
    virtual void slot40();
    virtual void slot48();
    virtual void slot50();
    virtual void slot58();
    virtual void slot60();
    virtual void slot68();
    virtual void slot70();
    virtual void CollectProperties(uint64_t objTarget, void* boundScript, bool postSaveConstOnly, PropertyMap* properties, uint32_t* nonConvertedCount);

    void* unk08;
    IVMObjectBindInterface* scriptObject;
};

void GameScript_ObjectBindPolicy_ResolveProperties_BoundScript(ObjectBindPolicy* policy, uint64_t auiCObjTarget, void* akObject, void* akBoundScript, bool abPostSaveConstOnly)
{
    PropertyMap kproperties;
    uint32_t uinonConvertedProperties;

    kproperties.sentinel = &BSTScatterTableKernel_deadbeef_Variable;
    kproperties.unk0c = 0;
    kproperties.unk10 = 0;
    kproperties.unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* scrapHeap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);

    kproperties.entries = 0;
    uinonConvertedProperties = 0;
    kproperties.scrapHeap = scrapHeap;

    policy->CollectProperties(auiCObjTarget, akBoundScript, abPostSaveConstOnly, &kproperties, &uinonConvertedProperties);

    policy->scriptObject->Resolve(akObject, &kproperties, uinonConvertedProperties, !abPostSaveConstOnly);
    BSTScatterTableBase_dtor_Variable(&kproperties.unk08);
}
}   // namespace ns_GameScript_ObjectBindPolicy_ResolveProperties_BoundScript

// @f4 0x14131d4d0  game/script/BGSGameScriptObjectBindPolicy.cpp:1205
namespace ns_GameScript_ObjectBindPolicy_ResolveProperties_MergedBoundScript {
struct ScriptRequest;
struct ScriptContext;
struct ArgumentList;
struct ArgumentTable
{
    uint32_t entryLimit;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    void* chainEnd;
    void* allocator;
    void* entries;
};

// The table the arguments are prepared in: a word, then the table itself.
struct PreparedArguments
{
    void* unknown000;
    ArgumentTable table;
};

struct IVMObjectBindInterface;
struct DispatcherOperations
{
    void (*reserved[10])();
    void (*dispatch)(IVMObjectBindInterface*, ScriptContext*, const PreparedArguments*, uint32_t, bool);
};

struct IVMObjectBindInterface
{
    const DispatcherOperations* operations;
};

struct ObjectBindPolicy;
struct ScriptCallOperations
{
    void (*reserved[14])();
    void (*prepare)(ObjectBindPolicy*, ScriptRequest*, const ArgumentList*, bool, PreparedArguments*, uint32_t*);
};

struct ObjectBindPolicy
{
    const ScriptCallOperations* operations;
    void* owner;
    IVMObjectBindInterface* dispatcher;

    void GameScript_ObjectBindPolicy_ResolveProperties_MergedBoundScript(ScriptRequest* request, ScriptContext* context,
                       const ArgumentList* arguments, bool deferred);
};

uint32_t BSScript_MergedBoundScript_GetMaxPropertyCount(const ArgumentList* arguments);
void BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy(ArgumentTable* table, uint32_t capacity);
void BSTScatterTableBase_dtor_Variable(ArgumentTable* table);

void ObjectBindPolicy::GameScript_ObjectBindPolicy_ResolveProperties_MergedBoundScript(ScriptRequest* auiCObjTarget, ScriptContext* akObject,
                              const ArgumentList* akBoundScript, bool abPostSaveConstOnly)
{
    PreparedArguments kproperties;
    BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy(&kproperties.table, BSScript_MergedBoundScript_GetMaxPropertyCount(akBoundScript));
    uint32_t uinonConvertedProperties = 0;

    operations->prepare(this, auiCObjTarget, akBoundScript, abPostSaveConstOnly, &kproperties, &uinonConvertedProperties);
    dispatcher->operations->dispatch(dispatcher, akObject, &kproperties, uinonConvertedProperties, !abPostSaveConstOnly);
    BSTScatterTableBase_dtor_Variable(&kproperties.table);
}
}   // namespace ns_GameScript_ObjectBindPolicy_ResolveProperties_MergedBoundScript

// @f4 0x14131e460  game/script/BGSGameScriptObjectBindPolicy.cpp:1332
namespace ns_GameScript_ObjectBindPolicy_ReadAliases {
// A stream that saved data is read from.
class BSStorage {
public:
    virtual void Unk00();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual int32_t Read(uint32_t size, void* buffer);

    // Reads a 16-bit count; a failed read counts as nothing.
    uint16_t ReadCount()
    {
        uint16_t count = 0;
        uint16_t stored;
        if (Read(sizeof(stored), &stored) == 0) {
            count = stored;
        }
        return count;
    }
};

// Decides what object handles mean.
class IObjectHandlePolicy {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t EmptyHandle();
};

// The script machine; only the function that gives the handle policy is used here.
class IVirtualMachine {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual IObjectHandlePolicy* GetHandlePolicy();
};

struct LoadContext;

void BSScript_ObjectBindPolicy_ReadObjectHandle(BSStorage* reader, LoadContext* context, uint16_t version, uint64_t* handle);

// Loads saved objects into the script machine.
struct ObjectBindPolicy {
    void GameScript_ObjectBindPolicy_ReadAliases(LoadContext* context, uint16_t version, BSStorage* reader);
    void BSScript_ObjectBindPolicy_LoadFromBoundInfoBuffer(uint64_t handle, LoadContext* context, BSStorage* reader);

    uint64_t unk00;
    IVirtualMachine* machine;
};

// Reads a count, then that many handles, loading the object behind each one.
void ObjectBindPolicy::GameScript_ObjectBindPolicy_ReadAliases(LoadContext* arkHandleReaderWriter, uint16_t ausHandleVersion, BSStorage* reader)
{
    uint16_t count = reader->ReadCount();
    uint64_t handle = machine->GetHandlePolicy()->EmptyHandle();
    for (uint16_t i = 0; i < count; ++i) {
        BSScript_ObjectBindPolicy_ReadObjectHandle(reader, arkHandleReaderWriter, ausHandleVersion, &handle);
        BSScript_ObjectBindPolicy_LoadFromBoundInfoBuffer(handle, arkHandleReaderWriter, reader);
    }
}
}   // namespace ns_GameScript_ObjectBindPolicy_ReadAliases

// @f4 0x14131f100  game/script/BGSGameScriptObjectBindPolicy.cpp:1572
void BSScript_ObjectBindPolicy_ReadString(char*, char*);
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_ObjectBindPolicy_ReadFragment(char* akStorage, char* arsObjName, char* arsFuncName)
{
    uint64_t out1;
    uint32_t value1 = etMemContextS;
    etMemContextS = 0x16;
    char* value2 = *reinterpret_cast<char**>(akStorage);
    (*reinterpret_cast<void (***)(char*, uint32_t, uint64_t*)>(akStorage))[4](akStorage, 1, &out1);
    BSScript_ObjectBindPolicy_ReadString(akStorage, arsObjName);
    BSScript_ObjectBindPolicy_ReadString(akStorage, arsFuncName);
    etMemContextS = value1;
}

// @f4 0x14131f190  game/script/BGSGameScriptObjectBindPolicy.cpp:1585
struct GameScript_ObjectBindPolicy_ResolveQueuedObjectFunctor_operator_call_Source
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

struct GameScript_ObjectBindPolicy_ResolveQueuedObjectFunctor_operator_call_Target
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(uint64_t, GameScript_ObjectBindPolicy_ResolveQueuedObjectFunctor_operator_call_Source*, uint64_t*, bool);
};

struct GameScript_ObjectBindPolicy_ResolveQueuedObjectFunctor_operator_call_Object
{
    uint64_t unknown000;
    GameScript_ObjectBindPolicy_ResolveQueuedObjectFunctor_operator_call_Target* unknown008;
};

int GameScript_ObjectBindPolicy_ResolveQueuedObjectFunctor_operator_call(GameScript_ObjectBindPolicy_ResolveQueuedObjectFunctor_operator_call_Object* object, GameScript_ObjectBindPolicy_ResolveQueuedObjectFunctor_operator_call_Source* source)
{
    if (source->unknown000 != 0)
    {
        uint64_t* second = &source->unknown008;
        if (source->unknown008 != 0 || second[1] != 0)
        {
            GameScript_ObjectBindPolicy_ResolveQueuedObjectFunctor_operator_call_Target* target = object->unknown008;
            uint64_t firstArg = object->unknown000;
            target->unknown060(firstArg, source, second, false);
        }
    }
    return 1;
}

// @f4 0x14131f1e0  game/script/BGSGameScriptObjectBindPolicy.cpp:1597
namespace ns_GameScript_ObjectBindPolicy_ResolveObjectListFunctor_operator_call {
namespace BSScript { class Object; class BoundScript; }
struct BSTSmartPointerIntrusiveRefCount;

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pObject;
};

namespace BSScript
{
    struct MergedBoundScript
    {
        BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> spChildScript;
        BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> spParentScript;
        bool IsValid() const { return spChildScript.pObject || spParentScript.pObject; }
    };
}

namespace GameScript
{
    class ObjectBindPolicy
    {
    public:
        typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
        typedef BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> ScriptPtr;

        struct QueuedObject
        {
            ObjectPtr spObject;         // 0x00
            BSScript::MergedBoundScript kScript;   // 0x08
        };

        virtual void Slot0();
        virtual void Slot1();
        virtual void Slot2();
        virtual void Slot3();
        virtual void Slot4();
        virtual void Slot5();
        virtual void Slot6();
        virtual void Slot7();
        virtual void Slot8();
        virtual void Slot9();
        virtual void Slot10();
        virtual void Slot11();
        virtual void Slot12(unsigned __int64 akHandle, const ObjectPtr& aspObject, const BSScript::MergedBoundScript& akScript, bool abFlag);

        class ResolveObjectListFunctor;
    };
}

template <class T>
class BSTSmallSharedArray
{
public:
    T* GetData() { return uiSize > 1 ? pExternalStorage : reinterpret_cast<T*>(InternalStorage); }

    uint32_t uiSize;    // 0x00
    union
    {
        T* pExternalStorage;            // 0x08
        unsigned char InternalStorage[24];
    };
};

class GameScript::ObjectBindPolicy::ResolveObjectListFunctor
{
public:
    BSContainer::ForEachResult operator()(unsigned __int64 akHandle, const BSTSmallSharedArray<QueuedObject>& akList);

    ObjectBindPolicy& rObjBindPolicy;
};

// src: PC_PDB_2019 0x14131f1e0
BSContainer::ForEachResult GameScript::ObjectBindPolicy::ResolveObjectListFunctor::operator()(unsigned __int64 akHandle, const BSTSmallSharedArray<QueuedObject>& akList)
{
    ObjectBindPolicy& policy = rObjBindPolicy;
    QueuedObject* data = const_cast<BSTSmallSharedArray<QueuedObject>&>(akList).GetData();
    for (uint32_t i = 0; i < akList.uiSize; ++i)
    {
        const QueuedObject& obj = data[i];
        if (obj.spObject.pObject && obj.kScript.IsValid())
            policy.Slot12(akHandle, obj.spObject, obj.kScript, false);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_GameScript_ObjectBindPolicy_ResolveObjectListFunctor_operator_call

// @f4 0x14131f280  game/script/BGSGameScriptObjectBindPolicy.cpp:1607
namespace ns_GameScript_ObjectBindPolicy_InitQueuedObjects_operator_call {
struct Target;
void GameScript_ObjectBindPolicy_InitScripts(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int GameScript_ObjectBindPolicy_InitQueuedObjects_operator_call(Target** slot)
{
    GameScript_ObjectBindPolicy_InitScripts(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_GameScript_ObjectBindPolicy_InitQueuedObjects_operator_call

// @f4 0x14131f2a0  game/script/BGSGameScriptObjectBindPolicy.cpp:1617
namespace ns_GameScript_ObjectBindPolicy_ClearQueuedObjects_operator_call {
struct VariantValue {
    uint32_t type;
    uint32_t unk04;
    union {
        uint64_t raw;
        void* pointer;
    } payload;
    uint64_t unk30;
    uint64_t unk38;
};

extern "C" void GameScript_ObjectBindPolicy_QueuedObject_ctor_BGSGameScriptObjectBindPolicy(void* dest, void* source);
extern "C" void BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_Clear(VariantValue* value);
extern "C" void GameScript_ObjectBindPolicy_QueuedObject_dtor(void* dest);

void GameScript_ObjectBindPolicy_ClearQueuedObjects_operator_call(void* unused1, void* akHandle, VariantValue* arValue)
{
    VariantValue toClear;
    toClear.type = arValue->type;
    if (arValue->type == 1)
        GameScript_ObjectBindPolicy_QueuedObject_ctor_BGSGameScriptObjectBindPolicy(&toClear.payload, &arValue->payload);
    else
        toClear.payload.raw = arValue->payload.raw;
    BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_Clear(&toClear);
    if (toClear.type == 1)
        GameScript_ObjectBindPolicy_QueuedObject_dtor(&toClear.payload);
}
}   // namespace ns_GameScript_ObjectBindPolicy_ClearQueuedObjects_operator_call

// @f4 0x141320610  game/script/BGSGameScriptObjectBindPolicy.cpp:279
namespace ns_BGSGameScriptObjectBindPolicy_lambda_ba40e40a_operator_call {
struct DiagnosticText
{
    void* data;
};

struct ScriptDiagnosticRecord
{
    void* value;
    void* script;
    void* attachedObject;
};

struct ScriptDiagnosticContext
{
    ScriptDiagnosticRecord* record;
    const char** kind;
    void* memberName;
};

extern void BSFixedString_ctor(DiagnosticText* text);
extern const char* BSFixedString_QString(const void* text);
extern void BSFixedString_dtor(DiagnosticText* text);
extern void BSFixedString_operator_shl(void* output, const char* text);
extern int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

// src: STRING "cannot be bound because an array could not be created".
void FormatScriptArrayCreationBindingError(ScriptDiagnosticContext* context, void* arsError)
{
    DiagnosticText attachedName;
    BSFixedString_ctor(&attachedName);
    typedef void* (*GetDescriptionService)(void*);
    void* object = context->record->attachedObject;
    void* service = ((GetDescriptionService)(*static_cast<void***>(object))[51])(object);
    typedef void (*DescribeValue)(void*, void*, DiagnosticText*);
    ((DescribeValue)(*static_cast<void***>(service))[15])(
        service, context->record->value, &attachedName);
    const char* attached = BSFixedString_QString(&attachedName);
    const char* script = BSFixedString_QString(
        static_cast<char*>(context->record->script) + 0x10);
    const char* member = BSFixedString_QString(context->memberName);
    char smsg[512];
    FormatTextBuffer(smsg, 512,
        "%s %s on script %s attached to %s cannot be bound because an array could not be created",
        *context->kind, member, script, attached);
    BSFixedString_operator_shl(arsError, smsg);
    BSFixedString_dtor(&attachedName);
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_ba40e40a_operator_call

// @f4 0x141320710  game/script/BGSGameScriptObjectBindPolicy.cpp:333
namespace ns_BGSGameScriptObjectBindPolicy_lambda_172af002_operator_call {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...) throw();
extern const char str_s_s_on_script_s_attached_to_s_cannot_be[];

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string) throw();
    const char* data;
};

struct Name
{
    const char* data;
};
typedef Name Name_BSFixedString_dtor;
Name_BSFixedString_dtor* BSFixedString_ctor(Name_BSFixedString_dtor* self) throw();
void BSFixedString_dtor(Name_BSFixedString_dtor* self) throw();
const char* BSFixedString_QString(const void* name) throw();

struct Key;

class IObjectHandlePolicy
{
public:
    virtual void r0() throw();
    virtual void r1() throw();
    virtual void r2() throw();
    virtual void r3() throw();
    virtual void r4() throw();
    virtual void r5() throw();
    virtual void r6() throw();
    virtual void r7() throw();
    virtual void r8() throw();
    virtual void r9() throw();
    virtual void r10() throw();
    virtual void r11() throw();
    virtual void r12() throw();
    virtual void r13() throw();
    virtual void r14() throw();
    virtual void Resolve(Key* key, Name_BSFixedString_dtor* out) throw();
};

class IVirtualMachine
{
public:
    virtual void p0() throw();
    virtual void p1() throw();
    virtual void p2() throw();
    virtual void p3() throw();
    virtual void p4() throw();
    virtual void p5() throw();
    virtual void p6() throw();
    virtual void p7() throw();
    virtual void p8() throw();
    virtual void p9() throw();
    virtual void p10() throw();
    virtual void p11() throw();
    virtual void p12() throw();
    virtual void p13() throw();
    virtual void p14() throw();
    virtual void p15() throw();
    virtual void p16() throw();
    virtual void p17() throw();
    virtual void p18() throw();
    virtual void p19() throw();
    virtual void p20() throw();
    virtual void p21() throw();
    virtual void p22() throw();
    virtual void p23() throw();
    virtual void p24() throw();
    virtual void p25() throw();
    virtual void p26() throw();
    virtual void p27() throw();
    virtual void p28() throw();
    virtual void p29() throw();
    virtual void p30() throw();
    virtual void p31() throw();
    virtual void p32() throw();
    virtual void p33() throw();
    virtual void p34() throw();
    virtual void p35() throw();
    virtual void p36() throw();
    virtual void p37() throw();
    virtual void p38() throw();
    virtual void p39() throw();
    virtual void p40() throw();
    virtual void p41() throw();
    virtual void p42() throw();
    virtual void p43() throw();
    virtual void p44() throw();
    virtual void p45() throw();
    virtual void p46() throw();
    virtual void p47() throw();
    virtual void p48() throw();
    virtual void p49() throw();
    virtual void p50() throw();
    virtual IObjectHandlePolicy* GetResolver() throw();
};


struct Entry
{
    Key* key;
    char* inner;
    IVirtualMachine* provider;
};

struct Owner
{
    Entry* entry;     // 0x00
    void** extra;               // 0x08
    void* name;                 // 0x10

    void BGSGameScriptObjectBindPolicy_lambda_172af002_operator_call(BSFixedString* out);
};

void Owner::BGSGameScriptObjectBindPolicy_lambda_172af002_operator_call(BSFixedString* arsError)
{
    Name_BSFixedString_dtor sobjAttachedToString;
    BSFixedString_ctor(&sobjAttachedToString);
    IObjectHandlePolicy* resolver = entry->provider->GetResolver();
    resolver->Resolve(entry->key, &sobjAttachedToString);
    const char* a = BSFixedString_QString(&sobjAttachedToString);
    const char* b = BSFixedString_QString(entry->inner + 0x10);
    const char* c = BSFixedString_QString(name);
    char smsg[0x200];
    FormatTextBuffer(smsg, 0x200, str_s_s_on_script_s_attached_to_s_cannot_be, *extra, c, b, a);
    *arsError = smsg;
    BSFixedString_dtor(&sobjAttachedToString);
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_172af002_operator_call

// @f4 0x141320820  game/script/BGSGameScriptObjectBindPolicy.cpp:378
namespace ns_BGSGameScriptObjectBindPolicy_lambda_033381a3_operator_call {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
extern uint8_t str_s_s_on_script_s_attached_to_s_cannot_be_2[];
void BSFixedString_ctor(uint64_t);
uint64_t BSFixedString_QString(uint64_t);
void BSsprintf_char_uint64(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_operator_shl(uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);

void BGSGameScriptObjectBindPolicy_lambda_033381a3_operator_call(uint64_t *self,uint64_t arsError)

{
  uint64_t string;
  uint64_t string2;
  uint64_t string3;
  uint64_t string4;
  uint8_t auStackX_8 [8];
  uint8_t smsg [512];

  BSFixedString_ctor((uint64_t)(auStackX_8));
  (*reinterpret_cast<const StoredCallback1*>((*(int64_t *)*self + 0x78)))((uint64_t)((int64_t *)*self), (uint64_t)(*(uint64_t *)self[1]), (uint64_t)(auStackX_8));
  string = BSFixedString_QString((uint64_t)(self[4]));
  string2 = BSFixedString_QString((uint64_t)(auStackX_8));
  string3 = BSFixedString_QString((uint64_t)(*(int64_t *)(self[1] + 8) + 0x10));
  string4 = BSFixedString_QString((uint64_t)(self[3]));
  BSsprintf_char_uint64((uint64_t)(smsg),(uint64_t)(0x200),(uint64_t)(str_s_s_on_script_s_attached_to_s_cannot_be_2),(uint64_t)(*(uint64_t *)self[2]),(uint64_t)(string4),(uint64_t)(string3),(uint64_t)(string2),(uint64_t)(string));
  BSFixedString_operator_shl((uint64_t)(arsError),(uint64_t)(smsg));
  BSFixedString_dtor((uint64_t)(auStackX_8));
  return;
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_033381a3_operator_call

// @f4 0x141320940  game/script/BGSGameScriptObjectBindPolicy.cpp:395
namespace ns_BGSGameScriptObjectBindPolicy_lambda_d261d8e3_operator_call {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t, uint64_t);
extern uint8_t str_s_s_on_script_s_attached_to_s_cannot_be_3[];
void BSFixedString_ctor(uint64_t);
uint64_t BSFixedString_QString(uint64_t);
void BSsprintf_char_uint64(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_operator_shl(uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);

void BGSGameScriptObjectBindPolicy_lambda_d261d8e3_operator_call(uint64_t *self,uint64_t arsError)

{
  uint64_t string;
  uint64_t string2;
  uint64_t string3;
  uint64_t string4;
  uint8_t auStackX_8 [8];
  uint8_t sobjToBindString [8];
  uint8_t smsg [512];

  BSFixedString_ctor((uint64_t)(sobjToBindString));
  (*reinterpret_cast<const StoredCallback1*>((*(int64_t *)*self + 0x78)))((uint64_t)((int64_t *)*self), (uint64_t)(*(uint64_t *)self[1]), (uint64_t)(sobjToBindString));
  BSFixedString_ctor((uint64_t)(auStackX_8));
  (*reinterpret_cast<const StoredCallback2*>((*(int64_t *)*self + 0x78)))((uint64_t)((int64_t *)*self), (uint64_t)(*(uint64_t *)self[2]), (uint64_t)(auStackX_8));
  string = BSFixedString_QString((uint64_t)(sobjToBindString));
  string2 = BSFixedString_QString((uint64_t)(auStackX_8));
  string3 = BSFixedString_QString((uint64_t)(*(int64_t *)(self[2] + 8) + 0x10));
  string4 = BSFixedString_QString((uint64_t)(self[4]));
  BSsprintf_char_uint64((uint64_t)(smsg),(uint64_t)(0x200),(uint64_t)(str_s_s_on_script_s_attached_to_s_cannot_be_3),(uint64_t)(*(uint64_t *)self[3]),(uint64_t)(string4),(uint64_t)(string3),(uint64_t)(string2),(uint64_t)(string));
  BSFixedString_operator_shl((uint64_t)(arsError),(uint64_t)(smsg));
  BSFixedString_dtor((uint64_t)(auStackX_8));
  BSFixedString_dtor((uint64_t)(sobjToBindString));
  return;
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_d261d8e3_operator_call

// @f4 0x141320a90  game/script/BGSGameScriptObjectBindPolicy.cpp:435
namespace ns_BGSGameScriptObjectBindPolicy_lambda_6431ab12_operator_call {
extern unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_vftable[];
unsigned char GameScript_ConvertPropertyFunctor_ConvertSimpleValueToVar(__int64, __int64, __int64, __int64, __int64, __int64);
int BSScript_StructTypeInfo_GetVariableIndex(__int64);
void BSFixedString_ctor(__int64);
void BSFixedString_dtor(__int64);
void BSScript_Variable_Cleanup(__int64);
void BSScript_Variable_Assign(__int64, __int64);
void BSScript_ICachedErrorMessage_ctor(__int64);
void BSScript_ICachedErrorMessage_dtor(__int64);
void BSScript_StructTypeInfo_GetVariable(__int64, __int64, __int64, unsigned char);

static __forceinline void postError(void* obj, void* err)
{
    void** vt = *(void***)obj;
    ((void(*)(void*, void*, int))vt[0x1e8 / 8])(obj, err, 1);
}

int BGSGameScriptObjectBindPolicy_lambda_6431ab12_operator_call(__int64 self, __int64 asElementName, __int64 aElementValue)
{
    struct { __int64 q[8]; } elementVar;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    unsigned int variableIndex;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v1027;
    unsigned char v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1044;
    __int64 v1045;
    __int64 v1046;
    __int64 v1047;
    __int64 v1048;
    __int64 v1049;
    unsigned char convertSimpleValueToVar;
    __int64 v1063;
    __int64 v1064;
    __int64 v1065;
    __int64 v1066;
    __int64 v1067;
    __int64 v1068;
    __int64 v1069;
    __int64 v1083;
    __int64 v1097;
    __int64 v1098;
    __int64 v1099;
    __int64 v1100;
    __int64 v1101;
    __int64 v1102;
    __int64 v1103;
    __int64 v1117;
    __int64 v1118;
    __int64 v1119;
    __int64 v1150;
    __int64 v1164;
    __int64 v1178;
    __int64 v1179;
    __int64 v1180;
    __int64 v1181;
    unsigned int v1182;
    unsigned int v1183;
    __int64 v_lh0;
    __int64 v_l24;
    __int64 v_w_rsp;
    v1006 = (__int64)(*(__int64*)((char*)((__int64)(self))));
    v1007 = (__int64)((__int64)(self));
    v1008 = (__int64)((__int64)(aElementValue));
    v1009 = (__int64)(*(__int64*)((char*)(v1006)));
    v1010 = (__int64)((__int64)(asElementName));
    variableIndex = (int)BSScript_StructTypeInfo_GetVariableIndex((__int64)(v1009));
    v1024 = (unsigned int)((unsigned int)0);
    v1025 = (unsigned int)(variableIndex);
    if (variableIndex != (unsigned int)(-1)) {
        v1026 = (__int64)(*(__int64*)((char*)(v1007)));
        v1027 = (__int64)((__int64)&v_lh0);
        v1028 = (unsigned char)((unsigned char)1);
        v1029 = (__int64)(*(__int64*)((char*)(v1026)));
        v1030 = (__int64)(v1010);
        BSScript_StructTypeInfo_GetVariable((__int64)(v1029), (__int64)(v1027), (__int64)(v1030), (unsigned char)(v1028));
        v1044 = (__int64)(*(__int64*)((char*)(v1007) + 24));
        v1045 = (__int64)(*(__int64*)((char*)(v1007) + 16));
        v1046 = (__int64)((__int64)&elementVar);
        *(__int64*)((char*)((__int64)&elementVar)) = (__int64)(v1024);
        v1047 = (__int64)((__int64)&v_lh0);
        v1048 = (__int64)"Struct variable of property";
        v1049 = (__int64)(v1008);
        *(int*)((char*)((__int64)&elementVar)) = (int)((unsigned int)(v1024));
        *(__int64*)((char*)((__int64)&elementVar) + 8) = (__int64)(v1024);
        convertSimpleValueToVar = (unsigned char)GameScript_ConvertPropertyFunctor_ConvertSimpleValueToVar((__int64)(v1045), (__int64)(v1049), (__int64)(v1047), (__int64)(v1044), (__int64)(v1048), (__int64)(v1046));
        v1063 = (__int64)(*(__int64*)((char*)(v1007) + 8));
        *(unsigned char*)((char*)(v1063)) = (unsigned char)(convertSimpleValueToVar);
        v1064 = (__int64)(*(__int64*)((char*)(v1007) + 8));
        if ((unsigned char)*(unsigned char*)((char*)(v1064)) != (unsigned char)(v1024)) {
            v1065 = (__int64)(*(__int64*)((char*)(v1007) + 32));
            v1066 = (__int64)(v1025 + (__int64)2);
            v1067 = (__int64)((__int64)&elementVar);
            v1068 = (__int64)(v1066 << (unsigned char)4);
            v1069 = (__int64)(v1068 + (__int64)*(__int64*)((char*)(v1065)));
            BSScript_Variable_Assign((__int64)(v1069), (__int64)&elementVar);
        }
        v1083 = (__int64)((__int64)&elementVar);
        BSScript_Variable_Cleanup((__int64)(v1083));
    } else {
        v1097 = (__int64)(*(__int64*)((char*)(v1007) + 40));
        v1098 = (__int64)(v1007 + (__int64)16);
        *(__int64*)((char*)((__int64)&elementVar) + 48) = (__int64)(v1010);
        *(__int64*)((char*)((__int64)&elementVar) + 32) = (__int64)(v1097);
        v1099 = (__int64)(*(__int64*)((char*)(v1007) + 24));
        *(__int64*)((char*)((__int64)&elementVar) + 24) = (__int64)(v1098);
        *(__int64*)((char*)((__int64)&elementVar) + 40) = (__int64)(v1099);
        v1100 = (__int64)(*(__int64*)((char*)(v1007)));
        *(__int64*)((char*)((__int64)&elementVar) + 56) = (__int64)(v1100);
        v1101 = (__int64)(*(__int64*)((char*)(v1098)));
        v1102 = (__int64)((__int64)&elementVar);
        v1103 = (__int64)(*(__int64*)((char*)(v1101) + 16));
        BSScript_ICachedErrorMessage_ctor((__int64)(v1102));
        v1117 = (__int64)((__int64)BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_vftable);
        *(__int64*)((char*)((__int64)&elementVar)) = (__int64)(v1117);
        v1118 = (__int64)((__int64)&elementVar + (__int64)24);
        v1119 = (__int64)((__int64)&elementVar + (__int64)16);
        *(__int64*)((char*)((__int64)&elementVar) + 8) = (__int64)(v1118);
        BSFixedString_ctor((__int64)(v1119));
        postError((void*)v1103, (void*)&elementVar);
        v1150 = (__int64)((__int64)&elementVar + (__int64)16);
        BSFixedString_dtor((__int64)(v1150));
        v1164 = (__int64)((__int64)&elementVar);
        BSScript_ICachedErrorMessage_dtor((__int64)(v1164));
    }
    v1178 = (__int64)(*(__int64*)((char*)(v1007) + 8));
    v1179 = (__int64)((__int64)&v_l24);
    v1180 = (__int64)(*(__int64*)((char*)(v1179) + 40));
    v1181 = (__int64)(*(__int64*)((char*)(v1179) + 48));
    v1182 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1178)) != (unsigned char)(v1024));
    v1183 = (unsigned int)(v1182);
    v_w_rsp = (__int64)(v1179);
    return (int)((int)(v1183));
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_6431ab12_operator_call

// @f4 0x141320d40  game/script/BGSGameScriptObjectBindPolicy.cpp:496
namespace ns_BGSGameScriptObjectBindPolicy_lambda_83812416_operator_call {
struct DiagnosticText
{
    void* data;
};

struct ScriptDiagnosticRecord
{
    void* value;
    void* script;
    void* attachedObject;
};

struct ScriptDiagnosticContext
{
    ScriptDiagnosticRecord* record;
    const char** kind;
    void* memberName;
};

extern void BSFixedString_ctor(DiagnosticText* text);
extern const char* BSFixedString_QString(const void* text);
extern void BSFixedString_dtor(DiagnosticText* text);
extern void BSFixedString_operator_shl(void* output, const char* text);
extern int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

// src: STRING "cannot be initialized because the value is the incorrect type".
void FormatScriptInitializationTypeError(ScriptDiagnosticContext* context, void* arsError)
{
    DiagnosticText attachedName;
    BSFixedString_ctor(&attachedName);
    typedef void* (*GetDescriptionService)(void*);
    void* object = context->record->attachedObject;
    void* service = ((GetDescriptionService)(*static_cast<void***>(object))[51])(object);
    typedef void (*DescribeValue)(void*, void*, DiagnosticText*);
    ((DescribeValue)(*static_cast<void***>(service))[15])(
        service, context->record->value, &attachedName);
    const char* attached = BSFixedString_QString(&attachedName);
    const char* script = BSFixedString_QString(
        static_cast<char*>(context->record->script) + 0x10);
    const char* member = BSFixedString_QString(context->memberName);
    char smsg[512];
    FormatTextBuffer(smsg, 512,
        "%s %s on script %s attached to %s cannot be initialized because the value is the incorrect type",
        *context->kind, member, script, attached);
    BSFixedString_operator_shl(arsError, smsg);
    BSFixedString_dtor(&attachedName);
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_83812416_operator_call

// @f4 0x141320f70  game/script/BGSGameScriptObjectBindPolicy.cpp:545
namespace ns_GameScript_GetScriptedNPCBase {
struct TESForm;

// A form component that holds other forms by slot.
struct SlotComponent {
    bool TESActorBaseData_GetTemplateUseFlag(uint32_t slot);
    TESForm* TESActorBaseData_GetTemplateForm(uint32_t slot);
};

struct TESForm {
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    SlotComponent slots;
};

// Follows slot 9 from form to form for as long as it leads to another form of type 0x2D; returns the last one.
TESForm* GameScript_GetScriptedNPCBase(TESForm* apNPC)
{
    TESForm* result = apNPC;
    for (TESForm* current = apNPC; current;) {
        SlotComponent* slots = &current->slots;
        current = slots->TESActorBaseData_GetTemplateUseFlag(TESActorBaseData::TU_SCRIPT) ? slots->TESActorBaseData_GetTemplateForm(TESActorBaseData::TU_SCRIPT) : 0;
        if (current && current->formType == 0x2D) {
            result = current;
        } else {
            current = 0;
        }
    }
    return result;
}
}   // namespace ns_GameScript_GetScriptedNPCBase

// @f4 0x141321100  game/script/BGSGameScriptObjectBindPolicy.cpp:1125
namespace ns_BGSGameScriptObjectBindPolicy_lambda_a06d8d10_operator_call {
char* BSScript_MergedBoundScript_GetType(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSGameScriptObjectBindPolicy_lambda_a06d8d10_operator_call(char* self, char* akCurObj)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    char* result2 = BSScript_MergedBoundScript_GetType(value1);
    char* result3 = BSScript_MergedBoundScript_GetType((akCurObj + 0x8));
    char* value4 = *reinterpret_cast<char**>(result2);
    char* value5 = *reinterpret_cast<char**>(result3);
    char* value6 = *reinterpret_cast<char**>(self);
    bool value7 = value5 == value4;
    *value6 = value7;
    char* value8 = *reinterpret_cast<char**>(self);
    uint8_t value9 = *value8;
    bool value10 = value9 == 0;
    return value10;
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_a06d8d10_operator_call

// @f4 0x141321170  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptObjectBindPolicy_lambda_25004a50_operator_call {
struct Resource;
struct ResourcePriorityQueue;

struct ResourceManager
{
    unsigned char stateBeforePriorityQueue[0x200];

    ResourcePriorityQueue* PriorityQueue()
    {
        return reinterpret_cast<ResourcePriorityQueue*>(stateBeforePriorityQueue + sizeof(stateBeforePriorityQueue));
    }
};

extern ResourceManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(ResourcePriorityQueue* queue, Resource* resource, uint32_t priority);

struct SetResourcePriority
{
    uint32_t priority;

    bool BGSGameScriptObjectBindPolicy_lambda_25004a50_operator_call(Resource* const& entry) const;
};

bool SetResourcePriority::BGSGameScriptObjectBindPolicy_lambda_25004a50_operator_call(Resource* const& aHandle) const
{
    Resource* resource = aHandle;
    if (resource)
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->PriorityQueue(), resource, priority);
    return false;
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_25004a50_operator_call

// @f4 0x1413211f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptObjectBindPolicy_lambda_8ba19924_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSGameScriptObjectBindPolicy_lambda_8ba19924_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_8ba19924_operator_call

// @f4 0x141321280  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptObjectBindPolicy_lambda_ffcece57_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSGameScriptObjectBindPolicy_lambda_ffcece57_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_ffcece57_operator_call

// @f4 0x1413212d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptObjectBindPolicy_lambda_ffcece57_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptObjectBindPolicy_lambda_ffcece57_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_ffcece57_helper_func_cdecl

// @f4 0x141321350  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptObjectBindPolicy_lambda_17ebe91c_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSGameScriptObjectBindPolicy_lambda_17ebe91c_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_17ebe91c_operator_call

// @f4 0x141321370  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptObjectBindPolicy_lambda_17ebe91c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSGameScriptObjectBindPolicy_lambda_17ebe91c_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_17ebe91c_helper_func_cdecl

// @f4 0x1413213c0  bscore/bstsmallsharedarray.h:386
namespace ns_BSTSmallSharedArray_Add_GameScript {
// One pending object bind: the script object plus its bound script info.  // src: PDB 1.10.155
struct MergedBoundScript
{
    char pad[16];
};

// A queued object bind.  // src: PDB 1.10.155
struct QueuedObject
{
    void* kCreatedObject;           // src: PDB 1.10.155
    MergedBoundScript kBoundInfo;   // src: PDB 1.10.155
};

// Small array that keeps one element inline and moves to the heap from two on.  // src: PDB 1.10.155
struct QueuedObjectArray
{
    unsigned int uiSize;   // src: PDB 1.10.155
    union
    {
        QueuedObject* pExternalStorage;   // src: PDB 1.10.155
        QueuedObject local;
    };
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void GameScript_ObjectBindPolicy_QueuedObject_ctor_BSTSmartPointer(void* pItem, const void* arItemInitializer1, const void* arItemInitializer2);
void* MemoryManager_Allocate(void* aBuffer, size_t uiSize, void* pArg, unsigned char aFlag);
void MemoryManager_Deallocate(void* aBuffer, void* pBlock, unsigned char aFlag);
void MemoryManager_UpdateInitState(void* aBuffer, void* pState);

// Appends one element, growing the storage when a second element arrives.
// QueuedObjectArray::Add  // src: PDB 1.10.155
void BSTSmallSharedArray_Add_GameScript(QueuedObjectArray* array, const void* arItemInitializer1, const void* arItemInitializer2)
{
    unsigned int uiSize = array->uiSize;
    if (uiSize == 0)
    {
        QueuedObject* pLocal = &array->local;
        if (pLocal != nullptr)
            GameScript_ObjectBindPolicy_QueuedObject_ctor_BSTSmartPointer(pLocal, arItemInitializer1, arItemInitializer2);
        array->uiSize = 1;
        return;
    }

    size_t uiNewSize = uiSize + 1;
    array->uiSize = (unsigned int)uiNewSize;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    size_t uiByteSize = uiNewSize * sizeof(QueuedObject);
    QueuedObject* pNew = (QueuedObject*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, uiByteSize, nullptr, false);
    if (uiSize == 1)
    {
        memcpy_s(pNew, uiByteSize, &array->local, sizeof(QueuedObject));
    }
    else
    {
        memcpy_s(pNew, uiByteSize, array->pExternalStorage, (size_t)uiSize * sizeof(QueuedObject));
        QueuedObject* pExternalStorage = array->pExternalStorage;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pExternalStorage, false);
    }

    QueuedObject* pItem = &pNew[uiSize];
    if (pItem != nullptr)
        GameScript_ObjectBindPolicy_QueuedObject_ctor_BSTSmartPointer(pItem, arItemInitializer1, arItemInitializer2);
    array->pExternalStorage = pNew;
}
}   // namespace ns_BSTSmallSharedArray_Add_GameScript

// @f4 0x141321510  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ObjectBindPolicy {
// src: PC_PDB_2019 0x141321510

namespace GameScript {
namespace ObjectBindPolicy {
struct QueuedObject {
    unsigned char pad[8];
    ~QueuedObject();
};
}
}

typedef GameScript::ObjectBindPolicy::QueuedObject QueuedObject;

template <class T>
class BSTSmallSharedArray {
public:
    unsigned int m_count;
    unsigned char _pad0[4];
    T m_elem;
    unsigned char _pad1[0x10];

    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& other);
};

static inline void releaseValue(BSTSmallSharedArray<QueuedObject>* p)
{
    if (p->m_count == 1)
        p->m_elem.~QueuedObject();
}

struct BSTScatterTableDefaultKVStorage {
    template <class K, class V>
    struct Storage { K key; V value; };
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class StoragePolicy>
struct BSTScatterTableEntry : public StoragePolicy::template Storage<K, V> {
    BSTScatterTableEntry* pNext;
};

template <class K, class V, class StoragePolicy, class HashPolicy, class Allocator, unsigned int T_SIZE>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, StoragePolicy> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchExtractValueFunctor {
        mapped_type* m_pDest;
        bool operator()(const entry_type& e) {
            *m_pDest = e.value;
            return true;
        }
    };

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;

    template <class Functor>
    bool ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, Functor& arFunctor) {
        bool bRemoved = false;
        if (apTable) {
            entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry->pNext) {
                entry_type* pPrev = 0;
                do {
                    if (pEntry->key == arKey && arFunctor(*pEntry)) {
                        bRemoved = true;
                        entry_type* pNext = pEntry->pNext;
                        if (pNext == pTerminator) {
                            if (pPrev)
                                pPrev->pNext = pTerminator;
                            pEntry->pNext = 0;
                            releaseValue(&pEntry->value);
                        } else {
                            pEntry->pNext = 0;
                            releaseValue(&pEntry->value);
                            memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                            pNext->pNext = 0;
                        }
                        ++uiFree;
                    } else {
                        pPrev = pEntry;
                        pEntry = pEntry->pNext;
                    }
                } while (!bRemoved && pEntry != pTerminator);
            }
        }
        return bRemoved;
    }
};

typedef BSTScatterTableTraits<
    unsigned __int64,
    BSTSmallSharedArray<QueuedObject>,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage> >,
    8
> ObjectBindTraits;

typedef BSTScatterTableKernel<ObjectBindTraits> ObjectBindKernel;

template bool ObjectBindKernel::ConditionalRemoveAt<ObjectBindKernel::AlwaysMatchExtractValueFunctor>(
    BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage>*,
    unsigned int,
    unsigned __int64 const&,
    ObjectBindKernel::AlwaysMatchExtractValueFunctor&
);
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ObjectBindPolicy

// @f4 0x141321670  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_uint64_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x1413216c0  bscore/bstarrayalg.h:220
namespace ns_Find_unsigned_int64_BSTArrayHeapAllocator_unsigned_int64 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_unsigned_int64_BSTArrayHeapAllocator_unsigned_int64(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_unsigned_int64_BSTArrayHeapAllocator_unsigned_int64

// @f4 0x141321710  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_SimpleValue {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct SimpleValue { uint64_t a; uint64_t b; uint64_t c; };

// the lambda declared in BGSGameScriptObjectBindPolicy.cpp; its operator() is BGSGameScriptObjectBindPolicy_lambda_db77b269_operator_call
struct Functor
{
    BSContainer::ForEachResult BGSGameScriptObjectBindPolicy_lambda_db77b269_operator_call(SimpleValue& value) const;
};

class ScrapHeap;
struct BSScrapArrayAllocator
{
    ScrapHeap* allocator;                 // 0x00
    SimpleValue* data;     // 0x08
    uint32_t capacity;               // 0x10
};

struct Array : BSScrapArrayAllocator, BSTArrayBase
{
    SimpleValue* begin() { return size == 0 ? 0 : data; }
    SimpleValue* end() { return size == 0 ? 0 : data + size; }
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

// src: PC_PDB_2019 0x141321710
BSContainer::ForEachResult Array::ForEach(const Functor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (SimpleValue* it = begin(), *last = end(); it != last; ++it)
    {
        result = functor.BGSGameScriptObjectBindPolicy_lambda_db77b269_operator_call(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_SimpleValue

// @f4 0x141321790  bscore/bstsmallsharedarray.h:201
namespace ns_BSTSmallSharedArray_ForEach_lambda_a06d8d10 {
struct QueuedObject
{
    char pad00[8];
    uint64_t key;               // 0x08
    char pad10[8];
};

struct Pad
{
    uint64_t value;
};

struct SmallArray
{
    uint32_t size;              // 0x00
    char pad04[4];
    QueuedObject* external;   // 0x08 (inline storage starts here when size <= 1)

    QueuedObject* data() { return size > 1 ? external : (QueuedObject*)&external; }

    int BSTSmallSharedArray_ForEach_lambda_a06d8d10(void* visitor);
};

struct Visitor
{
    bool* out;                  // 0x00
    void* key;                  // 0x08
};

uint64_t* BSScript_MergedBoundScript_GetType(void* p) throw();

int SmallArray::BSTSmallSharedArray_ForEach_lambda_a06d8d10(void* arFunctor)
{
    Visitor* visitor = (Visitor*)arFunctor;
    QueuedObject* base = data();
    int result = 1;
    for (uint32_t i = 0; i < size && result == 1; ++i)
    {
        uint64_t* wanted = BSScript_MergedBoundScript_GetType(visitor->key);
        uint64_t* actual = BSScript_MergedBoundScript_GetType(&base[i].key);
        *visitor->out = *actual == *wanted;
        result = *visitor->out == 0;
    }
    return result;
}
}   // namespace ns_BSTSmallSharedArray_ForEach_lambda_a06d8d10

// @f4 0x141321870  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_uint64 {
class Node;

extern "C" void GameScript_ObjectBindPolicy_InitScripts(void* object, Node* element);

class NodeArray
{
public:
    uint32_t BSTArray_ForEach_uint64(NodeArray* target);

    Node** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t NodeArray::BSTArray_ForEach_uint64(NodeArray* functor)
{
    Node** current = count == 0 ? 0 : items;
    Node** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
        GameScript_ObjectBindPolicy_InitScripts(*(void**)functor, *current);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_uint64

// @f4 0x1413218d0  bscore/bstset.h:95
namespace ns_BSTSetBase_ForEach_GameScript {
namespace GameScript {
struct ObjectBindPolicy { void InitScripts(uint64_t a_uiKey); };
struct InitQueuedObjects {
    ObjectBindPolicy& rObjBindPolicy;
    void operator()(uint64_t key) const { rObjBindPolicy.InitScripts(key); }
};
}

struct ScatterEntry { uint64_t key; uint64_t value; };
struct SetBase {
    char pad00[0xc];
    uint32_t count;
    char pad10[0x18];
    ScatterEntry* entries;
};

// src: PC_PDB_2019 0x1413218d0
void BSTSetBase_ForEach_GameScript(SetBase const* _this, GameScript::InitQueuedObjects& arFunctor)
{
    ScatterEntry* p = 0;
    ScatterEntry* end1 = 0;
    if (_this->entries) {
        p = _this->entries;
        end1 = _this->entries + _this->count;
        bool done = false;
        do {
            if (p >= end1) { done = true; break; }
            if (p->value != 0) { done = true; break; }
            ++p;
        } while (!done);
    }
    ScatterEntry* end2 = _this->entries ? _this->entries + _this->count : 0;
    if (p != end2) {
        do {
            arFunctor(p->key);
            do { ++p; } while (p < end1 && p->value == 0);
        } while (p != end2);
    }
}
}   // namespace ns_BSTSetBase_ForEach_GameScript

// @f4 0x141321970  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_RemoveDiskLoadedAliasFunctor {
struct BGSBaseAlias;
struct ObjectBindPolicy;

struct IObjectHandlePolicy {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual uint64_t GetHandleForObject(uint32_t auiTypeID, const void* apObject) const;
};

void BSScript_ObjectBindPolicy_ClearDiskLoadedBoundInfo(ObjectBindPolicy* apPolicy, uint64_t auiHandle);

struct RemoveDiskLoadedAliasFunctor {
    ObjectBindPolicy* pBindPolicy;
    IObjectHandlePolicy* pHandlePolicy;
};

struct AliasArray {
    BGSBaseAlias** pData;
    uint32_t uiCapacity;
    uint32_t uiPad0C;
    uint32_t uiSize;

    BGSBaseAlias** begin() const {
        return uiSize == 0 ? 0 : pData;
    }

    BGSBaseAlias** end() const {
        return uiSize == 0 ? 0 : pData + uiSize;
    }

    int32_t BSTArray_ForEach_RemoveDiskLoadedAliasFunctor(RemoveDiskLoadedAliasFunctor& arFunctor);
};

int32_t AliasArray::BSTArray_ForEach_RemoveDiskLoadedAliasFunctor(RemoveDiskLoadedAliasFunctor& functor) {
    BGSBaseAlias** pCur = begin();
    BGSBaseAlias** pEnd = end();
    for (; pCur != pEnd; ++pCur) {
        BGSBaseAlias* pAlias = *pCur;
        if (pAlias) {
            uint64_t uiHandle = functor.pHandlePolicy->GetHandleForObject(0xa0, pAlias);
            BSScript_ObjectBindPolicy_ClearDiskLoadedBoundInfo(functor.pBindPolicy, uiHandle);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_RemoveDiskLoadedAliasFunctor

// @f4 0x1413219f0  bscore/bstsmallsharedarray.h:201
namespace ns_BSTSmallSharedArray_ForEach_ResolveQueuedObjectFunctor {
struct QueuedObject {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct ItemList {
    uint32_t count;
    uint8_t unk04[4];
    union {
        QueuedObject* items;
        QueuedObject inlineItem;
    };
};

struct ObjectBindPolicy {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void invoke(void* context, QueuedObject* item, void** values, bool flag) = 0;
};

struct ResolveQueuedObjectFunctor {
    void* unk00;
    ObjectBindPolicy* unk08;
};

// src: PC_PDB_2019 0x1413219f0
int BSTSmallSharedArray_ForEach_ResolveQueuedObjectFunctor(ItemList* list, ResolveQueuedObjectFunctor* arFunctor)
{
    uint32_t count = list->count;
    QueuedObject* items;
    if (count > 1)
        items = list->items;
    else
        items = &list->inlineItem;

    for (uint32_t index = 0; index < list->count; ++index) {
        QueuedObject* item = &items[index];
        if (item->unk00 != 0) {
            void** values = &item->unk08;
            if (values[0] != 0 || values[1] != 0)
                arFunctor->unk08->invoke(arFunctor->unk00, item, values, false);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTSmallSharedArray_ForEach_ResolveQueuedObjectFunctor

// @f4 0x141321aa0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_6431ab12 {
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


namespace BSScript {
// A script bound to an object.  src: modding community (Buffout 4 PDB, name)
class BoundScript {
public:
    // A property value.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (0x18 bytes)
    struct SimpleValue {
        uint64_t data[3];
    };
};
}

// A hash table: property names to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class PropertyTable {
public:
    struct Entry {
        BSFixedString key;
        BSScript::BoundScript::SimpleValue value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_6431ab121f50d37dcf41edb9deea62fc_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_6431ab12(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_6431ab121f50d37dcf41edb9deea62fc_: the work done on each property (its type has no name in C++).
struct Work6431ab12 {
    // _lambda_6431ab121f50d37dcf41edb9deea62fc_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult BGSGameScriptObjectBindPolicy_lambda_6431ab12_operator_call(BSFixedString& key, BSScript::BoundScript::SimpleValue& value);

    BSContainer::ForEachResult operator()(BSFixedString& key, BSScript::BoundScript::SimpleValue& value) { return BGSGameScriptObjectBindPolicy_lambda_6431ab12_operator_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void PropertyTable::BSTScatterTableBase_ForEachImpl_lambda_6431ab12<Work6431ab12>(Work6431ab12& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_6431ab12

// @f4 0x141321b40  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_InitQueuedObjects {
extern void GameScript_ObjectBindPolicy_InitScripts(void* apPolicy, uint64_t auiHandle);

namespace {

struct ScatterEntry {
    uint64_t uiKey;
    ScatterEntry* pNext;
};

struct ScatterIterator {
    ScatterEntry* pCurrent;
    ScatterEntry* pEnd;

    ScatterIterator() : pCurrent(0), pEnd(0) {}

    void Start(ScatterEntry* apFirst, ScatterEntry* apLast) {
        pCurrent = apFirst;
        pEnd = apLast;
        bool bFound = false;
        while (!bFound && pCurrent < pEnd) {
            if (pCurrent->pNext) {
                bFound = true;
            } else {
                ++pCurrent;
            }
        }
    }

    void Advance() {
        do {
            ++pCurrent;
        } while (pCurrent < pEnd && pCurrent->pNext == 0);
    }
};

struct InitQueuedObjectsFunctor {
    void* pPolicy;

    void operator()(uint64_t auiHandle) const {
        GameScript_ObjectBindPolicy_InitScripts(pPolicy, auiHandle);
    }
};

struct SetForEachShimFunctor {
    InitQueuedObjectsFunctor* pInner;
};

struct ScatterTable {
    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint64_t uiPad08[3];
    ScatterEntry* pEntries;

    ScatterIterator Begin() const {
        ScatterIterator kIter;
        if (pEntries) {
            kIter.Start(pEntries, pEntries + uiCapacity);
        }
        return kIter;
    }

    ScatterEntry* End() const {
        return pEntries ? pEntries + uiCapacity : 0;
    }
};

}  // namespace

void BSTScatterTableBase_ForEachImpl_InitQueuedObjects(const ScatterTable* apTable, SetForEachShimFunctor* aFunctor) {
    ScatterIterator kIter;
    if (apTable->pEntries) {
        kIter.Start(apTable->pEntries, apTable->pEntries + apTable->uiCapacity);
    }
    ScatterEntry* pEnd = apTable->pEntries ? apTable->pEntries + apTable->uiCapacity : 0;
    while (kIter.pCurrent != pEnd) {
        (*aFunctor->pInner)(kIter.pCurrent->uiKey);
        kIter.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_InitQueuedObjects

// @f4 0x141321be0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_ConvertPropertyFunctor {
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


namespace BSScript {
// A script bound to an object.  src: modding community (Buffout 4 PDB, name)
class BoundScript {
public:
    // A property value.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (0x18 bytes)
    struct SimpleValue {
        uint64_t data[3];
    };
};
}

// A hash table: property names to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class PropertyTable {
public:
    struct Entry {
        BSFixedString key;
        BSScript::BoundScript::SimpleValue value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<GameScript::`anonymous_namespace'::ConvertPropertyFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_ConvertPropertyFunctor(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace GameScript {
namespace {
// Converts each property.  src: modding community (Buffout 4 PDB, name)
struct ConvertPropertyFunctor {
    // ConvertPropertyFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult GameScript_ConvertPropertyFunctor_operator_call(BSFixedString& key, BSScript::BoundScript::SimpleValue& value);

    BSContainer::ForEachResult operator()(BSFixedString& key, BSScript::BoundScript::SimpleValue& value) { return GameScript_ConvertPropertyFunctor_operator_call(key, value); }
};
}
}

// Calls the functor on each used entry until it says to stop.
template <>
void PropertyTable::BSTScatterTableBase_ForEachImpl_ConvertPropertyFunctor<GameScript::ConvertPropertyFunctor>(GameScript::ConvertPropertyFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_ConvertPropertyFunctor

// @f4 0x141321c80  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_QueuedObject {
namespace BSContainer {
enum ForEachResult { kContinue = 1, kStop = 0 };
}

template <class T> class BSTSmallSharedArray { public: unsigned char _pad[0x20]; };

namespace GameScript {
namespace ObjectBindPolicy {
struct QueuedObject { unsigned char _pad[8]; };
struct ResolveObjectListFunctor {
    void* rObjBindPolicy;
    BSContainer::ForEachResult operator()(unsigned __int64, BSTSmallSharedArray<QueuedObject> const&);
};
}
}

struct ScatterEntry {
    unsigned __int64 key;                          // +0x00
    BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject> value; // +0x08 .. 0x27
    unsigned __int64 hash;                         // +0x28
};                                                 // 0x30

struct Table {
    unsigned char _pad0[4];   // +0x00
    unsigned int  count;      // +0x04
    unsigned char _pad1[0x18];// +0x08..0x1f
    ScatterEntry* pTable;     // +0x20
};

// src: PC_PDB_2019 0x141321c80
void BSTScatterTableBase_ForEachImpl_QueuedObject(Table const* _this, GameScript::ObjectBindPolicy::ResolveObjectListFunctor& aFunctor)
{
    ScatterEntry* p = 0;
    ScatterEntry* end1 = 0;
    if (_this->pTable) {
        p = _this->pTable;
        end1 = _this->pTable + _this->count;
        bool done = false;
        do {
            if (p >= end1) { done = true; break; }
            if (p->hash != 0) { done = true; break; }
            p += 1;
        } while (!done);
    }
    ScatterEntry* end2 = _this->pTable ? _this->pTable + _this->count : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (p != end2) {
        do {
            if (result != BSContainer::kContinue) break;
            result = aFunctor(p->key, p->value);
            do { p += 1; } while (p < end1 && p->hash == 0);
        } while (p != end2);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_QueuedObject

// @f4 0x141321d30  bsscript/BSScriptBoundScript.h:302
namespace ns_BSScript_BoundScript_ForEachProperty_GameScript_ConvertPropertyFunctor {
struct Visitor;

struct Elem
{
    char pad00[8];
    char payload[0x18];             // 0x08
};

int GameScript_ConvertPropertyFunctor_operator_call(Visitor* visitor, Elem* elem, void* payload);

struct List
{
    char pad00[0x10];
    uint32_t sizeBytes;               // 0x10
    char pad14[4];
    Elem elems[1];          // 0x18

    int BSScript_BoundScript_ForEachProperty_GameScript_ConvertPropertyFunctor(Visitor* visitor);
};

int List::BSScript_BoundScript_ForEachProperty_GameScript_ConvertPropertyFunctor(Visitor* arFunc)
{
    uint32_t count = sizeBytes >> 3;
    int result = 1;
    for (uint32_t i = 0; i < count && result == 1; ++i)
    {
        Elem* e = &elems[i];
        result = GameScript_ConvertPropertyFunctor_operator_call(arFunc, e, e->payload);
    }
    return result;
}
}   // namespace ns_BSScript_BoundScript_ForEachProperty_GameScript_ConvertPropertyFunctor

// @f4 0x141321da0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptObjectBindPolicy {
struct TableEntry {
    void* key;
    uint32_t value;
    TableEntry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    TableEntry* end;
};

// Looks up a key in a chained table and copies the found value out.
bool BSTScatterTableKernel_GetAt_BGSGameScriptObjectBindPolicy(Table* table, TableEntry* apTable, uint32_t auiHashValue, void** aKey, uint32_t* aValue)
{
    TableEntry* found = 0;
    if (apTable) {
        TableEntry* node = &apTable[(table->size - 1) & auiHashValue];
        if (node && node->next) {
            do {
                if (node->key == *aKey) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool hit = found != 0;
    if (hit) {
        *aValue = found->value;
    }
    return hit;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptObjectBindPolicy

// @f4 0x141321e10  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy {
// Value stored in the table (32 bytes); assigned through its copy routine.
struct TableValue
{
    uint64_t data[4];
};

void BSTSmallSharedArray_operator_assign_GameScript(TableValue* dest, const TableValue* source);

struct TableEntry
{
    uint64_t    key;    // 00
    TableValue  value;  // 08
    TableEntry* next;   // 28
};

// Hash table with chained entries (BSTScatterTable layout).
struct ScatterTable
{
    uint32_t    unk00;      // 00
    uint32_t    capacity;   // 04
    uint64_t    unk08;      // 08
    TableEntry* sentinel;   // 10

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy(TableEntry* entries, uint32_t hash, const uint64_t& key, TableValue& value) const;
};

// Looks up key in its hash chain and copies the value out when found.
bool ScatterTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy(TableEntry* apTable, uint32_t auiHashValue, const uint64_t& aKey, TableValue& aValue) const
{
    TableEntry* found = 0;
    if (apTable)
    {
        TableEntry* entry = &apTable[auiHashValue & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool ok = found != 0;
    if (ok)
        BSTSmallSharedArray_operator_assign_GameScript(&aValue, &found->value);
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy

// @f4 0x141321e80  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_SimpleValue {
struct Heap;
struct BSFixedString {
    const void* pData;
    void BSFixedString_dtor();
};
struct ScatterValue {
    uint64_t content[3];
    void BSScript_BoundScript_SimpleValue_dtor();
};
struct ScatterEntry;
struct ScatterLink {
    ScatterValue value;
    ScatterEntry* next;
};
struct ScatterEntry {
    BSFixedString key;
    ScatterLink link;
};

void ScrapHeap_Deallocate(Heap*, ScatterEntry* entries);
typedef void (*EntryCleanup)(BSFixedString* key, ScatterValue* value);

struct ScatterTable {
    uint32_t settings;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    ScatterEntry* endOfChain;
    Heap* heap;
    ScatterEntry* entries;

    void BSTScatterTableBase_KillTable_SimpleValue(EntryCleanup cleanup, bool releaseStorage);
};

void ScatterTable::BSTScatterTableBase_KillTable_SimpleValue(EntryCleanup aFunctor, bool abFreeMemory)
{
    ScatterLink* link;
    ScatterEntry* entry = entries;
    if (entry) {
        uint32_t remaining = capacity;
        if (remaining) {
            link = &entry->link;
            do {
                --remaining;
                if (link->next) {
                    aFunctor(&entry->key, &link->value);
                    link->next = 0;
                    link->value.BSScript_BoundScript_SimpleValue_dtor();
                    entry->key.BSFixedString_dtor();
                }
                ++entry;
                link = reinterpret_cast<ScatterLink*>(
                    reinterpret_cast<char*>(link) + sizeof(ScatterEntry));
            } while (remaining);
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(heap, entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    freeSlotHint = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_SimpleValue

// @f4 0x141321f40  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_Variable {
struct Variable;

// A script value. src: reasoned name
struct Variable
{
    uint64_t unk00;                 // 0x00
    uint64_t unk08;                 // 0x08
};
void BSFixedString_dtor(void** string);
void BSScript_Variable_Cleanup(Variable*);

// One chained hash-map slot with a string key and a script value.  src: reasoned name
struct MapEntry
{
    void* key;                      // 0x00
    Variable value;       // 0x08
    MapEntry* next;       // 0x18
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry* buckets;    // 0x20
};

typedef void (*EntryCallback)(MapEntry* entry, Variable* value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable_Variable(HashMap* map, EntryCallback aFunctor, bool abFreeMemory)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    aFunctor(entry, &entry->value);
                    entry->next = 0;
                    BSScript_Variable_Cleanup((Variable*)&entry->value);
                    BSFixedString_dtor(&entry->key);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_Variable

// @f4 0x141322000  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_ClearQueuedObjects {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x4];
    int m4;
    int m8;
    int mc;
    uint8_t pad10[0x10];
    Object2* m20;
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18;
};

struct Object3
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    Object4* m10;
    Object5* m18;
    Object6* m20;
};

struct Object4
{
    int m0;
};

struct Object5
{
    int m0;
};

struct Object6
{
    int m0;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

struct StackObj20
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    StackObj30 m10;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void BSScript_MergedBoundScript_dtor(void*);
void BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_Clear(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_Object_dtor(void*);
void BSScript_Object_IncRef(void*);
int BSScript_Object_DecRef(void*);

void BSTScatterTableBase_KillTable_ClearQueuedObjects(Object* apArg1, void* aFunctor, unsigned char abFreeMemory)
{
    StackObj20 tmp;
    Object2* table;
    int count;
    Object3* cur;
    int value;
    void* obj;
    int refs;
    void* value2;
    void* value3;
    void* value4;
    void* value5;
    void* value6;
    void* value7;
    table = apArg1->m20;
    if (table != 0)
    {
        count = apArg1->m4;
        if (count != 0)
        {
            cur = (Object3*)&table->m18;
            do
            {
                count = count - 1;
                if (((Object3*)((uint8_t*)cur - 0x10))->m20 != 0)
                {
                    tmp.m0 = ((Object3*)((uint8_t*)cur - 0x10))->m0;
                    if (tmp.m0 == 1)
                    {
                        obj = ((Object3*)((uint8_t*)cur - 0x10))->m8;
                        (&tmp.m8)[0] = obj;
                        if (obj != 0)
                        {
                            BSScript_Object_IncRef(obj);
                        }
                        value2 = ((Object3*)((uint8_t*)cur - 0x10))->m10;
                        (&tmp.m10.m0)[0] = value2;
                        if (value2 != 0)
                        {
                            _InterlockedIncrement((long*)&((Object4*)value2)->m0);
                        }
                        value3 = ((Object3*)((uint8_t*)cur - 0x10))->m18;
                        (&tmp.m10.m8)[0] = value3;
                        if (value3 != 0)
                        {
                            _InterlockedIncrement((long*)&((Object5*)value3)->m0);
                        }
                    }
                    else
                    {
                        obj = ((Object3*)((uint8_t*)cur - 0x10))->m8;
                        (&tmp.m8)[0] = obj;
                    }
                    BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_Clear(&tmp);
                    if (tmp.m0 == 1)
                    {
                        BSScript_MergedBoundScript_dtor(&tmp.m10);
                        value4 = tmp.m8;
                        if (value4 != 0)
                        {
                            refs = BSScript_Object_DecRef(value4);
                            if (refs == 0)
                            {
                                BSScript_Object_dtor(value4);
                                if (MemoryManager_Instance_uiinitFence != 2)
                                {
                                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                                }
                                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value4, 0);
                            }
                        }
                    }
                    (&((Object3*)((uint8_t*)cur - 0x10))->m20)[0] = 0;
                    if (((Object3*)((uint8_t*)cur - 0x10))->m0 == 1)
                    {
                        BSScript_MergedBoundScript_dtor(cur);
                        value5 = ((Object3*)((uint8_t*)cur - 0x10))->m8;
                        if (value5 != 0)
                        {
                            refs = BSScript_Object_DecRef(value5);
                            if (refs == 0)
                            {
                                BSScript_Object_dtor(value5);
                                if (MemoryManager_Instance_uiinitFence != 2)
                                {
                                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                                }
                                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value5, 0);
                            }
                        }
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x30);
            } while (count != 0);
        }
        if (abFreeMemory != 0)
        {
            value6 = apArg1->m20;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                value7 = apArg1->m20;
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                value6 = value7;
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value6, 0);
            (&apArg1->m4)[0] = 0;
            (&apArg1->m20)[0] = 0;
        }
    }
    else
    {
        (&apArg1->m4)[0] = 0;
    }
    value = apArg1->m4;
    (&apArg1->m8)[0] = value;
    (&apArg1->mc)[0] = value;
}
}   // namespace ns_BSTScatterTableBase_KillTable_ClearQueuedObjects

// @f4 0x1413221d0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_512 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_512

// @f4 0x141322250  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_60_BGSGameScriptObjectBindPolicy {
struct IVirtualMachine;

struct CachedErrorMessage
{
    const void* dispatch;
    const char* message;
    FixedString cachedText;
};

extern const void* const BSScript_Internal_CachedErrorMessageImpl_char_vftable[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);
void BSFixedString_ctor(FixedString* text);
void BSFixedString_dtor(FixedString* text);

struct IVirtualMachine
{
    typedef void (*ReportError)(IVirtualMachine*, CachedErrorMessage*, uint32_t);
    static const size_t reportErrorSlot = 61;
    const ReportError* dispatch;

    void BSScript_IVirtualMachine_PostErrorToLogger_char_60_BGSGameScriptObjectBindPolicy(const char* message, uint32_t severity);
};

void IVirtualMachine::BSScript_IVirtualMachine_PostErrorToLogger_char_60_BGSGameScriptObjectBindPolicy(const char* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessage error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.message = aFunctorOrString;
    error.dispatch = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(&error.cachedText);
    dispatch[reportErrorSlot](this, &error, aSeverity);
    BSFixedString_dtor(&error.cachedText);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_60_BGSGameScriptObjectBindPolicy

// @f4 0x1413222d0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_033381a3 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_033381a3

// @f4 0x141322350  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_172af002 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_172af002

// @f4 0x1413223d0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_83812416 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_83812416

// @f4 0x141322450  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_9ca7a24b {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_9ca7a24b

// @f4 0x1413224d0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ba40e40a {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ba40e40a

// @f4 0x141322550  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_cf21a741 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_cf21a741

// @f4 0x1413225d0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_d261d8e3 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_d261d8e3

// @f4 0x141322650  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ed07b502 {
struct IVirtualMachine;

struct CachedErrorMessage
{
    const void* dispatch;
    const char* message;
    FixedString cachedText;
};

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_vftable[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);
void BSFixedString_ctor(FixedString* text);
void BSFixedString_dtor(FixedString* text);

struct IVirtualMachine
{
    typedef void (*ReportError)(IVirtualMachine*, CachedErrorMessage*, uint32_t);
    static const size_t reportErrorSlot = 61;
    const ReportError* dispatch;

    void BSScript_IVirtualMachine_PostErrorToLogger_lambda_ed07b502(const char* message, uint32_t severity);
};

void IVirtualMachine::BSScript_IVirtualMachine_PostErrorToLogger_lambda_ed07b502(const char* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessage error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.message = aFunctorOrString;
    error.dispatch = BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_vftable;
    BSFixedString_ctor(&error.cachedText);
    dispatch[reportErrorSlot](this, &error, aSeverity);
    BSFixedString_dtor(&error.cachedText);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ed07b502

// @f4 0x1413226d0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::TypeInfo: the raw type word, 8 bytes)
class TypeInfo
{
public:
    enum RawType
    {
        kNone
    };

    TypeInfo()
    {
        uiRaw = 0;
        eRawType = kNone;
    }

    union
    {
        unsigned __int64 uiRaw;
        RawType eRawType;
    };
};

// src: PC_PDB_2019 (BSScript::Variable: type + 8-byte value, copied through the private Assign 0x1426f0fb0)
class Variable
{
public:
    Variable(const Variable& arVariable)
    {
        uiValue = 0;
        Assign(arVariable);
    }
    Variable& operator=(const Variable& arVariable)
    {
        Assign(arVariable);
        return *this;
    }

private:
    void Assign(const Variable& arVariable) throw();   // Q14: declared nothrow (see BSFixedString)

    TypeInfo varType;          // 0x00
    unsigned __int64 uiValue;  // 0x08
};
}

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}

    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BSScript::Variable, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, BSTScatterTableDefaultKVStorage> >, 8>
    StringVariableMapTraits_t;
typedef BSTScatterTableKernel<StringVariableMapTraits_t> StringVariableMapKernel_t;

// src: PC_PDB_2019 0x1413226d0
template bool StringVariableMapKernel_t::SetAt<StringVariableMapKernel_t::NoOpPreviousValueFunctor>(
    StringVariableMapKernel_t::Entry* apTable, unsigned int auiHashValue, const StringVariableMapKernel_t::Key& aKey, const StringVariableMapKernel_t::Value& aValue,
    StringVariableMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy

// @f4 0x141322850  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

struct ValueT {
    char data[32];
    ValueT& BSTSmallSharedArray_operator_assign_GameScript(const ValueT& arOther);
};
struct HandleEntry {
    unsigned __int64 key;
    ValueT value;
    HandleEntry* next;
    void BSTScatterTableEntry_ctor_ObjectBindPolicy(HandleEntry* apNext, const unsigned __int64& aKey, const ValueT& aValue);
};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry_ObjectBindPolicy(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy(HandleEntry* apTable, unsigned int auiHashValue, const unsigned __int64& aKey, const ValueT& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x141322850
bool HandleKernel::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy(HandleEntry* apTable, unsigned int auiHashValue, const unsigned __int64& aKey, const ValueT& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            pEntry->BSTScatterTableEntry_ctor_ObjectBindPolicy(pSentinel, aKey, aValue);
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value.BSTSmallSharedArray_operator_assign_GameScript(aValue);
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry_ObjectBindPolicy(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, pEntry->key, 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        pFree->BSTScatterTableEntry_ctor_ObjectBindPolicy(pEntry->next, aKey, aValue);
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        pEntry->BSTScatterTableEntry_ctor_ObjectBindPolicy(pSentinel, aKey, aValue);
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy

// @f4 0x1413229d0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy {
void BSTScatterTableBase_Rehash_Variable(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_Variable(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy

// @f4 0x141322a60  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy {
void BSTScatterTableBase_Rehash_ObjectBindPolicy(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_ObjectBindPolicy(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy

// @f4 0x141322b10  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_ctor_BGSGameScriptObjectBindPolicy {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_ctor_BGSGameScriptObjectBindPolicy(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSScrapArray_ctor_BGSGameScriptObjectBindPolicy

// @f4 0x141322b40  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSScript_MergedBoundScript_ctor_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSScript::MergedBoundScript>: a BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>.
class BSScript_MergedBoundScriptScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSScript_MergedBoundScriptScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSScript_MergedBoundScriptScrapArray* BSScript_MergedBoundScriptScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 16  /* sizeof(BSScript::MergedBoundScript) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSScript_MergedBoundScript_ctor_uint

// @f4 0x141322bb0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSScript_BoundScript_SimpleValue_ctor {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSScrapArray_BSScript_BoundScript_SimpleValue_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSScrapArray_BSScript_BoundScript_SimpleValue_ctor

// @f4 0x141322be0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BGSGameScriptObjectBindPolicy {
// The allocator constructor of 0x141b10d00 is not declared in the shared headers yet.
void BSTArrayBase_ctor(BSTArrayHeapAllocator* allocator);

// An array head: the heap block at the end, the heap block and element count of
// the array it belongs to in front of it.
// src: reasoned name
struct ArrayHead {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase countBase;
    uint32_t gap;
    BSTArrayHeapAllocator block;
};

ArrayHead* BSTArray_ctor_BGSGameScriptObjectBindPolicy(ArrayHead* array) {
    BSTArrayHeapAllocator* block = &array->block;
    memset(&array->allocator, 0, sizeof(array->allocator) + sizeof(array->countBase));
    BSTArrayBase_ctor(block);
    return array;
}
}   // namespace ns_BSTArray_ctor_BGSGameScriptObjectBindPolicy

// @f4 0x141322c10  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_ctor_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>
class BSScript_MergedBoundScriptScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSScript_MergedBoundScriptScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSScript_MergedBoundScriptScrapBSTArray* BSScript_MergedBoundScriptScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 16  /* sizeof(BSScript::MergedBoundScript) */);
    return this;
}
}   // namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_ctor_uint

// @f4 0x141322c80  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator_ctor {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator_ctor

// @f4 0x141322d00  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_ctor_BSScript_BoundScript_SimpleValue {
extern const char BSTScatterTableKernel_deadbeef_SimpleValue[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_BSScript_BoundScript_SimpleValue(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_SimpleValue;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BSScript_BoundScript_SimpleValue

// @f4 0x141322d60  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_BSFixedString_BSScript_Variable_ctor_uint {
void BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy(void* apThis);

void* BSTDefaultScrapScatterTable_BSFixedString_BSScript_Variable_ctor_uint(void* apThis)
{
	BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BSFixedString_BSScript_Variable_ctor_uint

// @f4 0x141322d80  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_BSFixedString_BSScript_Variable_ctor_BGSGameScriptObjectBindPolicy {
extern const char BSTScatterTableKernel_deadbeef_Variable[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_BSFixedString_BSScript_Variable_ctor_BGSGameScriptObjectBindPolicy(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_Variable;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BSFixedString_BSScript_Variable_ctor_BGSGameScriptObjectBindPolicy

// @f4 0x141322de0  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSFixedString_BSScript_BoundScript_BGSGameScriptObjectBindPolicy {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_SimpleValue;
void MemoryManager_UpdateInitState(void*,uint32_t*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_BSFixedString_BSScript_BoundScript_BGSGameScriptObjectBindPolicy(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_SimpleValue;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, (uint32_t*)&MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_BSScript_BoundScript_BGSGameScriptObjectBindPolicy

// @f4 0x141322e40  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_BSFixedString_BSScript_Variable_BSTDefaultScrapScatterTable_uint {
void BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy(void*);

void* BSTHashMapBase_ctor_BSFixedString_BSScript_Variable_BSTDefaultScrapScatterTable_uint(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_BSScript_Variable_BSTDefaultScrapScatterTable_uint

// @f4 0x141322e60  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy {
class HeapManager;
class ScrapHeap;
struct ScatterTableEntry;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern ScatterTableEntry BSTScatterTableKernel_deadbeef_Variable;

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(HeapManager* manager);

struct ScrapScatterTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    ScatterTableEntry* sentinel;
    ScrapHeap* heap;
    ScatterTableEntry* entries;
    ScrapScatterTable* BSTHashMapBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy();
};

// Sets up an empty table whose entries come from the thread's scrap heap.
ScrapScatterTable* ScrapScatterTable::BSTHashMapBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy()
{
    capacity = 0;
    freeCount = 0;
    freeOffset = 0;
    sentinel = &BSTScatterTableKernel_deadbeef_Variable;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScatterTableEntry** slot = &entries;
    *slot = 0;
    return this;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy

// @f4 0x141322ec0  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSScript_BoundScript_BGSGameScriptObjectBindPolicy {
extern const char BSTScatterTableKernel_deadbeef_SimpleValue[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_BSFixedString_BSScript_BoundScript_BGSGameScriptObjectBindPolicy(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_SimpleValue;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSScript_BoundScript_BGSGameScriptObjectBindPolicy

// @f4 0x141322f20  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy {
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_Variable;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[3];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x20)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t auiSize)
    : capacity(CalcPow2Cap(auiSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_Variable),
      lastFreeIndex(capacity)
{
    storage.entries = auiSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (auiSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy

// @f4 0x141323010  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy_2 {
extern const char BSTScatterTableKernel_deadbeef_Variable[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy_2(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_Variable;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy_2

// @f4 0x141323070  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable_ctor {
// The BSFixedString copy constructor.  src: traced callee
extern "C" void BSFixedString_ctor_2(void* pString, void* pSource);

// The inner object's initialiser.  src: traced callee
extern "C" void BSScript_Variable_Assign(void* pInner, void* pArg);

// The inner object: two overlapping zero views and a second word.
// src: reasoned name
struct Variable {
    union {
        uint64_t VarType;   // +0x00
        uint32_t VarType_uData_eRawType;  // +0x00
    };
    uint64_t uiValue;       // +0x08
};

// The object holding the string and the inner object.  src: reasoned name
struct StringAndInner {
    uint64_t m_string;         // +0x00
    Variable m_inner;       // +0x08
};

// Copies the string and initialises the inner object.  src: reasoned name
StringAndInner* BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable_ctor(StringAndInner* self, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(self, aKey);

    Variable* pInner = &self->m_inner;
    pInner->VarType = 0;
    pInner->VarType_uData_eRawType = 0;
    pInner->uiValue = 0;

    BSScript_Variable_Assign(pInner, aValue);
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable_ctor

// @f4 0x1413230b0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_ObjectBindPolicy {
uint64_t GameScript_ObjectBindPolicy_QueuedObject_ctor_BGSGameScriptObjectBindPolicy(uint64_t, uint64_t);

uint64_t BSTScatterTableDefaultKVStorage_ctor_ObjectBindPolicy(uint64_t self, uint64_t aKey, uint64_t aValue)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(aKey);
    *reinterpret_cast<uint64_t*>(self) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(aValue);
    *reinterpret_cast<uint32_t*>(self + 0x8) = value3;
    if (!(value3 != 1)) {
        if (!((self + 16) == 0)) {
            GameScript_ObjectBindPolicy_QueuedObject_ctor_BGSGameScriptObjectBindPolicy((self + 16), aValue + 0x8);
            return self;
        }
        return self;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(aValue + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x10) = value5;
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_ObjectBindPolicy

// @f4 0x141323100  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_Variable {
// Copies a BSFixedString into the object's first member.  src: shared symbol map (0x141b41d70)
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

// Initializes the stream member at self+8 from the description at arg4.  src: reasoned name
extern "C" void BSScript_Variable_Assign(void* member, void* description);

// The head of the stream member: either a pointer or a dword, whichever the source selects.
union MemberHead {
    volatile uint64_t pointer;
    volatile uint32_t value;
};

// The stream member: the head at 0x00 and its second pointer at 0x08.  src: reasoned name
struct MemberState {
    MemberHead head;        // 0x00
    volatile uint64_t tail; // 0x08
};

// The object being built: the name at 0x00, the stream member at 0x08 and the owner pointer at 0x18.
// src: reasoned name
struct InfoStreamOwner {
    void* name;           // 0x00 (BSFixedString)
    MemberState member;   // 0x08
    void* field18;        // 0x18
};

// Builds the owner around the supplied name, stream description and owner pointer.  src: reasoned name
void* InfoStreamOwner_Init(InfoStreamOwner* self, void* apNext, const void* aKey, void* aValue)
{
    BSFixedString_ctor_2(&self->name, aKey);

    MemberState* member = &self->member;
    member->head.pointer = 0;
    member->head.value = 0;
    member->tail = 0;
    BSScript_Variable_Assign(member, aValue);

    self->field18 = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_Variable

// @f4 0x141323150  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_ObjectBindPolicy {
// BSTScatterTableEntry constructor for unsigned __int64 key and BSTSmallSharedArray value // src: PDB 1.10.155

struct BSTSmallSharedArray_QueuedObject {
    uint32_t uiSize;
    uint32_t pad04;
    uint64_t data;
};

struct BSTScatterTableEntry {
    uint64_t Key;        // +0x00
    uint32_t uiSize;     // +0x08
    uint32_t pad0c;      // +0x0c
    uint64_t Value;      // +0x10
    uint64_t pad18;      // +0x18
    uint64_t pNext;      // +0x20
    uint64_t pad28;      // +0x28
};

void GameScript_ObjectBindPolicy_QueuedObject_ctor_BGSGameScriptObjectBindPolicy(void* dest, const void* src);

BSTScatterTableEntry* BSTScatterTableEntry_ctor_ObjectBindPolicy(
    BSTScatterTableEntry* self,
    BSTScatterTableEntry* apNext,
    const uint64_t* aKey,
    const BSTSmallSharedArray_QueuedObject* aValue)
{
    self->Key = *aKey;
    uint32_t uiSize = aValue->uiSize;
    self->uiSize = uiSize;
    if (uiSize == 1) {
        void* pValue = (char*)self + 0x10;
        if (pValue != nullptr) {
            GameScript_ObjectBindPolicy_QueuedObject_ctor_BGSGameScriptObjectBindPolicy(pValue, (const void*)((char*)aValue + 8));
            self->pad28 = (uint64_t)apNext;
            return self;
        }
        self->pad28 = (uint64_t)apNext;
        return self;
    }
    uint64_t value = aValue->data;
    self->Value = value;
    uint64_t* pNextSlot = &self->pad28;
    *pNextSlot = (uint64_t)apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_ObjectBindPolicy

// @f4 0x141323250  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_SimpleValue {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_SimpleValue(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_SimpleValue

// @f4 0x141323290  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_Variable {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_Variable(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_Variable

// @f4 0x1413232d0  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_BSFixedString_BSScript_BoundScript_SimpleValue_ctor_BGSGameScriptObjectBindPolicy {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_SimpleValue;
void MemoryManager_UpdateInitState(void*,uint32_t*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BSFixedString_BSScript_BoundScript_SimpleValue_ctor_BGSGameScriptObjectBindPolicy(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_SimpleValue;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, (uint32_t*)&MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSScript_BoundScript_SimpleValue_ctor_BGSGameScriptObjectBindPolicy

// @f4 0x141323330  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_BSFixedString_BSScript_Variable_ctor_uint {
void BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy(void*);

void* BSTScrapHashMap_BSFixedString_BSScript_Variable_ctor_uint(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSScript_Variable_ctor_uint

// @f4 0x141323350  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_BSFixedString_BSScript_Variable_ctor_BGSGameScriptObjectBindPolicy {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_Variable;
void MemoryManager_UpdateInitState(void*,uint32_t*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BSFixedString_BSScript_Variable_ctor_BGSGameScriptObjectBindPolicy(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_Variable;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, (uint32_t*)&MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSScript_Variable_ctor_BGSGameScriptObjectBindPolicy

// @f4 0x1413233b0  bscore/bstsmallsharedarray.h:111
namespace ns_BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_ctor {
uint64_t GameScript_ObjectBindPolicy_QueuedObject_ctor_BGSGameScriptObjectBindPolicy(uint64_t, uint64_t);

uint64_t BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_ctor(uint64_t self, uint64_t arOther)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arOther);
    *reinterpret_cast<uint32_t*>(self) = value1;
    if (!(value1 != 1)) {
        if (!((self + 8) == 0)) {
            GameScript_ObjectBindPolicy_QueuedObject_ctor_BGSGameScriptObjectBindPolicy((self + 8), (arOther + 8));
            return self;
        }
        return self;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arOther + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x8) = value3;
    return self;
}
}   // namespace ns_BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_ctor

// @f4 0x141323450  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_ctor

// @f4 0x141323490  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_ctor

// @f4 0x1413234d0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_ctor

// @f4 0x141323510  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_ctor

// @f4 0x141323550  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_ctor

// @f4 0x141323590  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_ctor

// @f4 0x1413235d0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_ctor

// @f4 0x141323610  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_ctor

// @f4 0x141323740
namespace ns_GameScript_ObjectBindPolicy_QueuedObject_ctor_BGSGameScriptObjectBindPolicy {
void BSScript_Object_IncRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* GameScript_ObjectBindPolicy_QueuedObject_ctor_BGSGameScriptObjectBindPolicy(char* self, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>(self) = value1;
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        BSScript_Object_IncRef(value2);
    }
    char* value5 = *reinterpret_cast<char**>((arg1 + 0x8));
    *reinterpret_cast<char**>((self + 0x8)) = value5;
    char* value6 = *reinterpret_cast<char**>((arg1 + 0x8));
    if (value6 != 0) {
        long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>(value6));
    }
    char* value8 = *reinterpret_cast<char**>((arg1 + 0x10));
    *reinterpret_cast<char**>((self + 0x10)) = value8;
    char* value9 = *reinterpret_cast<char**>((arg1 + 0x10));
    if (value9 != 0) {
        long interlockedIncrement2 = _InterlockedIncrement(reinterpret_cast<long*>(value9));
    }
    return self;
}
}   // namespace ns_GameScript_ObjectBindPolicy_QueuedObject_ctor_BGSGameScriptObjectBindPolicy

// @f4 0x1413237a0  game/script/BGSGameScriptObjectBindPolicy.h:144
namespace ns_GameScript_ObjectBindPolicy_QueuedObject_ctor_BSTSmartPointer {
void BSScript_Object_IncRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* GameScript_ObjectBindPolicy_QueuedObject_ctor_BSTSmartPointer(char* self, char* akCreatedObject, char* akBoundInfo)
{
    char* value1 = *reinterpret_cast<char**>(akCreatedObject);
    *reinterpret_cast<char**>(self) = value1;
    char* value2 = *reinterpret_cast<char**>(akCreatedObject);
    if (value2 != 0) {
        BSScript_Object_IncRef(value2);
    }
    char* value5 = *reinterpret_cast<char**>(akBoundInfo);
    *reinterpret_cast<char**>((self + 0x8)) = value5;
    char* value6 = *reinterpret_cast<char**>(akBoundInfo);
    if (value6 != 0) {
        long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>(value6));
    }
    char* value8 = *reinterpret_cast<char**>((akBoundInfo + 0x8));
    *reinterpret_cast<char**>((self + 0x10)) = value8;
    char* value9 = *reinterpret_cast<char**>((akBoundInfo + 0x8));
    if (value9 != 0) {
        long interlockedIncrement2 = _InterlockedIncrement(reinterpret_cast<long*>(value9));
    }
    return self;
}
}   // namespace ns_GameScript_ObjectBindPolicy_QueuedObject_ctor_BSTSmartPointer

// @f4 0x141323870
namespace ns_BSScrapArray_dtor_BoundScript {
void BSTArray_Clear_BSScript_BoundScript(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSScrapArray_dtor_BoundScript(void* apArg1)
{
    BSTArray_Clear_BSScript_BoundScript(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSScrapArray_dtor_BoundScript

// @f4 0x141323890
namespace ns_BSScrapArray_BSScript_BoundScript_SimpleValue_dtor {
struct ArrayEntry
{
    void BSScript_BoundScript_SimpleValue_dtor();

    void* unk00;
    void* unk08;
    void* unk10;
};

void BSTArrayBase_dtor(BSTArrayBase* base);

struct EntryArray : BSScrapArrayAllocator, BSTArrayBase
{
    void BSScrapArray_BSScript_BoundScript_SimpleValue_dtor();
};

// Destroys every entry, frees the block and tears down the array base.
void EntryArray::BSScrapArray_BSScript_BoundScript_SimpleValue_dtor()
{
    ArrayEntry* items = static_cast<ArrayEntry*>(data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].BSScript_BoundScript_SimpleValue_dtor();
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSScript_BoundScript_SimpleValue_dtor

// @f4 0x1413238f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BoundScript {
void BSTArray_Clear_BSScript_BoundScript(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor_BoundScript(void* apArg1)
{
    BSTArray_Clear_BSScript_BoundScript(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSTArray_dtor_BoundScript

// @f4 0x141323910  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator_dtor {
struct Object
{
    uint8_t unknown000[8];
    uint8_t* elements;
    uint8_t unknown010[8];
    uint32_t count;
};

void BSScript_BoundScript_SimpleValue_dtor(uint8_t* element);
void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator_dtor(Object* object)
{
    uint8_t* element = object->elements;
    if (element != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                BSScript_BoundScript_SimpleValue_dtor(element);
                element += 0x18;
                --remaining;
            } while (remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace ns_BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator_dtor

// @f4 0x141323a00  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BoundScript {
extern "C" void BSTScatterTableKernel_NoOpFunctor_SimpleValue(void* key, void* value);
extern "C" void ScrapHeap_Deallocate(void* scrapHeap, void* table);
extern "C" void BSFixedString_dtor(void* string);
extern "C" void BSScript_BoundScript_SimpleValue_dtor(void* value);

struct ScrapHeap;

// src: PDB 1.10.155
struct SimpleValue {
    uint32_t eType : 16;
    int32_t eDiffType : 16;
    uint64_t data[2];
};

struct Entry;

// The value and the entry's chain pointer share one storage slot.
struct ValueSlot {
    SimpleValue value;
    Entry* pNext;
};

// src: PDB 1.10.155
struct Entry {
    BSFixedString Key;
    ValueSlot slot;
};

// src: PDB 1.10.155
struct ScatterTableBase {
    char gap0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    ScrapHeap* pThreadScrapHeap;
    Entry* pTable;
};

void BSTScatterTableBase_dtor_BoundScript(ScatterTableBase* table)
{
    Entry* pEntry = table->pTable;
    if (pEntry != nullptr)
    {
        uint32_t uiSize = table->uiSize;
        if (uiSize != 0)
        {
            ValueSlot* pSlot = &pEntry->slot;
            do
            {
                --uiSize;
                if (pSlot->pNext != nullptr)
                {
                    BSTScatterTableKernel_NoOpFunctor_SimpleValue(pEntry, &pSlot->value);
                    pSlot->pNext = nullptr;
                    BSScript_BoundScript_SimpleValue_dtor(&pSlot->value);
                    BSFixedString_dtor(&pEntry->Key);
                }
                ++pEntry;
                pSlot = (ValueSlot*)((char*)pSlot + sizeof(Entry));
            } while (uiSize != 0);
        }
        ScrapHeap_Deallocate(table->pThreadScrapHeap, table->pTable);
        table->uiSize = 0;
        table->uiFree = 0;
        table->pTable = nullptr;
        table->uiLastFree = 0;
    }
    else
    {
        table->uiSize = 0;
        table->uiFree = 0;
        table->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BoundScript

// @f4 0x141323ac0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_Variable {
struct Count {
    uint32_t lo;
    uint32_t hi;
};

// A nested record held by each entry.
struct SubRecord {
    char unk00[0x10];
    void* ref;
};

// Each entry in the owner's table is 0x20 bytes.
struct Entry {
    void* unk00;
    SubRecord sub;
};

// The container that owns the entry table.
struct Owner {
    uint32_t unk00;
    Count count;
    uint32_t unk0c;
    uint64_t unk10;
    void* holder;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_Variable(Entry* entry, SubRecord* sub);
void BSScript_Variable_Cleanup(SubRecord* sub);
void BSFixedString_dtor(Entry* entry);
void ScrapHeap_Deallocate(void* holder, Entry* entries);

void BSTScatterTableBase_dtor_Variable(Owner* self)
{
    Entry* entry = self->entries;
    if (entry != nullptr) {
        uint32_t remaining = self->count.lo;
        if (remaining != 0) {
            SubRecord* sub = &entry->sub;
            while (remaining--) {
                if (sub->ref != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_Variable(entry, sub);
                    sub->ref = nullptr;
                    BSScript_Variable_Cleanup(sub);
                    BSFixedString_dtor(entry);
                }
                entry = (Entry*)((char*)entry + sizeof(Entry));
                sub = (SubRecord*)((char*)sub + sizeof(Entry));
            }
        }
        ScrapHeap_Deallocate(self->holder, self->entries);
        self->count.lo = 0;
        self->count.hi = 0;
        self->entries = nullptr;
        self->unk0c = 0;
    } else {
        self->count.lo = 0;
        self->count.hi = 0;
        self->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_Variable

// @f4 0x141323b80
namespace ns_BSTScatterTableDefaultKVStorage_dtor_SimpleValue {
// BSFixedString destructor.
void BSFixedString_dtor(FixedString* string);
// Destructor of the member at +8.
void BSScript_BoundScript_SimpleValue_dtor(void* member);

// A named entry: the name, then its data.
struct NamedEntry {
    FixedString name;  // 00
    char data[8];               // 08

    void BSTScatterTableDefaultKVStorage_dtor_SimpleValue();
};

// Destructor: destroy the data, then the name.
void NamedEntry::BSTScatterTableDefaultKVStorage_dtor_SimpleValue()
{
    BSScript_BoundScript_SimpleValue_dtor(data);
    BSFixedString_dtor(&name);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_SimpleValue

// @f4 0x141323ba0
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable_dtor {
// BSFixedString destructor.
void BSFixedString_dtor(FixedString* string);
// Destructor of the member at +8.
void BSScript_Variable_Cleanup(void* member);

// A named entry: the name, then its data.
struct NamedEntry {
    FixedString name;  // 00
    char data[8];               // 08

    void BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable_dtor();
};

// Destructor: destroy the data, then the name.
void NamedEntry::BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable_dtor()
{
    BSScript_Variable_Cleanup(data);
    BSFixedString_dtor(&name);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable_dtor

// @f4 0x141323be0  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_SimpleValue {
void BSFixedString_dtor(char*);
void BSScript_BoundScript_SimpleValue_dtor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableEntry_dtor_SimpleValue(char* self)
{
    *reinterpret_cast<char**>((self + 0x20)) = 0;
    BSScript_BoundScript_SimpleValue_dtor((self + 0x8));
    BSFixedString_dtor(self);
}
}   // namespace ns_BSTScatterTableEntry_dtor_SimpleValue

// @f4 0x141323c10  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_Variable {
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

struct Variant
{
    char data[0x10];
};

void BSScript_Variable_Cleanup(Variant* value) throw();

struct Entry
{
    BSFixedString name;         // 0x00
    Variant value;    // 0x08
    void* extra;                // 0x18

    void BSTScatterTableEntry_dtor_Variable() throw();
};

void Entry::BSTScatterTableEntry_dtor_Variable() throw()
{
    extra = 0;
    BSScript_Variable_Cleanup(&value);
    name.~BSFixedString();
}
}   // namespace ns_BSTScatterTableEntry_dtor_Variable

// @f4 0x141323cd0  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_BSScript_Struct_BSTSmartPointerIntrusiveRefCount_dtor {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSScript_Struct_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void*,uint32_t*);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_BSScript_Struct_BSTSmartPointerIntrusiveRefCount_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSScript_Struct_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, (uint32_t*)&MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSTSmartPointer_BSScript_Struct_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x141323d50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_dtor

// @f4 0x141323d70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_dtor

// @f4 0x141323d90
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}

// @f4 0x141323db0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_dtor

// @f4 0x141323dd0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_dtor

// @f4 0x141323df0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_dtor

// @f4 0x141323e10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_dtor

// @f4 0x141323e30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_dtor

// @f4 0x141323e90
namespace ns_GameScript_ObjectBindPolicy_QueuedObject_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class MergedBoundScript
{
public:
    ~MergedBoundScript() throw();

    void* pkChildScript;
};

class Object
{
public:
    ~Object() throw();
    int BSScript_Object_DecRef() throw();

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }
};

struct QueuedObject
{
    Object* shared;   // 0x00
    MergedBoundScript member;    // 0x08
};

void GameScript_ObjectBindPolicy_QueuedObject_dtor(QueuedObject* holder)
{
    holder->member.~MergedBoundScript();
    Object* shared = holder->shared;
    if (shared && shared->BSScript_Object_DecRef() == 0)
        delete shared;
}
}   // namespace ns_GameScript_ObjectBindPolicy_QueuedObject_dtor

// @f4 0x141323f00  bsscript/BSScriptStruct.h:40
namespace ns_BSScript_Struct_operator_delete {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSScript_Struct_operator_delete(void* apMem)
{
    if (apMem != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apMem, 0);
    }
}
}   // namespace ns_BSScript_Struct_operator_delete

// @f4 0x141324010  bssystem/BSTSmartPointer.h:194
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    RefCounted* object;

    SmartPointer* BSTSmartPointer_operator_assign_BGSGameScriptObjectBindPolicy(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_BGSGameScriptObjectBindPolicy(const SmartPointer& other)
{
    RefCounted* newObject = other.object;
    RefCounted* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}

// @f4 0x141324050  bsscript/BSScriptBoundScript.h:250
namespace ns_BSScript_MergedBoundScript_operator_assign {
void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(NiObject* object1, NiObject* object2);

NiObject* BSScript_MergedBoundScript_operator_assign(NiObject* object1, NiObject* arkOther)
{
    BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(object1, arkOther);
    BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8),
                   reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(arkOther) + 8));
    return object1;
}
}   // namespace ns_BSScript_MergedBoundScript_operator_assign

// @f4 0x1413240a0
namespace ns_GameScript_ObjectBindPolicy_QueuedObject_operator_assign {
// Smart-pointer assignment helpers. // src: PDB 1.10.155
extern "C" void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(void* aDest, const void* aSrc);
extern "C" void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(void* aDest, const void* aSrc);

// src: PDB 1.10.155 - BSScript::MergedBoundScript.
struct QueuedObjectBoundInfo
{
    void* pkChildScript;   // src: PDB 1.10.155
    void* pkParentScript;  // src: PDB 1.10.155

    QueuedObjectBoundInfo& operator=(const QueuedObjectBoundInfo& other)
    {
        BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(&pkChildScript, &other.pkChildScript);
        BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(&pkParentScript, &other.pkParentScript);
        return *this;
    }
};

// src: PDB 1.10.155 - GameScript::ObjectBindPolicy::QueuedObject.
struct QueuedObject
{
    void* kCreatedObject;                 // src: PDB 1.10.155
    QueuedObjectBoundInfo kBoundInfo;     // src: PDB 1.10.155
};

// GameScript::ObjectBindPolicy::QueuedObject::operator=  // src: PDB 1.10.155
QueuedObject& GameScript_ObjectBindPolicy_QueuedObject_operator_assign(QueuedObject* self, const QueuedObject& other)
{
    BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(&self->kCreatedObject, &other.kCreatedObject);
    self->kBoundInfo = other.kBoundInfo;
    return *self;
}
}   // namespace ns_GameScript_ObjectBindPolicy_QueuedObject_operator_assign

// @f4 0x1413242a0  bscore/bstset.h:136
namespace ns_BSTSetBase_SetForEachShimFunctor_operator_call_uint64 {
void GameScript_ObjectBindPolicy_InitScripts(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t BSTSetBase_SetForEachShimFunctor_operator_call_uint64(char* self, char* akKey)
{
    char* v1 = *reinterpret_cast<char**>(self);
    char* v2 = *reinterpret_cast<char**>(akKey);
    char* v3 = *reinterpret_cast<char**>(v1);
    GameScript_ObjectBindPolicy_InitScripts(v3, v2);
    return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachShimFunctor_operator_call_uint64

// @f4 0x1413242c0  bscore/BSTScatterTable.h:137
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_GameScript {
void BSTSmallSharedArray_operator_assign_GameScript(void*, void*);

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_GameScript(void* apArg1, void* apArg2, void* arValue)
{
    BSTSmallSharedArray_operator_assign_GameScript(*(void**)apArg1, arValue);
    return true;
}
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_GameScript

// @f4 0x1413242e0  game/script/BGSGameScriptObjectBindPolicy.cpp:523
namespace ns_GameScript_RemoveDiskLoadedAliasFunctor_operator_call {
void BSScript_ObjectBindPolicy_ClearDiskLoadedBoundInfo(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GameScript_RemoveDiskLoadedAliasFunctor_operator_call(char* arg0, char* apkAlias)
{
    if (apkAlias != 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
        char* value2 = *reinterpret_cast<char**>(value1);
        char* result3 = (*reinterpret_cast<char* (***)(char*, uint32_t, char*)>(value1))[7](value1, 0xA0, apkAlias);
        char* value4 = *reinterpret_cast<char**>(arg0);
        BSScript_ObjectBindPolicy_ClearDiskLoadedBoundInfo(value4, result3);
    }
    return BSContainer::Continue;
}
}   // namespace ns_GameScript_RemoveDiskLoadedAliasFunctor_operator_call

// @f4 0x141324320
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SimpleValue {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x17];
    void* m20; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSScript_BoundScript_SimpleValue_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_SimpleValue(Object* apArg1, int apArg2)
{
    apArg1->m20 = 0;
    BSScript_BoundScript_SimpleValue_dtor(&apArg1->m8, apArg2);
    BSFixedString_dtor(apArg1);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SimpleValue

// @f4 0x141324390
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Variable {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* m18; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSScript_Variable_Cleanup(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_Variable(Object* apArg1, int apArg2)
{
    apArg1->m18 = 0;
    BSScript_Variable_Cleanup(&apArg1->m8, apArg2);
    BSFixedString_dtor(apArg1);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Variable

// @f4 0x141324400
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ObjectBindPolicy {
// src: PC_PDB_2019 0x141324400
// Game/Script/BGSGameScriptObjectBindPolicy.cpp
// BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,
//                      BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace GameScript
{
namespace ObjectBindPolicy
{
struct QueuedObject
{
    ~QueuedObject();

    unsigned __int64 uiHandle;
    void* pObject;
    unsigned int uiFlags;
};
}
}

// A shared array that stores a single element in place.
template <class T>
struct BSTSmallSharedArray
{
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1)
            reinterpret_cast<T*>(&kData)->~T();
    }

    unsigned int uiSize;
    // One element is stored in place; more live in a shared heap block.
    union
    {
        T* pHeap;
        unsigned __int64 auiLocal[(sizeof(T) + 7) / 8];
    } kData;
};

template <class KEY, class VALUE, class STORAGE>
struct BSTScatterTableEntry
{
    ~BSTScatterTableEntry() { pNext = 0; }

    KEY kKey;
    VALUE kValue;
    BSTScatterTableEntry* pNext;
};


typedef BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,
                             BSTScatterTableDefaultKVStorage> QueuedObjectEntry;

void* BSTScatterTableEntry_scalar_deleting_dtor_ObjectBindPolicy(QueuedObjectEntry* pEntry, unsigned int uiFlags)
{
    pEntry->~QueuedObjectEntry();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pEntry, false);
    return pEntry;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ObjectBindPolicy

// @f4 0x141324470
namespace ns_BSTSmartPointer_scalar_deleting_dtor_BoundScript {
struct Object;
struct BoundScript;

struct Object
{
    BoundScript* m0; // +0x0
};

struct BoundScript
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSScript_BoundScript_ClearProperties(void*, int);

Object* BSTSmartPointer_scalar_deleting_dtor_BoundScript(Object* apArg1, int apArg2)
{
    void* value6 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        BoundScript* value = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m0) == 0)
        {
            BSScript_BoundScript_ClearProperties(value, apArg2);
            BSFixedString_dtor(&value->m8);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
        value6 = value;
    }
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
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_BoundScript

// @f4 0x141324520
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_033381a3 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* capture;
    void* message;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_033381a3

// @f4 0x141324590
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_172af002 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* capture;
    void* message;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_172af002

// @f4 0x141324600
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_83812416 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* capture;
    void* message;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_83812416

// @f4 0x141324670
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_9ca7a24b {
struct ErrorDetails;


struct CachedErrorMessage
{
    const void* dispatch;
    const ErrorDetails* details;
    FixedString message;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSFixedString_dtor(FixedString*);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage*);
void MemoryManager_UpdateInitState(MemoryManager*, int32_t* state);
void MemoryManager_Deallocate(MemoryManager*, void* allocation, bool aligned);

CachedErrorMessage* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_9ca7a24b(CachedErrorMessage* error, uint32_t deletionFlags)
{
    BSFixedString_dtor(&error->message);
    BSScript_ICachedErrorMessage_dtor(error);

    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, error, false);
    }
    return error;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_9ca7a24b

// @f4 0x1413246e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ba40e40a {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* capture;
    void* message;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ba40e40a

// @f4 0x141324750
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_cf21a741 {
// The cached error message object of a script lambda: its base part, then a member at +0x10.
struct CachedErrorMessage
{
    void* vtable;
    void* unk08;
    void* message;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSFixedString_dtor(void** member);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* object);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Scalar deleting destructor: tears the object down and frees it when bit 0 of the flags is set.
CachedErrorMessage* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_cf21a741(CachedErrorMessage* object, unsigned int deleteFlags)
{
    BSFixedString_dtor(&object->message);
    BSScript_ICachedErrorMessage_dtor(object);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_cf21a741

// @f4 0x1413247c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_d261d8e3 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* capture;
    void* message;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_d261d8e3

// @f4 0x141324830
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ed07b502 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* capture;
    void* message;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ed07b502

// @f4 0x1413248a0
namespace ns_GameScript_ObjectBindPolicy_QueuedObject_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_ObjectBindPolicy_QueuedObject_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_ObjectBindPolicy_QueuedObject_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameScript_ObjectBindPolicy_QueuedObject_dtor(apArg1, apArg2);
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
}   // namespace ns_GameScript_ObjectBindPolicy_QueuedObject_scalar_deleting_dtor

// @f4 0x141324900
namespace ns_BSScript_BoundScript_SimpleValue_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_BoundScript_SimpleValue_dtor(void*, int);

void* BSScript_BoundScript_SimpleValue_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_BoundScript_SimpleValue_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_BoundScript_SimpleValue_scalar_deleting_dtor

// @f4 0x141324960
namespace ns_BSScript_Struct_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_Struct_dtor(void*, int);

void* BSScript_Struct_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_Struct_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
        }
    }
    return apArg1;
}
}   // namespace ns_BSScript_Struct_scalar_deleting_dtor

// @f4 0x1413249d0  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_Add_BGSGameScriptObjectBindPolicy {

struct BoundScript {
    volatile long refCount;
};

struct MergedBoundScript {
    BoundScript* pkChildScript;
    BoundScript* pkParentScript;
};

struct ElementArray : BSScrapArrayAllocator, BSTArrayBase {
};

uint32_t BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_Add_BGSGameScriptObjectBindPolicy(ElementArray* array, MergedBoundScript* amValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacity, sizeof(MergedBoundScript));
    MergedBoundScript* destination = (MergedBoundScript*)array->data + index;
    if (destination) {
        destination->pkChildScript = amValue->pkChildScript;
        if (amValue->pkChildScript) {
            _InterlockedIncrement(&amValue->pkChildScript->refCount);
        }
        destination->pkParentScript = amValue->pkParentScript;
        if (amValue->pkParentScript) {
            _InterlockedIncrement(&amValue->pkParentScript->refCount);
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_Add_BGSGameScriptObjectBindPolicy

// @f4 0x141324a50  bscore/BSTArray.inl:584
namespace ns_BSTArray_unsigned_int64_BSTArrayHeapAllocator_Add {
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_unsigned_int64_BSTArrayHeapAllocator_Add(PointerArray* array, void** aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_unsigned_int64_BSTArrayHeapAllocator_Add

// @f4 0x141324ab0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_MergedBoundScript {
struct BSScript_MergedBoundScript;  // BSScript::MergedBoundScript
class ScrapHeap;

// BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>
struct BSScript_MergedBoundScriptArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_MergedBoundScriptArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSScript::MergedBoundScript) */);
}
}   // namespace ns_BSTArray_AddUninitialized_MergedBoundScript

// @f4 0x141324af0  bscore/BSTArray.inl:731
namespace ns_BSTArray_unsigned_int64_BSTArrayHeapAllocator_AddUninitialized {
struct UInt64;  // unsigned___int64

// BSTArray<unsigned___int64, BSTArrayHeapAllocator>
struct UInt64Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UInt64Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(unsigned___int64) */);
}
}   // namespace ns_BSTArray_unsigned_int64_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141324b30  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_ObjectBindPolicy {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_ObjectBindPolicy(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 48;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_ObjectBindPolicy

// @f4 0x141324c20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSScript_BoundScript {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSScrapArrayAllocator_Deallocate(Object*);
void* BSFixedString_dtor(void*);
void* BSScript_BoundScript_ClearProperties(void*);

void BSTArray_Clear_BSScript_BoundScript(Object* apArg1, unsigned char abFreeMemory)
{
    Object2* value13 = (Object2*)apArg1->m8;
    if (apArg1->m8 != 0)
    {
        Object2* value11 = (Object2*)apArg1->m8;
        if (apArg1->m18 != 0)
        {
            void* value = apArg1->m8;
            int value2 = apArg1->m18;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            void* value10;
            do
            {
                value10 = cur->m0;
                if (cur->m0 != 0)
                {
                    Object3* value5 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m0) == 0)
                    {
                        BSScript_BoundScript_ClearProperties(value5);
                        BSFixedString_dtor(&value5->m8);
                        if (MemoryManager_Instance_uiinitFence != 2)
                        {
                            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value5, 0);
                    }
                    value10 = value5;
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value11 = cur;
        }
        if (abFreeMemory != 0)
        {
            BSScrapArrayAllocator_Deallocate(apArg1);
        }
        apArg1->m18 = 0;
        value13 = value11;
    }
}
}   // namespace ns_BSTArray_Clear_BSScript_BoundScript

// @f4 0x141324ce0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator_Clear {
void BSScript_BoundScript_SimpleValue_dtor(uint64_t);
void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator_Clear(int64_t self,char abFreeMemory)

{

  int64_t value1;

  uint64_t value2;

  value1 = *(int64_t *)(self + 8);

  if (value1 != 0) {

    if (*(uint32_t *)(self + 0x18) != 0) {

      value2 = (uint64_t)*(uint32_t *)(self + 0x18);

      do {

        BSScript_BoundScript_SimpleValue_dtor((uint64_t)(value1));

        value1 = value1 + 0x18;

        value2 = value2 - 1;

      } while (value2 != 0);

    }

    if (abFreeMemory != '\0') {

      BSScrapArrayAllocator_Deallocate((uint64_t)(self));

    }

    *(uint32_t *)(self + 0x18) = 0;

  }

  return;

}
}   // namespace ns_BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator_Clear

// @f4 0x141324d50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_unsigned_int64_BSTArrayHeapAllocator_Clear {
struct UInt64;  // unsigned___int64

// BSTArray<unsigned___int64, BSTArrayHeapAllocator>
struct UInt64Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void UInt64Array::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_unsigned_int64_BSTArrayHeapAllocator_Clear

// @f4 0x141324da0  bscore/bstsmallsharedarray.h:297
namespace ns_BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_Clear {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct Payload;

struct Entry
{
    Payload* payload;   // 0x00
    char sub[0x10];               // 0x08
};

void GameScript_ObjectBindPolicy_QueuedObject_dtor(void* single) throw();
void BSScript_MergedBoundScript_dtor(void* sub) throw();
int BSScript_Object_DecRef(Payload* p) throw();
void BSScript_Object_dtor(Payload* p) throw();

inline void Free(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
}

struct Container
{
    uint32_t count;       // 0x00
    uint32_t pad04;
    union
    {
        char single[16];
        Entry* entries;   // 0x08
    };

    void BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_Clear();
};

void Container::BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_Clear()
{
    if (count == 1)
    {
        GameScript_ObjectBindPolicy_QueuedObject_dtor(single);
        count = 0;
        return;
    }
    if (count > 1)
    {
        for (uint32_t i = 0; i < count; ++i)
        {
            Entry* e = &entries[i];
            BSScript_MergedBoundScript_dtor(e->sub);
            Payload* p = e->payload;
            if (p && !BSScript_Object_DecRef(p))
            {
                BSScript_Object_dtor(p);
                Free(p);
            }
        }
        Free(entries);
        count = 0;
        return;
    }
    count = 0;
}
}   // namespace ns_BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_Clear

// @f4 0x141324eb0  game/script/BGSGameScriptObjectBindPolicy.cpp:576

// One stack of an inventory item.
struct InventoryStack {
    const void* const* vtable;
    uint32_t refCount;
    uint32_t unk0C;
    InventoryStack* nextStack;
    ExtraDataList* extra;      // +0x18
};

// Matches inventory stacks by their unique id.  src: RTTI (GameScript::UniqueIDCompareFunctor)
struct UniqueIDCompareFunctor {
    const void* const* vtable;
    uint16_t uniqueID;         // +0x08

    bool CompareData(const InventoryStack& stack) const;
};

// True when the stack's extra data carries this functor's unique id.
bool UniqueIDCompareFunctor::CompareData(const InventoryStack& stack) const
{
    uint16_t stackID = 0;
    uint32_t baseID = 0;
    stack.extra->GetUniqueID(stackID, baseID);
    return stackID == uniqueID;
}

// @f4 0x141325020  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_ObjectBindPolicy {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_ObjectBindPolicy(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_ObjectBindPolicy

// @f4 0x141325080  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_SimpleValue {
void BSFixedString_dtor(char*);
void BSScript_BoundScript_SimpleValue_dtor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableKernel_DestructEntry_BoundScript(char* apEntry)
{
    *reinterpret_cast<char**>((apEntry + 0x20)) = 0;
    BSScript_BoundScript_SimpleValue_dtor((apEntry + 0x8));
    BSFixedString_dtor(apEntry);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_SimpleValue

// @f4 0x1413250b0  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_Variable {
void BSFixedString_dtor(char*);
void BSScript_Variable_Cleanup(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableKernel_DestructEntry_Variable(char* apEntry)
{
    *reinterpret_cast<char**>((apEntry + 0x18)) = 0;
    BSScript_Variable_Cleanup((apEntry + 0x8));
    BSFixedString_dtor(apEntry);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_Variable

// @f4 0x141325190  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_SimpleValue {
// BSScript::BoundScript::SimpleValue (24 bytes)
struct BSScript_BoundScript_SimpleValue {
    // BSScript::BoundScript::SimpleValue::~SimpleValue  // src: modding community (Buffout 4 PDB)
    void BSScript_BoundScript_SimpleValue_dtor();

    uint8_t bytes[24];
};
class ScrapHeap;

// BSTArray<BSScript::BoundScript::SimpleValue, BSScrapArrayAllocator>
struct BSScript_BoundScript_SimpleValueArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSScript_BoundScript_SimpleValueArrayScrap::DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSScript_BoundScript_SimpleValue* item = &static_cast<BSScript_BoundScript_SimpleValue*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        item->BSScript_BoundScript_SimpleValue_dtor();
        ++item;
    }
}
}   // namespace ns_BSTArray_DestructItems_SimpleValue

// @f4 0x141325260  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptObjectBindPolicy_2 {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_BGSGameScriptObjectBindPolicy_2(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    HashNode* found = NULL;
    if (apTable != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & aHashValue;
        HashNode* node = &apTable[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptObjectBindPolicy_2

// @f4 0x1413252c0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy_2 {
struct HashMapEntry
{
    void* key;
    uint8_t unknown008[0x20];
    HashMapEntry* next;
};

struct HashMap
{
    uint8_t unknown000[0x4];
    uint32_t count;
    uint8_t unknown008[0x8];
    HashMapEntry* endMarker;
};

HashMapEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy_2(HashMap* map, HashMapEntry* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    HashMapEntry* result = NULL;
    if (apTable != NULL)
    {
        uint32_t mask = map->count - 1;
        HashMapEntry* entry = &apTable[mask & aHashValue];
        if (entry != NULL && entry->next != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (entry->key == target)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            }
            while (entry != NULL && entry != map->endMarker);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy_2

// @f4 0x141325320  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_uint {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

struct HashEntry {
    const void *key;
    uint64_t value;
    HashEntry *next;
};

struct HashTable {
    uint32_t unk000;
    uint32_t mask;
    uint32_t unk008;
    uint32_t unk00c;
    HashEntry *end;
    uint64_t unk018;
    HashEntry *buckets;
};

bool BSTScatterTableBase_GetAtImpl_BSFixedString_uint(HashTable *table, const void **aKey, uint32_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = *(uint32_t *)((uint8_t *)found + 8);

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_uint

// @f4 0x1413253c0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_ObjectBindPolicy {
struct EntryKey
{
    const char* name;
};

struct ScriptEntryValue
{
    uint32_t kind;
    void* payload;
    void* inputType;
    void* outputType;
};

struct ScriptEntry
{
    EntryKey key;
    ScriptEntryValue value;
    ScriptEntry* next;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* text, uint32_t seed);
void BSTSmallSharedArray_operator_assign_GameScript(ScriptEntryValue* destination, const ScriptEntryValue* source);

struct ScriptEntryTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeIndex;
    uint32_t reserved;
    ScriptEntry* chainEnd;
    void* allocator;
    ScriptEntry* entries;

    const ScriptEntry* Find(const EntryKey& key, uint32_t hash) const
    {
        const ScriptEntry* found = 0;
        ScriptEntry* buckets = entries;
        if (buckets)
        {
            const ScriptEntry* entry = buckets + (hash & (capacity - 1));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key.name == key.name)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        return found;
    }
};

bool BSTScatterTableBase_GetAtImpl_ObjectBindPolicy(const ScriptEntryTable* table, const EntryKey& aKey, ScriptEntryValue& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey.name, 0);
    const ScriptEntry* entry = table->Find(aKey, hash);
    bool found = entry ? true : false;
    if (found)
        BSTSmallSharedArray_operator_assign_GameScript(&aValue, &entry->value);
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_ObjectBindPolicy

// @f4 0x141325460  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_GetErrorMsg {
class BSFixedString;
void BSFixedString_ctor_char(BSFixedString* str, const char* text);
BSFixedString* BSFixedString_operator_assign(BSFixedString* str, const BSFixedString* other);

// Interned engine string handle.  src: modding community
class BSFixedString
{
public:
    const char* data;  // 00
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;  // initialization guard bits
extern BSFixedString BSFixedString_QEmptyString_empty;
extern char str_empty[];
void atexit_BSFixedString_QEmptyString_empty_address();
int atexit_atonexit(void (*function)());

void BGSGameScriptObjectBindPolicy_lambda_033381a3_operator_call(void* owner, BSFixedString* name);

class NamedEntry
{
public:
    BSFixedString* GetName(BSFixedString* out);

    void* vtable;        // 00
    void* owner;         // 08
    BSFixedString name;  // 10
};

// src: reasoned name (returns the entry's name, resolving it from the owner while it is still empty)
BSFixedString* NamedEntry::GetName(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (name.data == BSFixedString_QEmptyString_empty.data)
        BGSGameScriptObjectBindPolicy_lambda_033381a3_operator_call(owner, &name);
    return BSFixedString_operator_assign(arMessage, &name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_GetErrorMsg

// @f4 0x1413254e0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_GetErrorMsg {
// A script string: one handle to a reference-counted character buffer. // src: CommonLibF4
class BSFixedString
{
public:
	const char* _data;
};

extern BSFixedString BSFixedString_QEmptyString_empty;        // the shared empty script string
extern const unsigned char str_empty[];// the "" literal the shared empty string is built from
extern unsigned BSFixedString_QEmptyString_local_static_guard;             // one-time-initialization guard of the shared empty string

// The captured lambda that formats the error message on first use. // src: PDB 1.10.155
struct ErrorFormatFunctor;

void BGSGameScriptObjectBindPolicy_lambda_172af002_operator_call(ErrorFormatFunctor* apFunctor, BSFixedString* apValue); // lambda operator()
void BSFixedString_ctor_char(BSFixedString* apString, const unsigned char* apSource);// BSFixedString::BSFixedString
void BSFixedString_operator_assign(BSFixedString* apTarget, const BSFixedString* arSource); // BSFixedString::operator=
void atexit_atonexit(void (*apCallback)(void));                              // atexit
void atexit_BSFixedString_QEmptyString_empty();                                                      // dynamic atexit destructor for 'empty'

// A script error message formatted on first use and cached afterwards. // src: PDB 1.10.155
struct CachedErrorMessageImpl
{
	void* vfptr;                 // +0x00 ICachedErrorMessage's vtable
	ErrorFormatFunctor* Functor; // +0x08 the formatting lambda
	BSFixedString sCachedValue;  // +0x10 cached text
};

// CachedErrorMessageImpl::GetErrorMsg // src: PDB 1.10.155
// Formats the message into the cache the first time it is requested, then copies it out.
void BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_GetErrorMsg(CachedErrorMessageImpl* apError, BSFixedString* arMessage)
{
	if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
	{
		BSFixedString_QEmptyString_local_static_guard |= 1;
		BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
		atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
	}

	if (apError->sCachedValue._data == BSFixedString_QEmptyString_empty._data)
		BGSGameScriptObjectBindPolicy_lambda_172af002_operator_call(apError->Functor, &apError->sCachedValue);

	return BSFixedString_operator_assign(arMessage, &apError->sCachedValue);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_GetErrorMsg

// @f4 0x141325560  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptObjectBindPolicy_lambda_83812416_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptObjectBindPolicy_lambda_83812416_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_GetErrorMsg

// @f4 0x1413255e0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptObjectBindPolicy_lambda_9ca7a24b_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptObjectBindPolicy_lambda_9ca7a24b_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_GetErrorMsg

// @f4 0x141325660  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptObjectBindPolicy_lambda_ba40e40a_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptObjectBindPolicy_lambda_ba40e40a_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_GetErrorMsg

// @f4 0x1413256e0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptObjectBindPolicy_lambda_cf21a741_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptObjectBindPolicy_lambda_cf21a741_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_GetErrorMsg

// @f4 0x141325760  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_GetErrorMsg {
// Virtual slot 1 of CachedErrorMessageImpl<lambda> in BSScript::Internal.
// The shared message text is built once and cached in a process-wide slot;
// an exit callback releases it.  // src: RTTI (owner in the claim)

extern "C" {
    void BSFixedString_ctor_char(void* self, const char* text);
    void atexit_atonexit(void (__cdecl* function)(void));
    void BGSGameScriptObjectBindPolicy_lambda_d261d8e3_operator_call(void* owner, void* string);
    void BSFixedString_operator_assign(void* target, void* string);
    extern uint32_t BSFixedString_QEmptyString_local_static_guard;
    extern void* BSFixedString_QEmptyString_empty;
    extern char atexit_BSFixedString_QEmptyString_empty_address;
}

struct CachedErrorMessageImpl {
    void* vtable;      // +0x00
    void* owner;       // +0x08
    void* message;     // +0x10
};

void BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_GetErrorMsg(CachedErrorMessageImpl* self, void* arMessage)
{
    uint32_t flags = BSFixedString_QEmptyString_local_static_guard;
    if ((flags & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard = flags | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(reinterpret_cast<void (__cdecl*)(void)>(&atexit_BSFixedString_QEmptyString_empty_address));
    }
    if (self->message == BSFixedString_QEmptyString_empty)
        BGSGameScriptObjectBindPolicy_lambda_d261d8e3_operator_call(self->owner, &self->message);
    BSFixedString_operator_assign(arMessage, &self->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_GetErrorMsg

// @f4 0x1413257e0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptObjectBindPolicy_lambda_ed07b502_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptObjectBindPolicy_lambda_ed07b502_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_GetErrorMsg

// @f4 0x141325860  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_Variable {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};


// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_Variable(HashTable* table, HashEntry* apTable)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &apTable[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_Variable

// @f4 0x1413258b0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_ObjectBindPolicy {
namespace GameScript {
namespace ObjectBindPolicy {
// src: PC_PDB_2019 (GameScript::ObjectBindPolicy::QueuedObject)
struct QueuedObject;
}
}

// src: PC_PDB_2019 (BSTSmallSharedArray<T>): a count and either one inline element or a shared buffer.
template <class T>
class BSTSmallSharedArray
{
public:
    uint32_t uiSize;
    T*       pBuffer;
    void*    pInline[2];
};


// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<K>)
template <class K>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableTraits<...>)
template <class K, class V, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
    typedef HashPolicy HashPolicyType;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::HashPolicyType
{
public:
    typedef typename Traits::Entry Entry;

    Entry* GetNewEntry(Entry* apTable);

    uint32_t uiSize;       // 04
    uint32_t uiFree;       // 08
    uint32_t uiLastFree;   // 0c
    Entry*   pTerminator;  // 10
};

// src: PC_PDB_2019 0x1413258b0
template <class Traits>
typename BSTScatterTableKernel<Traits>::Entry* BSTScatterTableKernel<Traits>::GetNewEntry(Entry* apTable)
{
    Entry* pEntry = 0;
    if (uiFree > 0)
    {
        const uint32_t uiMask = uiSize - 1;
        do
        {
            Entry* pCandidate = &apTable[uiLastFree = (uiLastFree - 1) & uiMask];
            if (!pCandidate->pNext)
                pEntry = pCandidate;
        } while (!pEntry);
        --uiFree;
    }
    return pEntry;
}

typedef BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject> QueuedObjectArray;
template class BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, QueuedObjectArray, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, QueuedObjectArray, BSTScatterTableDefaultKVStorage> >, 8> >;
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ObjectBindPolicy

// @f4 0x141325910  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_SimpleValue {
// BSTScatterTableKernel_GetOccupied_SimpleValue: the first entry in [a_begin, a_end) whose pointer at +0x20 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    void*    value;  // 20
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_SimpleValue(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_SimpleValue

// @f4 0x141325930  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_ObjectBindPolicy {
// BSTScatterTableKernel_GetOccupied_GameScript: the first entry in [a_begin, a_end) whose pointer at +0x28 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    void*    value;  // 28
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_GameScript(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_ObjectBindPolicy

// @f4 0x141325950  bsscript/BSScriptStructTypeInfo.h:118
namespace ns_BSScript_StructTypeInfo_GetVariableIndex {
// src: PC_PDB_2019 0x141325950
// Game/Script/BGSGameScriptObjectBindPolicy.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, typename Traits::hash_policy()(kKey));
        if (pEntry)
        {
            rValue = pEntry->kValue;
            return true;
        }
        return false;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

class BSFixedString
{
public:
    bool operator==(const BSFixedString& kOther) const { return pData == kOther.pData; }

    void* pData;  // BSStringPool::Entry*
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};


template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript
{
    class ObjectTypeInfo;

    class IComplexType
    {
    public:
        virtual ~IComplexType();

        unsigned int uiRefCount;
    };

    class StructTypeInfo : public IComplexType
    {
    public:
        struct StructVar;
        enum LinkValidState
        {
        };

        unsigned int GetVariableIndex(const BSFixedString& asName) const;

        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pContainingObjTypeInfo;
        BSTArray<StructVar, BSTArrayHeapAllocator> VariablesA;
        BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> VarNameIndexMap;
        LinkValidState eLinkedValid;
    };
}

unsigned int BSScript::StructTypeInfo::GetVariableIndex(const BSFixedString& asName) const
{
    unsigned int uiIndex = 0xFFFFFFFF;
    VarNameIndexMap.GetValue(asName, uiIndex);
    return uiIndex;
}
}   // namespace ns_BSScript_StructTypeInfo_GetVariableIndex

// @f4 0x141325aa0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_InitialReserve {
// BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 16-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_InitialReserve

// @f4 0x141325b20  bscore/BSTArray.inl:1478
namespace ns_BSTArray_unsigned_int64_BSTArrayHeapAllocator_MoveItems {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_unsigned_int64_BSTArrayHeapAllocator_MoveItems(CharPtrArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(char*));
}
}   // namespace ns_BSTArray_unsigned_int64_BSTArrayHeapAllocator_MoveItems

// @f4 0x141325b50  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_SimpleValue {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_SimpleValue()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_SimpleValue

// @f4 0x141325b60  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_Variable {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_Variable()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_Variable

// @f4 0x141325b70  bsscript/BSScriptBoundScript.h:69
namespace ns_BSScript_BoundScript_SimpleValue_QDiffType {
struct SimpleValue {
    uint16_t unk00;
    int16_t unk02;
    int QDiffType();
};

int SimpleValue::QDiffType() {
    return unk02;
}
}   // namespace ns_BSScript_BoundScript_SimpleValue_QDiffType

// @f4 0x141325b80  bsscript/BSScriptBoundScript.h:258
namespace ns_BSScript_MergedBoundScript_QHasData {
struct MergedBoundScript
{
    uint64_t pkChildScript;
    uint64_t pkParentScript;
    bool QHasData();
};

bool MergedBoundScript::QHasData()
{
    if (pkChildScript == 0 && pkParentScript == 0)
        return false;
    return true;
}
}   // namespace ns_BSScript_MergedBoundScript_QHasData

// @f4 0x141325ba0  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_BSFixedString_unsigned_int_QKey(void* value)
{
    return value;
}

// @f4 0x141325bb0  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_SimpleValue(void* value)
{
    return value;
}

// @f4 0x141325bc0  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable_QKey(void* value)
{
    return value;
}

// @f4 0x141325bd0  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_ObjectBindPolicy(void* value)
{
    return value;
}

// @f4 0x141325be0  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_BSFixedString_uint(void* value)
{
    return value;
}

// @f4 0x141325bf0  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_SimpleValue(void* value)
{
    return value;
}

// @f4 0x141325c00  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_Variable(void* value)
{
    return value;
}

// @f4 0x141325c10  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_ObjectBindPolicy(void* value)
{
    return value;
}

// @f4 0x141325c20  bsscript/BSScriptStructTypeInfo.h:87
namespace ns_BSScript_StructTypeInfo_QName {
struct StructTypeInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    void* QName();
};

void* StructTypeInfo::QName() {
    return &unk10;
}
}   // namespace ns_BSScript_StructTypeInfo_QName

// @f4 0x141325c30  game/script/BGSGameScriptObjectBindPolicy.cpp:151
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
};
int GameScript_ConvertPropertyFunctor_QNonConvertedProperties(const UnknownRecord* record)
{
    return record->unk28;
}

// @f4 0x141325c40  bsscript/BSScriptBoundScript.h:172
// src: reasoned - returns a 32-byte record address after a 24-byte prefix.
unsigned char* GetRecord32Address(unsigned char* base, unsigned int index)
{
    return base + (static_cast<unsigned __int64>(index) * 32 + 24);
}

// @f4 0x141325c50  bsscript/BSScriptBoundScript.h:166
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
};
unsigned int BSScript_BoundScript_QPropertyCount(const Record* record)
{
    return record->unk10 >> 0x3u;
}

// @f4 0x141325c60  bscore/bstsmallsharedarray.h:228
void* BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_QPtr_BGSGameScriptObjectBindPolicy(void* rcx)
{
    if (*(uint32_t*)rcx > 1) {
        return *(void**)((uintptr_t)rcx + 8);
    } else {
        return (void*)((uintptr_t)rcx + 8);
    }
}

// @f4 0x141325c70  bscore/bstsmallsharedarray.h:235
void* BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_QPtr_BGSGameScriptObjectBindPolicy_2(void* rcx)
{
    if (*(uint32_t*)rcx > 1) {
        return *(void**)((uintptr_t)rcx + 8);
    } else {
        return (void*)((uintptr_t)rcx + 8);
    }
}

// @f4 0x141325c80  bsscript/BSScriptStruct.h:52
namespace ns_BSScript_Struct_QStructType {
struct StructTypeInfo
{
    virtual void Release(int flags) = 0;

    long uiRefCount;
};

struct Struct
{
    uint8_t unk00[0x10];
    StructTypeInfo* pType;
    void QStructType(StructTypeInfo** slot);
};

void Struct::QStructType(StructTypeInfo** arType)
{
    StructTypeInfo* incoming = pType;
    StructTypeInfo* previous = *arType;

    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->uiRefCount);

        *arType = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->uiRefCount) == 0)
            previous->Release(1);
    }
}
}   // namespace ns_BSScript_Struct_QStructType

// @f4 0x141325cb0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_SimpleValue {
// Returns the address of a global object. Name unknown.
extern char BSTScatterTableKernel_deadbeef_SimpleValue;

void* BSTScatterTableKernel_QTerminatorAddr_SimpleValue()
{
    return &BSTScatterTableKernel_deadbeef_SimpleValue;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_SimpleValue

// @f4 0x141325cc0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_Variable {
extern char BSTScatterTableKernel_deadbeef_Variable;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_Variable() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_Variable() const
{
    return &BSTScatterTableKernel_deadbeef_Variable;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_Variable

// @f4 0x141325cd0  bsscript/BSScriptBoundScript.h:151
namespace ns_BSScript_BoundScript_QType {
struct BoundScript {
    uint64_t unk00;
    uint8_t unk08;
    void* QType();
};

void* BoundScript::QType() {
    return &unk08;
}
}   // namespace ns_BSScript_BoundScript_QType

// @f4 0x141325ce0  bsscript/BSScriptBoundScript.h:68
unsigned short BSScript_BoundScript_SimpleValue_QType(const unsigned short* value)
{
    return *value;
}

// @f4 0x141325cf0  bsscript/bsscripttypetraitsstruct.inl:113
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSScript_TypeTraits_QTypeInfo_BSTSmartPointer(char* p0)
{
    *reinterpret_cast<char**>(p0) = 0;
    *reinterpret_cast<uint32_t*>(p0) = 0x7;
    return p0;
}

// @f4 0x141325d10  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_unsigned_int_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_BSFixedString_unsigned_int_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_unsigned_int_QValue

// @f4 0x141325d20  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_SimpleValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_SimpleValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_SimpleValue

// @f4 0x141325d30  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable_QValue

// @f4 0x141325d40  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_ObjectBindPolicy {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_ObjectBindPolicy(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_ObjectBindPolicy

// @f4 0x141325d50  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSFixedString_uint {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSFixedString_uint(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSFixedString_uint

// @f4 0x141325d60  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_SimpleValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_SimpleValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_SimpleValue

// @f4 0x141325d70  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_Variable {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_Variable(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_Variable

// @f4 0x141325d80  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_ObjectBindPolicy {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_ObjectBindPolicy(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_ObjectBindPolicy

// @f4 0x141325d90  bsscript/BSScriptStruct.h:142
namespace ns_BSScript_Struct_QVariables {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* BSScript_Struct_QVariables(UnkObject* self) {
    return &self->unk20;
}
}   // namespace ns_BSScript_Struct_QVariables

// @f4 0x141325da0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_Variable {
// BSTScatterTableBase_Rehash_Variable: grows a scatter table keyed by 64-bit values: allocates twice as many entries (8 for an empty table)
// from the table's allocator, marks them all free, re-inserts every entry in use from the old block, then returns
// the old block to the allocator. The table is a private stand-in of BSTScatterTable (field names after CommonLibF4
// BSTHashMap.h) until include/ has the type.

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

class TableAllocator;

void* ScrapHeap_Allocate(TableAllocator* allocator, uint64_t size, uint32_t alignment);   // allocates a block
void ScrapHeap_Deallocate(TableAllocator* allocator, void* block);                          // frees a block

class ScatterTable
{
public:
    struct Pair
    {
        uint64_t key;
        uint8_t unknown008[0x10];
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy_2(Entry* table, uint32_t hash, const Pair& pair);   // inserts into a table with room
    void BSTScatterTableBase_Rehash_Variable();

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    TableAllocator* allocator;
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_Rehash_Variable()
{
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    Entry* newEntries = static_cast<Entry*>(ScrapHeap_Allocate(allocator, newCapacity * sizeof(Entry), 0x10));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries)
    {
        Entry* entry = newEntries;
        for (uint32_t count = newCapacity; count; --count)
        {
            entry->next = 0;
            ++entry;
        }
    }
    if (oldEntries)
    {
        Entry* entry = oldEntries;
        while (oldCapacity--)
        {
            if (entry->next)
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy_2(entries, HashKey(entry->pair.key), entry->pair);
            ++entry;
        }
        ScrapHeap_Deallocate(allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_Variable

// @f4 0x141325e70  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_ObjectBindPolicy {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_ObjectBindPolicy
{
    unsigned __int64 key;
    void* value[4];
    Entry_BSTScatterTableBase_Rehash_ObjectBindPolicy* next;
};

struct Table_BSTScatterTableBase_Rehash_ObjectBindPolicy
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_ObjectBindPolicy* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy_2(Table_BSTScatterTableBase_Rehash_ObjectBindPolicy* table, Entry_BSTScatterTableBase_Rehash_ObjectBindPolicy* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_ObjectBindPolicy* source);

void BSTScatterTableBase_Rehash_ObjectBindPolicy(Table_BSTScatterTableBase_Rehash_ObjectBindPolicy* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_ObjectBindPolicy* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_ObjectBindPolicy* entries = (Entry_BSTScatterTableBase_Rehash_ObjectBindPolicy*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_ObjectBindPolicy), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_ObjectBindPolicy* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ObjectBindPolicy

// @f4 0x141325f80  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_BSScript_Struct_Release {
class MemoryManager;

struct Struct {
    volatile long referenceCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSScript_Struct_dtor(Struct* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(Struct* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->referenceCount) == 0) {
        BSScript_Struct_dtor(apPtr);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSScript_Struct_Release

// @f4 0x141325ff0  bscore/BSTArray.inl:1040
void BSTArray_unsigned_int64_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x141326050  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_ObjectBindPolicy {
// Callees bound to their own addresses, declared with the signatures used here.
void BSCRC32_GenerateCRC_uint64(int* out, const void* key, int mode);
void BSTScatterTableKernel_ConditionalRemoveAt_ObjectBindPolicy(void* object, const void* value, int code, void* owner, void** result);

// A command entry carries a target pointer at offset 0x20.
struct CommandRecord {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    const void* target;
};

struct Container {
    void* unk00;
    CommandRecord command;
};

struct Source {
    const void* key;
};

// Resolve a source's code, then dispatch the command with the caller's value.
void BSTHashMapBase_RemoveAt_ObjectBindPolicy(Container* container, Source* aKey, void* value) {
    CommandRecord* cmd = &container->command;
    int code;
    BSCRC32_GenerateCRC_uint64(&code, aKey->key, 0);

    __declspec(align(16)) void* result = value;
    BSTScatterTableKernel_ConditionalRemoveAt_ObjectBindPolicy(cmd, cmd->target, code, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_ObjectBindPolicy

// @f4 0x1413260b0  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_GameScript {
void BSTScatterTableKernel_ConditionalRemoveAt_ObjectBindPolicy(void* object, void* source, void* count, void* context, void*& value);

void BSTScatterTableKernel_RemoveAt_GameScript(void* object, void* apTable, void* auiHashValue, void* aKey, void* value)
{
    void* copy = value;
    BSTScatterTableKernel_ConditionalRemoveAt_ObjectBindPolicy(object, apTable, auiHashValue, aKey, copy);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_GameScript

// @f4 0x1413260e0  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_ObjectBindPolicy {
// BSTScatterTableBase_RemoveAtImpl_ObjectBindPolicy: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_ObjectBindPolicy(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_ObjectBindPolicy(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_ObjectBindPolicy(void* const& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_ObjectBindPolicy(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_ObjectBindPolicy

// @f4 0x141326190  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy_2 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy_2(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy_2

// @f4 0x141326330  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy_2 {
extern "C" uint32_t __fastcall BSCRC32_GenerateCRC_uint64(uint32_t* hashOut, uint64_t key, uint32_t seed);

struct Entry {
    uint64_t key;
    uint8_t data[0x20];
    Entry* next;
};


class Table {
public:
    uint32_t unk0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t freeCursor;
    Entry* sentinel;

    // src: reasoned name
    bool InsertEntry(Entry* entries, uint32_t hash, const Entry* src);
};


// Inserts a 48-byte scatter-table entry with Robin-Hood-style chain relocation.
bool Table::InsertEntry(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    if (entries) {
        uint32_t mask = cap - 1;
        Entry* slot = entries + (auiHashValue & mask);
        if (!slot->next) {
            memcpy_s(slot, sizeof(*slot), apEntry, sizeof(*slot));
            slot->next = sentinel;
            --freeCount;
            return true;
        }
        Entry* freeSlot = 0;
        if (freeCount) {
            do {
                freeCursor = (freeCursor - 1) & mask;
                Entry* cand = entries + freeCursor;
                if (!cand->next) {
                    freeSlot = cand;
                }
            } while (!freeSlot);
            --freeCount;
        }
        uint32_t bh;
        BSCRC32_GenerateCRC_uint64(&bh, slot->key, 0);
        Entry* head = entries + (bh & (cap - 1));
        if (slot == head) {
            memcpy_s(freeSlot, sizeof(*slot), apEntry, sizeof(*slot));
            freeSlot->next = slot->next;
            slot->next = freeSlot;
        } else {
            Entry* prev = head;
            while (prev->next != slot) {
                prev = prev->next;
            }
            memcpy_s(freeSlot, sizeof(*slot), slot, sizeof(*slot));
            prev->next = freeSlot;
            memcpy_s(slot, sizeof(*slot), apEntry, sizeof(*slot));
            slot->next = sentinel;
        }
        return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy_2

// @f4 0x1413264d0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_Variable(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_Variable(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy_2

// @f4 0x141326560  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_ObjectBindPolicy(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_ObjectBindPolicy(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy_2

// @f4 0x142ad3450  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSGameScriptObjectBindPolicy[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptObjectBindPolicy()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSGameScriptObjectBindPolicy, 0);
}

// @f4 0x142ad3460  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptObjectBindPolicy {
extern float fHk2BSScaleSC_BGSGameScriptObjectBindPolicy;
extern float fBS2HkScaleSC_BGSGameScriptObjectBindPolicy;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameScriptObjectBindPolicy()
{
    fBS2HkScaleSC_BGSGameScriptObjectBindPolicy = 1.0f / fHk2BSScaleSC_BGSGameScriptObjectBindPolicy;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptObjectBindPolicy

// @f4 0x142ad3480  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptObjectBindPolicy {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSGameScriptObjectBindPolicy;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptObjectBindPolicy();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptObjectBindPolicy()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptObjectBindPolicy, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptObjectBindPolicy);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptObjectBindPolicy

// @f4 0x142ad34b0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptObjectBindPolicy {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSGameScriptObjectBindPolicy[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptObjectBindPolicy();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptObjectBindPolicy()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptObjectBindPolicy, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptObjectBindPolicy);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptObjectBindPolicy

// @f4 0x142ad34e0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptObjectBindPolicy {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSGameScriptObjectBindPolicy;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptObjectBindPolicy();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptObjectBindPolicy()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptObjectBindPolicy, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptObjectBindPolicy);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptObjectBindPolicy

// @f4 0x142ad3510  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptObjectBindPolicy {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSGameScriptObjectBindPolicy;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptObjectBindPolicy();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptObjectBindPolicy()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptObjectBindPolicy, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptObjectBindPolicy);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptObjectBindPolicy

// @f4 0x142ad3540  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptObjectBindPolicy {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptObjectBindPolicy[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptObjectBindPolicy();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptObjectBindPolicy()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptObjectBindPolicy, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptObjectBindPolicy);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptObjectBindPolicy

// @f4 0x142ad3570  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptObjectBindPolicy {
extern float fBS2HkScaleSC_BGSGameScriptObjectBindPolicy;
extern float vBS2HkScaleSC_BGSGameScriptObjectBindPolicy;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameScriptObjectBindPolicy;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameScriptObjectBindPolicy;

void init_bhkConvert_vBS2HkScaleSC_BGSGameScriptObjectBindPolicy()
{
	vBS2HkScaleSC_BGSGameScriptObjectBindPolicy = fBS2HkScaleSC_BGSGameScriptObjectBindPolicy;
	vBS2HkScaleSC_m128_f32_1_BGSGameScriptObjectBindPolicy = fBS2HkScaleSC_BGSGameScriptObjectBindPolicy;
	vBS2HkScaleSC_m128_f32_2_BGSGameScriptObjectBindPolicy = fBS2HkScaleSC_BGSGameScriptObjectBindPolicy;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptObjectBindPolicy

// @f4 0x142ad35a0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptObjectBindPolicy {
extern float fHk2BSScaleSC_BGSGameScriptObjectBindPolicy;
extern float vHk2BSScaleSC_BGSGameScriptObjectBindPolicy;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameScriptObjectBindPolicy;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameScriptObjectBindPolicy;

void init_bhkConvert_vHk2BSScaleSC_BGSGameScriptObjectBindPolicy()
{
	vHk2BSScaleSC_BGSGameScriptObjectBindPolicy = fHk2BSScaleSC_BGSGameScriptObjectBindPolicy;
	vHk2BSScaleSC_m128_f32_1_BGSGameScriptObjectBindPolicy = fHk2BSScaleSC_BGSGameScriptObjectBindPolicy;
	vHk2BSScaleSC_m128_f32_2_BGSGameScriptObjectBindPolicy = fHk2BSScaleSC_BGSGameScriptObjectBindPolicy;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptObjectBindPolicy

// @f4 0x142bf7470
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptObjectBindPolicy()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}

// @f4 0x142bf7500
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptObjectBindPolicy {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptObjectBindPolicy;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptObjectBindPolicy() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptObjectBindPolicy); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptObjectBindPolicy

// @f4 0x142bf7510
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptObjectBindPolicy {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameScriptObjectBindPolicy;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptObjectBindPolicy() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptObjectBindPolicy); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptObjectBindPolicy

// @f4 0x142bf7520
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptObjectBindPolicy {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameScriptObjectBindPolicy;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptObjectBindPolicy() { BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptObjectBindPolicy); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptObjectBindPolicy

// @f4 0x142bf7530
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptObjectBindPolicy {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameScriptObjectBindPolicy;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptObjectBindPolicy() { BSFixedString_dtor(&sStateVarNameC_BGSGameScriptObjectBindPolicy); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptObjectBindPolicy

// @f4 0x142bf7540
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptObjectBindPolicy {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameScriptObjectBindPolicy;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptObjectBindPolicy() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptObjectBindPolicy); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptObjectBindPolicy
