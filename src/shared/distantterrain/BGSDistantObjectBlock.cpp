// Functions of shared/distantterrain/BGSDistantObjectBlock in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>
#include "BSSpinLock.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include <Windows.h>
#include <utility>
#include "MemoryManager.h"
#include "TESForm.h"
#include "shared/Bucket.h"
#include "shared/Container.h"
#include "shared/Ctrl.h"
#include "shared/Cursor.h"
#include "shared/EntryNode.h"
#include "shared/Extra.h"
#include "shared/ManagedObject.h"
#include "shared/Member10_Object.h"
#include "shared/Member18_Object.h"
#include "shared/Member20_Object.h"
#include "shared/Member28_Object.h"
#include "shared/OwnerStandIn.h"
#include "shared/PointerBlockPool.h"
#include "shared/RbNode.h"
#include "shared/RbTree.h"
#include "shared/Ring.h"
#include "shared/SlotBlock.h"
#include "shared/StreamRequest.h"
#include "shared/StreamRequestKey.h"
#include "shared/Token.h"
#include "shared/TreeNode.h"
#include "shared/VolInt.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "shared/Geometry.h"
#include "types/NiNode.h"
#include "types/BGSTerrainNode.h"
#include "types/BSCullingProcess.h"
#include "types/BGSDistantObjectBlock.h"
#include "enums/BSContainer.h"
#include "enums/BSResource.h"

// @f4 0x1407a6dc0  shared/distantterrain/BGSDistantObjectBlock.cpp:550
namespace ns_BGSBtoDB_DBTraits_ArgsType_ctor {

class NiTexture;
template <class T> class NiPointer;

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
    enum ErrorCode { kErrorNone = 0 };

    template <class T> class EntryDB;
    template <class TTraits, class TDB> struct EntryDBTraits {
        struct CArgs {};
    };
    template <class TData, class TArgs> class Entry {};

    template <class TEntry, class TDB>
    class RHandleType {
    public:
        TEntry* pEntry;
        RHandleType() : pEntry(0) {}
    };
}

namespace BSTextureDB {
    typedef BSResource::Entry<NiPointer<NiTexture>,
        BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs> TexEntry;
    typedef BSResource::RHandleType<TexEntry, BSResource::EntryDB<DBTraits> > TexHandle;

    BSResource::ErrorCode Request(const char* apName, TexHandle& arHandle, bool abA, bool abB,
        uint32_t auiA, uint32_t auiB, bool abC, bool abD, bool abE);
}

class TESWorldSpace {
public:
    virtual void V00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V05();
    virtual void V06();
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
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void V50();
    virtual void V51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetEditorID();
};

class BGSTerrainManager {
public:
    uint64_t unk00;
    TESWorldSpace* pWorldSpace;
};

class BGSTerrainNode {
public:
    BGSTerrainManager* pManager;
};

extern "C" void BGSTerrainUtils_BuildObjectDiffuseTextureAtlasFileName(char* apBuf, uint32_t auiBufLen, const char* apWorldName);
extern "C" void BGSTerrainUtils_BuildObjectNormalTextureAtlasFileName(char* apBuf, uint32_t auiBufLen, const char* apWorldName);

class BGSTerrainUtils {
public:
    static void BuildObjectSpecTextureAtlasFileName(char* apBuf, uint32_t auiBufLen, const char* apWorldName);
};

namespace BGSBtoDB {
    struct DBTraits {
        struct ArgsType {
            BGSTerrainNode* pNode;
            int32_t iCellX;
            int32_t iCellY;
            BSTextureDB::TexHandle Diffuse;
            BSTextureDB::TexHandle Normal;
            BSTextureDB::TexHandle Specular;

            ArgsType(BGSTerrainNode* apNode, short asCellX, short asCellY);
        };
    };
}

// src: PC_PDB_2019 0x1407a6dc0
BGSBtoDB::DBTraits::ArgsType::ArgsType(BGSTerrainNode* apNode, short asCellX, short asCellY)
    : pNode(apNode), iCellX(asCellX), iCellY(asCellY)
{
    TESWorldSpace* pWorld = apNode->pManager->pWorldSpace;
    char name[260];

    BGSTerrainUtils_BuildObjectDiffuseTextureAtlasFileName(name, 260, pWorld->GetEditorID());
    BSTextureDB::Request(name, Diffuse, true, false, 3, 0, false, true, false);
    BGSTerrainUtils_BuildObjectNormalTextureAtlasFileName(name, 260, pWorld->GetEditorID());
    BSTextureDB::Request(name, Normal, true, false, 3, 0, false, false, false);
    BGSTerrainUtils::BuildObjectSpecTextureAtlasFileName(name, 260, pWorld->GetEditorID());
    BSTextureDB::Request(name, Specular, true, false, 3, 0, false, false, false);
}
}   // namespace ns_BGSBtoDB_DBTraits_ArgsType_ctor

// @f4 0x1407a6f70  shared/distantterrain/BGSDistantObjectBlock.cpp:571
namespace ns_BGSBtoDB_DBTraits_ArgsType_operator_assign {
// Pointer-owning member whose move assignment releases any previous target.
struct OwnedHandle {
    void* object;
};

// Move assignment: the array descriptor is copied field by field, then the
// three owned handles are moved into place.
struct MoveTarget {
    void* data;
    uint32_t capacity;
    uint32_t size;
    OwnedHandle first;
    OwnedHandle second;
    OwnedHandle third;
};

void BSResource_RHandleType_operator_assign_NiPointer_BGSDistantObjectBlock(OwnedHandle* destination, OwnedHandle* source);

MoveTarget* BGSBtoDB_DBTraits_ArgsType_operator_assign(MoveTarget* self, MoveTarget* aRhs)
{
    self->data = aRhs->data;
    self->capacity = aRhs->capacity;
    self->size = aRhs->size;
    BSResource_RHandleType_operator_assign_NiPointer_BGSDistantObjectBlock(&self->first, &aRhs->first);
    BSResource_RHandleType_operator_assign_NiPointer_BGSDistantObjectBlock(&self->second, &aRhs->second);
    BSResource_RHandleType_operator_assign_NiPointer_BGSDistantObjectBlock(&self->third, &aRhs->third);
    return self;
}
}   // namespace ns_BGSBtoDB_DBTraits_ArgsType_operator_assign

// @f4 0x1407a6fd0  shared/distantterrain/BGSDistantObjectBlock.cpp:564
uint64_t BSTextureDB_WaitFor(uint64_t, uint8_t);

uint64_t BGSBtoDB_DBTraits_ArgsType_WaitForTextures(uint64_t self)
{
    BSTextureDB_WaitFor((self + 16), 1);
    BSTextureDB_WaitFor(self + 0x18, 1);
    return BSTextureDB_WaitFor(self + 0x20, 1);
}

// @f4 0x1407a7210  shared/distantterrain/BGSDistantObjectBlock.cpp:611
namespace ns_BGSBtoDB_DBTraits_Destroy {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BGSDistantObjectBlock_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BGSBtoDB_DBTraits_Destroy(void** arpBlock) {
    uint8_t* ptr = static_cast<uint8_t*>(arpBlock[0]);
    if (ptr != nullptr) {
        BGSDistantObjectBlock_dtor(ptr);
        HeapFree(ptr);
        arpBlock[0] = nullptr;
        return;
    }
    arpBlock[0] = nullptr;
}
}   // namespace ns_BGSBtoDB_DBTraits_Destroy

// @f4 0x1407a7290  shared/distantterrain/BGSDistantObjectBlock.cpp:618
// Always true (a trivial override).
bool BGSBtoDB_DBTraits_IsReleasable()
{
    return true;
}

// @f4 0x1407a73e0  shared/distantterrain/BGSDistantObjectBlock.cpp:747
namespace ns_BGSBtoDB_OutputCache {
extern unsigned char BSTSingletonSDMBase_pinstanceS_BGSBtoDB[];
void BSResource_EntryQueue_Push_BGSDistantObjectBlock(__int64, __int64);
void BSResource_REntryCache_ForEach_lambda_3ad60681(__int64, __int64);
unsigned char BSResource_EntryDBBaseUtil_ReleaseEntryAction(__int64);

void BGSBtoDB_OutputCache(__int64 apStream, unsigned int auiMinReferences)
{
    struct { __int64 q[52]; } lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v_lh0;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    unsigned char v1029;
    unsigned int v1038;
    __int64 v1039;
    unsigned int v1040;
    __int64 v1041;
    __int64 v1042;
    __int64 v1043;
    __int64 v1044;
    __int64 t6;
    __int64 t7;
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)((__int64)(apStream));
    v1004 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_BGSBtoDB));
    v1005 = (__int64)((__int64)&lframe + (__int64)16);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1005);
    *(int*)((char*)((__int64)&lframe) + 412) = (int)((unsigned int)(auiMinReferences));
    v1006 = (__int64)((__int64)&v_lh0);
    v1007 = (__int64)((__int64)&lframe);
    v1008 = (__int64)(v1004 + (__int64)384);
    v_lh0 = (__int64)((__int64)0);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1006);
    {
        __int64& v1008_in1 = v1008;
        __int64& v1007_in1 = v1007;
        __int64& v1022_in1 = v1022;
        __int64& v_lh0_in1 = v_lh0;
        __int64& v1023_in1 = v1023;
        __int64& v1024_in1 = v1024;
        unsigned char& v1029_in1 = v1029;
        unsigned int& v1038_in1 = v1038;
        __int64& v1039_in1 = v1039;
        unsigned int& v1040_in1 = v1040;
        __int64& v1041_in1 = v1041;
        __int64& t6_in1 = t6;
        __int64& v1042_in1 = v1042;
        __int64& v1043_in1 = v1043;
        __int64& t7_in1 = t7;
        __int64& v1044_in1 = v1044;
        BSResource_REntryCache_ForEach_lambda_3ad60681((__int64)(v1008_in1), (__int64)(v1007_in1));
        v1022_in1 = (__int64)(v_lh0_in1);
        if (v1022_in1 != (__int64)0) {
            v1023_in1 = (__int64)(v1022_in1);
            v1024_in1 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_BGSBtoDB));
            v1029_in1 = (unsigned char)BSResource_EntryDBBaseUtil_ReleaseEntryAction((__int64)(v1023_in1));
            if (v1029_in1 != (unsigned char)0) {
                v1038_in1 = (unsigned int)(*(int*)((char*)(v1024_in1) + 86784));
                v1039_in1 = (__int64)(v1022_in1);
                v1040_in1 = (int)(v1038_in1 + (unsigned int)127);
                v1041_in1 = (unsigned int)(v1040_in1 & (unsigned int)127);
                t6_in1 = (__int64)(v1041_in1 << (int)1);
                v1042_in1 = (__int64)(v1041_in1 + t6_in1);
                v1043_in1 = (__int64)(v1042_in1 + (__int64)10464);
                t7_in1 = (__int64)(v1043_in1 << (int)3);
                v1044_in1 = (__int64)(v1024_in1 + t7_in1);
                BSResource_EntryQueue_Push_BGSDistantObjectBlock((__int64)(v1044_in1), (__int64)(v1039_in1));
            }
        }
    }
    return;
}
}   // namespace ns_BGSBtoDB_OutputCache

// @f4 0x1407a7490  shared/distantterrain/BGSDistantObjectBlock.cpp:657
namespace ns_BGSBtoDB_Request {
// The named object a request is for: slot 58 (vtable offset 0x1D0) gives its file name.
class TESWorldSpace {
public:
    virtual void Unk00();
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
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk50();
    virtual void Unk51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetFileName();  // 58
};

// What the request's source points at: the named object at +0x08.
struct BGSTerrainManager {
    void* unk00;          // 00
    TESWorldSpace* pWorld;    // 08
};

// The request's source.
struct BGSTerrainNode {
    BGSTerrainManager* pManager;  // 00
};

// The request built for the loader (0x30 bytes).
struct A7490Request {
    char unk00[0x30];  // 00
};

// The loader manager: its queue at +0x100.
struct A7490Manager {
    char unk000[0x100];  // 000
    char queue[0x08];    // 100
};

// The key made from a path (0x10 bytes).
struct A7490Key {
    char unk00[0x10];  // 00
};

class A7490Owner;

extern A7490Manager* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;  // the loader manager
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();      // what runs when the loader reports a failure

void BGSTerrainUtils_BuildObjectMeshFileName(char* buffer, uint32_t size, const char* name, uint16_t unk1, uint16_t unk2, uint32_t unk3);  // builds the path
void* BGSBtoDB_DBTraits_ArgsType_ctor(A7490Request* request, BGSTerrainNode* source, uint16_t unk1, uint16_t unk2);  // builds the request
A7490Key* BSResource_ID_ctor_char_BSResourceID(A7490Key* key, const char* path);                                                // the path's key
uint32_t BSResource_EntryDBBase_Request_BGSBtoDB_ID_BGSDistantObjectBlock(void* queue, const char* path, A7490Key* key, A7490Owner* owner, bool unk1, uint32_t unk2,
                       void* request);                                                         // queues the load
void BGSBtoDB_DBTraits_ArgsType_dtor(A7490Request* request);                                                     // destroys the request
void BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(A7490Owner* owner, uint32_t unk);                                           // resets the owner

// src: reasoned name (queues a file load; the real name is not known yet).
// Builds the file's path from the source's name, queues the load for the owner and returns the queue's result; a
// result of 6 runs the failure hook, and any result other than 0 or 6 resets the owner.
uint32_t BGSBtoDB_Request(A7490Owner* arResult, BGSTerrainNode* apNode, int aiLevel, short asCellX, short asCellY)
{
    char name[0x104];
    BGSTerrainUtils_BuildObjectMeshFileName(name, sizeof(name), apNode->pManager->pWorld->GetFileName(), asCellX, asCellY, aiLevel);
    A7490Manager* manager = BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
    A7490Request request;
    void* built = BGSBtoDB_DBTraits_ArgsType_ctor(&request, apNode, asCellX, asCellY);
    A7490Key keyStorage;
    A7490Key* key = BSResource_ID_ctor_char_BSResourceID(&keyStorage, name + 5);
    const uint32_t result = BSResource_EntryDBBase_Request_BGSBtoDB_ID_BGSDistantObjectBlock(manager->queue, name + 5, key, arResult, false, 0, built);
    if (result == 6) {
        BSResource_IEntryDB_QRequestQueuedCB_instance();
    }
    BGSBtoDB_DBTraits_ArgsType_dtor(&request);
    if (result != 0 && result != 6) {
        BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(arResult, 0);
    }
    return result;
}
}   // namespace ns_BGSBtoDB_Request

// @f4 0x1407a75b0  shared/distantterrain/BGSDistantObjectBlock.cpp:677
namespace ns_BGSBtoDB_Demand {
struct Manager {
    char unk000[0x100];
    char area;
};

extern Manager* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;

struct TESWorldSpace {
    virtual void unk00() = 0;
    virtual void GetFormComponentType() = 0;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void InitializeData() = 0;
    virtual void ClearData() = 0;
    virtual void Load() = 0;
    virtual void LoadPartial() = 0;
    virtual void LoadEdit() = 0;
    virtual void CreateDuplicateForm() = 0;
    virtual void AddChange() = 0;
    virtual void RemoveChange() = 0;
    virtual void FindInFileFast() = 0;
    virtual void CheckSaveGame() = 0;
    virtual void SaveGame() = 0;
    virtual void LoadGame() = 0;
    virtual void InitLoadGame() = 0;
    virtual void FinishLoadGame() = 0;
    virtual void Revert() = 0;
    virtual void InitItemImpl() = 0;
    virtual void GetRevertFile() = 0;
    virtual void GetDescriptionOwnerFile() = 0;
    virtual void GetSavedFormType() = 0;
    virtual void GetFormDetailedString() = 0;
    virtual void GetKnown() = 0;
    virtual void GetRandomAnim() = 0;
    virtual void GetPlayable() = 0;
    virtual void unf0() = 0;
    virtual void unf8() = 0;
    virtual void GetDangerous() = 0;
    virtual void QHasCurrents() = 0;
    virtual void GetObstacle() = 0;
    virtual void QIsLODLandObject() = 0;
    virtual void GetOnLocalMap() = 0;
    virtual void GetMustUpdate() = 0;
    virtual void SetOnLocalMap() = 0;
    virtual void GetIgnoredBySandbox() = 0;
    virtual void SetDelete() = 0;
    virtual void SetAltered() = 0;
    virtual void SaveObjectBound() = 0;
    virtual void LoadObjectBound() = 0;
    virtual void SavePreviewTransform() = 0;
    virtual void LoadPreviewTransform() = 0;
    virtual void IsBoundObject() = 0;
    virtual void IsObject() = 0;
    virtual void IsMagicItem() = 0;
    virtual void IsWater() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void GetRefCount() = 0;
    virtual void GetTextForParsedSubTag() = 0;
    virtual void Copy() = 0;
    virtual void BelongsInGroup() = 0;
    virtual void CreateGroupData() = 0;
    virtual void GetFormEditorIDLength() = 0;
    virtual void* GetFormEditorID() = 0;
};

struct BGSTerrainManager {
    uint64_t unk00;
    TESWorldSpace* pWorld;
};

struct BGSTerrainNode {
    BGSTerrainManager* pManager;
};

struct Local30 {
    uint64_t unk00;
    uint64_t unk08;
};

struct WorkArea {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Buffer {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t state;
    char rest[0xFE];
};

bool BSResource_IEntryDB_QCanRequestWait(void* arg1, void* arg2, uint32_t arg3, uint16_t arg4);
int BGSBtoDB_Request(void* arg1, void* arg2, uint32_t arg3, uint16_t arg4, uint16_t arg5);
int BSResource_EntryDB_BGSBtoDB_DBTraits_WaitFor(Manager* manager, void* arg1, int mode, int code);
void BGSTerrainUtils_BuildObjectMeshFileName(Buffer* buffer, uint32_t size, void* info, uint16_t arg4, uint16_t arg5, uint32_t arg3);
void* BGSBtoDB_DBTraits_ArgsType_ctor(WorkArea* area, void* arg2, uint16_t arg4, uint16_t arg5);
void* BSResource_ID_ctor_char_BSResourceID(Local30* local, uint8_t* state);
int BSResource_EntryDBBase_Demand_BGSBtoDB_ID_BGSDistantObjectBlock(void* manager, uint8_t* state, void* value, void* arg1, bool flag, void* data);
void BGSBtoDB_DBTraits_ArgsType_dtor(WorkArea* area);
void BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(void* arg1, int mode);

int BGSBtoDB_Demand(void* arResult, BGSTerrainNode* apNode, int aiLevel, short asCellX, short asCellY)
{
    int result = (int)aiLevel;
    if (BSResource_IEntryDB_QCanRequestWait(arResult, apNode, aiLevel, asCellX))
    {
        int status = BGSBtoDB_Request(arResult, apNode, aiLevel, asCellX, asCellY);
        if (status == 6)
            return BSResource_EntryDB_BGSBtoDB_DBTraits_WaitFor(BSTSingletonSDMBase_pinstanceS_BGSBtoDB, arResult, 0, status + 1);
        return status;
    }

    TESWorldSpace* target = apNode->pManager->pWorld;
    void* info = target->GetFormEditorID();

    Local30 local;
    WorkArea area;
    Buffer name;

    BGSTerrainUtils_BuildObjectMeshFileName(&name, 0x104, info, asCellX, asCellY, aiLevel);

    Manager* manager = BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
    void* data = BGSBtoDB_DBTraits_ArgsType_ctor(&area, apNode, asCellX, asCellY);

    void* value = BSResource_ID_ctor_char_BSResourceID(&local, &name.state);
    result = BSResource_EntryDBBase_Demand_BGSBtoDB_ID_BGSDistantObjectBlock(&manager->area, &name.state, value, arResult, false, data);
    BGSBtoDB_DBTraits_ArgsType_dtor(&area);

    if (result != 0 && result != 6)
        BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(arResult, 0);
    return result;
}
}   // namespace ns_BGSBtoDB_Demand

// @f4 0x1407a7900  shared/distantterrain/BGSDistantObjectBlock.cpp:118
namespace ns_BGSDistantObjectBlock_dtor {
struct BGSDistantObjectBlock;

struct NiPointer_NiNode {
    NiNode* m_pObject;
};

struct BSTArray_uint {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct __declspec(align(8)) BGSDistantObjectBlock {
    BGSTerrainNode* pNode;                        // offset 0
    NiPointer_NiNode spNode;           // offset 8
    BSTArray_uint pInstanceGroups;     // offset 0x10 (24 bytes, aligned to 8)
    bool bDoneLoading;                 // offset 0x28
    bool bAttached;                     // offset 0x29
    bool bPrepared;                     // offset 0x2a
};

void __fastcall BGSDistantObjectBlock_Detach(BGSDistantObjectBlock* thisPtr);  // Detach
void __fastcall BGSDistantObjectBlock_RemoveInstanceGroups(BGSDistantObjectBlock* thisPtr);  // RemoveInstanceGroups
void __fastcall BSTArrayBase_dtor(BSTArrayBase* base);             // BSTArrayBase dtor
void __fastcall BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* alloc);   // BSTArrayHeapAllocator::Deallocate
void __fastcall BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* alloc);   // BSTArrayHeapAllocator dtor

extern unsigned uiTotalBlocksCreated;  // uiTotalBlocksCreated

void __fastcall BGSDistantObjectBlock_dtor(BGSDistantObjectBlock* thisPtr)  // src: PDB 1.10.155
{
    if (thisPtr->bAttached)
        BGSDistantObjectBlock_Detach(thisPtr);
    else
        BGSDistantObjectBlock_RemoveInstanceGroups(thisPtr);

    --uiTotalBlocksCreated;

    NiNode* pObject = thisPtr->spNode.m_pObject;
    if (pObject != nullptr)
    {
        thisPtr->spNode.m_pObject = nullptr;
        long result = _InterlockedDecrement((long*)&pObject->m_uiRefCount);
        if (result == 0)
        {
            void** vftable = *(void***)pObject;
            ((void(__fastcall *)(NiNode*))vftable[1])(pObject);
        }
    }

    if (thisPtr->pInstanceGroups.allocator.data != nullptr)
    {
        BSTArrayHeapAllocator_Deallocate(&thisPtr->pInstanceGroups.allocator);
        thisPtr->pInstanceGroups.base.size = 0;
    }

    BSTArrayBase_dtor(&thisPtr->pInstanceGroups.base);
    BSTArrayHeapAllocator_dtor(&thisPtr->pInstanceGroups.allocator);

    NiNode* pObject2 = thisPtr->spNode.m_pObject;
    if (pObject2 != nullptr)
    {
        long result2 = _InterlockedDecrement((long*)&pObject2->m_uiRefCount);
        if (result2 == 0)
        {
            void** vftable2 = *(void***)pObject2;
            ((void(__fastcall *)(NiNode*))vftable2[1])(pObject2);
        }
    }
}
}   // namespace ns_BGSDistantObjectBlock_dtor

