// Functions of bsshader/BSResourceReloadManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include "BSFixedString.h"
#include <stdint.h>
#include <intrin.h>
#include "shared/Member18_Object.h"
#include "shared/Member20_Object.h"
#include "shared/PoolState.h"
#include "BSTArray_inst.h"
#include "shared/BSTListHeapAllocator.h"
#include "NiAVObject.h"
#include "fields/BSResourceReloadManager.h"
#include "types/NiCollisionObject.h"
#include "types/BSShaderData.h"
#include "enums/BSContainer.h"

// @f4 0x14289a860  bsshader/BSResourceReloadManager.cpp:48
namespace ns_BSResourceReloadManager_ctor {
// src: PC_PDB_2019 0x14289a860 (declaration types; members are read and written at byte offsets)

extern uint64_t BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager;
uint8_t* BSDirectoryMonitor_ctor(uint8_t*);

struct LocalQ
{
    uint8_t pad0[0x28];
    uint64_t volatile q;
};

uint64_t BSResourceReloadManager_ctor(uint8_t* self)
{
    BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager = (uint64_t)self;
    *(uint64_t *)&((fields::BSResourceReloadManager *)self)->PendingTextures_pList = (uint64_t)0;
    *(uint64_t *)&((fields::BSResourceReloadManager *)self)->PendingMaterials_pList = (uint64_t)0;
    BSDirectoryMonitor_ctor((self + 0x18));
    BSDirectoryMonitor_ctor((self + 0x20));
    BSSpinLock* l = (BSSpinLock*)(self + 0x28);
    l->owningThread = 0;
    l->lockCount = 0;
    (void)((LocalQ*)self)->q;
    return (uint64_t)self;
}
}   // namespace ns_BSResourceReloadManager_ctor

// @f4 0x14289a8b0  bsshader/BSResourceReloadManager.cpp:53
namespace ns_BSResourceReloadManager_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, PoolState*);
extern void* BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager;
struct ListA { void* p; void BSTList_BSFixedString_BSTListHeapAllocator_Clear(); };
struct ListB { void* p; void BSTList_Clear_BSResourceReloadManager(); };
struct Res { void* p; void BSDirectoryMonitor_StopMonitoring(); void BSDirectoryMonitor_dtor(); };
template <class T> inline void FreeField(T& f) {
    void* p = f.p;
    if (p) {
        if (MemoryManager_Instance_uiinitFence.state != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(p, false);
        f.p = 0;
    }
}
struct BSResourceReloadManager {
    void* vt; ListA a; ListB b; Res r1; Res r2;
    void BSResourceReloadManager_dtor();
};
void BSResourceReloadManager::BSResourceReloadManager_dtor() {
    r1.BSDirectoryMonitor_StopMonitoring();
    r2.BSDirectoryMonitor_StopMonitoring();
    r2.BSDirectoryMonitor_dtor();
    r1.BSDirectoryMonitor_dtor();
    b.BSTList_Clear_BSResourceReloadManager();
    FreeField(b);
    a.BSTList_BSFixedString_BSTListHeapAllocator_Clear();
    FreeField(a);
    BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager = 0;
}
}   // namespace ns_BSResourceReloadManager_dtor

// @f4 0x14289a9b0  bsshader/BSResourceReloadManager.cpp:122
struct BSResourceReloadManager;

struct BSResourceReloadManager
{
	char pad00[0x18];
	Member18_Object k18;
	Member20_Object k20;
    void Shutdown();
};

void BSDirectoryMonitor_StopMonitoring(void*);

void BSResourceReloadManager::Shutdown()
{
	BSDirectoryMonitor_StopMonitoring(&k18);
	BSDirectoryMonitor_StopMonitoring(&k20);
}

// @f4 0x14289a9e0  bsshader/BSResourceReloadManager.cpp:249
// Does nothing (an empty override or callback).
void BSResourceReloadManager_Update()
{
}

