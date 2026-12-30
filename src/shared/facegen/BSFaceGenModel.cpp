// Functions of shared/facegen/BSFaceGenModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "NiTransform.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/RefCountedBlock.h"
#include "NiExtraData.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "shared/Part.h"
#include "types/NiNode.h"
#include "types/BSTriShape.h"
#include "types/NiRTTI.h"
#include "types/BSFaceGenModelExtraData.h"

// @f4 0x14067e7f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSFaceGenModel_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenModel_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BSFaceGenModel_lambda_3917b636_operator_call

// @f4 0x14067e840  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenModel_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BSFaceGenModel_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BSFaceGenModel_lambda_4b841932_operator_call

// @f4 0x14067e890  shared/facegen/BSFaceGenModel.cpp:66
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And18And20(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    return fields;
}

// @f4 0x14067e970  shared/facegen/BSFaceGenModel.cpp:81
namespace ns_BSFaceGenModel_ctor {
extern uint8_t NiRefObject_vftable[];
extern uint8_t BSFaceGenModel_vftable[];
extern uint32_t NiRefObject_ms_uiObjects;

uint64_t * BSFaceGenModel_ctor(uint64_t *self)

{
  *self = (uint64_t)NiRefObject_vftable;
  *(uint32_t *)(self + 1) = 0;
  _InterlockedIncrement((long *)(&NiRefObject_ms_uiObjects));
  *self = (uint64_t)BSFaceGenModel_vftable;
  self[2] = 0;
  *(uint32_t *)(self + 3) = 0;
  return self;
}
}   // namespace ns_BSFaceGenModel_ctor

// @f4 0x14067ea90  shared/facegen/BSFaceGenModel.cpp:87
namespace ns_BSFaceGenModel_ctor_2 {
struct BSFaceGenModelMeshData
{
    long uiRefCount;
};

// src: RTTI
struct BSFaceGenModel
{
    void* vtable;
    uint32_t m_uiRefCount;
    uint32_t unk0c;
    BSFaceGenModelMeshData* spMeshData_pPtr;
    uint32_t MeshProtect_uiLock;
};

extern void* NiRefObject_vftable;
extern void* BSFaceGenModel_vftable;
extern long NiRefObject_ms_uiObjects;

BSFaceGenModel* BSFaceGenModel_ctor_2(BSFaceGenModel* self, const BSFaceGenModel& aRhs)
{
    self->vtable = &NiRefObject_vftable;
    self->m_uiRefCount = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);

    self->vtable = &BSFaceGenModel_vftable;

    self->spMeshData_pPtr = aRhs.spMeshData_pPtr;
    BSFaceGenModelMeshData* ref = aRhs.spMeshData_pPtr;
    if (ref)
        _InterlockedIncrement(&ref->uiRefCount);

    self->MeshProtect_uiLock = 0;
    return self;
}
}   // namespace ns_BSFaceGenModel_ctor_2

// @f4 0x14067eae0  shared/facegen/BSFaceGenModel.cpp:96
namespace ns_BSFaceGenModel_operator_assign {
void BSTSmartPointer_operator_assign_BSFaceGenModel(unsigned __int64, unsigned __int64);

unsigned __int64 BSFaceGenModel_operator_assign(unsigned __int64 auiArg0, unsigned __int64 aRhs)
{
	BSTSmartPointer_operator_assign_BSFaceGenModel(auiArg0 + 0x10, aRhs + 0x10);
	return auiArg0;
}
}   // namespace ns_BSFaceGenModel_operator_assign

// @f4 0x14067eb10  shared/facegen/BSFaceGenModel.cpp:104
namespace ns_BSFaceGenModel_GetSkinInstance {
namespace BSSkin
{
    // src: modding community skin instance type
    class Instance : public NiObject
    {
    };
}

// src: PC_PDB_2019 smart pointer layout and reasoned ownership operations
template <class T>
class NiPointer
{
public:
    T* get() const { return m_pObject; }

