// Functions of shared/tesforms/objects/BGSObjectInstance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSInventoryItem.h"
#include "types/BGSLoadGameBuffer.h"

// @f4 0x1402f7b50  shared/tesforms/objects/BGSObjectInstance.cpp:24
class RefObject
{
public:
    virtual void* Delete(uint32_t flags);
    volatile long refCount;         // 0x08 (low dword at +8)
};

struct Sub
{
    char pad00[0x100];
    void* node;                     // 0x100
};

class Target
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual Sub* GetSub();
};

RefObject* ExtraDataList_GetInstanceData(void* node);

struct Link
{
    Target* target;       // 0x00
    RefObject* ref;       // 0x08

    Link* BGSObjectInstance_ctor_TESForm(Target* t, RefObject* r);
};

Link* Link::BGSObjectInstance_ctor_TESForm(Target* t, RefObject* r)
{
    Target** p = &target;
    *p = t;
    ref = r;
    if (r)
        _InterlockedIncrement(&r->refCount);
    if (t && t->GetSub() && !r)
    {
        RefObject* newRef = ExtraDataList_GetInstanceData(t->GetSub()->node);
        RefObject* old = ref;
        if (newRef != old)
        {
            if (newRef)
                _InterlockedIncrement(&newRef->refCount);
            ref = newRef;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->Delete(1);
        }
    }
    return this;
}

// @f4 0x1402f7bf0  shared/tesforms/objects/BGSObjectInstance.cpp:37
namespace ns_BGSObjectInstance_ctor {
struct BGSObjectInstance_ctor_Object
{
    uint64_t      unk00;
    volatile long refCount; // 0x08
};

// Reasoned: copy constructor; copies the key and takes a reference to the object.
struct BGSObjectInstance_ctor_Ref
{
    BGSObjectInstance_ctor_Ref(const BGSObjectInstance_ctor_Ref& other);

    void*                 key;    // 0x00
    BGSObjectInstance_ctor_Object* object; // 0x08
};

BGSObjectInstance_ctor_Ref::BGSObjectInstance_ctor_Ref(const BGSObjectInstance_ctor_Ref& arCopy) : key(arCopy.key), object(arCopy.object)
{
    if (arCopy.object)
        _InterlockedIncrement(&arCopy.object->refCount);
}
}   // namespace ns_BGSObjectInstance_ctor

// @f4 0x1402f7c20  shared/tesforms/objects/BGSObjectInstance.cpp:44
struct SharedCounted {
    virtual void unk00(int flags) = 0;

    long refCount;
    uint32_t unkPad;
    uint64_t unk10;
};

struct SharedPair {
    uint64_t value;
    SharedCounted* owner;
};

SharedPair* BGSObjectInstance_operator_assign(SharedPair* dest, const SharedPair* src)
{
    dest->value = src->value;
    SharedCounted* incoming = src->owner;
    SharedCounted* previous = dest->owner;
    if (incoming != previous) {
        if (incoming != 0) {
            _InterlockedIncrement(&incoming->refCount);
        }
        dest->owner = incoming;
        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0) {
            previous->unk00(1);
        }
    }
    return dest;
}

// @f4 0x1402f7cf0  shared/tesforms/objects/BGSObjectInstance.cpp:63
namespace ns_BGSObjectInstance_LoadGame_BSPointerHandle {
// BGSObjectInstance_LoadGame_BSPointerHandle: resolves a reference handle and passes the reference (or null) on to the
// owner, keeping it alive for the call.

class NiRefObject
{
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();

    volatile long refCountAndFlags;
};

class RefObjectBase
{
public:
    virtual ~RefObjectBase() throw();

    unsigned char pad08[0x18];
};

class TESObjectREFR : public RefObjectBase, public NiRefObject
{
};

struct RefPtr
{
    RefPtr() throw() : object(0) {}

    ~RefPtr() throw()
    {
        if (object) {
            NiRefObject* counted = object;
            if ((_InterlockedDecrement(&counted->refCountAndFlags) & 0x3ff) == 0) {
                counted->DeleteThis();
            }
        }
    }

    TESObjectREFR* object;
};

struct RefHandle
{
    uint32_t value;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const RefHandle* a_handle, TESObjectREFR** a_ref) throw();

struct BGSObjectInstance
{
    void BGSObjectInstance_LoadGame_BSPointerHandle(BGSLoadGameBuffer* a_arg, const RefHandle* a_handle);
    void BGSObjectInstance_LoadGame_BGSLoadGameBuffer_TESObjectREFR(void* a_arg, TESObjectREFR* a_ref) throw();
};

void BGSObjectInstance::BGSObjectInstance_LoadGame_BSPointerHandle(BGSLoadGameBuffer* apLoadGameBuffer, const RefHandle* ahRef)
{
    TESObjectREFR* found = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahRef, &found);
    RefPtr ref;
    ref.object = found;
    BGSObjectInstance_LoadGame_BGSLoadGameBuffer_TESObjectREFR(apLoadGameBuffer, found);
}
}   // namespace ns_BGSObjectInstance_LoadGame_BSPointerHandle

// @f4 0x1402f7d70  shared/tesforms/objects/BGSObjectInstance.cpp:72
namespace ns_BGSObjectInstance_SaveGame_bool {
// BGSObjectInstance::SaveGame (0x1402f7d70)
// src: PDB symbol ?SaveGame@BGSObjectInstance@@QEBAXPEAVBGSSaveGameBuffer@@PEAVTESObjectREFR@@_N@Z


// src: PDB symbol ?GetInventoryItem@TESObjectREFR@@QEBAPEBVBGSInventoryItem@@PEBVTESBoundObject@@@Z
class TESBoundObject : public TESForm {};


// src: PDB symbol ?GetInventoryItem@TESObjectREFR@@QEBAPEBVBGSInventoryItem@@PEBVTESBoundObject@@@Z
class TESObjectREFR : public TESForm {
public:
    const BGSInventoryItem* GetInventoryItem(const TESBoundObject* apObject) const;
};

// src: PDB symbols ?SaveFormID@BGSSaveGameBuffer@@QEAAXPEBVTESForm@@I@Z, ?ExpandBuffer@BGSSaveGameBuffer@@IEAAXI@Z
class BGSSaveGameBuffer {
protected:
    void ExpandBuffer(unsigned int auiSize);

public:
    virtual ~BGSSaveGameBuffer();
    unsigned char* pBuffer;
    unsigned int uiSize;
    unsigned int uiPosition;

    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);

    void SaveDataBuffer(const void* apData, unsigned int auiSize) {
        if (auiSize == 4) {
            unsigned int uiVal = *(const unsigned int*)apData;
            unsigned int uiNewPos = uiPosition + auiSize;
            if (uiNewPos > uiSize) {
                ExpandBuffer(uiNewPos);
            }
            *(unsigned int*)(pBuffer + uiPosition) = uiVal;
            uiPosition = uiNewPos;
        } else {
            memmove(pBuffer + uiPosition, apData, auiSize);
        }
    }

    template <class T>
    void SaveData(const T& aData) {
        SaveDataBuffer(&aData, sizeof(T));
    }
};

// src: PDB symbol ?SaveGameWarning@@YAXPEBDZZ
void SaveGameWarning(const char* apFormat, ...);

template <class T>
class BSTSmartPointer {
public:
    T* pPointer;

    T* get() const { return pPointer; }
    operator bool() const { return pPointer != nullptr; }
};

// src: PDB symbol ?SaveGame@BGSObjectInstance@@QEBAXPEAVBGSSaveGameBuffer@@PEAVTESObjectREFR@@_N@Z
class BGSObjectInstance {
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;

    void SaveGame(BGSSaveGameBuffer* apBuffer, TESObjectREFR* apRef, bool abUnused) const;
};

// src: PDB symbol ?SaveGame@BGSObjectInstance@@QEBAXPEAVBGSSaveGameBuffer@@PEAVTESObjectREFR@@_N@Z
void BGSObjectInstance::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer, TESObjectREFR* apRef, bool abIgnoreFailure) const {
    apSaveGameBuffer->SaveFormID(pObject, 0);
    unsigned int uistackID = 0xFFFFFFFF;
    if (pObject && spInstanceData.get()) {
        const TESBoundObject* pBoundObject = pObject->IsBoundObject() ? static_cast<const TESBoundObject*>(pObject) : nullptr;
        if (apRef && pBoundObject) {
            const BGSInventoryItem* pItem = apRef->GetInventoryItem(pBoundObject);
            uistackID = pItem ? pItem->GetInstanceDataStack(spInstanceData.get()) : 0xFFFFFFFF;
            if (uistackID == 0xFFFFFFFF) {
                SaveGameWarning(
                    "Stack or inventory item not found when saving object instance '%s' (%08X): Ref: '%s' (%08X) Item: %p Stack: %08X",
                    pObject->GetFormEditorID(), pObject->GetFormID(),
                    apRef->GetFormEditorID(), apRef->GetFormID(),
                    pItem, uistackID);
            }
        } else {
            SaveGameWarning(
                "Ref or bound object not found when saving object instance '%s' (%08X): Ref: '%s' (%08X) Bound Object: %p",
                pObject->GetFormEditorID(), pObject->GetFormID(),
                apRef ? apRef->GetFormEditorID() : "Not Found",
                apRef ? apRef->GetFormID() : 0,
                pBoundObject);
        }
    }
    apSaveGameBuffer->SaveData(uistackID);
}
}   // namespace ns_BGSObjectInstance_SaveGame_bool

// @f4 0x1402f80c0  shared/tesforms/objects/BGSObjectInstance.cpp:133
class DispatchInterface_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BGSObjectInstance_SaveGame_BGSSaveGameBuffer(uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t BGSObjectInstance_SaveGame_BGSSaveFormBuffer(uint64_t self, uint64_t apSaveGameBuffer)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_16*>(apSaveGameBuffer)->Invoke();
    return BGSObjectInstance_SaveGame_BGSSaveGameBuffer(self, apSaveGameBuffer, callResult1, 0);
}

// @f4 0x1402f8100  shared/tesforms/objects/BGSObjectInstance.cpp:140
namespace ns_BGSObjectInstance_LoadGame_BGSLoadFormBuffer {
struct BGSLoadFormBuffer;

struct Member28_Arg1
{
	char data[0x8];
};

struct BGSLoadFormBuffer
{
	char pad00[0x28];
	Member28_Arg1 k28;
};

unsigned __int64 BGSLoadFormData_GetReference(void*);
void BGSObjectInstance_LoadGame_BGSLoadGameBuffer_TESObjectREFR(unsigned __int64, BGSLoadFormBuffer*, unsigned __int64);

void BGSObjectInstance_LoadGame_BGSLoadFormBuffer(unsigned __int64 auiArg0, BGSLoadFormBuffer* apLoadGameBuffer)
{
	unsigned __int64 k282 = BGSLoadFormData_GetReference(&apLoadGameBuffer->k28);
	BGSObjectInstance_LoadGame_BGSLoadGameBuffer_TESObjectREFR(auiArg0, apLoadGameBuffer, k282);
}
}   // namespace ns_BGSObjectInstance_LoadGame_BGSLoadFormBuffer

// @f4 0x1402f8150  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSObjectInstance_lambda_9ed78441_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSObjectInstance_lambda_9ed78441_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSObjectInstance_lambda_9ed78441_operator_call

// @f4 0x1402f81d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSObjectInstance_lambda_55462cb7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSObjectInstance_lambda_55462cb7_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSObjectInstance_lambda_55462cb7_operator_call

// @f4 0x1402f8260  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSObjectInstance_lambda_296779eb_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSObjectInstance_lambda_296779eb_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSObjectInstance_lambda_296779eb_operator_call

// @f4 0x1402f82b0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSObjectInstance_lambda_296779eb_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1402f8330  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSObjectInstance_lambda_56461a60_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSObjectInstance_lambda_56461a60_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSObjectInstance_lambda_56461a60_operator_call

// @f4 0x1402f8350  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSObjectInstance_lambda_56461a60_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSObjectInstance_lambda_56461a60_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSObjectInstance_lambda_56461a60_helper_func_cdecl

// @f4 0x1429c2160  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSObjectInstance[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSObjectInstance()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSObjectInstance, 0);
}

// @f4 0x142b632e0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