// @f4 0x14289b000  bsshader/BSResourceReloadManager.cpp:140
namespace ns_BSResourceReloadManager_RegisterTextureForReload_NameContext_ctor {
void* BSResource_PrepareName(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* BSResourceReloadManager_RegisterTextureForReload_NameContext_ctor(char* apThis, const char* apName)
{
	*reinterpret_cast<void**>(apThis + 0x108) = BSResource_PrepareName(apThis, 0x104, apName, "textures\\");
	return apThis;
}
}   // namespace ns_BSResourceReloadManager_RegisterTextureForReload_NameContext_ctor

// @f4 0x14289b060  bsshader/BSResourceReloadManager.cpp:210
namespace ns_BSResourceReloadManager_lambda_6de13da0_operator_call {
void BSTList_NiAVObject_BSTListHeapAllocator_AddFront(void* object, void* destination);

int BSResourceReloadManager_lambda_6de13da0_operator_call(void** source, void* apChild)
{
    BSTList_NiAVObject_BSTListHeapAllocator_AddFront(*source, &apChild);
    return BSContainer::Continue;
}
}   // namespace ns_BSResourceReloadManager_lambda_6de13da0_operator_call

// @f4 0x14289b0a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSResourceReloadManager_lambda_26c4bd6a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSResourceReloadManager_lambda_26c4bd6a_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSResourceReloadManager_lambda_26c4bd6a_operator_call

// @f4 0x14289b120  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSResourceReloadManager_lambda_c11214f7_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool BSResourceReloadManager_lambda_c11214f7_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSResourceReloadManager_lambda_c11214f7_operator_call

// @f4 0x14289b1b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSResourceReloadManager_lambda_5eb5ad75_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSResourceReloadManager_lambda_5eb5ad75_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSResourceReloadManager_lambda_5eb5ad75_operator_call

// @f4 0x14289b1d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSResourceReloadManager_lambda_5eb5ad75_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSResourceReloadManager_lambda_5eb5ad75_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSResourceReloadManager_lambda_5eb5ad75_helper_func_cdecl

// @f4 0x14289b220  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool BSResourceReloadManager_lambda_f54064c8_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, handle);
    return true;
}

// @f4 0x14289b240  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSResourceReloadManager_lambda_f54064c8_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool BSResourceReloadManager_lambda_f54064c8_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_BSResourceReloadManager_lambda_f54064c8_helper_func_cdecl

// @f4 0x14289b270  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_6de13da0 {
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



// The collision object of a scene-graph object.  src: RTTI

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    T* get() const { return ptr; }

    T* ptr;
};

// An object in the scene graph.  src: RTTI; layout src: modding community (CommonLibF4 NiAVObject)
class NiAVObject {
public:
    uint8_t pad00[0xb0];
    NiBound worldBound;                           // src: reasoned (+0xb0)
    uint8_t padC0[0x40];
    NiPointer<NiCollisionObject> collisionObject;  // src: modding community (CommonLibF4, +0x100)
};

// An array of scene-graph pointers.  src: modding community (Buffout 4 PDB, name); layout src: modding community
// (CommonLibF4 NiTArray)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;
    uint16_t growBy;
};

// A scene-graph node with children.  src: RTTI; layout src: reasoned (children at +0x120)
class NiNode : public NiAVObject {
public:
    // NiNode::ForEachChild<_lambda_6de13da0cc2c4a0949c61a1af02a6b9c_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult NiNode_ForEachChild_lambda_6de13da0(F& functor);

    uint8_t pad108[0x18];
    NiTObjectArray<NiPointer<NiAVObject> > children;
};

// The allocator of a linked list.  src: modding community (Buffout 4 PDB, name)

// A linked list.  src: modding community (Buffout 4 PDB, name)
template <class T, class Allocator>
class BSTList;

template <>
class BSTList<NiAVObject*, BSTListHeapAllocator> {
public:
    // BSTList<NiAVObject*,BSTListHeapAllocator>::AddFront  // src: modding community (Buffout 4 PDB)
    void BSTList_NiAVObject_BSTListHeapAllocator_AddFront(NiAVObject*& object);
};

// _lambda_6de13da0cc2c4a0949c61a1af02a6b9c_: puts each child in a list (its type has no name in C++).
struct ListChildren6de13da0 {
    BSContainer::ForEachResult operator()(NiAVObject* child)
    {
        list->BSTList_NiAVObject_BSTListHeapAllocator_AddFront(child);
        return BSContainer::kContinue;
    }

    BSTList<NiAVObject*, BSTListHeapAllocator>* list;
};