    NiPointer& operator=(T* object)
    {
        if (m_pObject == object) {
            return *this;
        }

        T* previous = m_pObject;
        if (object) {
            object->IncRefCount();
        }
        m_pObject = object;
        if (previous) {
            previous->DecRefCount();
        }
        return *this;
    }

private:
    T* m_pObject;
};

class NiNode;
class NiTimeController;
class NiCollisionObject;
class NiProperty;






class BSGeometry : public NiAVObject
{
    NiBound modelBound;
    NiPointer<NiProperty> properties[2];

public:
    NiPointer<BSSkin::Instance> skinInstance; // src: reasoned from the geometry's skin accessor
};

// src: reasoned mesh data layout from ownership and the mesh access chain
class BSFaceGenModelMeshData
{
    uint32_t refCount;
    NiRefObject* morphData;

public:
    BSGeometry* mesh;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 smart pointer type and single-pointer representation
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019 lock type and reasoned state based on acquisition and release
class BSNonReentrantSpinLock
{
public:
    bool TryLock()
    {
        bool acquired = _InterlockedCompareExchange(&lockState, 1, 0) == 0;
        if (acquired) {
            _mm_mfence();
        }
        return acquired;
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lockState, 0);
    }

private:
    long lockState;
};

// src: PC_PDB_2019 class layout
class BSFaceGenModel : public NiRefObject
{
public:
    bool GetSkinInstance(NiPointer<BSSkin::Instance>& arspResult) const;

private:
    BSTSmartPointer<BSFaceGenModelMeshData, BSTSmartPointerIntrusiveRefCount> spMeshData;
    mutable BSNonReentrantSpinLock MeshProtect;
};

// src: PC_PDB_2019 0x14067eb10
bool BSFaceGenModel::GetSkinInstance(NiPointer<BSSkin::Instance>& arspResult) const
{
    const bool locked = MeshProtect.TryLock();
    arspResult = nullptr;

    if (locked && spMeshData.get() && spMeshData.get()->mesh) {
        arspResult = spMeshData.get()->mesh->skinInstance.get();
    }

    const bool found = arspResult.get() != nullptr;
    if (locked) {
        MeshProtect.Unlock();
    }
    return found;
}
}   // namespace ns_BSFaceGenModel_GetSkinInstance

// @f4 0x14067ebd0  shared/facegen/BSFaceGenModel.cpp:117
namespace ns_BSFaceGenModel_GetMorph {
// src: RTTI and the intrusive reference-count operations.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

// src: RTTI.
class BSFaceGenMorphData : public NiRefObject {};

// src: PC_PDB_2019 0x14067ebd0
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}

    ~NiPointer() {
        T* previous = m_pObject;
        if (previous && _InterlockedExchangeAdd(&previous->refCount, -1) - 1 == 0)
            previous->DeleteThis();
    }

    NiPointer& operator=(NiPointer&& other) {
        if (m_pObject != other.m_pObject) {
            T* previous = m_pObject;
            m_pObject = other.m_pObject;
            other.m_pObject = previous;
        }
        return *this;
    }

    NiPointer& operator=(T* object) {
        T* previous = m_pObject;
        if (previous != object) {
            if (object)
                _InterlockedIncrement(&object->refCount);
            m_pObject = object;
            if (previous && _InterlockedDecrement(&previous->refCount) == 0)
                previous->DeleteThis();
        }
        return *this;
    }

    operator bool() const { return m_pObject != nullptr; }

private:
    T* m_pObject;
};

// src: PC_PDB_2019 0x140004c90, with the flag identified by the lock operations.
class BSNonReentrantSpinLock {
public:
    bool TryLock() {
        long expected = 0;
        const bool acquired = CompareExchange(expected, 1);
        if (acquired)
            _mm_mfence();
        return acquired;
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&locked, 0);
    }

private:
    bool CompareExchange(long& expected, long desired) {
        const long comparand = expected;
        expected = _InterlockedCompareExchange(&locked, desired, comparand);
        return expected == comparand;
    }

    long locked;
};

// src: PC_PDB_2019 0x14066ba30 and the resource lookup in GetMorph.
namespace BSFaceGenDB {
namespace TRI {
class TriData {
    // The fields preceding the morph are opaque here.
    uint64_t resourceState;
    uint64_t fileHeader;
    uint64_t vertexState;
    uint64_t triangleState;
    uint64_t textureState;
    uint64_t morphState;
    uint64_t modifierState;
    uint64_t vertexData;
    uint64_t triangleData;
    uint64_t textureData;
    uint64_t modifierData;

public:
    BSFaceGenMorphData* morph;
};
}
}

// src: PC_PDB_2019 0x14067fa80, with members named for the lookup in GetMorph.
struct FaceGenTriEntry {
    uint64_t resourceID;
    uint64_t cacheState;
    uint64_t streamState;
    uint64_t entryState;
    BSFaceGenDB::TRI::TriData* triData;
};

// src: PC_PDB_2019 0x14067e890, with members named for the mesh and TRI resources.
class BSFaceGenModelMeshData {
    long refCount;
    NiNode* mesh;
    BSTriShape* meshEntry;

public:
    FaceGenTriEntry* triEntry;

    BSFaceGenDB::TRI::TriData* GetTriData() const {
        return triEntry ? triEntry->triData : nullptr;
    }
};

class BSFaceGenModel : public NiRefObject {
public:
    bool GetMorph(NiPointer<BSFaceGenMorphData>& arspResult) const;

private:
    // src: PC_PDB_2019 0x14067ebd0
    BSFaceGenModelMeshData* spMeshData;
    mutable BSNonReentrantSpinLock MeshProtect;
};

// src: PC_PDB_2019 0x14067ebd0
bool BSFaceGenModel::GetMorph(NiPointer<BSFaceGenMorphData>& arspResult) const {
    const bool acquired = MeshProtect.TryLock();
    arspResult = NiPointer<BSFaceGenMorphData>();
    if (acquired && spMeshData) {
        const BSFaceGenDB::TRI::TriData* triData = spMeshData->GetTriData();
        arspResult = triData ? triData->morph : nullptr;
    }
    const bool hasMorph = static_cast<bool>(arspResult);
    if (acquired)
        MeshProtect.Unlock();
    return hasMorph;
}
}   // namespace ns_BSFaceGenModel_GetMorph

// @f4 0x14067eca0  shared/facegen/BSFaceGenModel.cpp:132
void BSFaceGenModel_LoadModelMesh(void* a, void* b, void* c, void* d, bool e);

// Reasoned: forwards to BSFaceGenModel_LoadModelMesh.
void BSFaceGenModel_LoadModel(void* a, void* b, void* c, void* d, bool e)
{
    BSFaceGenModel_LoadModelMesh(a, b, c, d, e);
}

// @f4 0x14067eeb0  shared/facegen/BSFaceGenModel.cpp:226
struct ActionContext;
struct ActionSource;
struct ActionTarget;
struct ActionName;

// Argument whose name decides whether the action can run.
struct ActionArgument
{
    void* vtable;
    ActionName* name;  // 0x08
};

bool BSFaceGenModel_CreateNewMesh(ActionContext* context, ActionTarget* target);
int BSFixedString_QLength(ActionName** name);
bool BSFaceGenModel_ApplyMorphToExistingMesh(ActionContext* context, ActionSource* source, ActionArgument* argument, ActionTarget* target,
                   float value, bool immediate);

// Runs the action right away when the target accepts it and the argument is named.
bool BSFaceGenModel_ApplyMorphToNewMesh(ActionContext* context, ActionSource* source, ActionArgument* argument, ActionTarget* target,
                   float value)
{
    if (BSFaceGenModel_CreateNewMesh(context, target) && BSFixedString_QLength(&argument->name))
        return BSFaceGenModel_ApplyMorphToExistingMesh(context, source, argument, target, value, true);
    return false;
}

// @f4 0x14067f080  shared/facegen/BSFaceGenModel.cpp:321
namespace ns_BSFaceGenModel_UnloadMeshData {
extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
}

class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);

public:
    void Deallocate(void* ptr, bool aligned);

    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
};

class BSNonReentrantSpinLock {
public:
    bool TryLock() {
        bool locked = (_InterlockedCompareExchange(&uiLock, 1, 0) == 0);
        if (locked) {
            _mm_mfence();
        }
        return locked;
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    volatile long uiLock;
};


class BSFaceGenModelMeshData {
public:
    ~BSFaceGenModelMeshData();

    volatile long m_uiRefCount;
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* p) {
        if (m_pObject != p) {
            T* old = m_pObject;
            m_pObject = p;
            if (old && _InterlockedDecrement(&old->m_uiRefCount) == 0) {
                old->~T();
                MemoryManager::GetSingleton()->Deallocate(old, false);
            }
        }
        return *this;
    }

    T* m_pObject;
};

class BSFaceGenModel : public NiRefObject {
public:
    void UnloadMeshData();

    BSTSmartPointer<BSFaceGenModelMeshData> spMeshData;
    BSNonReentrantSpinLock MeshProtect;
};

// src: PC_PDB_2019 0x14067f080
void BSFaceGenModel::UnloadMeshData() {
    if (MeshProtect.TryLock()) {
        spMeshData = 0;
        MeshProtect.Unlock();
    }
}
}   // namespace ns_BSFaceGenModel_UnloadMeshData

// @f4 0x14067f4e0  shared/facegen/BSFaceGenModel.cpp:295
// One 8-byte smart-pointer slot.
struct RefSlot {
    void* ptr;
};

// An array object whose element storage begins at offset 0x20.
struct RefSlotArray {
    char header[0x20];
    RefSlot slots[1];
};

// Assigns the smart pointer in the source slot into the destination slot.
void BSFixedString_operator_assign(void* destination, void* source);

// Assign element `index` of the array from the given smart-pointer slot.
void BSFaceGenModelExtraData_SetBoneName(RefSlotArray* self, uint32_t index, void* value)
{
    BSFixedString_operator_assign(&self->slots[index], value);
}

// @f4 0x14067f500  shared/facegen/BSFaceGenModel.cpp:308
namespace ns_BSFaceGenModelExtraData_InitSDM {
extern "C" void* BSFixedString_ctor_char(void* self, const char* str);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSFixedString_operator_assign_2(void* self, void* str);
extern "C" char str_FMD;
extern "C" char BSFaceGenModelExtraData_sTag;

extern "C" void BSFaceGenModelExtraData_InitSDM()
{
    char buffer[8];
    void* str = BSFixedString_ctor_char(buffer, &str_FMD);
    BSFixedString_operator_assign_2(&BSFaceGenModelExtraData_sTag, str);
    BSFixedString_dtor(buffer);
}
}   // namespace ns_BSFaceGenModelExtraData_InitSDM

// @f4 0x14067f590  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSFaceGenModel_lambda_c3ad1278_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_TRI;
void BSResource_Streamer_RescheduleEntry_BSTSmartPointer(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenModel_lambda_c3ad1278_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSTSmartPointer(&BSTSingletonSDMBase_pinstanceS_TRI->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BSFaceGenModel_lambda_c3ad1278_operator_call

// @f4 0x14067f620  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenModel_lambda_d5d73ef8_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(DispatchSink* sink, Record* record);

bool BSFaceGenModel_lambda_d5d73ef8_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_TRI;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BSFaceGenModel_lambda_d5d73ef8_operator_call

// @f4 0x14067f670  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSFaceGenModel_lambda_d5d73ef8_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_TRI);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x14067f750  shared/facegen/BSFaceGenDB.h:61
namespace ns_BSFaceGenDB_TRI_DBTraits_ArgsType_ctor_bool {
// Stand-in for the engine string type whose constructor runs first.
class BSFixedString
{
public:
    BSFixedString(const char* str);

private:
    const char* m_data;
};

// Stand-in record; the target is its constructor (no PDB name).
struct Object
{
    BSFixedString name;     // +0x00
    unsigned int field08;   // +0x08
    unsigned char field0C;  // +0x0c
    unsigned char field0D;  // +0x0d
    unsigned char field0E;  // +0x0e

    Object(unsigned char arg2, unsigned int arg3,
                     unsigned char arg4, unsigned char arg5,
                     const char* text);
};

// src: reasoned name (record constructor)
Object::Object(unsigned char abHair, unsigned int auiBaseVertexCount,
                                   unsigned char abOverrideBaseVertexCount, unsigned char abHasWrinkleData,
                                   const char* apWrinkleMapPath)
    : name(apWrinkleMapPath)
{
    field08 = auiBaseVertexCount;
    field0C = abHair;
    field0D = abOverrideBaseVertexCount;
    field0E = abHasWrinkleData;
}
}   // namespace ns_BSFaceGenDB_TRI_DBTraits_ArgsType_ctor_bool

// @f4 0x14067f850  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_BSFaceGenModelMeshData {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSFaceGenModelMeshData_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor_BSFaceGenModelMeshData(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSFaceGenModelMeshData_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSTSmartPointer_dtor_BSFaceGenModelMeshData

// @f4 0x14067f8d0
namespace ns_BSFaceGenModelExtraData_dtor {
struct Object;
struct NiRefObject;

struct Object
{
    uint8_t pad0[0x18];
    NiRefObject* m18; // +0x18
    uint8_t pad20[0x400];
    unsigned char m420; // +0x420
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


void BSFixedString_dtor(void*);
void NiExtraData_dtor(void*);

void BSFaceGenModelExtraData_dtor(Object* apArg1)
{
    void* cur = &apArg1->m420;
    int cur2 = 0x7f;
    do
    {
        auto t1 = (uint8_t*)cur;
        cur = (char*)cur - 0x8;
        BSFixedString_dtor(t1 - 0x8);
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    if (0 != (&apArg1->m18)[0])
    {
        NiRefObject* value3 = (&apArg1->m18)[0];
        unsigned long count0 = _InterlockedDecrement((long*)&apArg1->m18->m_uiRefCount);
        if (count0 == 0)
        {
            value3->DeleteThis();
        }
    }
    NiExtraData_dtor(apArg1);
}
}   // namespace ns_BSFaceGenModelExtraData_dtor

// @f4 0x14067f950  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BSFaceGenModel {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void BSFaceGenModelMeshData_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_operator_assign_BSFaceGenModel(Handle* handle, Handle* aRhs)
{
    Counted* incoming = aRhs->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSFaceGenModelMeshData_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSFaceGenModel

// @f4 0x14067f9d0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BSFaceGenModel_2 {
// BSFaceGenModelMeshData and its intrusive-refcount smart pointer.  // src: PDB 1.10.155
struct BSFaceGenModelMeshData {
    long uiRefCount;
};

struct BSTSmartPointer {
    BSFaceGenModelMeshData* pPtr;
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void BSFaceGenModelMeshData_dtor(BSFaceGenModelMeshData* p);            // ~BSFaceGenModelMeshData
void MemoryManager_Deallocate(unsigned char* pool, void* p, bool b);  // MemoryManager::Deallocate
void MemoryManager_UpdateInitState(unsigned char* pool, unsigned* fence);  // MemoryManager::UpdateInitState

// BSTSmartPointer<BSFaceGenModelMeshData,BSTSmartPointerIntrusiveRefCount>::operator=  // src: PDB 1.10.155
BSTSmartPointer* BSTSmartPointer_operator_assign_BSFaceGenModel_2(BSTSmartPointer* self, BSFaceGenModelMeshData* apRhs)
{
    BSFaceGenModelMeshData* pPtr = self->pPtr;
    if (apRhs != pPtr) {
        if (apRhs != nullptr)
            _InterlockedIncrement(&apRhs->uiRefCount);
        self->pPtr = apRhs;
        if (pPtr != nullptr && _InterlockedDecrement(&pPtr->uiRefCount) == 0) {
            BSFaceGenModelMeshData_dtor(pPtr);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pPtr, false);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSFaceGenModel_2

// @f4 0x14067fa40  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSSkin_Instance_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x14067fa80  bsresource/BSResourceEntryDB.h:363
namespace ns_BSResource_RHandleType_operator_assign_BSFaceGenModel {
// addr: 0x14067fa80
// src: PC_PDB_2019 0x14067fa80
// src: public symbol name, PC_PDB_2019 0x14067fa80

// BSResource::EntryBase
struct LocalEntryBase;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(LocalEntryBase* apEntry) throw();

// BSResource::EntryQueue
struct LocalEntryQueue
{
    LocalEntryBase* pHead;
    LocalEntryBase* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void BSResource_EntryQueue_Push_TRI(LocalEntryBase* apEntry) throw();
};

// BSResource::EntryDB for face gen tri data
struct LocalEntryDB
{
    uint8_t pad00000[0x11700];
    LocalEntryQueue queues[32];
    uint32_t uiQueueIndex;
};

extern LocalEntryDB* BSTSingletonSDMBase_pinstanceS_TRI;

// BSResource::RHandleType
struct RHandle
{
    LocalEntryBase* pEntry;

    // operator=
    RHandle* BSResource_RHandleType_operator_assign_BSFaceGenModel(RHandle* apRhs);
};

RHandle* RHandle::BSResource_RHandleType_operator_assign_BSFaceGenModel(RHandle* arRhs)
{
    LocalEntryBase* pNew = arRhs->pEntry;
    LocalEntryBase* pOld = pEntry;
    if (pNew != pOld)
    {
        arRhs->pEntry = 0;
        pEntry = pNew;
        if (pOld)
        {
            LocalEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_TRI;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 31;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~31u);
                ((LocalEntryQueue*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->BSResource_EntryQueue_Push_TRI(pOld);
            }
        }
    }
    return this;
}
}   // namespace ns_BSResource_RHandleType_operator_assign_BSFaceGenModel

// @f4 0x14067fb80
namespace ns_BSFaceGenModel_scalar_deleting_dtor {
// Forward declarations from DECLS.txt
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// Callees
void __fastcall BSFaceGenModel_dtor(void *thisPtr);
void __fastcall MemoryManager_UpdateInitState(unsigned char *cbuffer, unsigned *uiinitFence);
void __fastcall MemoryManager_Deallocate(unsigned char *cbuffer, void *ptr, int bSub);

// BSFaceGenModel scalar deleting destructor // src: PDB 1.10.155
void *__fastcall BSFaceGenModel_scalar_deleting_dtor(void *thisPtr, int flags)
{
    BSFaceGenModel_dtor(thisPtr);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, 0);
    }
    return thisPtr;
}
}   // namespace ns_BSFaceGenModel_scalar_deleting_dtor

// @f4 0x14067fbe0
namespace ns_BSFaceGenModelExtraData_scalar_deleting_dtor {
struct Object;
struct NiRefObject;

struct Object
{
    uint8_t pad0[0x18];
    NiRefObject* __restrict m18; // +0x18
    bool pad20[0x400];
    unsigned char m420; // +0x420
};

struct NiRefObject
{
    virtual void vf0() throw();
    virtual void* DeleteThis() throw();
    unsigned int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern bool MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* NiExtraData_dtor(void*);

void* BSFaceGenModelExtraData_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    void* cur = &apArg1->m420;
    int32_t cur2 = 0x7f;
    do
    {
        auto t1 = (int8_t*)cur;
        auto t2 = (uint8_t*)cur;
        cur = (t1) - 0x8;
        BSFixedString_dtor(t2 - 0x8);
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    if ((&apArg1->m18)[0] != 0)
    {
        NiRefObject* __restrict value4 = (&apArg1->m18)[0];
        long fc_t1 = _InterlockedDecrement ( ( long * ) & apArg1 -> m18 -> m_uiRefCount ) ;
        if ( !fc_t1 ) {
            value4->DeleteThis();
        }
    }
    NiExtraData_dtor(apArg1);
    if ((1 & apArg2) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSFaceGenModelExtraData_scalar_deleting_dtor

// @f4 0x14067fc90
namespace ns_BSFaceGenModelMeshData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSFaceGenModelMeshData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSFaceGenModelMeshData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSFaceGenModelMeshData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSFaceGenModelMeshData_scalar_deleting_dtor

// @f4 0x14067fd10  shared/facegen/BSFaceGenModel.h:158
extern const NiRTTI BSFaceGenModelExtraData_ms_RTTI;


// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFaceGenModelExtraData::GetRTTI() const
{
    return &BSFaceGenModelExtraData_ms_RTTI;
}

// @f4 0x14067fd20  shared/facegen/BSFaceGenModel.h:78
namespace ns_BSFaceGenModelMeshData_GetTri {

struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Part part;  // 20
};

struct BSFaceGenModelMeshData {
    uint64_t unk00;  // 00
    uint64_t spModelRoot;  // 08
    uint64_t spModel;  // 10
    Inner* inner;  // 18

    Part* BSFaceGenModelMeshData_GetTri();
};

Part* BSFaceGenModelMeshData::BSFaceGenModelMeshData_GetTri()
{
    return &inner->part;
}
}   // namespace ns_BSFaceGenModelMeshData_GetTri

// @f4 0x14067fd30  shared/facegen/BSFaceGenDB.h:104
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BSFaceGenDB_TRI_TriData_QData(UnkObject* self) {
    return &self->unk10;
}

// @f4 0x14067fd40  shared/facegen/BSFaceGenModel.h:80
struct InnerData
{
    uint8_t unk00[0x58];
    uint64_t value;
};

struct MiddleData
{
    uint8_t unk00[0x20];
    InnerData* innerData;
};

struct TargetStruct
{
    uint8_t unk00[0x18];
    MiddleData* middleData;
};

extern "C" uint64_t BSFaceGenModelMeshData_QMorphData(TargetStruct* self)
{
    if (self->middleData != nullptr)
    {
        if (self->middleData->innerData != nullptr)
        {
            return self->middleData->innerData->value;
        }
    }

    return 0;
}

// @f4 0x14067fd60  shared/facegen/BSFaceGenModel.h:81
namespace ns_BSFaceGenModelMeshData_QTriData {
struct BSFaceGenModelMeshData;
struct Type1_18;

struct BSFaceGenModelMeshData
{
	char pad00[0x18];
	Type1_18* hTri;
    unsigned __int64 QTriData();
};

struct Type1_18
{
	char pad00[0x20];
	unsigned __int64 u20;
};

unsigned __int64 BSFaceGenModelMeshData::QTriData()
{

	return hTri->u20 + 0x10;
}
}   // namespace ns_BSFaceGenModelMeshData_QTriData

// @f4 0x14067fd70  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_BSFaceGenModelMeshData_Release {
class MemoryManager;

struct BSFaceGenModelMeshData {
    volatile long referenceCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSFaceGenModelMeshData_dtor(BSFaceGenModelMeshData* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(BSFaceGenModelMeshData* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->referenceCount) == 0) {
        BSFaceGenModelMeshData_dtor(apPtr);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSFaceGenModelMeshData_Release

// @f4 0x142a53a60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenModel {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenModel;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenModel(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenModel

// @f4 0x142a53a70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenModel {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenModel;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenModel(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenModel

// @f4 0x142a53a80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenModel {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenModel;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenModel(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenModel

// @f4 0x142a53a90  shared/facegen/BSFaceGenModel.cpp:58
namespace ns_init_BSFaceGenModelExtraData_ms_RTTI {
// src: reasoned name

extern unsigned char BSFaceGenModelExtraData_ms_RTTI[];
extern unsigned char NiExtraData_ms_RTTI[];
void* NiRTTI_ctor(void*, void*, void*);

void* init_BSFaceGenModelExtraData_ms_RTTI()
{
    return NiRTTI_ctor(BSFaceGenModelExtraData_ms_RTTI, "BSFaceGenModelExtraData", NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSFaceGenModelExtraData_ms_RTTI

// @f4 0x142a53ab0  shared/facegen/BSFaceGenModel.cpp:302
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BSFaceGenModelExtraData_sTag();
extern uint64_t BSFaceGenModelExtraData_sTag;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BSFaceGenModelExtraData_sTag() {
    BSFixedString_ctor(&BSFaceGenModelExtraData_sTag);
    atexit_atonexit(atexit_BSFaceGenModelExtraData_sTag);
}

// @f4 0x142bb7400
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenModel

// @f4 0x142bb7410
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenModel

// @f4 0x142bb7420
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenModel

// @f4 0x142bb7430
namespace ns_atexit_BSFaceGenModelExtraData_sTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSFaceGenModelExtraData_sTag;
void BSFixedString_dtor(void *object);

void atexit_BSFaceGenModelExtraData_sTag() { BSFixedString_dtor(&BSFaceGenModelExtraData_sTag); }
}   // namespace ns_atexit_BSFaceGenModelExtraData_sTag