// @f4 0x1407a7a60  shared/distantterrain/BGSDistantObjectBlock.cpp:755
class DispatchInterface_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t) = 0;
};
class DispatchInterface_38 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BGSDistantObjectBlock_GetMesh(uint64_t self, uint64_t auiMesh)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(auiMesh);
    const uint16_t value3 = *reinterpret_cast<const uint16_t*>(value1 + 0x134);
    if (!(value2 >= static_cast<uint32_t>(value3))) {
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1 + 0x128);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + (static_cast<uint64_t>(value2) * 8));
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface_24*>(value5)->Invoke(auiMesh, value1);
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x128);
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value8);
        const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value9);
        return reinterpret_cast<DispatchInterface_38*>(value9)->Invoke();
    }
    return static_cast<uint64_t>(0);
}

// @f4 0x1407a7c00  shared/distantterrain/BGSDistantObjectBlock.cpp:284
namespace ns_BGSDistantObjectBlock_UpdateMultiBoundVisibility {
class NiCamera
{
public:
    uint8_t pad00[0xa0];
    float fWorldX;
    float fWorldY;
    float fWorldZ;
};

class BGSDistantObjectBlock;

extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread

// Switches the thread's allocation context and restores the previous one afterwards.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

namespace BSResource
{
    struct EntryBase
    {
    };

    class EntryDBBaseUtil
    {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    struct DistantObjectEntry : public EntryBase
    {
    };

    struct EntryQueue
    {
        uint64_t pHead;
        uint64_t pTail;
        uint64_t uiCount;

        void BSResource_EntryQueue_Push_BGSDistantObjectBlock(DistantObjectEntry* apEntry);
    };

    struct EntryBucketQueue
    {
        EntryQueue kBuckets[128];
        uint32_t uiWriteBucket;

        void Process(struct ReleaseBucketFunctor& arFunctor);

        // Queues the entry in the bucket processed last.
        void PushDeferred(DistantObjectEntry* apEntry)
        {
            uint32_t uiBucket = uiWriteBucket + 0x7f;
            const uint32_t* pBucket = &uiBucket;
            kBuckets[*pBucket & 0x7f].BSResource_EntryQueue_Push_BGSDistantObjectBlock(apEntry);
        }
    };

    struct EntryCache
    {
        void BSResource_REntryCache_ForEach_lambda_149f6884(void* apFunctor);
    };

    struct EntryDBCore;

    // Finishes the entries waiting in one release bucket.
    struct ReleaseBucketFunctor
    {
        EntryDBCore* pDB;
    };

    struct EntryDBCore
    {
        uint8_t pad000[0x80];
        EntryCache kCache;
        uint8_t pad081[0x14600 - 0x81];
        EntryBucketQueue kReleaseQueue;

        void ProcessReleaseQueue()
        {
            ReleaseBucketFunctor kFunctor = { this };
            for (uint32_t i = 0; i < 128; ++i)
            {
                kReleaseQueue.Process(kFunctor);
            }
        }
    };

    struct EntryDBHeader
    {
        uint8_t pad000[0x100];
    };

    struct EntryDB : public EntryDBHeader, public EntryDBCore
    {
    };
}

extern BSResource::EntryDB* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;

// Marks the visible multi-bounds of every loaded block.
struct UpdateMultiBoundFunctor
{
    BSCullingProcess* pCullProc;
    float fCameraX;
    float fCameraY;
    float fCameraZ;
};

// Visits every cached block, keeping the last released entry.
struct VisitCachedBlocks
{
    UpdateMultiBoundFunctor* pFunctor;
    BSResource::DistantObjectEntry** ppEntry;
};


class BGSDistantObjectBlock
{
public:
    static void UpdateMultiBoundVisibility(const NiCamera* apCamera, BSCullingProcess& aCullProc);
};

// src: PC_PDB_2019 0x1407a7c00
void BGSDistantObjectBlock::UpdateMultiBoundVisibility(const NiCamera* apCamera, BSCullingProcess& aCullProc)
{
    AllocationContextScope kContext;
    kContext.Enter(0x54);

    UpdateMultiBoundFunctor functor;
    functor.pCullProc = &aCullProc;
    functor.fCameraX = apCamera->fWorldX;
    functor.fCameraY = apCamera->fWorldY;
    functor.fCameraZ = apCamera->fWorldZ;

    BSTSingletonSDMBase_pinstanceS_BGSBtoDB->ProcessReleaseQueue();

    BSResource::DistantObjectEntry* pEntry = 0;
    VisitCachedBlocks kVisitor = { &functor, &pEntry };
    BSTSingletonSDMBase_pinstanceS_BGSBtoDB->kCache.BSResource_REntryCache_ForEach_lambda_149f6884(&kVisitor);

    BSResource::DistantObjectEntry* pReleased = pEntry;
    if (pReleased)
    {
        BSResource::EntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pReleased))
        {
            pDB->kReleaseQueue.PushDeferred(pReleased);
        }
    }

    kContext.Leave();
}
}   // namespace ns_BGSDistantObjectBlock_UpdateMultiBoundVisibility

// @f4 0x1407a7d40  shared/distantterrain/BGSDistantObjectBlock.cpp:780
namespace ns_BGSDistantObjectBlock_UpdateInstanceVisibility {
struct Context {
    void* deferred;
};

extern __declspec(thread) Context* BSGraphics_pCurContext;

namespace BSGraphics {
struct Renderer {
    void BSGraphics_Renderer_Lock() throw();
    void BSGraphics_Renderer_Unlock() throw();
};
}
extern BSGraphics::Renderer BSGraphics_gRenderer;

namespace BSPreCulledObjects {
bool QEnabled() throw();
}

class BSDistantObjectInstanceRenderer {
public:
    static BSDistantObjectInstanceRenderer& QInstance() throw();
    void ShowAllForBlock(unsigned int id) throw();
    void UpdateBlockVisibility(unsigned int id, bool (*filter)(unsigned int)) throw();
};

bool BGSDistantObjectBlock_lambda_dcc94a80_helper_func_cdecl(unsigned int id);

struct RendererLock {
    RendererLock() throw() { if (BSGraphics_pCurContext->deferred == 0) BSGraphics_gRenderer.BSGraphics_Renderer_Lock(); }
    ~RendererLock() throw() { if (BSGraphics_pCurContext->deferred == 0) BSGraphics_gRenderer.BSGraphics_Renderer_Unlock(); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }
    T* QBuffer() { return (T*)data; }
};

class BGSTerrainNode;
class NiNode;
class BGSDistantObjectBlock {
public:
    void UpdateInstanceVisibility(bool abShowAll);

    BGSTerrainNode* pNode;                                        // 0x00
    NiNode* spNode;                                       // 0x08
    BSTArray<unsigned int, BSTArrayHeapAllocator> pInstanceGroups;  // 0x10
    bool bDoneLoading;                                  // 0x28
    bool bAttached;                                     // 0x29
    bool bPrepared;                                     // 0x2a
};

// src: PC_PDB_2019 0x1407a7d40
void BGSDistantObjectBlock::UpdateInstanceVisibility(bool abShowAll)
{
    if (!BSPreCulledObjects::QEnabled()) {
        RendererLock lock;
        for (uint32_t i = 0; i < pInstanceGroups.QSize(); ++i) {
            if (abShowAll)
                BSDistantObjectInstanceRenderer::QInstance().ShowAllForBlock(pInstanceGroups.QBuffer()[i]);
            else
                BSDistantObjectInstanceRenderer::QInstance().UpdateBlockVisibility(pInstanceGroups.QBuffer()[i], BGSDistantObjectBlock_lambda_dcc94a80_helper_func_cdecl);
        }
    }
}
}   // namespace ns_BGSDistantObjectBlock_UpdateInstanceVisibility

// @f4 0x1407a7f20  shared/distantterrain/BGSDistantObjectBlock.cpp:503
namespace ns_BGSDistantObjectBlock_UpdateLODFade {
extern "C" void BSShaderProperty_SetFlag(void* self, uint32_t flag, bool value);

class NiNode;
struct BGSDistantObjectBlock {
    uint8_t unk00[8];
    void* spNode;
};

struct Sub {
    uint8_t unk00[0x128];
    void** unk128;
    uint8_t unk130[4];
    uint16_t unk134;
};

struct Prop {
    uint8_t unk00[0x64];
    float unk64;
};

extern "C" void BGSDistantObjectBlock_UpdateLODFade(BGSDistantObjectBlock* self, float afFade, bool abInvertedFadePattern)
{
    Sub* sub = static_cast<Sub*>(self->spNode);
    uint32_t count = sub->unk134;
    uint32_t i = 0;
    if (count != 0) {
        do {
            if (i >= count) {
                goto next;
            }
            void* obj = sub->unk128[i];
            void* r = reinterpret_cast<NiObject*>(obj)->IsNode();
            void* r2 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x128);
            void* r3 = *reinterpret_cast<void**>(r2);
            void* r4 = reinterpret_cast<NiObject*>(r3)->IsSubIndexTriShape();
            if (r4 != nullptr) {
                Prop* prop = static_cast<Prop*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r4) + 0x138));
                prop->unk64 = afFade;
                BSShaderProperty_SetFlag(prop, 0x3a, abInvertedFadePattern);
            }
        next:
            sub = static_cast<Sub*>(self->spNode);
            ++i;
            count = sub->unk134;
        } while (i < count);
    }
}
}   // namespace ns_BGSDistantObjectBlock_UpdateLODFade

// @f4 0x1407a7fc0  shared/distantterrain/BGSDistantObjectBlock.cpp:305
namespace ns_BGSDistantObjectBlock_DisableBlockVisibility {
// addr: 0x1407a7fc0
// src: PC_PDB_2019 0x1407a7fc0

// src: reasoned name
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *entry);
extern void *BSTSingletonSDMBase_pinstanceS_BGSBtoDB;

struct EntryQueue
{
    void BSResource_EntryQueue_Push_BGSDistantObjectBlock(void *entry);
    void *head;
    void *tail;
    void *lock;
};

// A ring of 128 release queues of 24 bytes each, followed by the current ring index.
struct LocalDB
{
    char pad[0x14700];
    EntryQueue queues[128];
    volatile uint32_t current;
};

struct FindEntry
{
    char *key;
    void **result;
};

struct EntryLock
{
    void BSResource_REntryCache_ForEach_lambda_361d5998(FindEntry *functor);
};

// BGSDistantObjectBlock::DisableBlockVisibility
void BGSDistantObjectBlock_DisableBlockVisibility()
{
    void *entry = 0;
    char key;
    FindEntry functor;
    functor.key = &key;
    functor.result = &entry;
    ((EntryLock *)((char *)BSTSingletonSDMBase_pinstanceS_BGSBtoDB + 0x180))->BSResource_REntryCache_ForEach_lambda_361d5998(&functor);
    void *found = entry;
    if (found) {
        void *owner = BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(found)) {
            // The released entry goes to the previous slot of the ring.
            LocalDB *db = (LocalDB *)owner;
            uint32_t prev = db->current + 127;
            uint64_t idx = prev & 127;
            ((EntryQueue *)&((uint64_t *)owner)[(idx << 1) + idx + 0x28e0])->BSResource_EntryQueue_Push_BGSDistantObjectBlock(found);
        }
    }
}
}   // namespace ns_BGSDistantObjectBlock_DisableBlockVisibility

// @f4 0x1407a8060  shared/distantterrain/BGSDistantObjectBlock.cpp:310
namespace ns_BGSDistantObjectBlock_EnableBlockVisibility {
// addr: 0x1407a7fc0
// src: PC_PDB_2019 0x1407a7fc0

// src: reasoned name
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *entry);
extern void *BSTSingletonSDMBase_pinstanceS_BGSBtoDB;

struct EntryQueue
{
    void BSResource_EntryQueue_Push_BGSDistantObjectBlock(void *entry);
    void *head;
    void *tail;
    void *lock;
};

// A ring of 128 release queues of 24 bytes each, followed by the current ring index.
struct LocalDB
{
    char pad[0x14700];
    EntryQueue queues[128];
    volatile uint32_t current;
};

struct FindEntry
{
    char *key;
    void **result;
};

struct EntryLock
{
    void BSResource_REntryCache_ForEach_lambda_56806a34(FindEntry *functor);
};

// BGSDistantObjectBlock::DisableBlockVisibility
void BGSDistantObjectBlock_EnableBlockVisibility()
{
    void *entry = 0;
    char key;
    FindEntry functor;
    functor.key = &key;
    functor.result = &entry;
    ((EntryLock *)((char *)BSTSingletonSDMBase_pinstanceS_BGSBtoDB + 0x180))->BSResource_REntryCache_ForEach_lambda_56806a34(&functor);
    void *found = entry;
    if (found) {
        void *owner = BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(found)) {
            // The released entry goes to the previous slot of the ring.
            LocalDB *db = (LocalDB *)owner;
            uint32_t prev = db->current + 127;
            uint64_t idx = prev & 127;
            ((EntryQueue *)&((uint64_t *)owner)[(idx << 1) + idx + 0x28e0])->BSResource_EntryQueue_Push_BGSDistantObjectBlock(found);
        }
    }
}
}   // namespace ns_BGSDistantObjectBlock_EnableBlockVisibility

// @f4 0x1407a8100  shared/distantterrain/BGSDistantObjectBlock.cpp:296
namespace ns_BGSDistantObjectBlock_SetMapMode {
extern unsigned char BSTSingletonSDMBase_pinstanceS_BGSBtoDB[];
void BSResource_EntryQueue_Push_BGSDistantObjectBlock(__int64, __int64);
void BSResource_REntryCache_ForEach_lambda_bd2eb0f3(__int64, __int64);
void BSResource_EntryBucketQueue_Process_lambda_102c47dd(__int64, __int64);
unsigned char BSResource_EntryDBBaseUtil_ReleaseEntryAction(__int64);

struct EntryQueue
{
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct EntryQueueRing
{
    EntryQueue maQueues[128];   // +0x000
    uint32_t uiHead;                      // +0xc00

    EntryQueue* GetPrevQueue()
    {
        // Q14: the slot is written as x ^ (x & ~0x7f) rather than x & 0x7f, which keeps the game's add 0x7f instead of a decrement
        unsigned int uiNext = uiHead + 0x7f;
        return &maQueues[uiNext ^ (uiNext & ~0x7fu)];
    }
};

struct LocalDB
{
    uint8_t pad0[0x14700];
    EntryQueueRing kRing;       // +0x14700
};

class BGSDistantObjectBlock
{
public:
    static void SetMapMode(bool abSet);
};

// src: PC_PDB_2019 0x1407a8100
void BGSDistantObjectBlock::SetMapMode(bool abSet)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v_lh2;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v_lh1;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned char releaseEntryAction;
    __int64 v1057;
    __int64 v1062;

    v1003 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_BGSBtoDB));
    bool functor = abSet;
    v1004 = (__int64)128;
    v1005 = (__int64)(v1003 + (__int64)256);
    v_lh2 = (__int64)(v1005);
    v1006 = (__int64)(v1005 + (__int64)83456);
    do {
        v1007 = (__int64)((__int64)&v_lh2);
        v1008 = (__int64)(v1006);
        BSResource_EntryBucketQueue_Process_lambda_102c47dd((__int64)(v1008), (__int64)(v1007));
        v1004 = (__int64)(v1004 - (__int64)1);
    } while (v1004 != (__int64)0);

    v1022 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_BGSBtoDB));
    v1023 = (__int64)((__int64)&functor);
    v1024 = (__int64)((__int64)&lframe);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1023);
    v1025 = (__int64)((__int64)&v_lh1);
    v1026 = (__int64)(v1022 + (__int64)384);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1025);
    v_lh1 = (__int64)(v1004);
    BSResource_REntryCache_ForEach_lambda_bd2eb0f3((__int64)(v1026), (__int64)(v1024));

    v1040 = (__int64)(v_lh1);
    if (v1040 != (__int64)0) {
        v1041 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_BGSBtoDB));
        v1042 = (__int64)(v1040);
        releaseEntryAction = (unsigned char)BSResource_EntryDBBaseUtil_ReleaseEntryAction((__int64)(v1042));
        if (releaseEntryAction != (unsigned char)0) {
            LocalDB* pDB = (LocalDB*)v1041;
            v1057 = (__int64)(v1040);
            v1062 = (__int64)((__int64)pDB->kRing.GetPrevQueue());
            BSResource_EntryQueue_Push_BGSDistantObjectBlock((__int64)(v1062), (__int64)(v1057));
        }
    }
    return;
}
}   // namespace ns_BGSDistantObjectBlock_SetMapMode

// @f4 0x1407a81f0  shared/distantterrain/BGSDistantObjectBlock.cpp:60
namespace ns_BGSDistantObjectBlock_UpdateInstanceBlockVisibility {
struct Owner
{
    char pad[0x40];
    uint32_t flags;             // 0x40
};

struct Manager;

Manager* BSDistantObjectInstanceRenderer_QInstance();
void BSDistantObjectInstanceRenderer_UnCullBlock(Manager* manager, uint32_t id);
void BSDistantObjectInstanceRenderer_CullBlock(Manager* manager, uint32_t id);

struct Object
{
    Owner* owner;     // 0x00
    char pad08[8];
    uint32_t* ids;              // 0x10
    char pad18[8];
    uint32_t count;             // 0x20

    void BGSDistantObjectBlock_UpdateInstanceVisibility(bool flag);
};

void BGSDistantObjectBlock_UpdateInstanceBlockVisibility(Object* apDistantObjectBlockAsVoid, bool abShow)
{
    if (apDistantObjectBlockAsVoid)
    {
        if (abShow)
        {
            for (uint32_t i = 0; i < apDistantObjectBlockAsVoid->count; ++i)
            {
                uint32_t* ids = apDistantObjectBlockAsVoid->ids;
                BSDistantObjectInstanceRenderer_UnCullBlock(BSDistantObjectInstanceRenderer_QInstance(), ids[i]);
                apDistantObjectBlockAsVoid->BGSDistantObjectBlock_UpdateInstanceVisibility((~(apDistantObjectBlockAsVoid->owner->flags >> 14)) & 1);
            }
        }
        else
        {
            for (uint32_t i = 0; i < apDistantObjectBlockAsVoid->count; ++i)
            {
                uint32_t* ids = apDistantObjectBlockAsVoid->ids;
                BSDistantObjectInstanceRenderer_CullBlock(BSDistantObjectInstanceRenderer_QInstance(), ids[i]);
            }
        }
    }
}
}   // namespace ns_BGSDistantObjectBlock_UpdateInstanceBlockVisibility

// @f4 0x1407a82a0  shared/distantterrain/BGSDistantObjectBlock.cpp:343
namespace ns_BGSDistantObjectBlock_RemoveInstanceGroups {
void BSDistantObjectInstanceRenderer_RemoveBlock(void* a, uint32_t b);
void* BSDistantObjectInstanceRenderer_QInstance();
extern uint32_t uiTotalRemoves;

struct BlockIter {
    uint32_t* cur;
};

struct BGSDistantObjectBlock {
    uint8_t pad0[16];
    uint32_t* pInstanceGroups_pBuffer;
    uint8_t gap1[0x8];
    uint32_t pInstanceGroups_iSize;
    void RemoveInstanceGroups();
};

static __forceinline void Help_1(BlockIter it)
{
    BSDistantObjectInstanceRenderer_RemoveBlock(BSDistantObjectInstanceRenderer_QInstance(), *it.cur);
    ++uiTotalRemoves;
}

void BGSDistantObjectBlock::RemoveInstanceGroups()
{
    BlockIter it;
    BlockIter last;
    it.cur = pInstanceGroups_iSize == 0 ? 0 : pInstanceGroups_pBuffer;

    last.cur = pInstanceGroups_iSize == 0 ? 0 : pInstanceGroups_pBuffer + pInstanceGroups_iSize;
    while (it.cur != last.cur) {
        Help_1(it);
        ++it.cur;
    }
    if (pInstanceGroups_pBuffer) {
        pInstanceGroups_iSize = 0;
    }
}
}   // namespace ns_BGSDistantObjectBlock_RemoveInstanceGroups