// Calls the lambda on each child until it says to stop.
template <>
BSContainer::ForEachResult NiNode::NiNode_ForEachChild_lambda_6de13da0<ListChildren6de13da0>(ListChildren6de13da0& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; result == BSContainer::kContinue && i < children.freeIndex; ++i) {
        NiAVObject* child = children.data[i].get();
        if (child) {
            result = functor(child);
        }
    }
    return result;
}
}   // namespace ns_NiNode_ForEachChild_lambda_6de13da0

// @f4 0x14289b3d0  bsshader/BSResourceReloadManager.cpp:41
namespace ns_MaterialNameContext_ctor {
void* BSResource_PrepareName(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* MaterialNameContext_ctor(char* apThis, const char* apName)
{
	*reinterpret_cast<void**>(apThis + 0x108) = BSResource_PrepareName(apThis, 0x104, apName, "materials\\");
	return apThis;
}
}   // namespace ns_MaterialNameContext_ctor

// @f4 0x14289b400
namespace ns_BSResourceReloadManager_MaterialReloadData_ctor {
extern "C" void BSFixedString_ctor_2(void* self, void* other);

struct MaterialReloadData {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
};

extern "C" MaterialReloadData* BSResourceReloadManager_MaterialReloadData_ctor(MaterialReloadData* self, MaterialReloadData* other)
{
    BSFixedString_ctor_2(self, other);
    self->unk08 = other->unk08;
    self->unk0c = other->unk0c;
    self->unk10 = other->unk10;
    self->unk18 = other->unk18;
    return self;
}
}   // namespace ns_BSResourceReloadManager_MaterialReloadData_ctor

// @f4 0x14289b440  bsshader/BSResourceReloadManager.h:63
namespace ns_BSResourceReloadManager_MaterialReloadData_ctor_BSFixedString {
struct MaterialReloadData {
    char head[8];
    char name[0x10];  // 08
    void* extra;      // 18
};
void BSFixedString_ctor_2(MaterialReloadData* object);
const char* BSFixedString_QString(void* name);
void BSResource_ID_ctor_char_BSResourceID(void* name, const char* text);

// Constructs the object from the source name: its head, the name text at +8, and a null +0x18.
MaterialReloadData* BSResourceReloadManager_MaterialReloadData_ctor_BSFixedString(MaterialReloadData* object, void* aMaterialPath)
{
    BSFixedString_ctor_2(object);
    BSResource_ID_ctor_char_BSResourceID(object->name, BSFixedString_QString(aMaterialPath));
    object->extra = 0;
    return object;
}
}   // namespace ns_BSResourceReloadManager_MaterialReloadData_ctor_BSFixedString

// @f4 0x14289b480  bscore/bstlist.inl:138
namespace ns_BSTList_NiAVObject_BSTListHeapAllocator_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTList_NiAVObject_BSTListHeapAllocator_Clear(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_NiAVObject_BSTListHeapAllocator_dtor(void* apArg1)
{
    BSTList_NiAVObject_BSTListHeapAllocator_Clear(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace ns_BSTList_NiAVObject_BSTListHeapAllocator_dtor

// @f4 0x14289b4e0  bscore/bstlist.inl:138
namespace ns_BSTList_dtor_BSResourceReloadManager {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTList_Clear_BSResourceReloadManager(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_dtor_BSResourceReloadManager(void* apArg1)
{
    BSTList_Clear_BSResourceReloadManager(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace ns_BSTList_dtor_BSResourceReloadManager

// @f4 0x14289b540  bscore/bstlist.inl:138
namespace ns_BSTList_BSFixedString_BSTListHeapAllocator_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTList_BSFixedString_BSTListHeapAllocator_Clear(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_BSFixedString_BSTListHeapAllocator_dtor(void* apArg1)
{
    BSTList_BSFixedString_BSTListHeapAllocator_Clear(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace ns_BSTList_BSFixedString_BSTListHeapAllocator_dtor

// @f4 0x14289b6c0
namespace ns_BSResourceReloadManager_MaterialReloadData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSResourceReloadManager_MaterialReloadData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSResourceReloadManager_MaterialReloadData_scalar_deleting_dtor

// @f4 0x14289b750  bscore/bstlist.inl:311
namespace ns_BSTList_AddBack_BSResourceReloadManager {
namespace BSResource {
struct ID {
    unsigned int file;
    unsigned int extension;
    unsigned int directory;
};
}


// src: PC_PDB_2019 0x14289b750
class BSResourceReloadManager {
public:
    struct MaterialReloadData {
        BSFixedString MaterialPath;
        BSResource::ID MaterialResID;
        BSShaderData* pShaderData;
    };
};

extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

// src: PC_PDB_2019 0x141b0efd0
class MemoryManager {
public:
    static MemoryManager* GetSingleton() // src: Reasoned name for accessing the shared memory manager.
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence); // src: PC_PDB_2019 0x141b0f450
};

// src: Reasoned names for the list links and stored value.
template <class T>
class BSTListNode {
public:
    BSTListNode* pNext;
    BSTListNode* pPrevious;
    T value;
};

// src: PC_PDB_2019 0x14289b750
template <class T>
class BSTListHeapAllocator {
protected:
    static BSTListNode<T>* AllocateNode() // src: Reasoned name for allocating node storage.
    {
        return static_cast<BSTListNode<T>*>(
            MemoryManager::GetSingleton()->Allocate(sizeof(BSTListNode<T>), 0, false));
    }
};

template <class T, template <class> class Allocator>
class BSTList : private Allocator<T> {
public:
    bool AddBack(const T& aValue);

private:
    BSTListNode<T>* CreateNode(const T& aValue); // src: PC_PDB_2019 0x14289bf10

    bool CreateList() // src: Reasoned name for allocating and linking the sentinel.
    {
        pList = this->AllocateNode();
        if (pList) {
            pList->pNext = pList;
            pList->pPrevious = pList;
        }
        return pList != nullptr;
    }

    BSTListNode<T>* pList;
};

// src: PC_PDB_2019 0x14289b750
template <class T, template <class> class Allocator>
bool BSTList<T, Allocator>::AddBack(const T& aValue)
{
    bool added = false;
    if (pList || CreateList()) {
        BSTListNode<T>* node = CreateNode(aValue);
        if (node) {
            node->pNext = pList;
            node->pPrevious = pList->pPrevious;
            pList->pPrevious->pNext = node;
            pList->pPrevious = node;
            added = true;
        }
    }
    return added;
}

template bool BSTList<BSResourceReloadManager::MaterialReloadData, BSTListHeapAllocator>::AddBack(
    const BSResourceReloadManager::MaterialReloadData& aValue);
}   // namespace ns_BSTList_AddBack_BSResourceReloadManager

// @f4 0x14289b970  bscore/bstlist.inl:156
namespace ns_BSTList_NiAVObject_BSTListHeapAllocator_AddFront {
// src: PC_PDB_2019 0x141b0efd0
class MemoryManager {
public:
    static MemoryManager& Instance();
    void* Allocate(size_t size, unsigned int alignment, bool alignmentRequired);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// src: PC_PDB_2019 0x1400048a0
inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

// src: PC_PDB_2019 0x14289b970
class BSTListHeapAllocator {
protected:
    static void* Allocate(size_t size)
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
};

// src: reasoned names for the two links and stored value
template <class T>
class BSTListNode {
public:
    BSTListNode* next;
    BSTListNode* previous;
    T value;
};

// src: PC_PDB_2019 0x14289b970
template <class T, class Allocator>
class BSTList : private Allocator {
public:
    bool AddFront(const T& aValue);

private:
    bool CreateList()
    {
        sentinel = static_cast<BSTListNode<T>*>(Allocator::Allocate(sizeof(BSTListNode<T>)));
        if (sentinel) {
            sentinel->next = sentinel;
            sentinel->previous = sentinel;
        }
        return sentinel != nullptr;
    }

    BSTListNode<T>* sentinel;  // src: reasoned name for the circular list anchor
};

// src: PC_PDB_2019 0x14289b970
template <>
bool BSTList<NiAVObject*, BSTListHeapAllocator>::AddFront(NiAVObject* const& aValue)
{
    bool inserted = false;
    if (sentinel || CreateList()) {
        BSTListNode<NiAVObject*>* node =
            static_cast<BSTListNode<NiAVObject*>*>(Allocate(sizeof(BSTListNode<NiAVObject*>)));
        if (node) {
            new (&node->value) NiAVObject*(aValue);
            node->previous = sentinel;
            node->next = sentinel->next;
            sentinel->next->previous = node;
            sentinel->next = node;
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTList_NiAVObject_BSTListHeapAllocator_AddFront

// @f4 0x14289ba60  bscore/bstlist.inl:1306
namespace ns_BSTListHeapAllocator_NiAVObject_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTListHeapAllocator_NiAVObject_Allocate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 24, 0, false);
}
}   // namespace ns_BSTListHeapAllocator_NiAVObject_Allocate

// @f4 0x14289baa0  bscore/bstlist.inl:1306
namespace ns_BSTListHeapAllocator_BSResourceReloadManager_MaterialReloadData_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTListHeapAllocator_BSResourceReloadManager_MaterialReloadData_Allocate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 48, 0, false);
}
}   // namespace ns_BSTListHeapAllocator_BSResourceReloadManager_MaterialReloadData_Allocate

// @f4 0x14289bae0  bscore/bstlist.inl:1306
namespace ns_BSTListHeapAllocator_BSFixedString_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTListHeapAllocator_BSFixedString_Allocate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 24, 0, false);
}
}   // namespace ns_BSTListHeapAllocator_BSFixedString_Allocate

// @f4 0x14289bb80  bscore/bstlist.inl:970
namespace ns_BSTList_NiAVObject_BSTListHeapAllocator_Clear {
struct MemoryPool;

struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

struct ListOwner
{
    ListNode* head;
};

void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);

extern MemoryPool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTList_NiAVObject_BSTListHeapAllocator_Clear(ListOwner* owner)
{
    if (owner->head != NULL)
    {
        ListNode* node = owner->head->next;
        while (node != owner->head)
        {
            ListNode* next = node->next;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
            node = next;
        }
        owner->head->prev = owner->head;
        owner->head->next = owner->head;
    }
}
}   // namespace ns_BSTList_NiAVObject_BSTListHeapAllocator_Clear

// @f4 0x14289bc00  bscore/bstlist.inl:970
namespace ns_BSTList_Clear_BSResourceReloadManager {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Node {
    Node* next;
    Node* prev;
    uint8_t unk10[0x10];
};

struct List {
    Node* head;
};

extern "C" void BSTList_Clear_BSResourceReloadManager(List* self)
{
    Node* node = self->head;
    if (node != nullptr) {
        Node* cur = node->next;
        if (cur != node) {
            do {
                Node* next = cur->next;
                BSFixedString_dtor(&cur->unk10);
                if (MemoryManager_Instance_uiinitFence != 2U) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, cur, false);
                cur = next;
            } while (cur != self->head);
        }
        Node* head = self->head;
        head->prev = head;
        self->head->next = self->head;
    }
}
}   // namespace ns_BSTList_Clear_BSResourceReloadManager

// @f4 0x14289bc90  bscore/bstlist.inl:970
namespace ns_BSTList_BSFixedString_BSTListHeapAllocator_Clear {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Node {
    Node* next;
    Node* prev;
    uint8_t unk10[0x10];
};

struct List {
    Node* head;
};

extern "C" void BSTList_BSFixedString_BSTListHeapAllocator_Clear(List* self)
{
    Node* node = self->head;
    if (node != nullptr) {
        Node* cur = node->next;
        if (cur != node) {
            do {
                Node* next = cur->next;
                BSFixedString_dtor(&cur->unk10);
                if (MemoryManager_Instance_uiinitFence != 2U) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, cur, false);
                cur = next;
            } while (cur != self->head);
        }
        Node* head = self->head;
        head->prev = head;
        self->head->next = self->head;
    }
}
}   // namespace ns_BSTList_BSFixedString_BSTListHeapAllocator_Clear

// @f4 0x14289bd30  bscore/bstlist.inl:1474
namespace ns_BSTListNode_BSResourceReloadManager_MaterialReloadData_ConstructT {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString {
    void* pData;
};

struct MaterialReloadData {
    BSFixedString MaterialPath;
    uint32_t MaterialResID_uiFile;
    uint32_t MaterialResID_uiExt;
    uint32_t MaterialResID_uiDir;
    uint32_t unk14;
    uint64_t pShaderData;
};

struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    MaterialReloadData sub;
};

extern "C" void BSTListNode_BSResourceReloadManager_MaterialReloadData_ConstructT(Obj* self, MaterialReloadData* aP0)
{
    MaterialReloadData* dst = &self->sub;
    if (dst != nullptr) {
        BSFixedString_ctor_2(&dst->MaterialPath, &aP0->MaterialPath);
        dst->MaterialResID_uiFile = aP0->MaterialResID_uiFile;
        dst->MaterialResID_uiExt = aP0->MaterialResID_uiExt;
        dst->MaterialResID_uiDir = aP0->MaterialResID_uiDir;
        dst->pShaderData = aP0->pShaderData;
    }
}
}   // namespace ns_BSTListNode_BSResourceReloadManager_MaterialReloadData_ConstructT

// @f4 0x14289bd90  bscore/bstlist.inl:1057
namespace ns_BSTList_NiAVObject_BSTListHeapAllocator_CreateList {
struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* initState);

bool BSTList_NiAVObject_BSTListHeapAllocator_CreateList(ListNode** result)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ListNode* node = (ListNode*)MemoryManager_Instance_cbuffer.Allocate(0x18, 0, false);
    *result = node;
    if (node != NULL)
    {
        node->next = node;
        (*result)->prev = *result;
    }
    return *result != NULL;
}
}   // namespace ns_BSTList_NiAVObject_BSTListHeapAllocator_CreateList

// @f4 0x14289bdf0  bscore/bstlist.inl:1057
namespace ns_BSTList_CreateList_BSResourceReloadManager {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

struct ListNode {
    ListNode* next;
    ListNode* prev;
    uint8_t unk10[0x20];
};

// Allocates an empty circular list head; true on success.
bool BSTList_CreateList_BSResourceReloadManager(ListNode** head) {
    *head = static_cast<ListNode*>(GetMemoryManager().Allocate(0x30, 0, false));
    if (*head) {
        (*head)->next = *head;
        (*head)->prev = *head;
    }
    return *head != 0;
}
}   // namespace ns_BSTList_CreateList_BSResourceReloadManager

// @f4 0x14289be50  bscore/bstlist.inl:1057
namespace ns_BSTList_BSFixedString_BSTListHeapAllocator_CreateList {
struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* initState);

bool BSTList_BSFixedString_BSTListHeapAllocator_CreateList(ListNode** result)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ListNode* node = (ListNode*)MemoryManager_Instance_cbuffer.Allocate(0x18, 0, false);
    *result = node;
    if (node != NULL)
    {
        node->next = node;
        (*result)->prev = *result;
    }
    return *result != NULL;
}
}   // namespace ns_BSTList_BSFixedString_BSTListHeapAllocator_CreateList

// @f4 0x14289beb0  bscore/bstlist.inl:1095
namespace ns_BSTList_NiAVObject_BSTListHeapAllocator_CreateNode {
// BSTList_NiAVObject_BSTListHeapAllocator_CreateNode: makes a new 24-byte node on the heap and builds a copy of the given value in it; returns the node (or
// null). The list's own fields are not used. The list, its node and the value are private stand-ins in own words;
// MemoryManager::Allocate is bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct NodeValue
{
    void* data;
};

struct ListNode
{
    ListNode* links[2];
    NodeValue value;
};

struct NodeList
{
    ListNode* BSTList_NiAVObject_BSTListHeapAllocator_CreateNode(const NodeValue& value);
};

ListNode* NodeList::BSTList_NiAVObject_BSTListHeapAllocator_CreateNode(const NodeValue& aP0)
{
    ListNode* node = static_cast<ListNode*>(GetMemoryManager().Allocate(sizeof(ListNode), 0, false));
    if (node)
        new (&node->value) NodeValue(aP0);
    return node;
}
}   // namespace ns_BSTList_NiAVObject_BSTListHeapAllocator_CreateNode

// @f4 0x14289bf10  bscore/bstlist.inl:1095
namespace ns_BSTList_CreateNode_BSResourceReloadManager {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();
    void* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* initState);

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct MaterialReloadData {
    BSFixedString name;
    ID triple;
    uint32_t pad14;
    uint64_t value18;

    MaterialReloadData(const MaterialReloadData& other) throw()
        : name(other.name), triple(other.triple), value18(other.value18)
    {
    }
};

struct Node {
    void* next;
    void* prev;
    MaterialReloadData item;
};

Node* BSTList_CreateNode_BSResourceReloadManager(void* unused, const MaterialReloadData* aP0)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Node* node = (Node*)MemoryManager_Instance_cbuffer.Allocate(sizeof(Node), 0, false);
    if (node) {
        MaterialReloadData* slot = &node->item;
        if (slot)
            new (slot) MaterialReloadData(*aP0);
    }
    return node;
}
}   // namespace ns_BSTList_CreateNode_BSResourceReloadManager

// @f4 0x14289bfa0  bscore/bstlist.inl:1095
namespace ns_BSTList_BSFixedString_BSTListHeapAllocator_CreateNode {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void BSFixedString_ctor_2(void* self, const void* other);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x10];
    uint8_t str[8];
};

extern "C" Cls* BSTList_BSFixedString_BSTListHeapAllocator_CreateNode(void* self, const void* aP0)
{
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Cls* obj = static_cast<Cls*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
    if (obj != nullptr) {
        void* str = &obj->str;
        if (str != nullptr) {
            BSFixedString_ctor_2(str, aP0);
            return obj;
        }
    }
    return obj;
}
}   // namespace ns_BSTList_BSFixedString_BSTListHeapAllocator_CreateNode

// @f4 0x14289c010  bscore/bstlist.inl:1314
namespace ns_BSTListHeapAllocator_NiAVObject_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTListHeapAllocator_NiAVObject_Deallocate(void*, void* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apNode, false);
}
}   // namespace ns_BSTListHeapAllocator_NiAVObject_Deallocate

// @f4 0x14289c050  bscore/bstlist.inl:1314
namespace ns_BSTListHeapAllocator_Deallocate_BSResourceReloadManager {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTListHeapAllocator_Deallocate_BSResourceReloadManager(void*, void* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apNode, false);
}
}   // namespace ns_BSTListHeapAllocator_Deallocate_BSResourceReloadManager

// @f4 0x14289c090  bscore/bstlist.inl:1314
namespace ns_BSTListHeapAllocator_BSFixedString_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTListHeapAllocator_BSFixedString_Deallocate(void*, void* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apNode, false);
}
}   // namespace ns_BSTListHeapAllocator_BSFixedString_Deallocate

// @f4 0x14289c0d0  bscore/bstlist.inl:1077
namespace ns_BSTList_NiAVObject_BSTListHeapAllocator_DestroyList {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_NiAVObject_BSTListHeapAllocator_DestroyList(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace ns_BSTList_NiAVObject_BSTListHeapAllocator_DestroyList

// @f4 0x14289c120  bscore/bstlist.inl:1077
namespace ns_BSTList_DestroyList_BSResourceReloadManager {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_DestroyList_BSResourceReloadManager(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace ns_BSTList_DestroyList_BSResourceReloadManager

// @f4 0x14289c170  bscore/bstlist.inl:1077
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_BSFixedString_BSTListHeapAllocator_DestroyList(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, lValue, 0);
    *(void**)apArg1 = 0;
}

// @f4 0x14289c250  bscore/bstlist.inl:921
namespace ns_BSTList_NiAVObject_BSTListHeapAllocator_RemoveFirst {
struct ListNode
{
    ListNode* previous;
    ListNode* next;
};

struct NodeList
{
    ListNode* head;
};

struct Object
{
    NodeList* list;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);

void BSTList_NiAVObject_BSTListHeapAllocator_RemoveFirst(Object* object)
{
    NodeList* list = object->list;
    ListNode* node = list->head;

    node->next->previous = node->previous;
    node->previous->next = node->next;
    node->next = NULL;
    node->previous = NULL;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Instance_cbuffer.Deallocate(node, false);
}
}   // namespace ns_BSTList_NiAVObject_BSTListHeapAllocator_RemoveFirst

// @f4 0x142b4f520  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSResourceReloadManager {
// src: reasoned name (thin registration thunk: forwards the address of a
// callback object/function to a registrar)
void atexit_atonexit(void (*callback)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSResourceReloadManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSResourceReloadManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSResourceReloadManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSResourceReloadManager

// @f4 0x142b4f530  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSResourceReloadManager {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSResourceReloadManager;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSResourceReloadManager()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSResourceReloadManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSResourceReloadManager

// @f4 0x142c0b5f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSResourceReloadManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSResourceReloadManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSResourceReloadManager

// @f4 0x142c0b600
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSResourceReloadManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSResourceReloadManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSResourceReloadManager
