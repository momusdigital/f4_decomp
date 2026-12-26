// src/f4staging/f4blk_1406c0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <intrin.h>

// @f4 0x1406c2340
namespace f4m_1406c2340 {
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
};

class ActorState {
public:
    virtual ~ActorState();

    bool IsMoveModeSneaking() const { return DoGetMoveModeBits(0x400); }
    void SetUnknown08Bit30(bool abSet) { uiUnknown08Bit30 = abSet; }
    uint32_t GetUnknown0CBits11() const { return uiUnknown0CBits11; }

protected:
    bool DoGetMoveModeBits(unsigned short ausBits) const;

public:
    uint32_t uiUnknown08Bits0 : 30;
    uint32_t uiUnknown08Bit30 : 1;
    uint32_t uiUnknown08Bit31 : 1;
    uint32_t uiUnknown0CBits0 : 11;
    uint32_t uiUnknown0CBits11 : 3;
    uint32_t uiUnknown0CBits14 : 18;
};

class Actor : public TESObjectREFR, public ActorState {
public:
    bool IsOnMount() const;
};

namespace PowerArmor {
bool QActorInPowerArmor(const Actor& arActor);
}

class BGSProcessParams {
public:
    Actor* pUnknownActor00;
};

class IProcedureTreeExecState;

class BGSProcessContext {
public:
    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSProcedureAcquire {
public:
    virtual ~BGSProcedureAcquire();

protected:
    void SubProcessActivate(BGSProcessContext& arContext) const;
    void SubProcessSneakAndActivate(BGSProcessContext& arContext) const;
};

// src: PC_PDB_2019 0x1406c2340
void BGSProcedureAcquire::SubProcessSneakAndActivate(BGSProcessContext& arContext) const {
    Actor* pActor = arContext.rParams.pUnknownActor00;
    pActor->SetUnknown08Bit30(true);
    if (pActor->GetUnknown0CBits11() == 1 &&
        (!pActor->IsMoveModeSneaking() || PowerArmor::QActorInPowerArmor(*pActor)) && !pActor->IsOnMount()) {
        SubProcessActivate(arContext);
    }
    if (arContext.bNodeDone) {
        pActor->SetUnknown08Bit30(false);
    }
}
}   // namespace f4m_1406c2340

// @f4 0x1406c23e0
namespace f4m_1406c23e0 {
class Actor;
class TESQuest;
class TESObjectREFR;
class TESBoundObject;
class BGSPackageDataList;
class IAIWorldLocation;
class AIWorldLocationContext;
class AITargetContext;
class PackageTarget;

class BGSProcessParams {
public:
    Actor& rActor;
    TESQuest* pQuest;
    BGSPackageDataList& rPackageData;
};

class IProcedureTreeExecState {
public:
    const BSFixedString& QType() const { return vtable->qType(this); }

private:
    struct VTable {
        const void* precedingMethods[5];
        const BSFixedString& (*qType)(const IProcedureTreeExecState*);
    };
    const VTable* vtable;
};

class BGSProcessContext {
public:
    void SetNodeSucceeded();
    void SetNodeFailed();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle();

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>> class BSPointerHandle {
public:
    BSPointerHandle() : handle() {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        handle = other.handle;
        return *this;
    }

    static const BSPointerHandle DAT_1438cce04;

private:
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

enum PACK_TARG_TYPE {
    kTargetReference
};

class PackageTarget {
public:
    void SetTargType(PACK_TARG_TYPE type);
    void SetTargReference(ObjectRefHandle reference);
};

class IPackageData {
public:
    virtual ~IPackageData();
};

class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext&) const = 0;
    virtual void ReleaseLocation(const IAIWorldLocation*) const = 0;
    virtual bool IsRefAtLocation(AIWorldLocationContext&, TESObjectREFR*) const = 0;
};

class IAITarget : public IAIWorldLocationHandle, public IPackageData {
public:
    virtual ObjectRefHandle GetRef(AITargetContext&) const = 0;
    virtual TESBoundObject* GetObjectA(AITargetContext&) const = 0;
    virtual int GetTargetType() const = 0;
    virtual bool IsValidTarget(AITargetContext&, const TESObjectREFR&) const = 0;
    virtual bool HasNext() const = 0;
    virtual void Next() = 0;
    virtual int GetCount() const = 0;
};

class BGSPackageDataRef : public IAITarget {
public:
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext&) const;
    virtual void ReleaseLocation(const IAIWorldLocation*) const;
    virtual bool IsRefAtLocation(AIWorldLocationContext&, TESObjectREFR*) const;
    virtual ObjectRefHandle GetRef(AITargetContext&) const;
    virtual TESBoundObject* GetObjectA(AITargetContext&) const;
    virtual int GetTargetType() const;
    virtual bool IsValidTarget(AITargetContext&, const TESObjectREFR&) const;
    virtual bool HasNext() const;
    virtual void Next();
    virtual int GetCount() const;

    void SetReference(const ObjectRefHandle& reference)
    {
        PackageTarget* target = packageTarget;
        target->SetTargType(kTargetReference);
        target->SetTargReference(reference);
    }

    const char* name;
    PackageTarget* packageTarget;
};

class BGSProcedureAcquireExecState : public IProcedureTreeExecState {
public:
    void ResetActivation()
    {
        acquireRef = ObjectRefHandle::DAT_1438cce04;
        targetObject = 0;
        targetType = 0;
        activateState = 0;
        activateTarget.SetReference(ObjectRefHandle::DAT_1438cce04);
    }

    unsigned int remainingCount;
    ObjectRefHandle acquireRef;
    unsigned int targetType;
    TESBoundObject* targetObject;
    IProcedureTreeExecState* activateState;
    BGSPackageDataRef activateTarget;
};

void* PackageDataArray_GetAt_1406c09e0(void*, unsigned int, void*);

class BGSProcedureBase {
public:
    virtual ~BGSProcedureBase();

protected:
    class ParameterArray {
    public:
        IPackageData* GetParam(unsigned int index, BGSPackageDataList& data) const
        {
            return static_cast<IPackageData*>(
                PackageDataArray_GetAt_1406c09e0(const_cast<ParameterArray*>(this), index, &data));
        }

    private:
        BSTArrayHeapAllocator allocator;
        BSTArrayBase count;
        bool usesDataUIDs;
    } parameters;

    template <class T> T* GetParam(BGSProcessContext& context, unsigned int index) const
    {
        return static_cast<T*>(parameters.GetParam(index, context.rParams.rPackageData));
    }
};

struct Owner_1406beae0;
void* ScatterTableFindValue_1406beae0(Owner_1406beae0*, const uint64_t&);

template <class T> struct IBSTCreator {
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
    virtual void Recycle(T* object) const = 0;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

template <class Key, class Creator, unsigned int InlineCapacity, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, InlineCapacity, Singleton>> {
public:
    template <class T> static void Recycle(T* object)
    {
        const Key& name = object->QType();
        BSTFactoryManager& factory = BSTFactoryManager::QInstance();
        const Creator* creator = static_cast<const Creator*>(ScatterTableFindValue_1406beae0(
            reinterpret_cast<Owner_1406beae0*>(&factory), reinterpret_cast<const uint64_t&>(name.pData)));
        if (creator)
            creator->Recycle(object);
    }
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit>
    BGSProcedureTreeExecStateFactory;

class BGSProcedureAcquire : public BGSProcedureBase {
protected:
    void SubProcedureComplete(BGSProcessContext& context, bool succeeded) const;
};

// src: PC_PDB_2019 0x1406c23e0
void BGSProcedureAcquire::SubProcedureComplete(BGSProcessContext& context, bool succeeded) const
{
    BGSProcedureAcquireExecState& state = static_cast<BGSProcedureAcquireExecState&>(context.rExecState);
    IAITarget* target = GetParam<IAITarget>(context, 0);
    const unsigned int count = target->GetCount();
    if (succeeded && count >= state.remainingCount) {
        state.remainingCount = 0;
        context.SetNodeSucceeded();
    } else {
        if (succeeded)
            state.remainingCount -= count;
        if (target->HasNext())
            target->Next();
        else
            context.SetNodeFailed();
    }

    if (state.activateState)
        BGSProcedureTreeExecStateFactory::Recycle(state.activateState);
    state.ResetActivation();
}
}   // namespace f4m_1406c23e0

// @f4 0x1406c24f0
namespace f4m_1406c24f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
};

extern int DAT_1438cce04;
extern unsigned char DAT_142cef2d8[];
extern unsigned char DAT_142cef348[];
extern unsigned char DAT_142cf1f88[];
void FUN_1406b1ce0(void*);

Object* FUN_1406c24f0(Object* apArg1)
{
    apArg1->m8 = 0x7fffffff;
    (&apArg1->m0)[0] = DAT_142cf1f88;
    apArg1->mc = DAT_1438cce04;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    FUN_1406b1ce0(&apArg1->m28);
    apArg1->m28 = DAT_142cef2d8;
    apArg1->m30 = DAT_142cef348;
    return apArg1;
}
}   // namespace f4m_1406c24f0

// @f4 0x1406c2560
namespace f4m_1406c2560 {
struct Member28
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
};
extern void* DAT_142cf1f88[];
void FUN_1406c25c0(Object* apThis);
void FUN_1406b1df0(void* apThis);
extern void* DAT_142c49808[];

void FUN_1406c2560(Object* apThis)
{
	apThis->pVtable = DAT_142cf1f88;
	FUN_1406c25c0(apThis);
	FUN_1406b1df0(&apThis->k28);
	apThis->pVtable = DAT_142c49808;
}
}   // namespace f4m_1406c2560

// @f4 0x1406c25a0
namespace f4m_1406c25a0 {
struct Arg1;
struct Type1_0;

struct Arg1
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x130];
	unsigned int u130;
};



void FUN_1406c25a0(void*, Arg1* apArg1)
{
	Type1_0* v0 = apArg1->p0;
	apArg1->p0->u130 = apArg1->p0->u130 & 0xbfffffff;
}
}   // namespace f4m_1406c25a0

// @f4 0x1406c25c0
namespace f4m_1406c25c0 {
struct Object_1406c25c0;
struct Object2_1406c25c0;
struct Object3_1406c25c0;

struct Object_1406c25c0
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    Object2_1406c25c0* m20; // +0x20
};

struct Object2_1406c25c0
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void* unk28();
};

struct Object3_1406c25c0
{
    virtual void unk0();
    virtual void unk8();
    virtual void* unk10(void*);
};

Object3_1406c25c0* FUN_1406beae0(void*, void*);
void* FUN_1406bf130();

void FUN_1406c25c0(Object_1406c25c0* apArg1)
{
    Object2_1406c25c0* value = apArg1->m20;
    apArg1->m18 = 0;
    if (value != 0)
    {
        void* result = value->unk28();
        void* result2 = FUN_1406bf130();
        Object3_1406c25c0* result3 = (Object3_1406c25c0*)(FUN_1406beae0(result2, result));
        if (result3 != 0)
        {
            result3->unk10(value);
        }
    }
    apArg1->m20 = 0;
}
}   // namespace f4m_1406c25c0

// @f4 0x1406c2a60
namespace f4m_1406c2a60 {
// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool FUN_14000ab60(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct ObjectRefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline ObjectRefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    ObjectRefPointer ref;
    ref.m_pointer = 0;
    FUN_14000ab60(handle, ref.m_pointer);
    return ref;
}

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = value;
                const uint32_t size = m_size + sizeof(T);
                if (size > m_capacity)
                    ExpandBuffer(size);
                *(T*)(m_buffer + m_size) = copy;
                m_size = size;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

class CustomActorPackageData;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer(const BSTSmartPointer& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_uiRefCount);
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamWrite)
class BSPathingStreamWrite
{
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
    virtual void vf0a();
    virtual void vf0b();
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void FUN_140f3fe10(BGSSaveGameBuffer* buffer);                // constructor
    void FUN_140f3fe30();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    // src: reasoned name (slot 23, the type name saved before the location)
    virtual const BSFixedString& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;       // slot 24
};

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);   // slot 6
};

// src: RTTI (TESBoundObject)
class TESBoundObject : public TESForm
{
};

// src: RTTI (BGSProcedureActivateExecState)
class BGSProcedureActivateExecState : public IProcedureTreeExecState
{
};

// src: PC_PDB_2019 (BGSPackageDataRef)
struct BGSPackageDataRef
{
    uint8_t pad00[0x20];
};

// src: PC_PDB_2019 (BGSProcedureAcquireExecState)
class BGSProcedureAcquireExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    uint32_t uiAcquireCount;                                // 08
    ObjectRefHandle hAcquireRef;                            // 0c
    uint32_t uiAcquireType;                                 // 10
    TESBoundObject* pAcquireObject;                         // 18
    BGSProcedureActivateExecState* pActivateExecState;      // 20
    BGSPackageDataRef TargetWrapper;                        // 28
};

// src: PC_PDB_2019 0x1406c2a60
void BGSProcedureAcquireExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData)
{
    bool bactivateExecState = pActivateExecState != 0;
    apSaveGameBuffer->Write(uiAcquireCount);
    ObjectRefPointer ref = LookupRef(hAcquireRef);
    apSaveGameBuffer->SaveFormID(ref.m_pointer, 0);
    if (ref.m_pointer)
        ref.m_pointer->DecRefCount();
    apSaveGameBuffer->Write(uiAcquireType);
    apSaveGameBuffer->SaveFormID(pAcquireObject, 0);
    apSaveGameBuffer->Write(bactivateExecState);
    if (bactivateExecState)
        pActivateExecState->SaveGame(apSaveGameBuffer, apCustomData);
}
}   // namespace f4m_1406c2a60

// @f4 0x1406c2b90
namespace f4m_1406c2b90 {
class L2B90Loader;

// src: RTTI .?AVTESBoundObject@@ (a TESForm)
class TESBoundObject : public TESForm {
};

// An object made by a factory: slot 7 (vtable offset 0x38) loads it.
class L2B90Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Load(L2B90Loader* loader, void* unk);  // 7
};

// A factory filed in the registry: slot 1 makes an object.
class L2B90Factory {
public:
    virtual void Unk00();
    virtual L2B90Object* Create();  // 1
};

// One registry entry (24 bytes): its key, factory and chain link.
struct L2B90Entry {
    const void* key;            // 00
    L2B90Factory* factory;      // 08
    L2B90Entry* next;           // 10
};

// The procedure handler registry.
struct L2B90Registry {
    char unk0000[0x0C];          // 0000
    uint32_t capacity;           // 000C
    char unk0010[0x08];          // 0010
    L2B90Entry* sentinel;        // 0018
    char unk0020[0x1800];        // 0020
    L2B90Entry* entries;         // 1820
};

// The data loaded here.
struct L2B90Data {
    char unk00[0x08];            // 00
    uint32_t unk08;              // 08
    uint32_t handle;             // 0C
    uint32_t unk10;              // 10
    char unk14[0x04];            // 14
    TESBoundObject* object;      // 18
    L2B90Object* procedure;      // 20
};

// A pooled type name.
struct L2B90Name {
    void* data;
};

extern L2B90Name DAT_145a030b8;  // the registered type name

void FUN_140d06e20(L2B90Loader* loader, void* value, uint32_t size, uint32_t count);  // reads raw values
void FUN_140009f10(L2B90Loader* loader, uint32_t* handle);                           // reads a reference handle
void FUN_140d06bc0(L2B90Loader* loader, uint32_t* formID);                           // reads a form id
TESForm* FUN_140152c90(uint32_t formID);                                             // looks a form up
L2B90Registry* FUN_1406bf130();                                                      // the handler registry
void FUN_141b10830(uint32_t* result, const void* key, uint32_t seed);               // hashes a key

// The registry entry filed under a key, or NULL.
__forceinline L2B90Entry* L2B90Find(L2B90Registry* registry, const L2B90Name& key)
{
    L2B90Entry* found = NULL;
    uint32_t hash;
    FUN_141b10830(&hash, key.data, 0);
    L2B90Entry* entries = registry->entries;
    if (entries) {
        L2B90Entry* entry = &entries[hash & (registry->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key.data) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != registry->sentinel);
        }
    }
    return found;
}

// Makes an object through the factory registered under a name, or returns NULL.
__forceinline L2B90Object* L2B90Make(L2B90Registry* registry, const L2B90Name& name)
{
    L2B90Object* object = NULL;
    L2B90Entry* entry = L2B90Find(registry, name);
    if (entry && entry->factory) {
        object = entry->factory->Create();
    }
    return object;
}

// src: reasoned name (loads procedure data; the real name is not known yet).
// Reads the data's values, handle and bound object; when the save says it had a procedure object, makes one of the
// registered type and lets it load itself.
void FUN_1406c2b90(L2B90Data* data, L2B90Loader* loader, void* unk)
{
    bool hasProcedure = false;
    FUN_140d06e20(loader, &data->unk08, 4, 4);
    FUN_140009f10(loader, &data->handle);
    FUN_140d06e20(loader, &data->unk10, 4, 4);
    {
        uint32_t formID = 0;
        FUN_140d06bc0(loader, &formID);
        data->object = dynamic_cast<TESBoundObject*>(FUN_140152c90(formID));
    }
    data->procedure = NULL;
    FUN_140d06e20(loader, &hasProcedure, 1, 1);
    if (hasProcedure) {
        data->procedure = L2B90Make(FUN_1406bf130(), DAT_145a030b8);
        data->procedure->Load(loader, unk);
    }
}
}   // namespace f4m_1406c2b90

// @f4 0x1406c2cf0
namespace f4m_1406c2cf0 {
extern "C" void FUN_140729620(void* self, uint32_t value);
extern "C" void FUN_1407296f0(void* self, void* value);
extern "C" void FUN_1406c3fd0(void* self, void* value);

struct Cls_1406c2cf0 {
    uint8_t unk00[0xc];
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
    uint8_t unk28[0x18];
    void* unk40;
};

extern "C" void FUN_1406c2cf0(Cls_1406c2cf0* self)
{
    void* rbx = self->unk40;
    FUN_140729620(rbx, 0);
    uint32_t value = self->unk0c;
    FUN_1407296f0(rbx, &value);
    void* p = self->unk20;
    if (p != nullptr) {
        FUN_1406c3fd0(p, &self->unk28);
    }
}
}   // namespace f4m_1406c2cf0

// @f4 0x1406c2d50
namespace f4m_1406c2d50 {
struct BSFixedString_1406c2d50 {
    const char* data;
};

struct _Obj_1406c2d50 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406c2d50 {
    void** vtbl;
    _Obj_1406c2d50* GetObj() {
        typedef _Obj_1406c2d50* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406c2d50 {
    const char* key;
    _Val_1406c2d50* val;
    _Entry_1406c2d50* next;
};

extern "C" {
    extern BSFixedString_1406c2d50 DAT_145a030a0;
    void FUN_141b10830(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406c2d50 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406c2d50* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406c2d50* entries;

    _Entry_1406c2d50* Find(uint32_t h, const BSFixedString_1406c2d50& key) {
        _Entry_1406c2d50* res = 0;
        if (entries) {
            _Entry_1406c2d50* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" _Table_1406c2d50* FUN_140012080();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406c2d50() {
    _Table_1406c2d50* tbl = FUN_140012080();
    const BSFixedString_1406c2d50& k = DAT_145a030a0;
    uint32_t h;
    FUN_141b10830(&h, k.data, 0);
    _Entry_1406c2d50* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406c2d50* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406c2d50

// @f4 0x1406c2e10
namespace f4m_1406c2e10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406c2e10(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406c2e10

// @f4 0x1406c2e90
namespace f4m_1406c2e90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406c2e90(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406c2e90

// @f4 0x1406c2f40
namespace f4m_1406c2f40 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406c2f40(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406c2f40

// @f4 0x1406c2f60
namespace f4m_1406c2f60 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406c2f60(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406c2f60

// @f4 0x1406c2fb0
namespace f4m_1406c2fb0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1406c2fb0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406c2fb0