// @f4 0x1407a8530  shared/distantterrain/BGSDistantObjectBlock.cpp:792
namespace ns_BGSDistantObjectBlock_lambda_dcc94a80_operator_call {
// src: PC_PDB_2019 0x1407a8530

class TESObjectREFR;
class TESObjectCELL;

class TESForm {
public:
    void** vtbl;
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class TESObjectCELL {
public:
    void** vtbl;
    char pad0[0x3c];
    unsigned char ucType;
    bool IsCombinedObjectRef(TESObjectREFR const& arRefr) const;
    bool HasAttachedCombinedObjects() const;
};

struct TESBoundObject {
    char pad0[0x10];
    unsigned int iFormFlags;
};

struct AttachData {
    char pad0[0x108];
    unsigned char ucFlag;
};

class TESObjectREFR {
public:
    void** vtbl;
    char pad0[8];
    unsigned int uiFlags;
    char pad1[0xa4];
    TESObjectCELL* pCell;
    char pad2[0x20];
    TESBoundObject* pExtra;
};

struct TESDataHandler {
    char pad0[0xfd0];
    unsigned int uiCount;
};

extern "C" TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

typedef void* (*PFN_Object)(void*);

bool BGSDistantObjectBlock_lambda_dcc94a80_operator_call(void* pClosure, unsigned int auiRefID)
{
    TESObjectREFR* pRefr = 0;
    for (unsigned int i = 0; i < BSTSingletonSDMBase_pinstanceS_TESDataHandler->uiCount; ++i) {
        if (pRefr)
            break;
        TESForm* pForm = TESForm::GetFormByNumericID((auiRefID & 0xffffff) | (i << 24));
        if (pForm) {
            pRefr = (TESObjectREFR*)((PFN_Object)pForm->vtbl[0x198 / 8])(pForm);
            if (pRefr) {
                TESBoundObject* pExtra = pRefr->pExtra;
                unsigned int uiHi = pExtra->iFormFlags >> 0xf;
                bool bSet = (uiHi & 1) != 0;
                if (!pExtra || !bSet)
                    pRefr = 0;
            }
        } else {
            pRefr = 0;
        }
    }

    if (!pRefr)
        return true;

    TESObjectCELL* pCell = pRefr->pCell;
    if (pCell && pCell->IsCombinedObjectRef(*pRefr))
        return !pCell->HasAttachedCombinedObjects();

    if (((PFN_Object)pRefr->vtbl[0x460 / 8])(pRefr)) {
        AttachData* pAttach = (AttachData*)((PFN_Object)pRefr->vtbl[0x460 / 8])(pRefr);
        if ((pAttach->ucFlag & 1) == 0 && pRefr->pCell->ucType == 8)
            return false;
    }

    unsigned int uiFlags = pRefr->uiFlags;
    unsigned int uiA = uiFlags >> 0xb;
    bool bA = (uiA & 1) != 0;
    unsigned int uiB = uiFlags >> 5;
    bool bB = (uiB & 1) != 0;
    if (bA || bB)
        return false;
    return true;
}
}   // namespace ns_BGSDistantObjectBlock_lambda_dcc94a80_operator_call

// @f4 0x1407a8660  shared/distantterrain/BGSDistantObjectBlock.cpp:826
namespace ns_BGSDistantObjectBlock_lambda_dcc94a80_helper_func_cdecl {
void BGSDistantObjectBlock_lambda_dcc94a80_operator_call(unsigned, unsigned);

void BGSDistantObjectBlock_lambda_dcc94a80_helper_func_cdecl(unsigned auiRefID)
{
    BGSDistantObjectBlock_lambda_dcc94a80_operator_call(0, auiRefID);
}
}   // namespace ns_BGSDistantObjectBlock_lambda_dcc94a80_helper_func_cdecl

// @f4 0x1407a8690  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSDistantObjectBlock_lambda_0d6075fa_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSDistantObjectBlock_lambda_0d6075fa_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSDistantObjectBlock_lambda_0d6075fa_operator_call

// @f4 0x1407a8710  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSDistantObjectBlock_lambda_2d7a6b17_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSDistantObjectBlock_lambda_2d7a6b17_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSDistantObjectBlock_lambda_2d7a6b17_operator_call

// @f4 0x1407a87a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDistantObjectBlock_lambda_42ca633e_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSDistantObjectBlock_lambda_42ca633e_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSDistantObjectBlock_lambda_42ca633e_operator_call

// @f4 0x1407a87c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDistantObjectBlock_lambda_42ca633e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSDistantObjectBlock_lambda_42ca633e_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSDistantObjectBlock_lambda_42ca633e_helper_func_cdecl

// @f4 0x1407a8850  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDistantObjectBlock_lambda_dedb0f89_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDistantObjectBlock_lambda_dedb0f89_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSDistantObjectBlock_lambda_dedb0f89_operator_call

// @f4 0x1407a88a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDistantObjectBlock_lambda_dedb0f89_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDistantObjectBlock_lambda_dedb0f89_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSDistantObjectBlock_lambda_dedb0f89_helper_func_cdecl

// @f4 0x1407a89b0  bsresource/BSResourceEntryDB.h:1160
namespace ns_BGSDistantObjectBlock_lambda_149f6884_operator_call {
void BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(void* apA, void* apB);
void BGSBtoDB_UpdateMultiBoundVisibilityFunctor_operator_call(void* apA, void* apB, void* apC);

void BGSDistantObjectBlock_lambda_149f6884_operator_call(void** apThis, void* aKey, void* apEntry)
{
	BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(apThis[1], apEntry);
	BGSBtoDB_UpdateMultiBoundVisibilityFunctor_operator_call(apThis[0], aKey, apThis[1]);
}
}   // namespace ns_BGSDistantObjectBlock_lambda_149f6884_operator_call

// @f4 0x1407a8a10  bsresource/BSResourceEntryDB.h:1160
namespace ns_BGSDistantObjectBlock_lambda_bd2eb0f3_operator_call {
void BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(void* first, void* second);

uint32_t BGSDistantObjectBlock_lambda_bd2eb0f3_operator_call(void* self, void* aKey, void* apEntry)
{
    BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(*(void**)((uint8_t*)self + 8), apEntry);
    return BSContainer::Continue;
}
}   // namespace ns_BGSDistantObjectBlock_lambda_bd2eb0f3_operator_call

// @f4 0x1407a8a50  bsresource/BSResourceEntryDB.h:1147
namespace ns_BGSDistantObjectBlock_lambda_361d5998_operator_call {
void BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(void* apA, void* apB);
void BGSBtoDB_DisableBlockVisibilityFunctor_operator_call(void* apA, void* apB, void* apC);

void BGSDistantObjectBlock_lambda_361d5998_operator_call(void** apThis, void* aKey, void* apEntry)
{
	BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(apThis[1], apEntry);
	BGSBtoDB_DisableBlockVisibilityFunctor_operator_call(apThis[0], aKey, apThis[1]);
}
}   // namespace ns_BGSDistantObjectBlock_lambda_361d5998_operator_call

// @f4 0x1407a8ab0  bsresource/BSResourceEntryDB.h:1147
namespace ns_BGSDistantObjectBlock_lambda_56806a34_operator_call {
void BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(void* apA, void* apB);
void BGSBtoDB_EnableBlockVisibilityFunctor_operator_call(void* apA, void* apB, void* apC);

void BGSDistantObjectBlock_lambda_56806a34_operator_call(void** apThis, void* aKey, void* apEntry)
{
	BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(apThis[1], apEntry);
	BGSBtoDB_EnableBlockVisibilityFunctor_operator_call(apThis[0], aKey, apThis[1]);
}
}   // namespace ns_BGSDistantObjectBlock_lambda_56806a34_operator_call

// @f4 0x1407a8b10  bsresource/BSResourceEntryDB.h:1160
namespace ns_BGSDistantObjectBlock_lambda_3ad60681_operator_call {
void BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(void* apA, void* apB);
void BGSBtoDB_OutputModelInfoFunctor_operator_call(void* apA, void* apB, void* apC);

void BGSDistantObjectBlock_lambda_3ad60681_operator_call(void** apThis, void* aKey, void* apEntry)
{
	BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(apThis[1], apEntry);
	BGSBtoDB_OutputModelInfoFunctor_operator_call(apThis[0], aKey, apThis[1]);
}
}   // namespace ns_BGSDistantObjectBlock_lambda_3ad60681_operator_call

// @f4 0x1407a8b50  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_BGSDistantObjectBlock_BGSBtoDB {
namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct LocalID : public FileID {
    uint32_t uiDir;
};

struct Entry {
    LocalID id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt {
    volatile long v;
    explicit VolInt(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t BSResource_REntryCache_deadbeef_BGSDistantObjectBlock;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

extern BSResource::Entry* BSResource_REntryCache_Create_BGSDistantObjectBlock(void* self, const BSResource::LocalID& arID);
extern void BSResource_REntryCache_RemoveTombstones_BGSDistantObjectBlock(void* self);
extern BSResource::Entry** BSResource_REntryCache_Search_BGSDistantObjectBlock(void* self, const BSResource::LocalID& arID, void* sentinel);
extern void* MemoryManager_Allocate(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void MemoryManager_UpdateInitState(void* memMgr, uint32_t* fence);
extern void BSResource_EntryBase_ctor_BSResourceEntryDB(void* entry, const BSResource::LocalID& arID);
extern void* BSResource_DAP_Allocate(uint32_t size);
extern void BSResource_DAP_Deallocate(void* ptr);

namespace BSResource {

struct REntryCache {
    volatile long lock;
    uint32_t pad04;
    Entry** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt expected(cur);
        VolInt desired(cur + 1);
        long prev = _InterlockedCompareExchange(&lock, desired.v, expected.v);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            VolInt exp2(cur);
            VolInt des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt desired((long)0x80000000);
        VolInt expected(1);
        bool ok = (_InterlockedCompareExchange(&lock, desired.v, expected.v) == 1);
        if (!ok) {
            _InterlockedDecrement(&lock);
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            _mm_mfence();
        }
        return ok;
    }

    void UnlockWrite() {
        VolInt zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry** table, uint32_t cap, Entry* entry) {
        uint32_t mask = cap - 1;
        uint32_t idx = entry->id.uiFile & mask;
        uint32_t probes = mask;
        do {
            if (!table[idx]) {
                table[idx] = entry;
                probes = 1;
            } else {
                idx = (idx * 5 + 1) & mask;
            }
        } while (--probes != 0);
    }

    Entry* Acquire(const LocalID& arID, void (&arFunctor)(const Entry&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x1407a8b50
Entry* REntryCache::Acquire(const LocalID& arID, void (&arFunctor)(const Entry&)) {
    Entry* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry** ppSlot = BSResource_REntryCache_Search_BGSDistantObjectBlock(this, arID, &BSResource_REntryCache_deadbeef_BGSDistantObjectBlock);
        if (ppSlot) {
            Entry* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry*)&BSResource_REntryCache_deadbeef_BGSDistantObjectBlock);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = BSResource_REntryCache_Create_BGSDistantObjectBlock(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        BSResource_REntryCache_RemoveTombstones_BGSDistantObjectBlock(this);
                        InsertIntoTable(pTable, uiCapacity, pEntry);
                        ++uiCount;
                        ++uiTotalAllocated;
                    } else {
                        *ppSlot = pEntry;
                        uiTombstones -= bTombstone;
                        ++uiCount;
                        ++uiTotalAllocated;
                    }
                    UnlockWrite();
                }
                continue;
            }
        }

        if (UpgradeToWrite(uiSpins.n)) {
            uint32_t oldCap = uiCapacity;
            uint32_t newCap = oldCap + oldCap;
            Entry** newTable = (Entry**)BSResource_DAP_Allocate(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry* e = pTable[i];
                if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_BGSDistantObjectBlock) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            Entry* e = (Entry*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Entry), 0, false);
            if (e) {
                BSResource_EntryBase_ctor_BSResourceEntryDB(e, arID);
                e->pData18 = 0;
                e->pData20 = 0;
                e->uiFlags28 = 0;
                pEntry = e;
            } else {
                pEntry = 0;
            }
            arFunctor(*pEntry);
            InsertIntoTable(newTable, newCap, pEntry);
            BSResource_DAP_Deallocate(pTable);
            uiCapacity = newCap;
            pTable = newTable;
            uiTombstones = 0;
            uint32_t newThresh = (newCap * 2) / 3;
            if (newThresh < 16) {
                newThresh = 16;
            }
            ++uiCount;
            ++uiTotalAllocated;
            uiGrowThreshold = newThresh;
            UnlockWrite();
        }
    } while (!pEntry);

    return pEntry;
}

} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_Acquire_BGSDistantObjectBlock_BGSBtoDB

// @f4 0x1407a8ee0  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_lambda_0ae34b3f {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;


template <class T>
class BSTAtomicValue {
public:
    union {
        T Value;
        long lValue;
    };

    __forceinline uint32_t CompareExchange(T aExpected, T aDesired)
    {
        return static_cast<uint32_t>(_InterlockedCompareExchange(
            &lValue,
            static_cast<long>(aDesired),
            static_cast<long>(aExpected)));
    }

    __forceinline uint32_t Increment()
    {
        return static_cast<uint32_t>(_InterlockedIncrement(&lValue));
    }

    __forceinline uint32_t Decrement()
    {
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t DecrementRelease()
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t ExchangeRelease(T aDesired)
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedExchange(&lValue, static_cast<long>(aDesired)));
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};


class BGSDistantObjectBlock;
namespace BGSBtoDB { struct DBTraits {}; }

namespace anon {
class CacheWrapper;
}

namespace BSResource {

class Stream;

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct DAP {
    static void* Allocate(uint32_t auiBytes);
    static void Deallocate(void* apPtr);
};

namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor& arCursor, BSTSmartPointer<Stream>& aspStream);
}

template <class TTraits>
class EntryDB {};

template <class TTraits, class TDB>
struct EntryDBTraits {
    struct CArgs {};
};

struct EntryBase {
    ID NameID;
    BSTAtomicValue<volatile uint32_t> Ctrl;
    BSTSmartPointer<Stream> pStream;
};

} // namespace BSResource

extern "C" void* BSResource_EntryBase_ctor_BSResourceEntryDB(BSResource::EntryBase* apThis, const BSResource::ID& arID);
extern "C" void BSResource_REntryCache_RemoveTombstones_BGSDistantObjectBlock(void* apThis);

namespace BSResource {

template <class TType, class TCArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    TType Data;
    uint32_t UserFlags;

    __forceinline static Entry* AllocEntry(const ID& arID)
    {
        Entry* p = static_cast<Entry*>(MemoryManager::Instance().Allocate(sizeof(Entry), 0, false));
        if (p) {
            BSResource_EntryBase_ctor_BSResourceEntryDB(p, arID);
            p->pNext = 0;
            p->Data = 0;
            p->UserFlags = 0;
            return p;
        }
        return 0;
    }
};

template <class TType, class TCArgs, class TAlloc, uint32_t N>
struct EntryCacheTraits {
    typedef Entry<TType, TCArgs> TEntry;
};

template <class TTraits>
class REntryCache {
public:
    typedef typename TTraits::TEntry TEntry;

    BSTAtomicValue<volatile uint32_t> Ctrl;
    TEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

private:
    friend class anon::CacheWrapper;
    TEntry** Search(const ID& arID, const TEntry* const apSentinel) const;

public:
    TEntry* Create(const ID& arID);
};

} // namespace BSResource

typedef BSResource::EntryCacheTraits<
    BGSDistantObjectBlock*,
    BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,
    BSResource::DAP,
    64> CacheTraits;

extern "C" CacheTraits::TEntry BSResource_REntryCache_deadbeef_BGSDistantObjectBlock;

namespace anon {

struct RetrieveLambda {
    BSResource::SDirectory2::Cursor** ppCursor;

    __forceinline void operator()(CacheTraits::TEntry* apEntry) const
    {
        BSResource::SDirectory2::Retrieve(**ppCursor, apEntry->pStream);
    }
};

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

static __forceinline void InsertFresh(CacheTraits::TEntry** appTable, uint32_t auiTableSize, CacheTraits::TEntry* apEntry)
{
    uint32_t mask = auiTableSize - 1;
    uint32_t idx = mask;
    idx &= (&apEntry->NameID.uiFile)[0];
    uint32_t rem = mask;
    do {
        if (appTable[idx] == 0) {
            appTable[idx] = apEntry;
            rem = 1;
        } else {
            idx = (idx * 5 + 1) & mask;
        }
    } while (--rem != 0);
}

class CacheWrapper : public BSResource::REntryCache<CacheTraits> {
public:
    __forceinline bool CompareUpgrade()
    {
        return Ctrl.CompareExchange(1, 0x80000000U) == 1;
    }

    TEntry* AcquireImpl(const BSResource::ID& arID, const RetrieveLambda& arFunctor);
};

// src: PC_PDB_2019 0x1407a8ee0
CacheWrapper::TEntry* CacheWrapper::AcquireImpl(
    const BSResource::ID& arID,
    const RetrieveLambda& arFunctor)
{
    TEntry* pResult = 0;
    SpinBackoff spinCount;
    do {
        uint32_t expected = Ctrl.Value & 0x7fffffffU;
        uint32_t prev = Ctrl.CompareExchange(expected, expected + 1);
        while (prev != expected) {
            if (static_cast<int32_t>(prev) < 0) {
                spinCount.Wait();
                expected = Ctrl.Value;
            } else {
                expected = prev;
            }
            expected &= 0x7fffffffU;
            prev = Ctrl.CompareExchange(expected, expected + 1);
        }

        TEntry** ppSlot = Search(arID, &BSResource_REntryCache_deadbeef_BGSDistantObjectBlock);
        if (ppSlot) {
            TEntry* pFound = *ppSlot;
            uint32_t isTombstone = (pFound == &BSResource_REntryCache_deadbeef_BGSDistantObjectBlock);
            if (!isTombstone && pFound) {
                pFound->Ctrl.Increment();
                pResult = pFound;
                Ctrl.DecrementRelease();
                continue;
            }
            if (Active + 1 < MaxActive) {
                bool bUpgraded = CompareUpgrade();
                if (!bUpgraded) {
                    Ctrl.Decrement();
                    spinCount.Wait();
                } else {
                    _mm_mfence();
                    pResult = Create(arID);
                    arFunctor(pResult);
                    if (TableSize > 0x20 && TombstoneCount > (TableSize >> 1)) {
                        BSResource_REntryCache_RemoveTombstones_BGSDistantObjectBlock(this);
                        InsertFresh(ppTable, TableSize, pResult);
                        ++Active;
                        ++Misses;
                    } else {
                        *ppSlot = pResult;
                        TombstoneCount -= isTombstone;
                        ++Active;
                        ++Misses;
                    }
                    Ctrl.ExchangeRelease(0);
                }
                continue;
            }
        }

        bool bUpgraded = CompareUpgrade();
        if (!bUpgraded) {
            Ctrl.Decrement();
            spinCount.Wait();
        } else {
            _mm_mfence();
            uint32_t newSize = TableSize << 1;
            TEntry** ppNewTable = static_cast<TEntry**>(BSResource::DAP::Allocate(newSize * 8));
            memset(ppNewTable, 0, static_cast<size_t>(newSize) * 8);
            for (uint32_t i = 0; i < TableSize; ++i) {
                TEntry* pOld = ppTable[i];
                if (pOld && pOld != &BSResource_REntryCache_deadbeef_BGSDistantObjectBlock) {
                    InsertFresh(ppNewTable, newSize, pOld);
                }
            }
            pResult = TEntry::AllocEntry(arID);
            arFunctor(pResult);
            InsertFresh(ppNewTable, newSize, pResult);
            BSResource::DAP::Deallocate(ppTable);
            TableSize = newSize;
            ppTable = ppNewTable;
            TombstoneCount = 0;
            uint32_t newMax = (newSize * 2) / 3;
            if (newMax < 16) {
                newMax = 16;
            }
            ++Active;
            ++Misses;
            MaxActive = newMax;
            Ctrl.ExchangeRelease(0);
        }
    } while (!pResult);

    return pResult;
}

} // namespace anon
}   // namespace ns_BSResource_REntryCache_Acquire_lambda_0ae34b3f

// @f4 0x1407a92a0  bsresource/BSResourceEntryDB.h:1143
namespace ns_BSResource_EntryDBBase_CachedForEach_DisableBlockVisibilityFunctor {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BGSDistantObjectBlock(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BGSDistantObjectBlock(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[10464];
    BucketQueue ReleaseQueue;

    void Release(EntryNode* apEntry) {
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            ReleaseQueue.Push(apEntry);
        }
    }
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;

struct LockCtx {
    void* pArg;
    EntryNode** ppOutEntry;
};

extern "C" void BSResource_REntryCache_ForEach_lambda_361d5998(void* apLock, LockCtx* apCtx);

struct CacheOwner {
    uint64_t aState[16];
    uint64_t uiLock;

    void CachedForEach(void* apArg);
};

// src: PC_PDB_2019 0x1407a92a0
void CacheOwner::CachedForEach(void* aFunctor) {
    EntryNode* h = 0;
    LockCtx ctx;
    ctx.pArg = aFunctor;
    ctx.ppOutEntry = &h;
    BSResource_REntryCache_ForEach_lambda_361d5998(&uiLock, &ctx);
    if (h) {
        BSTSingletonSDMBase_pinstanceS_BGSBtoDB->Release(h);
    }
}
}   // namespace ns_BSResource_EntryDBBase_CachedForEach_DisableBlockVisibilityFunctor

// @f4 0x1407a9320  bsresource/BSResourceEntryDB.h:1143
namespace ns_BSResource_EntryDBBase_CachedForEach_EnableBlockVisibilityFunctor {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BGSDistantObjectBlock(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BGSDistantObjectBlock(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[10464];
    BucketQueue ReleaseQueue;

    void Release(EntryNode* apEntry) {
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            ReleaseQueue.Push(apEntry);
        }
    }
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;

struct LockCtx {
    void* pArg;
    EntryNode** ppOutEntry;
};

extern "C" void BSResource_REntryCache_ForEach_lambda_56806a34(void* apLock, LockCtx* apCtx);

struct CacheOwner {
    uint64_t aState[16];
    uint64_t uiLock;

    void CachedForEach(void* apArg);
};

// src: PC_PDB_2019 0x1407a9320
void CacheOwner::CachedForEach(void* aFunctor) {
    EntryNode* h = 0;
    LockCtx ctx;
    ctx.pArg = aFunctor;
    ctx.ppOutEntry = &h;
    BSResource_REntryCache_ForEach_lambda_56806a34(&uiLock, &ctx);
    if (h) {
        BSTSingletonSDMBase_pinstanceS_BGSBtoDB->Release(h);
    }
}
}   // namespace ns_BSResource_EntryDBBase_CachedForEach_EnableBlockVisibilityFunctor

// @f4 0x1407a93a0  bsresource/BSResourceEntryDB.h:1156
namespace ns_BSResource_EntryDBBase_CachedForEach_BGSBtoDB_OutputModelInfoFunctor {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BGSDistantObjectBlock(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BGSDistantObjectBlock(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[10464];
    BucketQueue ReleaseQueue;

    void Release(EntryNode* apEntry) {
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            ReleaseQueue.Push(apEntry);
        }
    }
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;

struct LockCtx {
    void* pArg;
    EntryNode** ppOutEntry;
};

extern "C" void BSResource_REntryCache_ForEach_lambda_3ad60681(void* apLock, LockCtx* apCtx);

struct CacheOwner {
    uint64_t aState[16];
    uint64_t uiLock;

    void CachedForEach(void* apArg);
};

// src: PC_PDB_2019 0x1407a93a0
void CacheOwner::CachedForEach(void* aFunctor) {
    EntryNode* h = 0;
    LockCtx ctx;
    ctx.pArg = aFunctor;
    ctx.ppOutEntry = &h;
    BSResource_REntryCache_ForEach_lambda_3ad60681(&uiLock, &ctx);
    if (h) {
        BSTSingletonSDMBase_pinstanceS_BGSBtoDB->Release(h);
    }
}
}   // namespace ns_BSResource_EntryDBBase_CachedForEach_BGSBtoDB_OutputModelInfoFunctor

// @f4 0x1407a9420  bsresource/BSResourceEntryDB.h:1156
namespace ns_BSResource_EntryDBBase_CachedForEach_BGSBtoDB_SetMapModeFunctor {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BGSDistantObjectBlock(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BGSDistantObjectBlock(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[10464];
    BucketQueue ReleaseQueue;

    void Release(EntryNode* apEntry) {
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            ReleaseQueue.Push(apEntry);
        }
    }
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;

struct LockCtx {
    void* pArg;
    EntryNode** ppOutEntry;
};

extern "C" void BSResource_REntryCache_ForEach_lambda_bd2eb0f3(void* apLock, LockCtx* apCtx);

struct CacheOwner {
    uint64_t aState[16];
    uint64_t uiLock;

    void CachedForEach(void* apArg);
};

// src: PC_PDB_2019 0x1407a9420
void CacheOwner::CachedForEach(void* aFunctor) {
    EntryNode* h = 0;
    LockCtx ctx;
    ctx.pArg = aFunctor;
    ctx.ppOutEntry = &h;
    BSResource_REntryCache_ForEach_lambda_bd2eb0f3(&uiLock, &ctx);
    if (h) {
        BSTSingletonSDMBase_pinstanceS_BGSBtoDB->Release(h);
    }
}
}   // namespace ns_BSResource_EntryDBBase_CachedForEach_BGSBtoDB_SetMapModeFunctor

// @f4 0x1407a94a0  bsresource/BSResourceEntryDB.h:1156
namespace ns_BSResource_EntryDBBase_CachedForEach_BGSBtoDB_UpdateMultiBoundVisibilityFunctor {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BGSDistantObjectBlock(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BGSDistantObjectBlock(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[10464];
    BucketQueue ReleaseQueue;

    void Release(EntryNode* apEntry) {
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            ReleaseQueue.Push(apEntry);
        }
    }
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;

struct LockCtx {
    void* pArg;
    EntryNode** ppOutEntry;
};

extern "C" void BSResource_REntryCache_ForEach_lambda_149f6884(void* apLock, LockCtx* apCtx);

struct CacheOwner {
    uint64_t aState[16];
    uint64_t uiLock;

    void CachedForEach(void* apArg);
};

// src: PC_PDB_2019 0x1407a94a0
void CacheOwner::CachedForEach(void* aFunctor) {
    EntryNode* h = 0;
    LockCtx ctx;
    ctx.pArg = aFunctor;
    ctx.ppOutEntry = &h;
    BSResource_REntryCache_ForEach_lambda_149f6884(&uiLock, &ctx);
    if (h) {
        BSTSingletonSDMBase_pinstanceS_BGSBtoDB->Release(h);
    }
}
}   // namespace ns_BSResource_EntryDBBase_CachedForEach_BGSBtoDB_UpdateMultiBoundVisibilityFunctor

// @f4 0x1407a9520  bsresource/bsresourceentrycache.h:388
namespace ns_BSResource_REntryCache_ForEach_lambda_361d5998 {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl_lambda_361d5998(Lock* self, void* arg);
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock(void* arg);
};

void Lock::WithReadLock(void* arFunctor) {
    LockRead();
    BSResource_REntryCache_ForEachImpl_lambda_361d5998(this, arFunctor);
    _InterlockedDecrement(&lock.v);
}
}   // namespace ns_BSResource_REntryCache_ForEach_lambda_361d5998

// @f4 0x1407a95d0  bsresource/bsresourceentrycache.h:388
namespace ns_BSResource_REntryCache_ForEach_lambda_3ad60681 {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl_lambda_3ad60681(Lock* self, void* arg);
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock(void* arg);
};

void Lock::WithReadLock(void* arFunctor) {
    LockRead();
    BSResource_REntryCache_ForEachImpl_lambda_3ad60681(this, arFunctor);
    _InterlockedDecrement(&lock.v);
}
}   // namespace ns_BSResource_REntryCache_ForEach_lambda_3ad60681

// @f4 0x1407a9680  bsresource/bsresourceentrycache.h:388
namespace ns_BSResource_REntryCache_ForEach_lambda_149f6884 {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl_lambda_149f6884(Lock* self, void* arg);
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock(void* arg);
};

void Lock::WithReadLock(void* arFunctor) {
    LockRead();
    BSResource_REntryCache_ForEachImpl_lambda_149f6884(this, arFunctor);
    _InterlockedDecrement(&lock.v);
}
}   // namespace ns_BSResource_REntryCache_ForEach_lambda_149f6884

// @f4 0x1407a9730  bsresource/bsresourceentrycache.h:388
namespace ns_BSResource_REntryCache_ForEach_lambda_bd2eb0f3 {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl_lambda_bd2eb0f3(Lock* self, void* arg);
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock(void* arg);
};

void Lock::WithReadLock(void* arFunctor) {
    LockRead();
    BSResource_REntryCache_ForEachImpl_lambda_bd2eb0f3(this, arFunctor);
    _InterlockedDecrement(&lock.v);
}
}   // namespace ns_BSResource_REntryCache_ForEach_lambda_bd2eb0f3

// @f4 0x1407a97e0  bsresource/bsresourceentrycache.h:388
namespace ns_BSResource_REntryCache_ForEach_lambda_56806a34 {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl_lambda_56806a34(Lock* self, void* arg);
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock(void* arg);
};

void Lock::WithReadLock(void* arFunctor) {
    LockRead();
    BSResource_REntryCache_ForEachImpl_lambda_56806a34(this, arFunctor);
    _InterlockedDecrement(&lock.v);
}
}   // namespace ns_BSResource_REntryCache_ForEach_lambda_56806a34

// @f4 0x1407a9890  bsresource/bsresourceentrycache.h:218
namespace ns_BSResource_REntryCache_ForEachImpl_lambda_361d5998 {
// An object whose flags word holds a reference count in the low bits and a state in bits 28-30.
struct StatefulObject {
    uint8_t unknown00[0xc];
    volatile long flags;
};

struct StatefulObjectArray {
    uint64_t unknown00;
    StatefulObject** data;
    uint32_t size;
};

struct VisitContext {
    void* target;
    void* extra;
};

inline long AtomicCompareExchange(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(void* extra, StatefulObject* object);
uint32_t BGSBtoDB_DisableBlockVisibilityFunctor_operator_call(void* target, StatefulObject* object, void* extra);
extern StatefulObject BSResource_REntryCache_deadbeef_BGSDistantObjectBlock;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects(StatefulObjectArray* objects, VisitContext* arFunctor)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &BSResource_REntryCache_deadbeef_BGSDistantObjectBlock && TryAcquire(object)) {
            StatefulObject* current = objects->data[i];
            BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(arFunctor->extra, current);
            result = BGSBtoDB_DisableBlockVisibilityFunctor_operator_call(arFunctor->target, current, arFunctor->extra);
        }
    }
}
}   // namespace ns_BSResource_REntryCache_ForEachImpl_lambda_361d5998

// @f4 0x1407a9980  bsresource/bsresourceentrycache.h:218
namespace ns_BSResource_REntryCache_ForEachImpl_lambda_3ad60681 {
// An object whose flags word holds a reference count in the low bits and a state in bits 28-30.
struct StatefulObject {
    uint8_t unknown00[0xc];
    volatile long flags;
};

struct StatefulObjectArray {
    uint64_t unknown00;
    StatefulObject** data;
    uint32_t size;
};

struct VisitContext {
    void* target;
    void* extra;
};

inline long AtomicCompareExchange(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(void* extra, StatefulObject* object);
uint32_t BGSBtoDB_OutputModelInfoFunctor_operator_call(void* target, StatefulObject* object, void* extra);
extern StatefulObject BSResource_REntryCache_deadbeef_BGSDistantObjectBlock;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects(StatefulObjectArray* objects, VisitContext* arFunctor)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &BSResource_REntryCache_deadbeef_BGSDistantObjectBlock && TryAcquire(object)) {
            StatefulObject* current = objects->data[i];
            BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(arFunctor->extra, current);
            result = BGSBtoDB_OutputModelInfoFunctor_operator_call(arFunctor->target, current, arFunctor->extra);
        }
    }
}
}   // namespace ns_BSResource_REntryCache_ForEachImpl_lambda_3ad60681

// @f4 0x1407a9a70  bsresource/bsresourceentrycache.h:218
namespace ns_BSResource_REntryCache_ForEachImpl_lambda_149f6884 {
// An object whose flags word holds a reference count in the low bits and a state in bits 28-30.
struct StatefulObject {
    uint8_t unknown00[0xc];
    volatile long flags;
};

struct StatefulObjectArray {
    uint64_t unknown00;
    StatefulObject** data;
    uint32_t size;
};

struct VisitContext {
    void* target;
    void* extra;
};

inline long AtomicCompareExchange(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(void* extra, StatefulObject* object);
uint32_t BGSBtoDB_UpdateMultiBoundVisibilityFunctor_operator_call(void* target, StatefulObject* object, void* extra);
extern StatefulObject BSResource_REntryCache_deadbeef_BGSDistantObjectBlock;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects(StatefulObjectArray* objects, VisitContext* arFunctor)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &BSResource_REntryCache_deadbeef_BGSDistantObjectBlock && TryAcquire(object)) {
            StatefulObject* current = objects->data[i];
            BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(arFunctor->extra, current);
            result = BGSBtoDB_UpdateMultiBoundVisibilityFunctor_operator_call(arFunctor->target, current, arFunctor->extra);
        }
    }
}
}   // namespace ns_BSResource_REntryCache_ForEachImpl_lambda_149f6884

// @f4 0x1407a9b60  bsresource/bsresourceentrycache.h:218
namespace ns_BSResource_REntryCache_ForEachImpl_lambda_bd2eb0f3 {
struct StreamedResource {
    char pad00[0xc];
    volatile uint32_t stateFlags;
};

struct ResourceSlotTable {
    void* unk00;
    StreamedResource** slots;
    uint32_t slotCount;

    void CopyLoadedResources(ResourceSlotTable* target);
};

inline uint32_t AtomicCompareExchange(volatile uint32_t* dest, volatile uint32_t exchange, volatile uint32_t comparand)
{
    return _InterlockedCompareExchange((long*)dest, exchange, comparand);
}

extern StreamedResource BSResource_REntryCache_deadbeef_BGSDistantObjectBlock;
extern void BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(StreamedResource** dest, StreamedResource* resource);

// src: reasoned name
void ResourceSlotTable::CopyLoadedResources(ResourceSlotTable* arFunctor)
{
    for (uint32_t i = 0; i < slotCount; ++i) {
        StreamedResource* resource = slots[i];
        if (resource && resource != &BSResource_REntryCache_deadbeef_BGSDistantObjectBlock) {
            StreamedResource* acquired = 0;
            uint32_t flags = resource->stateFlags;
            uint32_t state = flags & 0x70000000;
            while (state == 0x30000000 || state == 0x40000000) {
                uint32_t prev = AtomicCompareExchange(&resource->stateFlags, flags + 1, flags);
                if (prev == flags)
                    acquired = resource;
                flags = prev;
                state = prev & 0x70000000;
                if (acquired)
                    break;
            }
            if (acquired)
                BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(arFunctor->slots, slots[i]);
        }
    }
}
}   // namespace ns_BSResource_REntryCache_ForEachImpl_lambda_bd2eb0f3

// @f4 0x1407a9c30  bsresource/bsresourceentrycache.h:218
namespace ns_BSResource_REntryCache_ForEachImpl_lambda_56806a34 {
// An object whose flags word holds a reference count in the low bits and a state in bits 28-30.
struct StatefulObject {
    uint8_t unknown00[0xc];
    volatile long flags;
};

struct StatefulObjectArray {
    uint64_t unknown00;
    StatefulObject** data;
    uint32_t size;
};

struct VisitContext {
    void* target;
    void* extra;
};

inline long AtomicCompareExchange(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(void* extra, StatefulObject* object);
uint32_t BGSBtoDB_EnableBlockVisibilityFunctor_operator_call(void* target, StatefulObject* object, void* extra);
extern StatefulObject BSResource_REntryCache_deadbeef_BGSDistantObjectBlock;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects(StatefulObjectArray* objects, VisitContext* arFunctor)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &BSResource_REntryCache_deadbeef_BGSDistantObjectBlock && TryAcquire(object)) {
            StatefulObject* current = objects->data[i];
            BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(arFunctor->extra, current);
            result = BGSBtoDB_EnableBlockVisibilityFunctor_operator_call(arFunctor->target, current, arFunctor->extra);
        }
    }
}
}   // namespace ns_BSResource_REntryCache_ForEachImpl_lambda_56806a34

// @f4 0x1407a9d20  bscore/bstintrusiverbtree.h:45
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt28(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[3]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[2]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[2]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[5] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[2] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[5] & ~uintptr_t(1));
            }
        }
    }
    return result;
}

// @f4 0x1407a9d90  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_102c47dd {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry_BGSBtoDB(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_lambda_102c47dd(SlotRing* ring, Owner* aFunctor)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_BGSBtoDB(aFunctor->context, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_102c47dd

// @f4 0x1407a9ea0  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDistantObjectBlock_BGSBtoDB_512_LeftRight {
extern void BSTIntrusiveRBTree_Rotate_BGSDistantObjectBlock_BGSBtoDB_512_RightLeft(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BGSDistantObjectBlock_BGSBtoDB_512_LeftRight(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDistantObjectBlock_BGSBtoDB_512_LeftRight(TreeNode** arpTreeRoot, TreeNode** arpChild, TreeNode** arpParent)
{
    bool done = false;
    TreeNode* sibling = (*arpParent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*arpParent)->SetRed();
        RotateLeft(arpTreeRoot, *arpParent);
        sibling = (*arpParent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *arpChild = *arpParent;
        *arpParent = (*arpParent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BGSDistantObjectBlock_BGSBtoDB_512_RightLeft(arpTreeRoot, sibling);
            sibling = (*arpParent)->right;
        }
        sibling->SetColor((*arpParent)->IsBlack());
        (*arpParent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_BGSDistantObjectBlock_BGSBtoDB_512_LeftRight(arpTreeRoot, *arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDistantObjectBlock_BGSBtoDB_512_LeftRight

// @f4 0x1407a9fe0  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDistantObjectBlock_BGSBtoDB_512_RightLeft {
extern void BSTIntrusiveRBTree_Rotate_BGSDistantObjectBlock_BGSBtoDB_512_LeftRight(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BGSDistantObjectBlock_BGSBtoDB_512_RightLeft(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDistantObjectBlock_BGSBtoDB_512_RightLeft(TreeNode** arpTreeRoot, TreeNode** arpChild, TreeNode** arpParent)
{
    bool done = false;
    TreeNode* sibling = (*arpParent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*arpParent)->SetRed();
        RotateRight(arpTreeRoot, *arpParent);
        sibling = (*arpParent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *arpChild = *arpParent;
        *arpParent = (*arpParent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BGSDistantObjectBlock_BGSBtoDB_512_LeftRight(arpTreeRoot, sibling);
            sibling = (*arpParent)->left;
        }
        sibling->SetColor((*arpParent)->IsBlack());
        (*arpParent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate_BGSDistantObjectBlock_BGSBtoDB_512_RightLeft(arpTreeRoot, *arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDistantObjectBlock_BGSBtoDB_512_RightLeft

// @f4 0x1407aa120  bscore/bstintrusiverbtree.h:491
bool BSTIntrusiveRBTree_ResolveInsertUpwards_BGSDistantObjectBlock_BGSBtoDB_512_LeftRight(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}

// @f4 0x1407aa270  bscore/bstintrusiverbtree.h:491
bool BSTIntrusiveRBTree_ResolveInsertUpwards_BGSDistantObjectBlock_BGSBtoDB_512_RightLeft(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}

// @f4 0x1407aa3c0  bscore/bstintrusiverbtree.h:436
struct TaggedTreeNode {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNode* left;
    TaggedTreeNode* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft(TaggedTreeNode*& root, TaggedTreeNode* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode* pivot = node->right;
    TaggedTreeNode* parent = reinterpret_cast<TaggedTreeNode*>(node->parentAndColor & ~colorMask);
    TaggedTreeNode* middle = pivot->left;

    pivot->left = node;
    node->parentAndColor &= colorMask;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    node->right = middle;
    if (middle) {
        middle->parentAndColor &= colorMask;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        root = pivot;
    } else if (parent->left == node) {
        parent->left = pivot;
    } else {
        parent->right = pivot;
    }

    pivot->parentAndColor &= colorMask;
    pivot->parentAndColor |= reinterpret_cast<uintptr_t>(parent);
}

// @f4 0x1407aa430  bscore/bstintrusiverbtree.h:436
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt28(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[2]);
    const uintptr_t oldParentAndColor = node[5];
    const uintptr_t moved = pivot[3];
    pivot[3] = reinterpret_cast<uintptr_t>(node);
    node[5] = (node[5] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[2] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[5] = (child[5] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[3] == original) {
        parent[3] = replacement;
    } else {
        parent[2] = replacement;
    }
    pivot[5] = (pivot[5] & 1) | oldParent;
}

// @f4 0x1407aa4a0  bsresource/bsresourcestreamer.h:24
namespace ns_BSResource_StreamRequestGetStreamKey_BGSDistantObjectBlock {
// Hands out a value.  src: reasoned name
struct StreamBase {
    virtual void Unknown00();
    virtual void DoOpen();
    virtual void DoClose();
    virtual void* Get() = 0;  // vtable +0x18
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    StreamBase* part;

    void* BSResource_StreamRequestGetStreamKey_BGSDistantObjectBlock();
};

// The part's value, or null when there is no part.
void* Owner::BSResource_StreamRequestGetStreamKey_BGSDistantObjectBlock()
{
    return part ? part->Get() : 0;
}
}   // namespace ns_BSResource_StreamRequestGetStreamKey_BGSDistantObjectBlock

// @f4 0x1407aa4c0  VC/type_traits:1790
// Returns the object it was given.
void* std_move_BGSDistantObjectBlock(void* self)
{
    return self;
}

// @f4 0x1407aa4d0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BGSDistantObjectBlock {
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

void* BSTObjectArena_ctor_BGSDistantObjectBlock(void* apArg1)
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
}   // namespace ns_BSTObjectArena_ctor_BGSDistantObjectBlock

// @f4 0x1407aa580  bsresource/bsresourceentry.h:140
namespace ns_BSResource_Entry_ctor_BGSDistantObjectBlock {
void BSResource_EntryBase_ctor_BSResourceEntryDB(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor_BGSDistantObjectBlock(void* apArg1)
{
    BSResource_EntryBase_ctor_BSResourceEntryDB(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace ns_BSResource_Entry_ctor_BGSDistantObjectBlock

// @f4 0x1407aa5e0  bsresource/BSResourceEntryDB.h:1385
namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_ctor {
extern "C" void __fastcall BSResource_IEntryDB_ctor(void* p);
extern "C" void __fastcall BSResource_EntryDBBase_ctor_BGSBtoDB(void* p);
extern "C" uint8_t BSResource_EntryDB_BGSBtoDB_DBTraits_vftable[];

struct Derived;
extern "C" Derived* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;

struct Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    Base0() { BSResource_IEntryDB_ctor(this); }
};

struct Base1 {
    uint8_t pad[0x15280];
    Base1() { BSResource_EntryDBBase_ctor_BGSBtoDB(this); }
};

struct Base2 {
    uint64_t val;
};

struct Derived : public Base0, public Base1, public Base2 {
    // src: reasoned name
    Derived();
};

Derived::Derived() {
    Base2* b = (Base2*)((char*)this + 0x15380);
    BSTSingletonSDMBase_pinstanceS_BGSBtoDB = b ? (Derived*)((char*)b - 0x15380) : 0;
    vtbl = BSResource_EntryDB_BGSBtoDB_DBTraits_vftable;
}
}   // namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_ctor

// @f4 0x1407aa650  bsresource/BSResourceEntryDB.h:486
namespace ns_BSResource_EntryDBBase_ctor_BGSBtoDB {
// src: PC_PDB_2019 0x1407aa650
// BSResource::EntryDBBase<...BGSBtoDB...>::EntryDBBase(): builds the entry cache, the streamer and the release queue.

class BGSDistantObjectBlock;

// The cache lock: one volatile 4-byte word, zero when free (reasoned name).
class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock(volatile uint32_t init = 0) : lock(init) {}
    volatile uint32_t lock;
};

namespace BGSBtoDB {
struct DBTraits {
};
}

namespace BSResource {

struct DAP {
    static void* Allocate(uint32_t size);
};

struct EntryDBBaseUtil {
    EntryDBBaseUtil() : head(0), maxQueued(8), stopped(false) {}
    void* head;           // +0x00
    uint32_t maxQueued;   // +0x08
    bool stopped;         // +0x0c
};

template <class Traits> class EntryDB;

template <class DBT, class DB>
struct EntryDBTraits {
    struct CArgs {
    };
};

template <class T, class CArgs>
class Entry {
};

template <class EntryT, class DB>
class RHandleType {
};

template <class HandleT, uint32_t SIZE>
class Streamer {
public:
    Streamer();
    char storage[0x14500];
};

template <class T, class CArgs, class Allocator, uint32_t SIZE>
struct EntryCacheTraits {
};

template <class Traits>
class REntryCache;

template <class T, class CArgs, class Allocator, uint32_t SIZE>
class REntryCache<EntryCacheTraits<T, CArgs, Allocator, SIZE> > {
public:
    REntryCache() : table(static_cast<void**>(Allocator::Allocate(SIZE * sizeof(void*)))), capacity(SIZE), mask(0), count(0), loadFactor(16), used(0)
    {
        memset(table, 0, SIZE * sizeof(void*));
    }
    BSNonReentrantSpinLock lock;   // +0x00
    void** table;                  // +0x08
    uint32_t capacity;             // +0x10
    uint32_t mask;                 // +0x14
    uint32_t count;                // +0x18
    uint32_t loadFactor;           // +0x1c
    uint32_t used;                 // +0x20
};

template <class EntryT, uint32_t SIZE>
class EntryBucketQueue {
public:
    struct Bucket {
        Bucket() : count(0), head(0), tail(&head) {}
        uint32_t count;
        EntryT* head;
        EntryT** tail;
    };
    EntryBucketQueue() : current(0) {}
    Bucket buckets[SIZE];
    uint32_t current;
};

template <class Traits>
class EntryDBBase : public EntryDBBaseUtil, public BGSBtoDB::DBTraits {
public:
    typedef typename Traits::CArgs CArgs;
    typedef Entry<BGSDistantObjectBlock*, CArgs> EntryType;
protected:
    EntryDBBase();
public:
    __declspec(align(128)) REntryCache<EntryCacheTraits<BGSDistantObjectBlock*, CArgs, DAP, 64> > ECache;
    __declspec(align(128)) Streamer<RHandleType<EntryType, EntryDB<BGSBtoDB::DBTraits> >, 512> EStreamer;
    __declspec(align(128)) EntryBucketQueue<EntryType, 128> ReleaseQueue;
};

template <class Traits>
EntryDBBase<Traits>::EntryDBBase()
{
}

template class EntryDBBase<EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> > >;

}
}   // namespace ns_BSResource_EntryDBBase_ctor_BGSBtoDB

// @f4 0x1407aa770
void BSTLocklessQueue_ObjQueueBase_ctor_BGSDistantObjectBlock(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BGSDistantObjectBlock(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BGSDistantObjectBlock(apThis);
	return apThis;
}

// @f4 0x1407aa790  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BGSDistantObjectBlock {
struct Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BGSDistantObjectBlock(Ring* r, Entry* e);

struct LockFreeEntryMap {
    Entry entries[512];
    Ring ring1;
    Ring ring2;

    LockFreeEntryMap();
};

// Initializes the lock-free entry map and enqueues all 512 free entries.
// src: reasoned name
LockFreeEntryMap::LockFreeEntryMap() {
    for (int i = 0; i < 512; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add_BGSDistantObjectBlock(&ring2, &entries[i]);
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BGSDistantObjectBlock

// @f4 0x1407aa970  bscore/bstlocklessqueue.h:193
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x2000];
    uint32_t count2000;
    char unknown2004[0x7c];
    uint32_t count2080;
    char unknown2084[0x7c];
    uint32_t count2100;
    char unknown2104[0x7c];
    uint32_t count2180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_BGSDistantObjectBlock();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_BGSDistantObjectBlock()
{
    memset(data, 0, sizeof(data));
    count2000 = 0;
    count2100 = 0;
    count2080 = 0;
    count2180 = 0;
    return this;
}

// @f4 0x1407aa9b0  bsresource/bsresourceentrycache.h:341
namespace ns_BSResource_REntryCache_ctor_BGSDistantObjectBlock {
void* BSResource_DAP_Allocate(uint64_t size);

// src: reasoned name
struct CounterInit {
    volatile uint32_t value;
    CounterInit(uint32_t v) : value(v) {}
};
// A counter shared between threads.  src: reasoned name
struct Counter {
    volatile uint32_t value;
    Counter(const CounterInit& init) : value(init.value) {}
};
// A table of 0x40 eight-byte slots.  src: reasoned name
struct SlotTable {
    Counter counter;
    void** slots;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t count;
    uint32_t growBy;
    uint32_t unknown020;

    SlotTable();
};

SlotTable::SlotTable()
    : counter(CounterInit(0))
{
    slots = (void**)BSResource_DAP_Allocate(0x200);
    capacity = 0x40;
    unknown014 = 0;
    count = 0;
    growBy = 0x10;
    unknown020 = 0;
    memset(slots, 0, 0x200);
}
}   // namespace ns_BSResource_REntryCache_ctor_BGSDistantObjectBlock

// @f4 0x1407aaa50  bsresource/bsresourcestreamer.h:441
namespace ns_BSResource_Streamer_ctor_BGSDistantObjectBlock {
class BSFixedString {public: BSFixedString();const char* data;};
namespace BSResource {
template<class Traits> class EntryDB;
template<class Traits,class DB> struct EntryDBTraits {struct CArgs {typename Traits::ArgsType UserArgs;BSFixedString NameText;};};
template<class Data,class Args> class Entry;
template<class EntryType,class DB> class RHandleType {public: RHandleType():pEntry(0){} EntryType* pEntry;};
}
namespace BGSBtoDB {
struct DBTraits {
    struct ArgsType {
        ArgsType():pNode(0),iCellX(0),iCellY(0),pUnk10(0){}
        BGSTerrainNode* pNode;
        int iCellX,iCellY;
        void* pUnk10;
        BSResource::RHandleType<void,void> hUnk18,hUnk20;
    };
};
}
class LockFreeEntryMap {public: LockFreeEntryMap();unsigned char queueState[0xc400];};
class BSNonReentrantSpinLock {public: BSNonReentrantSpinLock():uiLock(0){} unsigned int uiLock;};
extern unsigned int BSResource_Streamer_deadbeef_BGSDistantObjectBlock;
namespace BSResource {
template<class Handle,int Capacity> struct StreamerTraits {
    struct __declspec(align(64)) StreamRequest {
        StreamRequest():KeyHigh(~0ULL),KeyLow(~0ULL),pLeft(0),pRight(0),ppRoot(0),ParentAndFlags(0),ppTable(0),pEntry(0){}
        uint64_t KeyHigh,KeyLow;
        StreamRequest* pLeft;StreamRequest* pRight;StreamRequest** ppRoot;
        uint64_t ParentAndFlags;
        StreamRequest** ppTable;
        void* pEntry;
    };
};
template<class T> class BSTAtomicValue {public: BSTAtomicValue(T a_value = 0):value(a_value){} T value;};
template<class Handle,int Capacity> class Streamer {
public:
    typedef typename StreamerTraits<Handle,Capacity>::StreamRequest StreamRequest;
    typedef EntryDBTraits<BGSBtoDB::DBTraits,EntryDB<BGSBtoDB::DBTraits> >::CArgs Args;
    Streamer();
    StreamRequest* pTableA[1024];
    LockFreeEntryMap Queue;
    Args CArgsA[Capacity];
    BSNonReentrantSpinLock SchedProtect;
    StreamRequest RescheduleSearchRequest;
    BSTAtomicValue<unsigned int> IDGen;
    StreamRequest* pRoot;StreamRequest* pLowest;StreamRequest* pTombstone;
    unsigned int TableActive;
};
// src: PC_PDB_2019 0x1407aaa50
template<> Streamer<RHandleType<Entry<BGSDistantObjectBlock*,EntryDBTraits<BGSBtoDB::DBTraits,EntryDB<BGSBtoDB::DBTraits> >::CArgs>,EntryDB<BGSBtoDB::DBTraits> >,512>::Streamer() {
    pRoot=0;
    pTombstone=reinterpret_cast<StreamRequest*>(&BSResource_Streamer_deadbeef_BGSDistantObjectBlock);
    pLowest=0;
    TableActive=0;
    RescheduleSearchRequest.KeyHigh=0;
    RescheduleSearchRequest.KeyLow=0;
    memset(pTableA,0,sizeof(pTableA));
}
}
}   // namespace ns_BSResource_Streamer_ctor_BGSDistantObjectBlock

// @f4 0x1407aab60  bsresource/BSResourceEntryDB.h:436
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSBtoDB_ArgsType {
extern "C" void BSFixedString_ctor_2(void* self);

struct Cls {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    void* unk20;
    uint8_t unk28[0x10];
};

extern "C" Cls* BSResource_EntryDBTraits_CArgs_ctor_BGSBtoDB_ArgsType(Cls* self, void* aNameText, Cls* arUserArgs)
{
    self->unk00 = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(arUserArgs) + 0x00);
    self->unk08 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arUserArgs) + 0x08);
    self->unk0c = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arUserArgs) + 0x0c);
    uint64_t zero = 0;
    void* p10 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arUserArgs) + 0x10);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(arUserArgs) + 0x10) = zero;
    self->unk10 = p10;
    void* p18 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arUserArgs) + 0x18);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(arUserArgs) + 0x18) = zero;
    self->unk18 = p18;
    void* p20 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arUserArgs) + 0x20);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(arUserArgs) + 0x20) = zero;
    self->unk20 = p20;
    BSFixedString_ctor_2(&self->unk28);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSBtoDB_ArgsType

// @f4 0x1407aabc0  bsresource/BSResourceEntryDB.h:440
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSBtoDB_BGSDistantObjectBlock {
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t BSResource_EntryDBTraits_CArgs_ctor_BGSBtoDB_BGSDistantObjectBlock(uint64_t self, uint64_t arRhs)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arRhs);
    *reinterpret_cast<uint64_t*>(self) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>((arRhs + 0x28) - 0x20);
    *reinterpret_cast<uint32_t*>(self + 0x8) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>((arRhs + 0x28) - 0x1c);
    *reinterpret_cast<uint32_t*>(self + 0xc) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>((arRhs + 0x28) - 0x18);
    *reinterpret_cast<uint64_t*>((arRhs + 0x28) - 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x10) = value7;
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>((arRhs + 0x28) - 0x10);
    *reinterpret_cast<uint64_t*>((arRhs + 0x28) - 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x18) = value10;
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>((arRhs + 0x28) - 0x8);
    *reinterpret_cast<uint64_t*>((arRhs + 0x28) - 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x20) = value13;
    BSFixedString_ctor_2(self + 0x28, (arRhs + 0x28));
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSBtoDB_BGSDistantObjectBlock

// @f4 0x1407aac20  bsresource/BSResourceEntryDB.h:432
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSBtoDB_BGSDistantObjectBlock_2 {
// src: reasoned name - a reference-counted pointer to a process-wide object.
// The callee stores the object (after taking a reference) into the slot it is given.
struct RefCountedPointer;

RefCountedPointer* BSFixedString_ctor(RefCountedPointer** destination);

// src: reasoned name - a record whose first five pointer-sized fields are cleared
// and whose trailing field holds a reference-counted pointer.
struct RefCountedRecord {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    RefCountedPointer* pointer;
};

RefCountedRecord* BSResource_EntryDBTraits_CArgs_ctor_BGSBtoDB_BGSDistantObjectBlock_2(RefCountedRecord* self)
{
    self->field_00 = nullptr;
    self->field_08 = nullptr;
    self->field_10 = nullptr;
    self->field_18 = nullptr;
    self->field_20 = nullptr;
    BSFixedString_ctor(&self->pointer);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSBtoDB_BGSDistantObjectBlock_2

// @f4 0x1407aad40  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BGSDistantObjectBlock {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor_BGSDistantObjectBlock(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_dtor_BGSDistantObjectBlock

// @f4 0x1407aaea0  bsresource/BSResourceEntryDB.h:1388
namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_dtor {
struct Object;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0xf8];
    unsigned char m100;
};

struct Object3
{
    uint8_t pad0[0x80];
    unsigned char m80;
    uint8_t pad81[0x7];
    void* m88;
    uint8_t pad90[0x14470];
    unsigned char m14500;
    uint8_t pad14501[0xff];
    unsigned char m14600;
};

struct Object4
{
    uint8_t pad0[0x28];
    void* m28;
};

extern __int64 BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
extern unsigned char BSResource_EntryDB_BGSBtoDB_DBTraits_vftable[];
void BSResource_EntryBucketQueue_Process_lambda_102c47dd(void*, void*);
void BGSBtoDB_DBTraits_ArgsType_dtor(Object4*);
void BSResource_REntryCache_Clear_BGSDistantObjectBlock(void*);
void BSResource_EntryDBBase_EmptyLoadQueue_BGSBtoDB(void*);
void BSFixedString_dtor(void*);
void BSResource_IEntryDB_dtor(Object*);
void BSResource_DAP_Deallocate(void*);

void BSResource_EntryDB_BGSBtoDB_DBTraits_dtor(Object* apArg1)
{
    apArg1->m0 = BSResource_EntryDB_BGSBtoDB_DBTraits_vftable;
    Object3* sub2 = (Object3*)&apArg1->m100;
    BSResource_EntryDBBase_EmptyLoadQueue_BGSBtoDB(sub2);
    __int64 cur;
    {
        void* tmp;
        tmp = sub2;
        cur = 0x80;
        do
        {
            BSResource_EntryBucketQueue_Process_lambda_102c47dd(&sub2->m14600, &tmp);
            cur = cur - 1;
        } while ((cur) != 0);
    }
    BSTSingletonSDMBase_pinstanceS_BGSBtoDB = cur;
    Object4* cur2 = (Object4*)&sub2->m14500;
    int cur3 = 0x1ff;
    do
    {
        cur2--;
        BSFixedString_dtor(&cur2->m28);
        BGSBtoDB_DBTraits_ArgsType_dtor(cur2);
        cur3 = cur3 - 1;
    } while ((cur3) >= 0);
    BSResource_REntryCache_Clear_BGSDistantObjectBlock(&sub2->m80);
    BSResource_DAP_Deallocate(sub2->m88);
    BSResource_IEntryDB_dtor(apArg1);
}
}   // namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_dtor

// @f4 0x1407aaf60  bsresource/BSResourceEntryDB.h:488
namespace ns_BSResource_EntryDBBase_dtor_BGSBtoDB {
struct NameHolder
{
    void* data;
};

void BSFixedString_dtor(NameHolder* name);

struct Slot;
void BGSBtoDB_DBTraits_ArgsType_dtor(Slot* slot);

// One 0x30-byte slot of the table: its name at 0x28 is released before the slot itself.
struct Slot
{
    ~Slot()
    {
        BSFixedString_dtor(&name);
        BGSBtoDB_DBTraits_ArgsType_dtor(this);
    }

    uint8_t data[0x28];
    NameHolder name;  // 0x28
};

// The fixed table of 512 slots.
struct SlotTable
{
    Slot slots[512];
};

struct Lookup
{
    void* data;
};

void BSResource_REntryCache_Clear_BGSDistantObjectBlock(Lookup* lookup);
void BSResource_DAP_Deallocate(void* memory);

struct SlotOwner
{
    void BSResource_EntryDBBase_dtor_BGSBtoDB();

    uint8_t unk00[0x80];
    Lookup lookup;      // 0x80
    void* buffer;       // 0x88
    uint8_t unk90[0xe500 - 0x90];
    SlotTable table;    // 0xe500
};

// Tears down the slot table, the lookup, and releases the buffer.
void SlotOwner::BSResource_EntryDBBase_dtor_BGSBtoDB()
{
    Slot* slot = table.slots + 512;
    for (int i = 511; i >= 0; --i)
    {
        --slot;
        slot->~Slot();
    }
    BSResource_REntryCache_Clear_BGSDistantObjectBlock(&lookup);
    BSResource_DAP_Deallocate(buffer);
}
}   // namespace ns_BSResource_EntryDBBase_dtor_BGSBtoDB

// @f4 0x1407ab010  bsresource/bsresourceentrycache.h:346
namespace ns_BSResource_REntryCache_dtor_BGSDistantObjectBlock {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear_BGSDistantObjectBlock(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor_BGSDistantObjectBlock(NiAVObject* object)
{
    BSResource_REntryCache_Clear_BGSDistantObjectBlock(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace ns_BSResource_REntryCache_dtor_BGSDistantObjectBlock

// @f4 0x1407ab030  bsresource/BSResourceEntryDB.h:351
namespace ns_BSResource_RHandleType_dtor_BGSDistantObjectBlock {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BGSDistantObjectBlock(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BGSDistantObjectBlock(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[10464];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;

struct RHandle {
    EntryNode* pEntry;
    ~RHandle();
};

// src: PC_PDB_2019 0x1407ab030
RHandle::~RHandle() {
    EntryNode* entry = pEntry;
    if (entry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_dtor_BGSDistantObjectBlock

// @f4 0x1407ab090  bsresource/bsresourcestreamer.h:449
namespace ns_BSResource_Streamer_dtor_BGSDistantObjectBlock {
// The engine's immutable string.  src: modding community
class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

// One cached entry: three released pointers and a name.  src: reasoned name
struct CacheEntry {
    char pad00[0x10];
    void* first;          // +0x10
    void* second;         // +0x18
    void* third;          // +0x20
    BSFixedString name;   // +0x28
};

// The owner of the entry cache.  src: reasoned name
struct CacheOwner {
    char pad00[0xe400];
    CacheEntry entries[0x200];   // +0xe400
};

extern "C" void BGSBtoDB_DBTraits_ArgsType_dtor(CacheEntry* entry);

// Releases the cached entries, newest first.
void BSResource_Streamer_dtor_BGSDistantObjectBlock(CacheOwner* self)
{
    CacheEntry* entry = self->entries + 0x200;
    int32_t index = 0x1ff;
    do {
        --entry;
        entry->name.~BSFixedString();
        BGSBtoDB_DBTraits_ArgsType_dtor(entry);
    } while (--index >= 0);
}
}   // namespace ns_BSResource_Streamer_dtor_BGSDistantObjectBlock

// @f4 0x1407ab1c0  bsresource/BSResourceEntryDB.h:442
namespace ns_BSResource_EntryDBTraits_CArgs_dtor_BGSBtoDB {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);
void BGSBtoDB_DBTraits_ArgsType_dtor(Object* obj);

void BSResource_EntryDBTraits_CArgs_dtor_BGSBtoDB(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    BGSBtoDB_DBTraits_ArgsType_dtor(obj);
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_dtor_BGSBtoDB

// @f4 0x1407ab230  bsresource/BSResourceEntryDB.h:353
namespace ns_BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock {
// src: PC_PDB_2019 0x1407ab230

class BGSDistantObjectBlock;
namespace BGSBtoDB { struct DBTraits {}; }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<BGSDistantObjectBlock*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[5216];
    EntryBucketQueue<EntryType, 128> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BGSBtoDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;

namespace BSResource {

template <>
RHandleType<
    Entry<BGSDistantObjectBlock*, EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> >::CArgs>,
    EntryDB<BGSBtoDB::DBTraits>
>& RHandleType<
    Entry<BGSDistantObjectBlock*, EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> >::CArgs>,
    EntryDB<BGSBtoDB::DBTraits>
>::operator=(Entry<BGSDistantObjectBlock*, EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<BGSDistantObjectBlock*, EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BGSBtoDB::DBTraits>* db = BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace ns_BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock

// @f4 0x1407ab2b0  bsresource/BSResourceEntryDB.h:363
namespace ns_BSResource_RHandleType_operator_assign_NiPointer_BGSDistantObjectBlock {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSTextureDB;

extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);               // ReleaseEntryAction
extern void BSResource_EntryQueue_Push_NiTexture(void* bucket, void* entry); // EntryQueue::Push

// A handle holds one pointer to its resource entry.
struct TextureHandle {
    void* pEntry;
};

// A 24-byte release-queue bucket.
struct ReleaseBucket {
    char data[24];
};

// The texture entry database singleton.  // src: PDB 1.10.155
struct EntryDbSingleton {
    char pad[0x22700];
    ReleaseBucket buckets[64];
    volatile unsigned int uiStep;
};

// BSResource::RHandleType<...>::operator=  // src: PDB 1.10.155
TextureHandle* BSResource_RHandleType_operator_assign_NiPointer_BGSDistantObjectBlock(TextureHandle* self, TextureHandle* arRhs)
{
    void* pEntry = arRhs->pEntry;
    void* oldEntry = self->pEntry;
    if (pEntry != oldEntry)
    {
        arRhs->pEntry = nullptr;
        self->pEntry = pEntry;
        if (oldEntry != nullptr)
        {
            EntryDbSingleton* db = (EntryDbSingleton*)BSTSingletonSDMBase_pinstanceS_BSTextureDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(oldEntry))
            {
                unsigned int uiIndex = db->uiStep + 63;
                uiIndex &= 0x3F;
                ReleaseBucket* bucket = &db->buckets[uiIndex];
                BSResource_EntryQueue_Push_NiTexture(bucket, oldEntry);
            }
        }
    }
    return self;
}
}   // namespace ns_BSResource_RHandleType_operator_assign_NiPointer_BGSDistantObjectBlock

// @f4 0x1407ab340  bsresource/BSResourceEntryDB.h:444
namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BGSBtoDB {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x8];
};

struct Member18_Arg1
{
	char data[0x8];
};

struct Member20_Arg1
{
	char data[0x8];
};

struct Member28_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	Member10_Arg1 k10;
	Member18_Arg1 k18;
	Member20_Arg1 k20;
	Member28_Arg1 k28;
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	Member10_Object k10;
	Member18_Object k18;
	Member20_Object k20;
	Member28_Object k28;
};

void BSResource_RHandleType_operator_assign_NiPointer_BGSDistantObjectBlock(void*, void*);
void BSFixedString_operator_assign(void*, void*);

Object* BSResource_EntryDBTraits_CArgs_operator_assign_BGSBtoDB(Object* apThis, Arg1* arRhs)
{
	apThis->u0 = arRhs->u0;
	apThis->u8 = arRhs->u8;
	apThis->uc = arRhs->uc;
	BSResource_RHandleType_operator_assign_NiPointer_BGSDistantObjectBlock(&apThis->k10, &arRhs->k10);
	BSResource_RHandleType_operator_assign_NiPointer_BGSDistantObjectBlock(&apThis->k18, &arRhs->k18);
	BSResource_RHandleType_operator_assign_NiPointer_BGSDistantObjectBlock(&apThis->k20, &arRhs->k20);
	BSFixedString_operator_assign(&apThis->k28, &arRhs->k28);
	return apThis;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BGSBtoDB

// @f4 0x1407ab530  shared/distantterrain/BGSDistantObjectBlock.cpp:182
namespace ns_BGSBtoDB_DisableBlockVisibilityFunctor_operator_call {
class BSSubIndexTriShape;

struct Node
{
    char pad000[0x128];
    BSSubIndexTriShape** children;     // 0x128
    char pad130[4];
    uint16_t count;                 // 0x134
};

class BSSubIndexTriShape
{
public:
    virtual void V00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void V03();
    virtual Node* GetNode();                  // 0x20
    virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual BSSubIndexTriShape* Next();                    // 0x68
    virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary();
    virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void UpdateControllers(); virtual void PerformOp(); virtual void AttachProperty(); virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag(); virtual void SetAppCulled(); virtual void GetObjectByName(); virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass(); virtual void UpdateSelectedDownwardPass(); virtual void UpdateRigidDownwardPass(); virtual void UpdateWorldBound();
    virtual void UpdateWorldData(); virtual void UpdateTransformAndBounds(); virtual void UpdateTransforms(); virtual void PreAttachUpdate();
    virtual void PostAttachUpdate(); virtual void OnVisible(); virtual void UpdatePropertyControllers();
    virtual BSSubIndexTriShape* Resolve();                 // 0x1d8

    char pad08[0x3d - 8];
    uint8_t flag;                   // 0x3d
};

struct Holder
{
    char pad00[8];
    Node* node;           // 0x08
};

struct Owner
{
    char pad00[0x20];
    Holder* holder;       // 0x20
};

int BGSBtoDB_DisableBlockVisibilityFunctor_operator_call(void* a, void* b, Owner** aHandle)
{
    for (uint32_t i = 0; i < (*aHandle)->holder->node->count; ++i)
    {
        Holder* holder = (*aHandle)->holder;
        BSSubIndexTriShape* w = i < holder->node->count ? holder->node->children[i]->GetNode()->children[0]->Next() : 0;
        BSSubIndexTriShape* v = w->Next();
        if (v)
            v->Resolve()->flag = 0;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSBtoDB_DisableBlockVisibilityFunctor_operator_call

// @f4 0x1407ab5f0  shared/distantterrain/BGSDistantObjectBlock.cpp:204
namespace ns_BGSBtoDB_EnableBlockVisibilityFunctor_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct NiObject;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct BSSubIndexTriShape;
struct Object11;

struct Object
{
    Object2* m0;
};

struct Object2
{
    uint8_t pad0[0x20];
    Object3* m20;
};

struct Object3
{
    uint8_t pad0[0x8];
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x128];
    void* m128;
    uint8_t pad130[0x4];
    uint16_t m134;
};

struct NiObject
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual Object6* vf4(Object3*, void*);
};

struct Object6
{
    uint8_t pad0[0x128];
    Object7* m128;
};

struct Object7
{
    Object8* m0;
};

struct Object8
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual Object9* IsSubIndexTriShape();
};

struct Object9
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
};

struct BSSubIndexTriShape
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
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
    virtual void UpdatePropertyControllers();
    virtual Object11* GetSegmentData();
};

struct Object11
{
    uint8_t pad0[0x3d];
    uint8_t m3d;
};

unsigned int BGSBtoDB_EnableBlockVisibilityFunctor_operator_call(void* apArg1, void* apArg2, Object* aHandle)
{
    uint32_t cur = 0;
    if (0 < aHandle->m0->m20->m8->m134)
    {
        Object3* cur2 = aHandle->m0->m20;
        do
        {
            Object9* value9;
            if (cur < cur2->m8->m134)
            {
                NiObject* sub = (NiObject*)(((void**)cur2->m8->m128)[cur]);
                Object6* result = sub->vf4(cur2, cur2->m8);
                value9 = result->m128->m0->IsSubIndexTriShape();
            }
            else
            {
                value9 = 0;
            }
            BSSubIndexTriShape* result3 = value9->IsSubIndexTriShape();
            if (result3 != 0)
            {
                Object11* result4 = result3->GetSegmentData();
                result4->m3d = 1;
            }
            ++cur;
            cur2 = aHandle->m0->m20;
        } while (cur < cur2->m8->m134);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSBtoDB_EnableBlockVisibilityFunctor_operator_call

// @f4 0x1407ab6b0  shared/distantterrain/BGSDistantObjectBlock.cpp:716
namespace ns_BGSBtoDB_OutputModelInfoFunctor_operator_call {
struct NodeObj {
    virtual ~NodeObj() {}
    virtual void DeleteThis() {}
    uint32_t refCount;      // +8
    uint32_t pad0c;
    uint8_t nameData[0x5c]; // +0x10
    float weight;           // +0x6c
};

struct NodeSlot {
    uint8_t pad[8];
    NodeObj* node;
};

struct SlotOwner {
    uint8_t pad[0x20];
    NodeSlot* slot;
};

struct Reporter {
    void* sink;             // +0
    char text[0x184];       // +8
    uint32_t limit;         // +0x18c
};

extern "C" const char str_4u_s_02f[];
extern "C" const char str_unnamed_node[];
extern const char* BSFixedString_QString(void* nameData);
extern void NiBinaryStream_PutS(void* sink, void* text);
extern int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);

int BGSBtoDB_OutputModelInfoFunctor_operator_call(Reporter* self, void* unused, SlotOwner** aHandle)
{
    NodeObj* node = (*aHandle)->slot->node;
    if (node) _InterlockedIncrement((long*)&node->refCount);
    if (node->refCount > self->limit) {
        const char* name = BSFixedString_QString(node->nameData);
        FormatTextBuffer(self->text, 0x184, str_4u_s_02f, node->refCount, name ? name : str_unnamed_node, (double)node->weight);
        if (self->sink) NiBinaryStream_PutS(self->sink, self->text);
    }
    uint32_t n = _InterlockedDecrement((long*)&node->refCount);
    if (n == 0) node->DeleteThis();
    return BSContainer::Continue;
}
}   // namespace ns_BGSBtoDB_OutputModelInfoFunctor_operator_call

// @f4 0x1407ab770  shared/distantterrain/BGSDistantObjectBlock.cpp:143
namespace ns_BGSBtoDB_UpdateMultiBoundVisibilityFunctor_operator_call {
struct GeometryData {
    uint8_t unk00[0x10];
    uint32_t flags;
};
struct GeometryRuntime {
    uint8_t unk00[0x18];
    GeometryData* data;
};

class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual Geometry* GetAsGeometry();
};

struct GeometryObject {
    uint8_t unk000[0x140];
    GeometryRuntime* runtime;
};

struct ChildNode {
    uint8_t unk000[0x128];
    NiAVObject** children;
    uint8_t unk130[4];
    uint16_t childCount;
};

struct ModelEntry {
    void* model;
    ChildNode* node;
};

struct ModelRef {
    uint8_t unk00[0x20];
    ModelEntry* entry;
};

struct Renderer;
extern Renderer* BSShaderManager_St;
bool BGSTerrainNode_CheckNodeIntersectsViewFrustum2D(void* model);
void ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundNode(Renderer* renderer, Geometry* geometry, void* params, void* context);

struct ModelVisitor {
    uint32_t BGSBtoDB_UpdateMultiBoundVisibilityFunctor_operator_call(void* unused, ModelRef** ref);

    void* context;
    uint8_t params[8];
};

// Resets and submits every geometry child of the referenced model.
uint32_t ModelVisitor::BGSBtoDB_UpdateMultiBoundVisibilityFunctor_operator_call(void* unused, ModelRef** aHandle) {
    ModelEntry* entry = (*aHandle)->entry;
    if (entry) {
        ChildNode* node = entry->node;
        if (BGSTerrainNode_CheckNodeIntersectsViewFrustum2D(entry->model) && node) {
            for (uint32_t i = 0; i < node->childCount; ++i) {
                Geometry* geometry = node->children[i]->GetAsGeometry();
                if (geometry) {
                    reinterpret_cast<GeometryObject*>(geometry)->runtime->data->flags = 0;
                    ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundNode(BSShaderManager_St, geometry, params, context);
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSBtoDB_UpdateMultiBoundVisibilityFunctor_operator_call

// @f4 0x1407ab850
namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_scalar_deleting_dtor {
struct MemoryManager;
struct BtoResourceDatabase;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSResource_EntryDB_BGSBtoDB_DBTraits_dtor(BtoResourceDatabase* function);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct BtoResourceDatabase
{
    BtoResourceDatabase* BSResource_EntryDB_BGSBtoDB_DBTraits_scalar_deleting_dtor(uint32_t deleteFlags);
};

BtoResourceDatabase* BtoResourceDatabase::BSResource_EntryDB_BGSBtoDB_DBTraits_scalar_deleting_dtor(uint32_t deleteFlags)
{
    BSResource_EntryDB_BGSBtoDB_DBTraits_dtor(this);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_scalar_deleting_dtor

// @f4 0x1407ab8b0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSDistantObjectBlock_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSDistantObjectBlock_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSDistantObjectBlock_dtor(apArg1, apArg2);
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

// @f4 0x1407ab910
namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSBtoDB {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFixedString_dtor(void* ptr);
void BGSBtoDB_DBTraits_ArgsType_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSBtoDB(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 40);
    BGSBtoDB_DBTraits_ArgsType_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSBtoDB

// @f4 0x1407ab9b0  bsresource/bsresourcestreamer.h:365
namespace ns_BSResource_Streamer_AcquireEntry_BGSDistantObjectBlock {
struct HandlePointer {
    void* object;
    HandlePointer& BSResource_RHandleType_operator_assign_NiPointer_BGSDistantObjectBlock(HandlePointer& other);
};

struct BSFixedString {
    const char* data;
    BSFixedString& BSFixedString_operator_assign(const BSFixedString& other);
};

struct PoolEntry {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
    HandlePointer unk10;
    HandlePointer unk18;
    HandlePointer unk20;
    BSFixedString unk28;
};

struct PoolNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    PoolNode* next;
};

struct Pool {
    PoolNode* Nodes() { return reinterpret_cast<PoolNode*>(reinterpret_cast<uint8_t*>(this) + 0x2000); }
    PoolEntry* Entries() { return reinterpret_cast<PoolEntry*>(reinterpret_cast<uint8_t*>(this) + 0xE400); }
    PoolNode* BSResource_Streamer_AcquireEntry_BGSDistantObjectBlock(PoolNode* node, PoolEntry& out);
};

PoolNode* Pool::BSResource_Streamer_AcquireEntry_BGSDistantObjectBlock(PoolNode* apReq, PoolEntry& arArgs)
{
    PoolNode* next = apReq->next;
    uint32_t index = static_cast<uint32_t>(apReq - Nodes());
    PoolEntry& entry = Entries()[index];
    arArgs.unk00 = entry.unk00;
    arArgs.unk08 = entry.unk08;
    arArgs.unk0C = entry.unk0C;
    arArgs.unk10.BSResource_RHandleType_operator_assign_NiPointer_BGSDistantObjectBlock(entry.unk10);
    arArgs.unk18.BSResource_RHandleType_operator_assign_NiPointer_BGSDistantObjectBlock(entry.unk18);
    arArgs.unk20.BSResource_RHandleType_operator_assign_NiPointer_BGSDistantObjectBlock(entry.unk20);
    arArgs.unk28.BSFixedString_operator_assign(entry.unk28);
    apReq->next = 0;
    return next;
}
}   // namespace ns_BSResource_Streamer_AcquireEntry_BGSDistantObjectBlock

// @f4 0x1407aba60  bsresource/bsresourceentrycache.h:562
namespace ns_BSResource_REntryCache_AcquireIfExist_BGSDistantObjectBlock {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl_BGSDistantObjectBlock(Lock* self, void* arg);
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock(void* arg);
};

void Lock::WithReadLock(void* arID) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl_BGSDistantObjectBlock(this, arID);
    _InterlockedDecrement(&lock.v);
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExist_BGSDistantObjectBlock

// @f4 0x1407abb10  bsresource/bsresourceentrycache.h:296
namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BGSDistantObjectBlock {
struct ID
{
    uint32_t uiFile;    // 00
    uint32_t uiExt;    // 04
    uint32_t uiDir; // 08

    uint64_t Wide() const { return ((uint64_t)uiExt << 32) | uiFile; }
    bool operator==(const ID& a_rhs) const { return (Wide() == a_rhs.Wide()) & (uiDir == a_rhs.uiDir); }
};

struct Entry
{
    ID key;                // 00
    volatile long refCount; // 0C
};

extern Entry BSResource_REntryCache_deadbeef_BGSDistantObjectBlock;

Entry** BSResource_REntryCache_Search_BGSDistantObjectBlock(void* a_map, const ID* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl_BGSDistantObjectBlock(void* a_map, const ID* arID)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search_BGSDistantObjectBlock(a_map, arID, &BSResource_REntryCache_deadbeef_BGSDistantObjectBlock);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &BSResource_REntryCache_deadbeef_BGSDistantObjectBlock && entry->key == *arID) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BGSDistantObjectBlock

// @f4 0x1407abb90  bsresource/bsresourceentrycache.h:92
namespace ns_BSResource_REntryCache_AcquireReadCtrl_BGSDistantObjectBlock {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

void BSResource_REntryCache_AcquireReadCtrl_BGSDistantObjectBlock(Ctrl* apCtrl, BSSafeSleep& arSleeper)
{
	long iExpected = apCtrl->iValue & 0x7fffffff;
	long iOld;
	while ((iOld = apCtrl->CompareExchange(iExpected, iExpected + 1)) != iExpected)
	{
		if (iOld < 0)
		{
			arSleeper.Wait();
			iExpected = apCtrl->iValue;
		}
		else
			iExpected = iOld;
		iExpected &= 0x7fffffff;
	}
}
}   // namespace ns_BSResource_REntryCache_AcquireReadCtrl_BGSDistantObjectBlock

// @f4 0x1407abc20  bsresource/bsresourceentrycache.h:167
namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BGSDistantObjectBlock {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl_BGSDistantObjectBlock(Ctrl* apCtrl, BSSafeSleep& arSleeper)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleeper.Wait();
	_mm_mfence();
}
}   // namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BGSDistantObjectBlock

// @f4 0x1407abca0  bscore/BSTObjectArena.h:176
void** BSTObjectArena_Reserve_BGSDistantObjectBlock(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_BGSDistantObjectBlock(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve_BGSDistantObjectBlock(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}

// @f4 0x1407abcd0  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSDistantObjectBlock {
struct LockFreeQueue {
    void* items[0x400];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_BGSDistantObjectBlock(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_BGSDistantObjectBlock(void* apElement) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x3ff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x3ff] = apElement;
    long tail = writeTail;
    if (items[tail & 0x3ff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x3ff]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSDistantObjectBlock

// @f4 0x1407abdf0  bscore/BSTObjectArena.h:554
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x400;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin_BGSDistantObjectBlock(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}

// @f4 0x1407abe60  bsresource/BSResourceEntryDB.h:615
namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BGSBtoDB {
// The record whose member at +0x20 is handed on.
struct Recordabe60
{
	void* unk00;     // 00
	void* unk08;     // 08
	void* unk10;     // 10
	void* unk18;     // 18
	void* m_member;  // 20
};

// The first argument: a handle passed by value, with a destructor; this callback does not use it.
struct Contextabe60
{
	void* m_value;  // 00

	~Contextabe60() {}
};

void BGSBtoDB_DBTraits_Create(void* a_first, void* a_second, void* a_third, void** a_member);

// A callback: drops its first argument, hands the next three on with the address of the record's member at +0x20.
void BSResource_EntryDBBase_CallFactoryCreate_BGSBtoDB(Contextabe60 a_context, void* arspCurr, void* apNameText, void* arUserArgs, Recordabe60* apEntry)
{
	BGSBtoDB_DBTraits_Create(arspCurr, apNameText, arUserArgs, &apEntry->m_member);
}
}   // namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BGSBtoDB

// @f4 0x1407abea0  bsresource/BSResourceEntryDB.h:635
namespace ns_BSResource_EntryDBBase_CallWaitForEntry_BGSBtoDB {
void BSResource_EntryDBBaseUtil_WaitForEntry(void* a_target, bool a_flag, unsigned int a_value, Extra a_extra);

// A handler that forwards to BSResource_EntryDBBaseUtil_WaitForEntry; it keeps no state used here.
struct Handler
{
	void BSResource_EntryDBBase_CallWaitForEntry_BGSBtoDB(void* a_target, bool a_flag, unsigned int a_value, Extra a_extra);
};

// Forwards the target, flag, value and the by-value record to BSResource_EntryDBBaseUtil_WaitForEntry.
void Handler::BSResource_EntryDBBase_CallWaitForEntry_BGSBtoDB(void* apEntry, bool abFlush, unsigned int auiMaxPriority, Extra arEntryDB)
{
	BSResource_EntryDBBaseUtil_WaitForEntry(apEntry, abFlush, auiMaxPriority, arEntryDB);
}
}   // namespace ns_BSResource_EntryDBBase_CallWaitForEntry_BGSBtoDB

// @f4 0x1407abed0  bsresource/BSResourceEntryDB.h:1227
namespace ns_BSResource_EntryDBBase_CancelEntry_BGSBtoDB {
namespace BSResource
{
    struct EntryBase
    {
        char pad00[0x10];
    };

    class EntryDBBaseUtil
    {
    public:
        enum TryFailAction
        {
            TFA_NONE = 0,
            TFA_RELEASE = 1
        };

        static TryFailAction TryFailEntryAction(EntryBase* apEntry);

        char pad00[0x10];
    };

    template <class T, class CArgs>
    class Entry : public EntryBase
    {
    };

    template <class Traits>
    class EntryDB;

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class E>
    class EntryQueue
    {
    public:
        void Push(E* apEntry);

        E* pHead;
        E* pTail;
        uint32_t uiCount;
    };

    template <class E, int N>
    class EntryBucketQueue
    {
    public:
        void PushPrevious(E* apEntry)
        {
            uint32_t uiBucket = uiCurrentBucket + N - 1;
            uiBucket %= N;
            Buckets[uiBucket].Push(apEntry);
        }

        EntryQueue<E> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };
}

class BGSDistantObjectBlock;

struct BGSBtoDB
{
    struct DBTraits
    {
        char pad00[0x70];
    };
};

namespace BSResource
{
    template <class Traits>
    struct EntryDBBase;
}

namespace BSResource
{
    typedef EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> > BtoTraits;
    typedef Entry<BGSDistantObjectBlock*, BtoTraits::CArgs> BtoEntry;

    template <>
    struct EntryDBBase<BtoTraits> : public EntryDBBaseUtil, public BGSBtoDB::DBTraits
    {
        void CancelEntry(BtoEntry* apEntry);

        char pad80[0x14580];                            // 0x080 ECache, EStreamer
        EntryBucketQueue<BtoEntry, 128> ReleaseQueue;   // 0x14600
    };
}

// src: PC_PDB_2019 0x1407abed0
void BSResource::EntryDBBase<BSResource::BtoTraits>::CancelEntry(BtoEntry* apEntry)
{
    if (TryFailEntryAction(apEntry) == TFA_RELEASE)
        ReleaseQueue.PushPrevious(apEntry);
}
}   // namespace ns_BSResource_EntryDBBase_CancelEntry_BGSBtoDB

// @f4 0x1407abf20  bsresource/BSResourceEntryDB.h:1688
namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_CancelLoads {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue_BGSBtoDB(void*);

void BSResource_EntryDB_BGSBtoDB_DBTraits_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue_BGSBtoDB(&apArg1->m100);
}
}   // namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_CancelLoads

// @f4 0x1407abf30  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BGSDistantObjectBlock {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_BGSDistantObjectBlock(ObjectArena* arena, bool abFreeMemory)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, abFreeMemory);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, abFreeMemory);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (abFreeMemory) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BGSDistantObjectBlock

// @f4 0x1407ac080  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDistantObjectBlock {
// BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDistantObjectBlock: clears the object's 0x2000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDistantObjectBlock();

    uint64_t       table[0x400];  // 0
    Bucket buckets[4];    // 2000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDistantObjectBlock()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDistantObjectBlock

// @f4 0x1407ac0c0  bsresource/bsresourceentrycache.h:756
namespace ns_BSResource_REntryCache_Clear_BGSDistantObjectBlock {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void BSResource_REntryCache_Clear_BGSDistantObjectBlock(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace ns_BSResource_REntryCache_Clear_BGSDistantObjectBlock

// @f4 0x1407ac180  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BGSDistantObjectBlock {
// BSTObjectArena_ClearFront_BGSDistantObjectBlock: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotPool
{
    void BSTObjectArena_ClearFront_BGSDistantObjectBlock(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront_BGSDistantObjectBlock(bool abFreeMemory)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BGSDistantObjectBlock

// @f4 0x1407ac3b0  bsresource/bsresourceentrycache.h:770
namespace ns_BSResource_REntryCache_Create_BGSDistantObjectBlock {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* heap, int* state);
void* MemoryManager_Allocate(char* heap, size_t size, uint32_t alignment, bool flag);
void BSResource_EntryBase_ctor_BSResourceEntryDB(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* BSResource_REntryCache_Create_BGSDistantObjectBlock(void* owner, void* arID)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeapObject* object = static_cast<HeapObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(HeapObject), 0, false));
    if (object) {
        BSResource_EntryBase_ctor_BSResourceEntryDB(object, arID);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace ns_BSResource_REntryCache_Create_BGSDistantObjectBlock

// @f4 0x1407ac430  bsresource/BSResourceEntryDB.h:1624
namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_Demand {
extern "C" void* BSResource_ID_ctor_char_BSResourceID(void* p0);
extern "C" void* BSResource_EntryDBBase_Demand_BGSBtoDB_ID_BGSDistantObjectBlock(void* a0, void* a1, void* a2, void* a3, unsigned char a4, void* a5);

// src: reasoned name
// Forwards to the sub-object at offset 0x100, after a helper call
// resolves an extra operand; byte and stack arguments pass through.
void* forward_to_member(void* a0, void* apNameText, void* arResult, unsigned char abCreateIfNotExist, void* aArgs)
{
    void* resolved[2];
    return BSResource_EntryDBBase_Demand_BGSBtoDB_ID_BGSDistantObjectBlock(static_cast<char*>(a0) + 0x100, apNameText,
                 BSResource_ID_ctor_char_BSResourceID(&resolved[0]), arResult, abCreateIfNotExist, aArgs);
}
}   // namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_Demand

// @f4 0x1407ac4a0  bsresource/BSResourceEntryDB.h:914
namespace ns_BSResource_EntryDBBase_Demand_BGSBtoDB_ID_BGSDistantObjectBlock {
struct BSResource_EntryDBBase_Demand_BGSBtoDB_ID_BGSDistantObjectBlock_Owner
{
    char  pad00[0x80];
    void* table;
};

void* BSResource_REntryCache_Acquire_BGSDistantObjectBlock_BGSBtoDB(void* table, void* key, void* create);
void* BSResource_REntryCache_AcquireIfExist_BGSDistantObjectBlock(void* table, void* key);
void* BSResource_REntryCache_Acquire_lambda_0ae34b3f(void* table, void* key, void* args);
void  BSResource_REntryCache_NoOpFunctor_BGSDistantObjectBlock();
void  BSResource_SDirectory2_GetReader(void** name);
bool  BSResource_SDirectory2_Exists(void* name, void* key);
void  BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* name);
void  BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(void** slot, void* value);
int   BSResource_EntryDBBase_DemandEntry_BGSBtoDB(BSResource_EntryDBBase_Demand_BGSBtoDB_ID_BGSDistantObjectBlock_Owner* owner, void* context, void* entry, void** slot, void* extra, bool create);

// Finds (or creates) the entry for key, clears the slot if it already holds it,
// then hands the entry on to the next step.
int BSResource_EntryDBBase_Demand_BGSBtoDB_ID_BGSDistantObjectBlock(BSResource_EntryDBBase_Demand_BGSBtoDB_ID_BGSDistantObjectBlock_Owner* owner, void* apNameText, void* arNameID, void** arResult, bool abCreateIfNotExist, void* arUserArgs)
{
    void* entry;
    if (abCreateIfNotExist)
    {
        entry = BSResource_REntryCache_Acquire_BGSDistantObjectBlock_BGSBtoDB(&owner->table, arNameID, (void*)&BSResource_REntryCache_NoOpFunctor_BGSDistantObjectBlock);
    }
    else
    {
        entry = BSResource_REntryCache_AcquireIfExist_BGSDistantObjectBlock(&owner->table, arNameID);
        if (entry)
            goto found;
        void* name;
        BSResource_SDirectory2_GetReader(&name);
        if (BSResource_SDirectory2_Exists(name, arNameID))
        {
            void* args = &name;
            entry = BSResource_REntryCache_Acquire_lambda_0ae34b3f(&owner->table, arNameID, &args);
        }
        BSResource_SDirectory2_HandlePolicy_ReleaseReader(name);
    }
    if (!entry)
        return BSResource::EC_NOT_EXIST;
found:
    if (*arResult == entry)
        BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(arResult, 0);
    return BSResource_EntryDBBase_DemandEntry_BGSBtoDB(owner, apNameText, entry, arResult, arUserArgs, abCreateIfNotExist);
}
}   // namespace ns_BSResource_EntryDBBase_Demand_BGSBtoDB_ID_BGSDistantObjectBlock

// @f4 0x1407ac5b0  bsresource/BSResourceEntryDB.h:1099
namespace ns_BSResource_EntryDBBase_Demand_BGSBtoDB_char_BGSDistantObjectBlock {
struct TempBuffer {
    uint8_t data[0x10];
};

void* BSResource_ID_ctor_char_BSResourceID(TempBuffer* buffer);
void BSResource_EntryDBBase_Demand_BGSBtoDB_ID_BGSDistantObjectBlock(void* target, void* a, void* b, void* c, bool flag, void* extra);

void BSResource_EntryDBBase_Demand_BGSBtoDB_char_BGSDistantObjectBlock(void* target, void* apNameNext, void* arResult, bool abCreateIfNotExist, void* arUserArgs)
{
    TempBuffer buffer;
    BSResource_EntryDBBase_Demand_BGSBtoDB_ID_BGSDistantObjectBlock(target, apNameNext, BSResource_ID_ctor_char_BSResourceID(&buffer), arResult, abCreateIfNotExist, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Demand_BGSBtoDB_char_BGSDistantObjectBlock

// @f4 0x1407ac610  bsresource/BSResourceEntryDB.h:723
namespace ns_BSResource_EntryDBBase_DemandEntry_BGSBtoDB {
// Reference-counted object (count word at +0xc, release through slot 0).
struct Stream {
    virtual ~Stream();
    virtual void DoOpen();
    virtual void DoClose();
    virtual void DoGetKey();
    virtual void DoGetInfo();
    virtual void DoClone();
    virtual void DoRead();
    virtual void DoReadAt();
    virtual void DoWrite();
    virtual void DoSeek();
    virtual void DoSetEndOfStream();
    virtual void DoPrefetchAt();
    virtual void DoStartTaggedPrioritizedRead();
    virtual void DoWaitTags();
    virtual void DoPrefetchAll();
    virtual bool Matches(BSFixedString* name);

    uint32_t uiTotalSize;
    uint32_t uiFlags;
};

struct Context {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

int BSResource_EntryDBBaseUtil_DemandEntryAction(void* first, const char* name, Context* second, Stream** found, int* state, uint8_t flag);
int BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(void* owner, Context* second);
void BSFixedString_ctor(BSFixedString* text);
void BSFixedString_dtor(BSFixedString* text);
const char* BSFixedString_QString(BSFixedString* text);
void BGSBtoDB_DBTraits_Create(Stream** slot, const char* name, void* extra, void* target);
void BSResource_EntryDBBaseUtil_PostDemandEntryAction(Context* object);

int BSResource_EntryDBBase_DemandEntry_BGSBtoDB(void* first, const char* apNameText, Context* apEntry, void* arResult, void* arUserArgs, uint8_t abSearchIfNoStream)
{
    Stream* pcurr = nullptr;
    int eaction = 0;
    int result = BSResource_EntryDBBaseUtil_DemandEntryAction(first, apNameText, apEntry, &pcurr, &eaction, abSearchIfNoStream);
    BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(arResult, apEntry);
    if (eaction == 1) {
        BSFixedString streamName;
        BSFixedString_ctor(&streamName);
        if (apNameText == nullptr || *apNameText == 0) {
            if (pcurr->Matches(&streamName)) {
                apNameText = BSFixedString_QString(&streamName);
            }
        }
        BGSBtoDB_DBTraits_Create(&pcurr, apNameText, arUserArgs, &apEntry->field_20);
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(apEntry);
        BSFixedString_dtor(&streamName);
    }
    Stream* owned = pcurr;
    if (owned) {
        uint32_t current = owned->uiFlags;
        uint32_t seen;
        uint32_t desired;
        do {
            seen = current;
            desired = seen - 0x1000;
            current = static_cast<uint32_t>(_InterlockedCompareExchange(&owned->uiFlags, desired, seen));
        } while (current != seen);
        if ((desired & 0xfffff000) == 0) {
            delete owned;
        }
    }
    return result;
}
}   // namespace ns_BSResource_EntryDBBase_DemandEntry_BGSBtoDB

// @f4 0x1407ac730  bsresource/BSResourceEntryDB.h:1371
namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_DoLoadIfSameOrBetter {
extern "C" void BSResource_EntryDBBase_PopIfSameOrBetter_BGSBtoDB(char*, int, unsigned char);
void BSResource_EntryDB_BGSBtoDB_DBTraits_DoLoadIfSameOrBetter(char* self, int aPriority) { BSResource_EntryDBBase_PopIfSameOrBetter_BGSBtoDB(self + 0x100, aPriority, 1); }
}   // namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_DoLoadIfSameOrBetter

// @f4 0x1407ac740  bsresource/BSResourceEntryDB.h:1369
namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_DoMergeLoadsFromTo {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule_BGSDistantObjectBlock(void*);

void BSResource_EntryDB_BGSBtoDB_DBTraits_DoMergeLoadsFromTo(Object* apArg1)
{
    BSResource_Streamer_Reschedule_BGSDistantObjectBlock(&apArg1->m200);
}
}   // namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_DoMergeLoadsFromTo

// @f4 0x1407ac870  bsresource/BSResourceEntryDB.h:966
namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_BGSBtoDB {
extern "C" void BSResource_EntryBucketQueue_Process_lambda_102c47dd(void* arg1, void* arg2);

extern "C" void BSResource_EntryDBBase_FlushReleaseQueue_BGSBtoDB(void* self)
{
    void* ptr = self;
    BSResource_EntryBucketQueue_Process_lambda_102c47dd((uint8_t*)self + 0x14600, &ptr);
}
}   // namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_BGSBtoDB

// @f4 0x1407ac890  bsresource/BSResourceEntryDB.h:1700
namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_FlushReleases_bool {
extern "C" void BSResource_EntryBucketQueue_Process_lambda_102c47dd(void* target, void** pptr);

struct Inner {
    uint8_t arr[0x14600];
    uint64_t target;
};

struct Obj {
    uint8_t pad00[0x100];
    Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange(Obj* self, bool abFullQueue) {
    if (abFullQueue) {
        Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x80; ++i) {
            BSResource_EntryBucketQueue_Process_lambda_102c47dd(&p->target, &ptr);
        }
    } else {
        Inner* p = &self->inner;
        void* ptr = p->arr;
        BSResource_EntryBucketQueue_Process_lambda_102c47dd(&p->target, &ptr);
    }
}
}   // namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_FlushReleases_bool

// @f4 0x1407ac910  bsresource/BSResourceEntryDB.h:1691
namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_FlushReleases_BGSDistantObjectBlock {
// A visitor that carries one pointer.
struct Visitor {
    char* target;
};

void BSResource_EntryBucketQueue_Process_lambda_102c47dd(char* container, Visitor* visitor);

// BSResource_EntryDB_BGSBtoDB_DBTraits_FlushReleases: visits the container at offset 0x14700 with a visitor pointing at offset 0x100.  src: reasoned name (placeholder kept)
void BSResource_EntryDB_BGSBtoDB_DBTraits_FlushReleases(char* self)
{
    Visitor visitor;
    visitor.target = self + 0x100;
    BSResource_EntryBucketQueue_Process_lambda_102c47dd(visitor.target + 0x14600, &visitor);
}
}   // namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_FlushReleases_BGSDistantObjectBlock

// @f4 0x1407aca10  bsresource/BSResourceEntryDB.h:795
namespace ns_BSResource_EntryDBBase_GetEntry_BGSBtoDB {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* BSResource_REntryCache_Acquire_BGSDistantObjectBlock_BGSBtoDB(char* table, void* key, void (*callback)());
extern void BSResource_REntryCache_NoOpFunctor_BGSDistantObjectBlock();
extern void* BSResource_REntryCache_AcquireIfExist_BGSDistantObjectBlock(char* table, void* key);
extern void BSResource_SDirectory2_GetReader(Handle* handle);
extern bool BSResource_SDirectory2_Exists(void* value, void* key);
extern void* BSResource_REntryCache_Acquire_lambda_0ae34b3f(char* table, void* key, Handle** handle);
extern void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool BSResource_EntryDBBase_GetEntry_BGSBtoDB(Owner* owner, void* arNameID, void** output, bool abCreateIfNotExist)
{
    void* entry;
    if (abCreateIfNotExist) {
        entry = BSResource_REntryCache_Acquire_BGSDistantObjectBlock_BGSBtoDB(&owner->table, arNameID, BSResource_REntryCache_NoOpFunctor_BGSDistantObjectBlock);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist_BGSDistantObjectBlock(&owner->table, arNameID);
        if (!entry) {
            Handle handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle.value, arNameID)) {
                Handle* createStream = &handle;
                entry = BSResource_REntryCache_Acquire_lambda_0ae34b3f(&owner->table, arNameID, &createStream);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace ns_BSResource_EntryDBBase_GetEntry_BGSBtoDB

// @f4 0x1407acb60  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BGSBtoDB {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_BGSBtoDB;
Singleton* BSResource_EntryDB_BGSBtoDB_DBTraits_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BGSBtoDB()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSBtoDB)
        BSTSingletonSDMBase_pinstanceS_BGSBtoDB = BSResource_EntryDB_BGSBtoDB_DBTraits_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BGSBtoDB);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BGSBtoDB

// @f4 0x1407acb90  bscore/bstsingleton.h:101
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_BGSBtoDB;
Singleton* BSResource_EntryDB_BGSBtoDB_DBTraits_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BGSBtoDB()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSBtoDB)
        BSTSingletonSDMBase_pinstanceS_BGSBtoDB = BSResource_EntryDB_BGSBtoDB_DBTraits_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BGSBtoDB);
}

// @f4 0x1407acbc0  bscore/bstintrusiverbtree.h:94
namespace ns_BSTIntrusiveRBTree_Insert_BGSDistantObjectBlock {
class BGSDistantObjectBlock;
namespace BGSBtoDB { struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BGSDistantObjectBlock*,
            BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BGSBtoDB::DBTraits> >,
    512> Traits;

extern "C" const Traits::StreamRequest BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock;

template <>
inline Traits::StreamRequestKey Traits::RBTNodeAccess::GetKey(const Traits::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x1407acbc0
template <>
void BSTIntrusiveRBTree<
    Traits::StreamRequest,
    Traits::StreamRequestKey,
    Traits::RBTNodeAccess>::Insert(
    Traits::StreamRequest*& arpTreeRoot,
    Traits::StreamRequest* apInsertNode,
    Traits::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits::StreamRequest* pparent;
    Traits::StreamRequest* pcurrent = arpTreeRoot;
    const Traits::StreamRequestKey& insertKey = Traits::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits::StreamRequestKey& curKey = Traits::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits::StreamRequest* cur = apInsertNode;
        Traits::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits::StreamRequest* grandParent = Traits::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_BGSDistantObjectBlock

// @f4 0x1407acdd0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BGSBtoDB {
// BSResource::EntryDB<BGSBtoDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSBtoDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSBtoDB_DBTraits();
};

extern BSResource_EntryDBBGSBtoDB_DBTraits* BSTSingletonSDMBase_pinstanceS_BGSBtoDB_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BGSBtoDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBGSBtoDB_DBTraitsSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSBtoDB_DBTraitsSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSBtoDB_global) {
        BSTSingletonSDMBase_pinstanceS_BGSBtoDB_global->~BSResource_EntryDBBGSBtoDB_DBTraits();
        BSTSingletonSDMBase_pinstanceS_BGSBtoDB_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BGSBtoDB

// @f4 0x1407ace00  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BGSBtoDB {
// BSResource::EntryDB<BGSBtoDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSBtoDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSBtoDB_DBTraits();
};

extern BSResource_EntryDBBGSBtoDB_DBTraits* BSTSingletonSDMBase_pinstanceS_BGSBtoDB_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSBtoDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSBtoDB::DBTraits>>>>
struct BSResource_EntryDBBGSBtoDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSBtoDB_DBTraitsSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSBtoDB_global) {
        BSTSingletonSDMBase_pinstanceS_BGSBtoDB_global->~BSResource_EntryDBBGSBtoDB_DBTraits();
        BSTSingletonSDMBase_pinstanceS_BGSBtoDB_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSBtoDB

// @f4 0x1407ad000  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSDistantObjectBlock {
struct LockFreeQueue {
    void* items[0x400];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* BSTLocklessQueue_PtrMultiProdCons_Next_BGSDistantObjectBlock();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Next_BGSDistantObjectBlock() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0x3ff];
            items[head & 0x3ff] = nullptr;
            long tail = readTail;
            if (!items[readTail & 0x3ff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0x3ff]);
            }
            return item;
        }
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSDistantObjectBlock

// @f4 0x1407ad0c0  bsresource/bsresourceentrycache.h:69
namespace ns_BSResource_REntryCache_NoOpFunctor_BGSDistantObjectBlock {
// Does nothing (an empty override or callback).
void BSResource_REntryCache_NoOpFunctor_BGSDistantObjectBlock()
{
}
}   // namespace ns_BSResource_REntryCache_NoOpFunctor_BGSDistantObjectBlock

// @f4 0x1407ad0d0  bsresource/BSResourceEntryDB.h:845
namespace ns_BSResource_EntryDBBase_OnWaitForEntry_BGSBtoDB {
bool BSResource_EntryDBBaseUtil_WaitForEntry(void* a1, bool a2, uint32_t a3, void* a4);
void BSResource_EntryDBBase_ForceLoadEntry_BGSBtoDB(void* a1, void* a2, void* a3);

void BSResource_EntryDBBase_OnWaitForEntry_BGSBtoDB(void* self, void* apEntry, bool abFlush, uint32_t auiMaxPriority, void* arEntryDB) {
    if (!BSResource_EntryDBBaseUtil_WaitForEntry(apEntry, abFlush, auiMaxPriority, arEntryDB))
        BSResource_EntryDBBase_ForceLoadEntry_BGSBtoDB(self, apEntry, arEntryDB);
}
}   // namespace ns_BSResource_EntryDBBase_OnWaitForEntry_BGSBtoDB

// @f4 0x1407ad140  bsresource/bsresourceentryqueue.h:71
namespace ns_BSResource_EntryQueue_Pop_BGSDistantObjectBlock {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool BSResource_EntryQueue_Pop_BGSDistantObjectBlock(LockedQueue* queue, QueueNode** arpEntry)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *arpEntry = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}
}   // namespace ns_BSResource_EntryQueue_Pop_BGSDistantObjectBlock

// @f4 0x1407ad470  bsresource/bsresourcestreamer.h:653
namespace ns_BSResource_Streamer_PopMatchingEntry_BGSDistantObjectBlock {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs {
    uint64_t data[2];
};

} // namespace BSResource

extern "C" {
void __fastcall BSResource_Streamer_ConsumeToSchedule_BGSDistantObjectBlock(void* streamer, BSResource::StreamRequest** appDeadHead);
BSResource::StreamRequest* __fastcall BSResource_Streamer_TableFind_BGSDistantObjectBlock(void* streamer, const BSResource::Entry* entry);
BSResource::Entry* __fastcall BSResource_Streamer_AcquireEntry_BGSDistantObjectBlock(void* streamer, BSResource::StreamRequest* req, BSResource::CArgs* dst);
BSResource::StreamRequest* __fastcall BSTIntrusiveRBTree_Iterate_BGSDistantObjectBlock(BSResource::StreamRequest* node);
void __fastcall BSTIntrusiveRBTree_Remove_BGSDistantObjectBlock(BSResource::StreamRequest* node);
void __fastcall BSResource_Streamer_ReleaseRequestList_BGSDistantObjectBlock(void* streamer, BSResource::StreamRequest*& arpDeadHead);
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x14400];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopMatchingEntry(const Entry* apEntry, CArgs& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x1407ad470
Entry* Streamer::PopMatchingEntry(const Entry* apEntry, CArgs& arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;
    BSResource_Streamer_ConsumeToSchedule_BGSDistantObjectBlock(this, &pdead);
    {
        AutoLightLock guard(kLock);
        StreamRequest* pReq = BSResource_Streamer_TableFind_BGSDistantObjectBlock(this, apEntry);
        if (pReq) {
            pResult = BSResource_Streamer_AcquireEntry_BGSDistantObjectBlock(this, pReq, &arArgsResult);
            if (pReq == pBestNode) {
                pBestNode = BSTIntrusiveRBTree_Iterate_BGSDistantObjectBlock(pReq);
            }
            BSTIntrusiveRBTree_Remove_BGSDistantObjectBlock(pReq);
            StreamRequest** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest* pOld = pdead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pdead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    BSResource_Streamer_ReleaseRequestList_BGSDistantObjectBlock(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopMatchingEntry_BGSDistantObjectBlock

// @f4 0x1407ad750  bsresource/bsresourcestreamer.h:273
namespace ns_BSResource_Streamer_PruneHeadProcessed_BGSDistantObjectBlock {
struct TrackedTreeObj {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode {
    uint64_t fields0[2];
    TaggedRBNode* left;
    TaggedRBNode* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj* obj;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner {
    uint8_t headerData[0x14490];
    TaggedRBNode* minNode;
    void* sentinel;
    uint32_t count;
};

extern void BSTIntrusiveRBTree_Remove_BGSDistantObjectBlock(TaggedRBNode* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode* PruneExpiredTreeNodes(RBTreeOwner* owner, TaggedRBNode** appDeadHead) {
    TaggedRBNode* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode* child = cur;
        TaggedRBNode* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode* parent = cur->GetParent();
            while (parent != 0 && next == 0) {
                if (parent->left == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        if (cur == owner->minNode) {
            owner->minNode = next;
        }
        BSTIntrusiveRBTree_Remove_BGSDistantObjectBlock(cur);
        *cur->backPtr = owner->sentinel;
        cur->backPtr = 0;
        --owner->count;
        cur->right = *appDeadHead;
        *appDeadHead = cur;
        cur = next;
    }
    return cur;
}
}   // namespace ns_BSResource_Streamer_PruneHeadProcessed_BGSDistantObjectBlock

// @f4 0x1407adcc0  bsresource/BSResourceEntryDB.h:549
namespace ns_BSResource_EntryDBBase_QueueToStreamer_BGSBtoDB {
namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct BSFixedString {
    const char* pData;
};

struct MovePtr {
    void* p;
    MovePtr() {}
    MovePtr(MovePtr& o) { void* t = o.p; o.p = 0; p = t; }
};

struct CArgs {
    uint64_t f0;
    uint32_t f8;
    uint32_t fC;
    MovePtr p10;
    MovePtr p18;
    MovePtr p20;
    BSFixedString str;
    CArgs(CArgs& o)
        : f0(o.f0), f8(o.f8), fC(o.fC), p10(o.p10), p18(o.p18), p20(o.p20)
    {
    }
};

} // namespace BSResource

extern "C" {
BSResource::BSFixedString* BSFixedString_ctor_char(BSResource::BSFixedString* dst, const char* src);
BSResource::BSFixedString* BSFixedString_ctor_2(BSResource::BSFixedString* dst, const BSResource::BSFixedString* src);
void BSFixedString_dtor(BSResource::BSFixedString* str);
bool BSResource_Streamer_Request_BGSDistantObjectBlock(void* streamer, BSResource::Entry* entry, uint32_t prio, const BSResource::CArgs* args);
bool BSResource_EntryDBBase_PopIfSameOrBetter_BGSBtoDB(void* db, uint32_t prio, bool flag);
void BSResource_EntryDBBase_LoadEntryFromQueue_BGSBtoDB(void* db, BSResource::Entry* entry, const BSResource::CArgs* args, uint32_t flag);
void BGSBtoDB_DBTraits_ArgsType_dtor(BSResource::CArgs* args);
}

namespace BSResource {

struct EntryDBBase {
    uint8_t pad0[0x100];
    uint8_t kStreamer[8];

    uint32_t QueueToStreamer(const char* apPath, Entry* apEntry, uint32_t auiPriority, CArgs& arArgs);
};

// Queues a resource entry to the streamer or loads it synchronously if the streamer queue is full.
// src: PC_PDB_2019 0x1407adcc0
uint32_t EntryDBBase::QueueToStreamer(const char* apNameText, Entry* apEntry, uint32_t aPriority, CArgs& arUserArgs) {
    BSFixedString tmp;
    BSFixedString* pTmp = BSFixedString_ctor_char(&tmp, apNameText);

    CArgs cargs(arUserArgs);
    BSFixedString_ctor_2(&cargs.str, pTmp);
    BSFixedString_dtor(&tmp);

    uint32_t minPrio = aPriority ? (aPriority - 1) : 0;
    uint32_t res = 6;
    while (!BSResource_Streamer_Request_BGSDistantObjectBlock(kStreamer, apEntry, aPriority, &cargs)) {
        if (!BSResource_EntryDBBase_PopIfSameOrBetter_BGSBtoDB(this, minPrio, true)) {
            BSResource_EntryDBBase_LoadEntryFromQueue_BGSBtoDB(this, apEntry, &cargs, 0);
            res = ((apEntry->uiState & 0x70000000u) != 0x30000000u) ? 1u : 0u;
            break;
        }
    }

    BSFixedString_dtor(&cargs.str);
    BGSBtoDB_DBTraits_ArgsType_dtor(&cargs);
    return res;
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_QueueToStreamer_BGSBtoDB

// @f4 0x1407ade20  bsresource/BSResourceEntryDB.h:534
namespace ns_BSResource_EntryDBBase_Release_BGSBtoDB {
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits, ...> >::Release
// src: PC_PDB_2019
//
// Pushes an entry onto the release queue: the bucket is chosen from the current queue
// count, so the queue fills as a ring. Buckets are 24 bytes and the live count follows
// the array.

struct Entry;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push_BGSDistantObjectBlock(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[128];         // +0x0000
    unsigned int m_uiCount;             // +0x0c00
};

struct EntryDBBase
{
    char             m_pad00[0x14600];
    EntryBucketQueue ReleaseQueue;      // +0x14600

    void Release(Entry *apEntry);
};

void EntryDBBase::Release(Entry *apEntry)
{
    if (!BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 127;

    Bucket *bucket = &queue.m_Buckets[a[0] & 127];
    BSResource_EntryQueue_Push_BGSDistantObjectBlock(bucket, apEntry);
}
}   // namespace ns_BSResource_EntryDBBase_Release_BGSBtoDB

// @f4 0x1407ade90  bsresource/BSResourceEntryDB.h:315
namespace ns_BSResource_RHandleType_Release_BGSDistantObjectBlock {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BGSDistantObjectBlock(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BGSDistantObjectBlock(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[10464];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;

// src: PC_PDB_2019 0x1407ade90
void ReleaseHandle(EntryNode* apEntry) {
    if (apEntry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_Release_BGSDistantObjectBlock

// @f4 0x1407ae0d0  bscore/bstintrusiverbtree.h:204
namespace ns_BSTIntrusiveRBTree_Remove_BGSDistantObjectBlock {
struct TaggedRBNode {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode* left;
    TaggedRBNode* right;
    TaggedRBNode** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDistantObjectBlock_BGSBtoDB_512_LeftRight(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDistantObjectBlock_BGSBtoDB_512_RightLeft(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode(TaggedRBNode* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode** rootPtr = node->rootPtr;
    TaggedRBNode* x;
    TaggedRBNode* pparent;
    TaggedRBNode* y = node;
    TaggedRBNode* cx;
    TaggedRBNode* cp;

    TaggedRBNode* left = node->left;
    TaggedRBNode* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        pparent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            pparent = cp;
        } else {
            cp = y->GetParent();
            pparent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDistantObjectBlock_BGSBtoDB_512_LeftRight(rootPtr, x, pparent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDistantObjectBlock_BGSBtoDB_512_RightLeft(rootPtr, x, pparent);
            }
            if (!done) {
                cx = x;
                cp = pparent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Remove_BGSDistantObjectBlock

// @f4 0x1407ae270  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BGSDistantObjectBlock {
struct QueueBlock
{
    uint8_t payload[0x400];
    QueueBlock* next;
};

struct QueueBlockPool;

struct BlockQueue
{
    QueueBlockPool* pool;
    QueueBlock* head;
    QueueBlock** tailLink;
    QueueBlock* tail;
    QueueBlock* recycled;
    QueueBlock* writeBlock;
    QueueBlock* readBlock;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);

void BSTObjectArena_RemoveHeadPage_BGSDistantObjectBlock(BlockQueue* queue, bool abFreeMemory)
{
    QueueBlock*& head = queue->head;
    QueueBlock* block = head;
    QueueBlock* next = block->next;

    if (block == queue->tail)
    {
        queue->tailLink = &head;
        queue->writeBlock = 0;
        queue->readBlock = 0;
        queue->tail = 0;
    }
    else
    {
        queue->readBlock = next;
    }

    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(queue, block);
        head = next;
    }
    else
    {
        block->next = queue->recycled;
        QueueBlock* removed = next;
        std::swap(head, removed);
        queue->recycled = removed;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BGSDistantObjectBlock

// @f4 0x1407ae2f0  bsresource/bsresourceentrycache.h:881
namespace ns_BSResource_REntryCache_RemoveTombstones_BGSDistantObjectBlock {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor_BGSDistantObjectBlock(void* q);
extern "C" uint8_t BSResource_REntryCache_deadbeef_BGSDistantObjectBlock;

struct Entry {
    uint32_t hash;
};

struct BSTScatterTable {
    uint64_t f00;
    Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct Page {
    Entry* items[128];
    Page* next;
};

struct Iter {
    Entry** cur;
    Page* page;

    Iter(Entry** c, Page* p) : cur(c), page(p) {}
    bool operator!=(const Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct Alloc {
    uint64_t m_addr;
    Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct ChunkQueue {
    Alloc alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Entry** tailEnd;
    Entry** headPtr;
    uint32_t count;

    ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~ChunkQueue() {
        BSTObjectArena_dtor_BGSDistantObjectBlock(this);
    }

    Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    Entry** EndPtr() const {
        Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    Iter Begin() const {
        return (headPtr == tailEnd)
            ? Iter(EndPtr(), NULL)
            : Iter(head ? headPtr : NULL, head);
    }

    Iter End() const {
        return Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable::RehashClearTombstones() {
    if (count != 0) {
        ChunkQueue arena;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            Entry* const* slot = &buckets[i];
            Entry* e = *slot;
            if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_BGSDistantObjectBlock) {
                Entry** dst = arena.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        Iter it = arena.Begin();
        Iter end = arena.End();
        while (it != end) {
            Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace ns_BSResource_REntryCache_RemoveTombstones_BGSDistantObjectBlock

// @f4 0x1407ae5c0  bsresource/BSResourceEntryDB.h:1457
namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_Request {
struct Owner {
    uint8_t unk00[0x100];
    uint8_t inner[8];
};

extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

Token* BSResource_ID_ctor_char_BSResourceID(Token* output);
int BSResource_EntryDBBase_Request_BGSBtoDB_ID_BGSDistantObjectBlock(void* inner, void* first, Token* token, void* second, uint8_t flag, uint32_t count, uint64_t value);

int BSResource_EntryDB_BGSBtoDB_DBTraits_Request(Owner* owner, void* apNameText, void* arResult, uint8_t abCreateIfNotExist, uint32_t aPriority, uint64_t aArgs)
{
    Token token;
    int result = BSResource_EntryDBBase_Request_BGSBtoDB_ID_BGSDistantObjectBlock(owner->inner, apNameText, BSResource_ID_ctor_char_BSResourceID(&token), arResult, abCreateIfNotExist, aPriority, aArgs);
    if (result == 6)
        BSResource_IEntryDB_QRequestQueuedCB_instance();
    return result;
}
}   // namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_Request

// @f4 0x1407ae650  bsresource/BSResourceEntryDB.h:877
namespace ns_BSResource_EntryDBBase_Request_BGSBtoDB_ID_BGSDistantObjectBlock {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* BSResource_REntryCache_Acquire_BGSDistantObjectBlock_BGSBtoDB(void* table, void* key, void* callback);
void* BSResource_REntryCache_Acquire_lambda_0ae34b3f(void* table, void* key, void*** ref);
void BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(void* slot, int value);
void* BSResource_REntryCache_AcquireIfExist_BGSDistantObjectBlock(void* table, void* key);
int BSResource_EntryDBBase_RequestEntry_BGSBtoDB(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void BSResource_SDirectory2_GetReader(void** handle);
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* handle);
bool BSResource_SDirectory2_Exists(void* handle, void* key);
void BSResource_REntryCache_NoOpFunctor_BGSDistantObjectBlock();

// Finds or creates an entry for a key, then hands it on.
int BSResource_EntryDBBase_Request_BGSBtoDB_ID_BGSDistantObjectBlock(Container* container, void* apNameText, void* arNameID, void** arResult, bool abCreateIfNotExist, int aPriority, void* arUserArgs)
{
    void* item;
    if (abCreateIfNotExist) {
        item = BSResource_REntryCache_Acquire_BGSDistantObjectBlock_BGSBtoDB(container->sub_80, arNameID, &BSResource_REntryCache_NoOpFunctor_BGSDistantObjectBlock);
    } else {
        item = BSResource_REntryCache_AcquireIfExist_BGSDistantObjectBlock(container->sub_80, arNameID);
        if (!item) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, arNameID)) {
                void** handleRef = &handle;
                item = BSResource_REntryCache_Acquire_lambda_0ae34b3f(container->sub_80, arNameID, &handleRef);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    if (!item)
        return BSResource::EC_NOT_EXIST;
    if (*arResult == item)
        BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(arResult, 0);
    return BSResource_EntryDBBase_RequestEntry_BGSBtoDB(container, apNameText, item, arResult, aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BGSBtoDB_ID_BGSDistantObjectBlock

// @f4 0x1407ae750  bsresource/BSResourceEntryDB.h:1020
namespace ns_BSResource_EntryDBBase_Request_BGSBtoDB_char_BGSDistantObjectBlock {
struct Object;

struct Local
{
    uint8_t unknown000[0x10];
};

Local* BSResource_ID_ctor_char_BSResourceID(Local* local);

void BSResource_EntryDBBase_Request_BGSBtoDB_ID_BGSDistantObjectBlock(Object* object, void* source, Local* local, void* context, bool flag, uint32_t value, uint64_t extra);

void BSResource_EntryDBBase_Request_BGSBtoDB_char_BGSDistantObjectBlock(Object* object, void* apNameText, void* arResult, bool abCreateIfNotExist, uint32_t aPriority, uint64_t arUserArgs)
{
    Local local;
    BSResource_EntryDBBase_Request_BGSBtoDB_ID_BGSDistantObjectBlock(object, apNameText, BSResource_ID_ctor_char_BSResourceID(&local), arResult, abCreateIfNotExist, aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BGSBtoDB_char_BGSDistantObjectBlock

// @f4 0x1407ae8b0  bsresource/BSResourceEntryDB.h:696
namespace ns_BSResource_EntryDBBase_RequestEntry_BGSBtoDB {
int BSResource_EntryDBBaseUtil_RequestEntryAction(void* object, uint64_t key, int* status, int value);
void BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(void* other, uint64_t key);
int BSResource_EntryDBBase_QueueToStreamer_BGSBtoDB(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int BSResource_EntryDBBase_RequestEntry_BGSBtoDB(void* object, void* apNameText, uint64_t apEntry, void* arResult, int aPriority, void* arUserArgs) {
    int eaction = 0;
    int result = BSResource_EntryDBBaseUtil_RequestEntryAction(object, apEntry, &eaction, aPriority);
    BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(arResult, apEntry);
    if (eaction == 1) {
        return BSResource_EntryDBBase_QueueToStreamer_BGSBtoDB(object, apNameText, apEntry, aPriority, arUserArgs);
    }
    return result;
}
}   // namespace ns_BSResource_EntryDBBase_RequestEntry_BGSBtoDB

// @f4 0x1407ae940  bsresource/bsresourcestreamer.h:478
namespace ns_BSResource_Streamer_Reschedule_BGSDistantObjectBlock {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace BtoStreaming {

enum { RequestCapacity = 512, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};
struct Streamer;
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock;
extern StreamRequest* BSTIntrusiveRBTree_Search_BGSDistantObjectBlock(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove_BGSDistantObjectBlock(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert_BGSDistantObjectBlock(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_BGSDistantObjectBlock(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList_BGSDistantObjectBlock(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][48];
    BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert_BGSDistantObjectBlock(&root, item, &result);
    }
    void retire(StreamRequest* item, RequestList& discard) {
        StreamRequest* const& tombstone = removed;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = discard.head;
        item->slot = 0;
        --count;
        discard.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!slots[probe] || slots[probe] == removed) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &slots[slot];
        *item->slot = item;
        ++count;
    }
};

// src: RTTI and modding community. The BGSBtoDB entry database forwards its load-priority merge to
// this streamer.
void BSResource_Streamer_Reschedule_BGSDistantObjectBlock(Streamer* queue, unsigned aOld, unsigned aNew) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(aNew + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = BSTIntrusiveRBTree_Search_BGSDistantObjectBlock(queue->root, &queue->searchRequest);
        while (item && item->priority() <= aOld) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            BSTIntrusiveRBTree_Remove_BGSDistantObjectBlock(item);
            if (item->active()) {
                item->setPriority(aNew);
                item->right = pending;
                pending = item;
            } else {
                queue->retire(item, discard);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            queue->insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next_BGSDistantObjectBlock(&queue->incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > aNew && priority <= aOld) {
                    entry->setPriority(aNew);
                }
                queue->insert(entry);
                queue->indexRequest(entry);
            } else {
                discard.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList_BGSDistantObjectBlock(queue, &discard.head);
}

} // namespace BtoStreaming
}   // namespace ns_BSResource_Streamer_Reschedule_BGSDistantObjectBlock

// @f4 0x1407aed30  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BGSDistantObjectBlock {
struct PointerPoolBlock {
    void* items[128];
    PointerPoolBlock* next;
};

struct PointerBlockPool {
    void* heap[2];
    PointerPoolBlock** tailLink;
    PointerPoolBlock* currentBlock;
    PointerPoolBlock* freeBlocks;
    void** cursor;
    PointerPoolBlock* firstBlock;
    int count;
};

extern void* BSTObjectArenaScrapAlloc_Allocate(PointerBlockPool* pool, unsigned long long size);

// src: reasoned name (hands out the next pointer slot, chaining a new 0x400-byte block when full)
void** PointerBlockPool_AllocateSlot(PointerBlockPool* pool)
{
    if (!pool->currentBlock || pool->cursor == pool->currentBlock->items + 128) {
        PointerPoolBlock* block = pool->freeBlocks;
        if (block)
            pool->freeBlocks = block->next;
        else
            block = static_cast<PointerPoolBlock*>(BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PointerPoolBlock)));
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->currentBlock = block;
        pool->cursor = block->items;
        if (!pool->firstBlock)
            pool->firstBlock = block;
    }
    ++pool->count;
    return pool->cursor++;
}
}   // namespace ns_BSTObjectArena_Reserve_BGSDistantObjectBlock

// @f4 0x1407aedc0  bsresource/bsresourcestreamer.h:325
namespace ns_BSResource_Streamer_ScheduleRequest_BGSDistantObjectBlock {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

// request used as the key when a null request is compared
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock;

// BSTIntrusiveRBTree::Insert
void BSTIntrusiveRBTree_Insert_BGSDistantObjectBlock(StreamRequest*& aprRoot, StreamRequest* apNode, StreamRequest*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer
{
    uint8_t pad00000[0x14488];
    StreamRequest* pRoot;
    StreamRequest* pFirst;

    static const StreamRequestKey& GetKey(StreamRequest* apReq)
    {
        const StreamRequestKey& kKey = apReq ? StreamRequestKey(apReq) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock);
        const StreamRequestKey* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void BSResource_Streamer_ScheduleRequest_BGSDistantObjectBlock(StreamRequest* apReq);
};

void Streamer::BSResource_Streamer_ScheduleRequest_BGSDistantObjectBlock(StreamRequest* apReq)
{
    StreamRequest* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    BSTIntrusiveRBTree_Insert_BGSDistantObjectBlock(pRoot, apReq, pcurr);
}
}   // namespace ns_BSResource_Streamer_ScheduleRequest_BGSDistantObjectBlock

// @f4 0x1407aee50  bsresource/bsresourcestreamer.h:311
namespace ns_BSResource_Streamer_ScheduleRequestList_BGSDistantObjectBlock {
struct TreeNode {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode* next;
};

struct NodePtr {
    TreeNode* p;
    NodePtr(TreeNode* x) : p(x) {}
    NodePtr(const NodePtr& o) : p(o.p) {}
};

extern TreeNode BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock;
extern "C" void BSTIntrusiveRBTree_Insert_BGSDistantObjectBlock(void* tree, TreeNode* node, TreeNode** outInserted);

struct Owner {
    uint8_t headerBlock[0x14488];
    void* treeRoot;
    TreeNode* minNode;
};

static inline bool KeyLess(const TreeNode* a, const TreeNode* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x14488)
void SpliceListToTree(Owner* owner, TreeNode** apHead) {
    TreeNode* node = *apHead;
    while (node != 0) {
        TreeNode* next = node->next;
        NodePtr curMin = owner->minNode ? NodePtr(owner->minNode) : NodePtr(&BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock);
        if (KeyLess(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode* inserted;
        BSTIntrusiveRBTree_Insert_BGSDistantObjectBlock(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ScheduleRequestList_BGSDistantObjectBlock

// @f4 0x1407aef10  bscore/bstintrusiverbtree.h:349
namespace ns_BSTIntrusiveRBTree_Search_BGSDistantObjectBlock {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* BSTIntrusiveRBTree_Search_BGSDistantObjectBlock(TreeNode* apTreeRoot, const TreeKey* const& arKey)
{
    TreeNode* result = 0;
    KeyRef best(&BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock);
    while (apTreeRoot) {
        const TreeKey& key = *arKey;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = apTreeRoot ? KeyRef(&apTreeRoot->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = apTreeRoot;
            best = ref;
        }
        if (key < *ref.key)
            apTreeRoot = apTreeRoot->left;
        else if (key > *ref.key)
            apTreeRoot = apTreeRoot->right;
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_Search_BGSDistantObjectBlock

// @f4 0x1407af040  bsresource/bsresourceentrycache.h:814
namespace ns_BSResource_REntryCache_Search_BGSDistantObjectBlock {
struct HashKey
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* m_flags;            // 00
    HashKey** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey** BSResource_REntryCache_Search_BGSDistantObjectBlock(HashTable* table, const HashKey* arID, HashKey* apTombstone)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey** result = 0;
    unsigned int index = arID->low & mask;
    do {
        HashKey** slot = &table->entries[index];
        HashKey* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == apTombstone) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(arID);
            bool sameExtra = entry->extra == arID->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace ns_BSResource_REntryCache_Search_BGSDistantObjectBlock

// @f4 0x1407af220  bsresource/bsresourcestreamer.h:222
namespace ns_BSResource_Streamer_TableFind_BGSDistantObjectBlock {
struct HashEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t key;
};

struct HashTable2048 {
    HashEntry* buckets[0x400];

    HashEntry* BSResource_Streamer_TableFind_BGSDistantObjectBlock(uint64_t key);
};

HashEntry* HashTable2048::BSResource_Streamer_TableFind_BGSDistantObjectBlock(uint64_t apEntry) {
    const uint8_t* raw = reinterpret_cast<const uint8_t*>(this);
    uint32_t remaining = *reinterpret_cast<const uint32_t*>(raw + 0x144a0);
    uint32_t idx = static_cast<uint32_t>((apEntry >> 4) & 0x3ff);
    HashEntry* result = 0;
    for (uint32_t probes = 0x400; remaining != 0 && probes != 0; --probes) {
        HashEntry* entry = buckets[idx];
        if (!entry) {
            remaining = 0;
        } else if (entry != *reinterpret_cast<HashEntry* const*>(raw + 0x14498)) {
            if (entry->key == apEntry) {
                result = entry;
                remaining = 0;
            } else {
                --remaining;
            }
        }
        idx = (idx * 5 + 1) & 0x3ff;
    }
    return result;
}
}   // namespace ns_BSResource_Streamer_TableFind_BGSDistantObjectBlock

// @f4 0x1407af330  bsresource/bsresourceentrycache.h:156
namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BGSDistantObjectBlock {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal {
    volatile long raw;
};

bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BGSDistantObjectBlock(LockVal* lockVal, uint32_t* arSleeper) {
    LockVal desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal expected;
    expected.raw = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->raw, desired.raw, expected.raw) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->raw);
        if (*arSleeper < 10000) {
            ++(*arSleeper);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BGSDistantObjectBlock

// @f4 0x1407af420  bsresource/bsresourcestreamer.h:352
namespace ns_BSResource_Streamer_UnscheduleRequest_BGSDistantObjectBlock {
struct StreamRequest;

// Streamer: storage layout of the streamer object; only the lowest scheduled
// request is referenced here.
struct Streamer {
    unsigned char pad[0x14490];
    StreamRequest* pLowest;  // src: PDB 1.10.155
    void UnscheduleRequest(StreamRequest* apReq);
};

StreamRequest* BSTIntrusiveRBTree_Iterate_BGSDistantObjectBlock(StreamRequest* apReq);
void BSTIntrusiveRBTree_Remove_BGSDistantObjectBlock(StreamRequest* apReq);

// BSResource::Streamer::UnscheduleRequest  src: PDB 1.10.155
// Drops a request from the scheduler, re-pointing the lowest entry to the
// next node when the removed one was it, then removes it from the tree.
void Streamer::UnscheduleRequest(StreamRequest* apReq)
{
    if (apReq == pLowest)
        pLowest = BSTIntrusiveRBTree_Iterate_BGSDistantObjectBlock(apReq);
    BSTIntrusiveRBTree_Remove_BGSDistantObjectBlock(apReq);
}
}   // namespace ns_BSResource_Streamer_UnscheduleRequest_BGSDistantObjectBlock

// @f4 0x1407af490  bsresource/BSResourceEntryDB.h:1377
// src: RTTI ?$EntryDB@UDBTraits@BGSBtoDB@@@BSResource, virtual function slot 5.
int BSResource_EntryDB_BGSBtoDB_DBTraits_UserFlush() {
    return 0;
}

// @f4 0x1407af4a0  bsresource/BSResourceEntryDB.h:1551
namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_WaitFor {
struct RefOwner;

bool BSResource_EntryDBBaseUtil_WaitForEntry(void* ref, bool flag, uint32_t type, void* owner);
void BSResource_EntryDBBase_ForceLoadEntry_BGSBtoDB(void* list, void* ref, void* owner);

struct RefHolder
{
    void* ref;
};

struct Owner
{
    char pad[0x100];
    void* list;
};

int BSResource_EntryDB_BGSBtoDB_DBTraits_WaitFor(Owner* owner, RefHolder* arHandle, bool abFlush, uint32_t auiMaxPriority)
{
    int result = 1;
    void* ref = arHandle->ref;
    if (ref)
    {
        if (!BSResource_EntryDBBaseUtil_WaitForEntry(ref, abFlush, auiMaxPriority, owner))
        {
            BSResource_EntryDBBase_ForceLoadEntry_BGSBtoDB(&owner->list, ref, owner);
        }
        uint32_t v = *(uint32_t*)((uint8_t*)ref + 0xc) & 0x70000000;
        if (v == 0x30000000 || v == 0x40000000)
            result = 0;
    }
    return result;
}
}   // namespace ns_BSResource_EntryDB_BGSBtoDB_DBTraits_WaitFor

// @f4 0x142a67090  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDistantObjectBlock {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDistantObjectBlock();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDistantObjectBlock()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDistantObjectBlock);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDistantObjectBlock

// @f4 0x142a670a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_BGSDistantObjectBlock {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_BGSDistantObjectBlock();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_BGSDistantObjectBlock()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_BGSDistantObjectBlock);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_BGSDistantObjectBlock

// @f4 0x142a670b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_BGSDistantObjectBlock {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_BGSDistantObjectBlock();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_BGSDistantObjectBlock()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_BGSDistantObjectBlock);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_BGSDistantObjectBlock

// @f4 0x142a670c0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_BGSDistantObjectBlock();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_BGSDistantObjectBlock()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_BGSDistantObjectBlock);
}

// @f4 0x142a670d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDistantObjectBlock {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDistantObjectBlock();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDistantObjectBlock()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDistantObjectBlock);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDistantObjectBlock

// @f4 0x142a670e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDistantObjectBlock {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDistantObjectBlock();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDistantObjectBlock()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDistantObjectBlock);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDistantObjectBlock

// @f4 0x142a670f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDistantObjectBlock {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDistantObjectBlock();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDistantObjectBlock()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDistantObjectBlock);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDistantObjectBlock

// @f4 0x142a67100  shared/distantterrain/BGSDistantObjectBlock.cpp:520
namespace ns_init_BGSBtoDB_BtoID {
extern unsigned char BtoID[];
void BSResource_ID_ctor_char_BSResourceID(void*, const char*);

void init_BGSBtoDB_BtoID()
{
    BSResource_ID_ctor_char_BSResourceID(BtoID, ".bto");
}
}   // namespace ns_init_BGSBtoDB_BtoID

// @f4 0x142a67120  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSDistantObjectBlock[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSDistantObjectBlock()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSDistantObjectBlock, 0);
}

// @f4 0x142bbe820
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDistantObjectBlock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDistantObjectBlock()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDistantObjectBlock

// @f4 0x142bbe830
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_BGSDistantObjectBlock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_BGSDistantObjectBlock()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_BGSDistantObjectBlock

// @f4 0x142bbe840
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_BGSDistantObjectBlock()
{
}

// @f4 0x142bbe850
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_BGSDistantObjectBlock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_BGSDistantObjectBlock()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_BGSDistantObjectBlock

// @f4 0x142bbe860
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDistantObjectBlock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDistantObjectBlock()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDistantObjectBlock

// @f4 0x142bbe870
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDistantObjectBlock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDistantObjectBlock()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDistantObjectBlock

// @f4 0x142bbe880
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDistantObjectBlock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDistantObjectBlock()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDistantObjectBlock
