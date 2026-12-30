// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSExtraData.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>
#include "Setting.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include <new>
#include "BSHandleRefObject.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <cstdint>
#include "TESObjectREFR.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/SaveSource.h"
#include "shared/SavedContext.h"
#include "shared/SyncQueueObj.h"
#include "shared/TESRegionList.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/SubgraphIdentifier.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "Actor.h"
#include "NiMatrix3.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "shared/BSTArrayIterator.h"
#include "fields/AddCellGrassTask.h"
#include "types/BGSKeyword.h"
#include "types/REF_ACTIVATE_DATA.h"
#include "types/NiNode.h"
#include "types/ExtraAliasInstanceArray.h"
#include "types/TESObjectCELL.h"
#include "types/BaseExtraList.h"
#include "types/BGSEncounterZone.h"
#include "types/BSMultiBound.h"
#include "types/ExtraMultiBound.h"
#include "types/PortalLinkedRefData.h"
#include "types/ExtraCell3D.h"
#include "types/ExtraGuardedRefData.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/ScrapHeap.h"
#include "enums/BSContainer.h"
#include "enums/OBJECT_ACTION.h"

// @f4 0x140080160  shared/extradata/ExtraDataList.cpp:413
namespace ns_BaseExtraList_RemoveAll {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct BSExtraData
{
    virtual BSExtraData* Destroy(uint32_t flags);
    BSExtraData* pNext;       // 0x08
};

struct BaseExtraList
{
    BSExtraData* pHead;       // 0x00
    void* ppTail;                 // 0x08
    void* pFlags;               // 0x10
    void RemoveAll(bool destroy);
};

void BaseExtraList::RemoveAll(bool abDelete)
{
    ScopedMemoryContext scope(0x5e);
    if (abDelete)
    {
        BSExtraData* node = pHead;
        while (node)
        {
            pHead = node->pNext;
            node->Destroy(1);
            node = pHead;
        }
    }
    void* buffer = pFlags;
    pHead = 0;
    ppTail = this;
    if (buffer)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(buffer, false);
        pFlags = 0;
    }
}
}   // namespace ns_BaseExtraList_RemoveAll

// @f4 0x140080230  shared/extradata/ExtraDataList.cpp:442
namespace ns_BaseExtraList_RemoveAllDefault {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSExtraData
{
    virtual ~BSExtraData() throw();
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

class BaseExtraList
{
public:
    void RemoveAllDefault(bool abDelete);

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// src: PC_PDB_2019 0x140080230
void BaseExtraList::RemoveAllDefault(bool abDelete)
{
    ScopedMemoryContext scope(0x5e);
    BSExtraData** ppPrev = &pHead;
    while (BSExtraData* pExtra = *ppPrev) {
        unsigned char ucType = pExtra->ucType;
        switch (ucType) {
        case 0x10: case 0x2d: case 0x37: case 0x4e: case 0x51: case 0x53: case 0x61:
        case 0x6d: case 0x74: case 0x75: case 0x77: case 0x79: case 0x80: case 0x91:
        case 0xa2: case 0xa5: case 0xaa: case 0xad: case 0xd4:
            ppPrev = &pExtra->pNext;
            break;
        default:
            if (&pExtra->pNext == ppTail)
                ppTail = ppPrev;
            *ppPrev = pExtra->pNext;
            if (abDelete)
                delete pExtra;
            if (pFlags) {
                unsigned int uiIndex = ucType >> 3;
                if (uiIndex < 0x1b)
                    pFlags[uiIndex] &= ~(unsigned char)(1 << (ucType & 7));
            }
            break;
        }
    }
}
}   // namespace ns_BaseExtraList_RemoveAllDefault

// @f4 0x1400808d0  shared/extradata/ExtraDataList.cpp:2323
namespace ns_ExtraDataList_RemoveAllCopyableExtra {
// src: PC_PDB_2019 0x1400808d0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, the lock policy)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_EXTRADATA = 0x5e
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (brief
// 026's verified form, 0x141c95bc0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};


// src: PDB 1.10.155 (members, ClearHasExtra and its parameter; the size, 0x18). ClearHasExtra as the game's own copy
// shows it (0x14007fea0): the type's bit in the flag bytes is cleared.
class BaseExtraList
{
public:
    void ClearHasExtra(unsigned char acType)
    {
        if (pFlags)
        {
            unsigned int uiIndex = acType >> 3;
            if (uiIndex < 27)
                pFlags[uiIndex] &= ~(1 << (acType & 7));
        }
    }

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// src: PDB 1.10.155 (the reference count of the BSIntrusiveRefCounted base, members, IsCopyableExtra,
// RemoveAllCopyableExtra; the size, 0x28)
class ExtraDataList
{
public:
    static bool IsCopyableExtra(const BSExtraData* apExtra);
    void RemoveAllCopyableExtra(bool abDelete);

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// Removes every copyable extra data from the list (with the list locked for writing, in the game's extra data memory
// context): each one is unlinked, its type's flag cleared and the tail kept right, and it is deleted when asked. The
// memory context's other arguments do not reach the code: written false, __FILE__ and __LINE__.
void ExtraDataList::RemoveAllCopyableExtra(bool abDelete)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> listLock(ExtraRWLock);
    AutoMemContext memContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    BSExtraData** ppLink = &ExtraData.pHead;
    for (BSExtraData* pExtra = *ppLink; pExtra; pExtra = *ppLink)
    {
        if (IsCopyableExtra(pExtra))
        {
            ExtraData.ClearHasExtra(pExtra->cEtype);
            if (&pExtra->pNext == ExtraData.ppTail)
                ExtraData.ppTail = ppLink;
            *ppLink = pExtra->pNext;
            if (abDelete)
                delete pExtra;
        }
        else
        {
            ppLink = &pExtra->pNext;
        }
    }
}
}   // namespace ns_ExtraDataList_RemoveAllCopyableExtra

// @f4 0x1400809d0  shared/extradata/ExtraDataList.cpp:2354
namespace ns_ExtraDataList_RemoveNonPersistentCellData {
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
  unsigned saved;

public:
  explicit MemoryContext(unsigned context) : saved(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContext() { etMemContextS = saved; }
};
class BSAutoWriteLock {
  BSReadWriteLock *pLock;

public:
  explicit BSAutoWriteLock(BSReadWriteLock &lock) : pLock(&lock) {
    lock.LockForWrite();
  }
  ~BSAutoWriteLock() {
    if (pLock)
      pLock->UnlockWrite();
  }
};
class BaseExtraList {
public:
  BSExtraData *pHead;
  BSExtraData **ppTail;
  unsigned char *pFlags;
  void ClearType(unsigned char type) {
    if (pFlags) {
      unsigned byte = type >> 3;
      if (byte < 27) {
        pFlags[byte] &= ~static_cast<unsigned char>(1 << (type & 7));
      }
    }
  }
};
struct ThreadFlags {
  unsigned flags;
  bool TestFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
extern __declspec(thread) ThreadFlags BGSSaveLoadGame_iThreadSpecificFlags;
extern __declspec(thread) bool TESDataHandler_bHotLoading;
extern bool bAllowPluginPreCalcDataWipe_uValue_str;
class BGSSaveLoadGame {
public:
  char saveLoadState[0x360];
  unsigned iGlobalFlags;
  bool TestFlag(unsigned bit) const { return (iGlobalFlags >> bit) & 1; }
};
class Main {
public:
  char mainState[0x25];
  bool bResetGame;
};
extern BGSSaveLoadGame *pSaveLoadGame;
extern Main *appMain;
enum CellExtraType {
  kHavok = 1,
  kCell3D = 2,
  kRegionList = 4,
  kCellDetachTime = 10,
  kCellPrevisRefs = 21,
  kWaterData = 170,
  kCellCombinedRefs = 197
};
class ExtraDataList {
  unsigned refCount;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;

public:
  void RemoveNonPersistentCellData();
};
// src: PC_PDB_2019 0x1400809d0
void ExtraDataList::RemoveNonPersistentCellData() {
  MemoryContext context(94);
  BSAutoWriteLock guard(ExtraRWLock);
  BSExtraData **link = &ExtraData.pHead;
  while (BSExtraData *extra = *link) {
    bool remove;
    switch (extra->cEtype) {
    case kCellPrevisRefs:
    case kCellCombinedRefs:
      remove = !bAllowPluginPreCalcDataWipe_uValue_str;
      break;
    case kHavok:
    case kCell3D:
    case kWaterData:
      remove = !BGSSaveLoadGame_iThreadSpecificFlags.TestFlag(2) && !TESDataHandler_bHotLoading;
      break;
    case kRegionList:
      remove = false;
      break;
    case kCellDetachTime:
      remove = pSaveLoadGame->TestFlag(1) || appMain->bResetGame;
      break;
    default:
      remove = true;
      break;
    }
    if (remove) {
      ExtraData.ClearType(extra->cEtype);
      if (&extra->pNext == ExtraData.ppTail)
        ExtraData.ppTail = link;
      *link = extra->pNext;
      delete extra;
    } else {
      link = &extra->pNext;
    }
  }
}
}   // namespace ns_ExtraDataList_RemoveNonPersistentCellData

// @f4 0x140080c50  shared/extradata/ExtraDataList.cpp:792
namespace ns_ExtraDataList_AddExtraCopy {
// Copies one extra-data entry from another list into this list: a switch on
// the entry type, each case adding or updating the matching entry here.

void* AllocateDefaultAlignedBytes(size_t size);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void MemoryManager_UpdateInitState(MemoryManager* heap, int* state);
extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave
{
    void Enter(uint32_t context)
    {
        old = etMemContextS;
        etMemContextS = context;
    }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct GameHeap
{
    static void* operator new(size_t n) { return AllocateDefaultAlignedBytes(n); }
};

class BSExtraData
{
public:
    explicit BSExtraData(uint8_t t) : next(0), flags(0), type(t) {}
    virtual ~BSExtraData();
    static void* operator new(size_t n) { return AllocateDefaultAlignedBytes(n); }
    void MergeFlags(const BSExtraData* from) { flags |= from->flags; }
    BSExtraData* next; // 08
    uint16_t flags;    // 10
    uint8_t type;      // 12
};

class ExtraDataList
{
public:
    void SetLeveledItem(uint32_t id);
public:
    void AddExtraCopy(BSExtraData* src);
};

class TESQuest;
class ExtraFromAlias : public BSExtraData
{
public:
    ExtraFromAlias() : BSExtraData(0x95), quest(0), alias(0xffffffff) {}
    TESQuest* quest;    // 18
    uint32_t alias; // 20
};

struct OWNERSHIP_DATA
{
    OWNERSHIP_DATA() : owner(0), rank(0), flag(0) {}
    void* owner;   // 00
    uint32_t rank; // 08
    uint8_t flag;  // 0c
};

struct RefPair
{
    RefPair() : first(0), second(0) {}
    void* first;
    void* second;
};

struct NullHandle
{
    NullHandle() : value(BSUntypedPointerHandle_21_5_hNull) {}
    uint32_t value;
};

class ExtraOwnership : public BSExtraData
{
public:
    ExtraOwnership() : BSExtraData(0x21) {}
    OWNERSHIP_DATA data; // 18
};

class ExtraLitWaterRefs : public BSExtraData
{
public:
    ExtraLitWaterRefs() : BSExtraData(0x81) {}
    RefPair refs; // 18
};

class ExtraWaterLightRefs : public BSExtraData
{
public:
    ExtraWaterLightRefs() : BSExtraData(0x80) {}
    RefPair refs; // 18
};

class ExtraFlags : public BSExtraData
{
public:
    ExtraFlags() : BSExtraData(0xa0), value(0) {}
    uint32_t value; // 18
};

struct ProjectedDecalData
{
    ProjectedDecalData()
    {
        fHeightScale = 1.0f;
        fWidthScale = 1.0f;
    }
    float fWidthScale;
    float fHeightScale;
};

class ExtraProjectedDecalData : public BSExtraData
{
public:
    ExtraProjectedDecalData() : BSExtraData(0xbe) {}
    ProjectedDecalData scale; // 18
};

struct RadioReceiverData
{
    RadioReceiverData() : source(0), id(0), volume(1.0f), enabled(true), muted(false) {}
    void* source;  // 00
    uint32_t id;   // 08
    float volume;  // 0c
    bool enabled;  // 10
    bool muted;    // 11
};

class ExtraRadioReceiver : public BSExtraData
{
public:
    ExtraRadioReceiver() : BSExtraData(0xc0) {}
    RadioReceiverData data; // 18
};

class ExtraRadioRepeater : public BSExtraData
{
public:
    ExtraRadioRepeater() : BSExtraData(0x82), first(0), second(0), flag(0) {}
    NullHandle handle; // 18
    uint32_t first;  // 1c
    uint32_t second; // 20
    uint8_t flag;    // 24
};

class ExtraOutfitItem : public BSExtraData
{
public:
    explicit ExtraOutfitItem(uint32_t id) throw();
    uint32_t id; // 18
};

class ActorValueStorage
{
public:
    void CopyArraysLocked(const ActorValueStorage& other);
    uint64_t body[7];
};

class ExtraActorValueStorage : public BSExtraData
{
public:
    ExtraActorValueStorage() throw();
    ActorValueStorage storage; // 18
};

class TESWorldSpace : public TESForm
{
};

struct REFR_LOCK : GameHeap
{
    REFR_LOCK() : first(0), target(0), second(0), value(0) {}
    uint8_t first;  // 00
    void* target;   // 08
    uint8_t second; // 10
    uint32_t value; // 14
};

struct OcclusionPlaneLinkedRefData : GameHeap
{
    OcclusionPlaneLinkedRefData() : a(0), b(0), c(0), d(0) {}
    uint32_t a, b, c, d;
};

struct CollisionData : GameHeap
{
    CollisionData() : value(0x16) {}
    uint32_t value;
};

struct RefNode
{
    void* item;    // 00
    RefNode* next; // 08
};

struct ItemEntry
{
    void* item;    // 00
    uint8_t flag;  // 08
};

struct ItemNode
{
    ItemEntry* item; // 00
    ItemNode* next;  // 08
};

struct HandleNode
{
    uint32_t value;   // 00
    HandleNode* next; // 08
};

struct LinkData
{
    uint64_t unk00;
    uint64_t unk08;
    HandleNode head; // 10
    uint8_t flag;    // 20
    void* first;     // 28
    void* second;    // 30
};

struct Triple
{
    void* a;
    void* b;
    void* c;
};

struct Pair
{
    void* a;
    void* b;
};

class TextCopy_BSCurrent_ActionArray_ctor_m128 : public GameHeap
{
public:
    TextCopy_BSCurrent_ActionArray_ctor_m128(void* text, uint32_t used, uint32_t limit) throw();
    uint64_t body[3];
};

struct TextData
{
    void* text;     // 00
    uint32_t unk08; // 08
    uint32_t used;  // 0c
    uint32_t size;  // 10
    void* c_str() const { return text; }
    uint32_t length() const { return used; }
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount; // 08
};

template <class T> struct ArrayView
{
    T* data;       // 00
    uint64_t cap;  // 08
    uint32_t size; // 10
    T* begin() { return size == 0 ? 0 : data; }
    T* end() { return size == 0 ? 0 : data + size; }
};

template <class T> static inline T& At(void* p, size_t off)
{
    return *(T*)((uint8_t*)p + off);
}

bool ExtraDataList_IsCopyableExtra(BSExtraData* src);
BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, uint8_t type);
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* entry);

BSExtraData* ExtraEditorRefMoveData_ctor(void* mem, void* arg);
BSExtraData* ExtraActivateRef_ctor(void* mem);
BSExtraData* ExtraReflectedRefs_ctor(void* mem);
BSExtraData* ExtraReflectorRefs_ctor(void* mem);
BSExtraData* ExtraKeywords_ctor(void* mem);
BSExtraData* ExtraInstanceData_ctor_ExtraDataObjects(void* mem);
BSExtraData* ExtraCulledBone_ctor_ExtraDataList(void* mem);
BSExtraData* ExtraWaterData_ctor(void* mem, void* arg);
BSExtraData* ExtraTextDisplayData_ctor_BGSMessage(void* mem, void* a, void* b, uint32_t c);
void* DoorTeleportData_ctor(void* mem);
void DoorTeleportData_Copy(void* obj, void* from);
void* MapMarkerData_ctor(void* mem);
void MapMarkerData_Copy(void* obj, void* from);
void* MultiBoundMarkerData_ctor(void* mem);
void MultiBoundMarkerData_Copy(void* obj, void* from);
void* PatrolRefData_ctor_PackageDataPatrol(void* mem);
void PatrolRefData_Copy(void* obj, void* from);
void BSCurrent_ActionArray_dtor(void* obj);
void ExtraActivateRef_Copy(BSExtraData* to, BSExtraData* from);
void ExtraReflectedRefs_Copy(BSExtraData* to, BSExtraData* from);
void ExtraReflectorRefs_Copy(BSExtraData* to, BSExtraData* from);
void ExtraLitWaterRefs_Copy(BSExtraData* to, BSExtraData* from);
void ExtraWaterLightRefs_Copy(BSExtraData* to, BSExtraData* from);
void ExtraKeywords_Copy(BSExtraData* to, BSExtraData* from);
void ExtraInstanceData_Copy(BSExtraData* to, BSExtraData* from);
void ExtraTextDisplayData_SetCustomName_ExtraDataObjects(BSExtraData* to, BSExtraData* from);
void ExtraCulledBone_AddCulledBone(BSExtraData* to, void** a, void** b);
void BSSimpleList_ExtraFollowerSwimBreadcrumb_RemoveAll(RefNode* node, void* a, void* b);
void BSSimpleList_ExtraFollowerSwimBreadcrumb_AddTail(RefNode* list, RefNode* from, void* a, void* b);
void ExtraLinkedRef_ForEachPair_lambda_92fe5861(BSExtraData* src, ExtraDataList** list, bool flag);
void* ExtraPoison_QPoison(BSExtraData* src);
void* BGSPrimitive_Copy(void* p);
void* BSFixedString_QString(void* p);
BSExtraData* BGSObjectInstanceExtra_MakeCopy(BSExtraData* src);
BSExtraData* ExtraDataList_GetOrCreateExtraFollowerSwimBreadcrumbs(ExtraDataList* list);

void ExtraDataList_SetActionFlag(ExtraDataList* list, uint8_t v);
void ExtraDataList_SetGlobal(ExtraDataList* list, void* v);
void ExtraDataList_SetRank(ExtraDataList* list, uint32_t v);
void ExtraDataList_SetModRank(ExtraDataList* list, uint32_t v);
void ExtraDataList_SetUniqueID(ExtraDataList* list, uint16_t a, uint32_t b);
void ExtraDataList_SetCount(ExtraDataList* list, uint16_t v);
void ExtraDataList_SetAmmoCount(ExtraDataList* list, uint32_t v);
void ExtraDataList_SetShouldWear(ExtraDataList* list, bool v);
void ExtraDataList_SetFavorite(ExtraDataList* list, uint8_t v);
void ExtraDataList_SetSeedIndex(ExtraDataList* list, uint8_t v);
void ExtraDataList_SetHealthPerc(ExtraDataList* list, float v);
void ExtraDataList_SetTimeLeft(ExtraDataList* list, float v);
void ExtraDataList_SetCurrentCharge(ExtraDataList* list, float v);
void ExtraDataList_SetScale(ExtraDataList* list, float v);
void ExtraDataList_SetLockPtr(ExtraDataList* list, REFR_LOCK* v);
void ExtraDataList_SetRadioData(ExtraDataList* list, void* v);
void ExtraDataList_SetTeleportPtr(ExtraDataList* list, void* v);
void ExtraDataList_SetTeleportNameMessage(ExtraDataList* list, void* v);
void ExtraDataList_SetMapMarkerPtr(ExtraDataList* list, void* v);
void ExtraDataList_SetPackageStartLocation(ExtraDataList* list, TESWorldSpace* world, TESObjectCELL* cell, void* pos, float z);
void ExtraDataList_SetRagDollDataFromCopy(ExtraDataList* list, void* v);
void ExtraDataList_SetDistantDataNormal(ExtraDataList* list, void* v);
void ExtraDataList_AddFollowersUnchecked(ExtraDataList* list, BSExtraData* v);
void ExtraDataList_AddOverrideRangeExtra(ExtraDataList* list, float a, float b);
void ExtraDataList_SetHeadTrackTargetExtra(ExtraDataList* list, uint32_t* v);
void ExtraDataList_SetPoison(ExtraDataList* list, void* a, uint32_t b);
void ExtraDataList_SetEnchantmentData(ExtraDataList* list, void* a, uint16_t b, uint8_t c);
void ExtraDataList_SetItemDropper(ExtraDataList* list, uint32_t* v);
void ExtraDataList_SetCell3D(ExtraDataList* list, void* v);
void ExtraDataList_SetWaterType(ExtraDataList* list, void* v);
void ExtraDataList_AddLocationRefType(ExtraDataList* list, void* v);
void ExtraDataList_SetLeveledItemBase(ExtraDataList* list, void* v);
void ExtraDataList_SetMusicType(ExtraDataList* list, void* v);
void ExtraDataList_SetAcousticSpace(ExtraDataList* list, void* v);
void ExtraDataList_SetSkyRegion(ExtraDataList* list, void* v);
void ExtraDataList_SetImageSpace(ExtraDataList* list, void* v);
void ExtraDataList_SetReferenceHandles(ExtraDataList* list, uint32_t* a, uint32_t* b);
void ExtraDataList_SetPackageExtra(ExtraDataList* list, void* a, uint32_t b, uint32_t* c, uint8_t d, uint8_t e, uint8_t f);
void ExtraDataList_SetTrespassPackageExtra(ExtraDataList* list, void* v);
void ExtraDataList_SetRunOnceExtraPackage(ExtraDataList* list, void* item, uint8_t flag);
void ExtraDataList_SetOriginalReferenceExtra(ExtraDataList* list, uint32_t* v);
void ExtraDataList_SetEnableStateParent(ExtraDataList* list, uint32_t* v);
void ExtraDataList_SetAttachRef(ExtraDataList* list, uint32_t* v);
void ExtraDataList_SetRandomTeleportMarker(ExtraDataList* list, void* v);
void ExtraDataList_SetLinkedRefsTransient(ExtraDataList* list, uint8_t v);
void ExtraDataList_SetSpawnContainer(ExtraDataList* list, uint32_t* v);
void ExtraDataList_SetAcousticParent(ExtraDataList* list, uint32_t* v);
void ExtraDataList_SetEncounterZone(ExtraDataList* list, void* v);
void ExtraDataList_SetLocation(ExtraDataList* list, void* v);
void ExtraDataList_SetEmittanceSource(ExtraDataList* list, void* v);
void ExtraDataList_SetMultiBoundRef(ExtraDataList* list, void* v);
void ExtraDataList_SetMultiBoundData(ExtraDataList* list, void* v);
void ExtraDataList_SetLevCreaModifier(ExtraDataList* list, uint32_t v);
void ExtraDataList_SetRefractionPropertyExtra(ExtraDataList* list, bool a, float b);
void ExtraDataList_SetCanNotWear(ExtraDataList* list, bool v);
void ExtraDataList_SetTalkToPlayer(ExtraDataList* list, uint8_t v);
void ExtraDataList_SetRadius(ExtraDataList* list, float v);
void ExtraDataList_AddFactionChangesExtra_ExtraFactionChanges(ExtraDataList* list, BSExtraData* v);
void ExtraDataList_SetNavMeshPortal(ExtraDataList* list, BSExtraData* v);
void ExtraDataList_SetPrimitive(ExtraDataList* list, void* v);
void ExtraDataList_SetMultiBound(ExtraDataList* list, void* v);
void ExtraDataList_SetRoom(ExtraDataList* list, void* v);
void ExtraDataList_SetPatrolRefData(ExtraDataList* list, void* v);
void ExtraDataList_SetOcclusionShape(ExtraDataList* list, void* v);
void ExtraDataList_SetOcclusionPlaneLinkedRefData(ExtraDataList* list, OcclusionPlaneLinkedRefData* v);
void ExtraDataList_SetPortalLinkedRoomRef(ExtraDataList* list, int index, uint32_t* v);
void ExtraDataList_AddRoomLinkedRoomRef(ExtraDataList* list, uint32_t* v);
void ExtraDataList_SetRoomLightingTemplate(ExtraDataList* list, void* v);
void ExtraDataList_SetRoomImageSpace(ExtraDataList* list, void* v);
void ExtraDataList_SetCollisionData(ExtraDataList* list, CollisionData* v);
void ExtraDataList_SetExtraSayTopicInfoOnceADayExtra(ExtraDataList* list, void* v);
void ExtraDataList_SetPortal(ExtraDataList* list, NiRefObject* v);
void ExtraDataList_SetIgnoredBySandbox(ExtraDataList* list, bool v);
void ExtraDataList_AddAliasToExtraInstanceArray(ExtraDataList* list, void* a, void* b, void* c);
void ExtraDataList_SetLightFOV(ExtraDataList* list, float v);
void ExtraDataList_SetLightFade(ExtraDataList* list, float v);
void ExtraDataList_SetLightEndDistanceCap(ExtraDataList* list, float v);
void ExtraDataList_SetLightShadowDepthBias(ExtraDataList* list, float v);
void ExtraDataList_SetLightSpotNearClip(ExtraDataList* list, float v);
void ExtraDataList_SetLightVolumetricIntensity(ExtraDataList* list, float v);
void ExtraDataList_SetSceneExtra(ExtraDataList* list, void* v);
void ExtraDataList_SetHeadTrackingWeight(ExtraDataList* list, float v);
void ExtraDataList_SetFavorCost(ExtraDataList* list, float v);
void ExtraDataList_SetStartingWorldOrCell(ExtraDataList* list, void* v);
void ExtraDataList_SetAlphaCutoff(ExtraDataList* list, uint8_t a, uint8_t b);
void ExtraDataList_SetHorse(ExtraDataList* list, uint32_t* v);
void ExtraDataList_SetForcedTarget(ExtraDataList* list, uint32_t* v);
void ExtraDataList_SetLockList(ExtraDataList* list, void* v);
void ExtraDataList_SetForcedLandingMarker(ExtraDataList* list, uint32_t* v);
void ExtraDataList_SetWaterEnvMap(ExtraDataList* list, void* v);
void ExtraDataList_SetWater(ExtraDataList* list, void* v);
void ExtraDataList_SetBendableSplineInfo(ExtraDataList* list, void* a, void* b, void* c, void* d);
void ExtraDataList_SetMaterialSwap(ExtraDataList* list, void* v);
void ExtraDataList_SetInteriorLODWorldSpace(ExtraDataList* list, void* v);
void ExtraDataList_SetGodRays(ExtraDataList* list, void* v);

static inline void CopyLinkFields(BSExtraData* to, BSExtraData* from)
{
    At<void*>(to, 0x20) = At<void*>(from, 0x20);
    At<void*>(to, 0x28) = At<void*>(from, 0x28);
    At<uint32_t>(to, 0x30) = At<uint32_t>(from, 0x30);
}

struct EntrySlot
{
    BSExtraData* e;
};

void ExtraDataList::AddExtraCopy(BSExtraData* src)
{
    uint32_t handle = 0;
    EntrySlot slot;
    BSExtraData*& e = slot.e;
    ContextSave save;
    if (!src)
        return;
    if (!ExtraDataList_IsCopyableExtra(src))
        return;
    save.Enter(0x5e);
    switch (src->type)
    {
    case 0x95:
    {
        ExtraFromAlias* e = (ExtraFromAlias*)ExtraDataList_GetExtraData(this, 0x95);
        if (!e)
        {
            e = new ExtraFromAlias();
            ExtraDataList_AddExtra(this, e);
        }
        e->quest = ((ExtraFromAlias*)src)->quest;
        e->alias = ((ExtraFromAlias*)src)->alias;
        break;
    }
    case 0x4b:
    {
        e = ExtraDataList_GetExtraData(this, 0x4b);
        if (!e)
        {
            void* mem = AllocateDefaultAlignedBytes(0x40);
            if (mem)
                e = ExtraEditorRefMoveData_ctor(mem, 0);
            else
                e = 0;
            ExtraDataList_AddExtra(this, e);
        }
        At<uint32_t>(e, 0x30) = At<uint32_t>(src, 0x30);
        At<uint32_t>(e, 0x34) = At<uint32_t>(src, 0x34);
        At<uint32_t>(e, 0x38) = At<uint32_t>(src, 0x38);
        At<uint32_t>(e, 0x18) = At<uint32_t>(src, 0x18);
        At<uint32_t>(e, 0x1c) = At<uint32_t>(src, 0x1c);
        At<uint32_t>(e, 0x20) = At<uint32_t>(src, 0x20);
        At<uint32_t>(e, 0x24) = At<uint32_t>(src, 0x24);
        At<uint32_t>(e, 0x28) = At<uint32_t>(src, 0x28);
        At<uint32_t>(e, 0x2c) = At<uint32_t>(src, 0x2c);
        break;
    }
    case 0xd:
        ExtraDataList_SetActionFlag(this, At<uint8_t>(src, 0x18));
        break;
    case 0x21:
    {
        ExtraOwnership* e = (ExtraOwnership*)ExtraDataList_GetExtraData(this, 0x21);
        if (!e)
        {
            e = new ExtraOwnership();
            ExtraDataList_AddExtra(this, e);
        }
        e->data.owner = ((ExtraOwnership*)src)->data.owner;
        e->data.rank = ((ExtraOwnership*)src)->data.rank;
        e->data.flag = ((ExtraOwnership*)src)->data.flag;
        break;
    }
    case 0x22:
        ExtraDataList_SetGlobal(this, At<void*>(src, 0x18));
        break;
    case 0x23:
        ExtraDataList_SetRank(this, At<uint32_t>(src, 0x18));
        break;
    case 0xc9:
        ExtraDataList_SetModRank(this, At<uint32_t>(src, 0x18));
        break;
    case 0x9f:
        ExtraDataList_SetUniqueID(this, At<uint16_t>(src, 0x18), At<uint32_t>(src, 0x1c));
        break;
    case 0x24:
        ExtraDataList_SetCount(this, At<uint16_t>(src, 0x18));
        break;
    case 0x6a:
        ExtraDataList_SetAmmoCount(this, At<uint32_t>(src, 0x18));
        break;
    case 0x96:
        ExtraDataList_SetShouldWear(this, true);
        break;
    case 0x49:
        ExtraDataList_SetFavorite(this, At<uint8_t>(src, 0x18));
        break;
    case 0x8e:
        if (!ExtraDataList_GetExtraData(this, 0x8e))
            ExtraDataList_AddExtra(this, new ExtraOutfitItem(At<uint32_t>(src, 0x18)));
        break;
    case 0x30:
        ExtraDataList_SetSeedIndex(this, At<uint8_t>(src, 0x18));
        break;
    case 0x2e:
        SetLeveledItem(At<uint32_t>(src, 0x18));
        break;
    case 0x25:
        ExtraDataList_SetHealthPerc(this, At<float>(src, 0x18));
        break;
    case 0x27:
        ExtraDataList_SetTimeLeft(this, At<float>(src, 0x18));
        break;
    case 0x28:
        ExtraDataList_SetCurrentCharge(this, At<float>(src, 0x18));
        break;
    case 0x2f:
        ExtraDataList_SetScale(this, At<float>(src, 0x18));
        break;
    case 0x2a:
    {
        REFR_LOCK* info = new REFR_LOCK();
        *info = *At<REFR_LOCK*>(src, 0x18);
        ExtraDataList_SetLockPtr(this, info);
        break;
    }
    case 0x64:
        ExtraDataList_SetRadioData(this, &At<void*>(src, 0x18));
        break;
    case 0x2b:
    {
        void* made = 0;
        void* mem = AllocateDefaultAlignedBytes(0x28);
        if (mem)
            made = DoorTeleportData_ctor(mem);
        DoorTeleportData_Copy(made, At<void*>(src, 0x18));
        ExtraDataList_SetTeleportPtr(this, made);
        break;
    }
    case 0xa8:
        ExtraDataList_SetTeleportNameMessage(this, At<void*>(src, 0x18));
        break;
    case 0x2c:
    {
        void* made = 0;
        void* mem = AllocateDefaultAlignedBytes(0x18);
        if (mem)
            made = MapMarkerData_ctor(mem);
        MapMarkerData_Copy(made, At<void*>(src, 0x18));
        ExtraDataList_SetMapMarkerPtr(this, made);
        break;
    }
    case 0x18:
    {
        TESWorldSpace* world = dynamic_cast<TESWorldSpace*>(At<TESForm*>(src, 0x18));
        TESObjectCELL* cell = dynamic_cast<TESObjectCELL*>(At<TESForm*>(src, 0x18));
        ExtraDataList_SetPackageStartLocation(this, world, cell, &At<float>(src, 0x20), At<float>(src, 0x2c));
        break;
    }
    case 0x14:
        ExtraDataList_SetRagDollDataFromCopy(this, At<void*>(src, 0x18));
        break;
    case 0x13:
        ExtraDataList_SetDistantDataNormal(this, &At<void*>(src, 0x18));
        break;
    case 0x1d:
        ExtraDataList_AddFollowersUnchecked(this, src);
        break;
    case 0x26:
        ExtraDataList_AddOverrideRangeExtra(this, At<float>(src, 0x18), At<float>(src, 0x1c));
        break;
    case 0x45:
        handle = At<uint32_t>(src, 0x18);
        ExtraDataList_SetHeadTrackTargetExtra(this, &handle);
        break;
    case 0x3e:
        ExtraDataList_SetPoison(this, ExtraPoison_QPoison(src), At<uint32_t>(src, 0x18));
        break;
    case 0x9b:
        ExtraDataList_SetEnchantmentData(this, At<void*>(src, 0x20), At<uint16_t>(src, 0x18), At<uint8_t>(src, 0x1a));
        break;
    case 0x38:
    {
        uint32_t h = At<uint32_t>(src, 0x18);
        ExtraDataList_SetItemDropper(this, &h);
        break;
    }
    case 0x2:
        ExtraDataList_SetCell3D(this, At<void*>(src, 0x18));
        break;
    case 0x3:
        ExtraDataList_SetWaterType(this, At<void*>(src, 0x18));
        break;
    case 0x8b:
    {
        ExtraDataList_RemoveExtra_uchar(this, 0x8b);
        ArrayView<void*>* refs = &At<ArrayView<void*> >(src, 0x18);
        for (void** it = refs->begin(), **last = refs->end(); it != last; ++it)
            ExtraDataList_AddLocationRefType(this, *it);
        break;
    }
    case 0x90:
        ExtraDataList_SetLeveledItemBase(this, At<void*>(src, 0x18));
        break;
    case 0x7:
        ExtraDataList_SetMusicType(this, At<void*>(src, 0x18));
        break;
    case 0x7d:
        ExtraDataList_SetAcousticSpace(this, At<void*>(src, 0x18));
        break;
    case 0x8:
        ExtraDataList_SetSkyRegion(this, At<void*>(src, 0x18));
        break;
    case 0x56:
        ExtraDataList_SetImageSpace(this, At<void*>(src, 0x18));
        break;
    case 0x1c:
    {
        uint32_t second = At<uint32_t>(src, 0x1c);
        uint32_t first = At<uint32_t>(src, 0x18);
        ExtraDataList_SetReferenceHandles(this, &first, &second);
        break;
    }
    case 0x19:
    {
        uint32_t h = At<uint32_t>(src, 0x24);
        ExtraDataList_SetPackageExtra(this, At<void*>(src, 0x18), At<uint32_t>(src, 0x20), &h, At<uint8_t>(src, 0x28),
                      At<uint8_t>(src, 0x29), At<uint8_t>(src, 0x2a));
        break;
    }
    case 0x1a:
        ExtraDataList_SetTrespassPackageExtra(this, At<void*>(src, 0x18));
        break;
    case 0x1b:
        for (ItemNode* n = At<ItemNode*>(src, 0x18); n; n = n->next)
        {
            ItemEntry* item = n->item;
            if (item)
                ExtraDataList_SetRunOnceExtraPackage(this, item->item, item->flag);
        }
        break;
    case 0x20:
    {
        uint32_t h = At<uint32_t>(src, 0x18);
        ExtraDataList_SetOriginalReferenceExtra(this, &h);
        break;
    }
    case 0x36:
    {
        uint32_t h = At<uint32_t>(src, 0x1c);
        ExtraDataList_SetEnableStateParent(this, &h);
        uint8_t state = At<uint8_t>(src, 0x18);
        BSExtraData* e = ExtraDataList_GetExtraData(this, 0x36);
        if (e)
            At<uint8_t>(e, 0x18) = state;
        break;
    }
    case 0xac:
    {
        uint32_t h = At<uint32_t>(src, 0x18);
        ExtraDataList_SetAttachRef(this, &h);
        break;
    }
    case 0x3a:
        ExtraDataList_SetRandomTeleportMarker(this, At<void*>(src, 0x18));
        break;
    case 0x50:
        ExtraDataList_RemoveExtra_uchar(this, 0x50);
        if (At<uint32_t>(src, 0x30) != 0 || At<uint8_t>(src, 0x38) != 0)
        {
            ExtraDataList* target = this;
            ExtraLinkedRef_ForEachPair_lambda_92fe5861(src, &target, true);
            ExtraDataList_SetLinkedRefsTransient(this, At<uint8_t>(src, 0x38));
        }
        break;
    case 0x52:
    {
        BSExtraData* e = ExtraDataList_GetExtraData(this, 0x52);
        if (!e)
        {
            void* mem = AllocateDefaultAlignedBytes(0x30);
            if (mem)
                e = ExtraActivateRef_ctor(mem);
            else
                e = 0;
            ExtraDataList_AddExtra(this, e);
        }
        ExtraActivateRef_Copy(e, src);
        break;
    }
    case 0x61:
    {
        BSExtraData* e = ExtraDataList_GetExtraData(this, 0x61);
        if (!e)
        {
            void* mem = AllocateDefaultAlignedBytes(0x30);
            if (mem)
                e = ExtraReflectedRefs_ctor(mem);
            else
                e = 0;
            ExtraDataList_AddExtra(this, e);
        }
        ExtraReflectedRefs_Copy(e, src);
        break;
    }
    case 0x62:
    {
        BSExtraData* e = ExtraDataList_GetExtraData(this, 0x62);
        if (!e)
        {
            void* mem = AllocateDefaultAlignedBytes(0x30);
            if (mem)
                e = ExtraReflectorRefs_ctor(mem);
            else
                e = 0;
            ExtraDataList_AddExtra(this, e);
        }
        ExtraReflectorRefs_Copy(e, src);
        break;
    }
    case 0x81:
    {
        BSExtraData* e = ExtraDataList_GetExtraData(this, 0x81);
        if (!e)
        {
            e = new ExtraLitWaterRefs();
            ExtraDataList_AddExtra(this, e);
        }
        ExtraLitWaterRefs_Copy(e, src);
        break;
    }
    case 0x80:
    {
        BSExtraData* e = ExtraDataList_GetExtraData(this, 0x80);
        if (!e)
        {
            e = new ExtraWaterLightRefs();
            ExtraDataList_AddExtra(this, e);
        }
        ExtraWaterLightRefs_Copy(e, src);
        break;
    }
    case 0x43:
    {
        uint32_t h = At<uint32_t>(src, 0x18);
        ExtraDataList_SetSpawnContainer(this, &h);
        break;
    }
    case 0xbc:
    {
        uint32_t h = At<uint32_t>(src, 0x18);
        ExtraDataList_SetAcousticParent(this, &h);
        break;
    }
    case 0x70:
        ExtraDataList_SetEncounterZone(this, At<void*>(src, 0x18));
        break;
    case 0x89:
        ExtraDataList_SetLocation(this, At<void*>(src, 0x18));
        break;
    case 0x63:
        ExtraDataList_SetEmittanceSource(this, At<void*>(src, 0x18));
        break;
    case 0x60:
        ExtraDataList_SetMultiBoundRef(this, At<void*>(src, 0x18));
        break;
    case 0x5f:
    {
        void* from = At<void*>(src, 0x18);
        void* made = 0;
        if (from)
        {
            void* mem = AllocateDefaultAlignedBytes(0xc);
            if (mem)
                made = MultiBoundMarkerData_ctor(mem);
            MultiBoundMarkerData_Copy(made, from);
        }
        ExtraDataList_SetMultiBoundData(this, made);
        break;
    }
    case 0x1e:
        ExtraDataList_SetLevCreaModifier(this, At<uint32_t>(src, 0x18));
        break;
    case 0x47:
        ExtraDataList_SetRefractionPropertyExtra(this, true, At<float>(src, 0x18));
        break;
    case 0x3d:
        ExtraDataList_SetCanNotWear(this, true);
        break;
    case 0x54:
        ExtraDataList_SetTalkToPlayer(this, At<uint8_t>(src, 0x18));
        break;
    case 0x59:
        ExtraDataList_SetRadius(this, At<float>(src, 0x18));
        break;
    case 0x5b:
        ExtraDataList_AddFactionChangesExtra_ExtraFactionChanges(this, src);
        break;
    case 0x57:
        ExtraDataList_SetNavMeshPortal(this, src);
        break;
    case 0x67:
        ExtraDataList_SetPrimitive(this, BGSPrimitive_Copy(At<void*>(src, 0x18)));
        break;
    case 0x5e:
        ExtraDataList_SetMultiBound(this, At<void*>(src, 0x18));
        break;
    case 0x75:
        ExtraDataList_SetRoom(this, At<void*>(src, 0x18));
        break;
    case 0x6b:
    {
        void* made = 0;
        void* mem = AllocateDefaultAlignedBytes(0x20);
        if (mem)
            made = PatrolRefData_ctor_PackageDataPatrol(mem);
        PatrolRefData_Copy(made, At<void*>(src, 0x18));
        ExtraDataList_SetPatrolRefData(this, made);
        break;
    }
    case 0x6d:
        ExtraDataList_SetOcclusionShape(this, At<void*>(src, 0x18));
        break;
    case 0x72:
    {
        OcclusionPlaneLinkedRefData* values = new OcclusionPlaneLinkedRefData();
        OcclusionPlaneLinkedRefData* from = At<OcclusionPlaneLinkedRefData*>(src, 0x18);
        values->a = from->a;
        values->b = from->b;
        values->c = from->c;
        values->d = from->d;
        ExtraDataList_SetOcclusionPlaneLinkedRefData(this, values);
        break;
    }
    case 0x73:
    {
        uint32_t* handles = At<uint32_t*>(src, 0x18);
        for (int i = 0; i < 2; ++i)
        {
            uint32_t h = handles[i];
            ExtraDataList_SetPortalLinkedRoomRef(this, i, &h);
        }
        break;
    }
    case 0x77:
    {
        LinkData* data = At<LinkData*>(src, 0x18);
        for (HandleNode* n = &data->head; n && n->value; n = n->next)
        {
            uint32_t h = n->value;
            ExtraDataList_AddRoomLinkedRoomRef(this, &h);
        }
        uint8_t flag = data->flag != 0;
        BSExtraData* e = ExtraDataList_GetExtraData(this, 0x77);
        if (e)
            At<LinkData*>(e, 0x18)->flag = flag != 0;
        ExtraDataList_SetRoomLightingTemplate(this, data->first);
        ExtraDataList_SetRoomImageSpace(this, data->second);
        break;
    }
    case 0x6e:
    {
        CollisionData* kind = new CollisionData();
        kind->value = At<CollisionData*>(src, 0x18)->value;
        ExtraDataList_SetCollisionData(this, kind);
        break;
    }
    case 0x6f:
    {
        RefNode* n = At<RefNode*>(src, 0x18);
        while (n && n->item)
            ExtraDataList_SetExtraSayTopicInfoOnceADayExtra(this, n->item);
        break;
    }
    case 0x74:
    {
        NiRefObject* obj = At<NiRefObject*>(src, 0x18);
        if (obj)
        {
            _InterlockedIncrement(&obj->refCount);
            if (_InterlockedDecrement(&obj->refCount) == 0)
                obj->DeleteThis();
        }
        ExtraDataList_SetPortal(this, obj);
        break;
    }
    case 0x7c:
        ExtraDataList_SetIgnoredBySandbox(this, true);
        break;
    case 0x87:
    {
        e = ExtraDataList_GetOrCreateExtraFollowerSwimBreadcrumbs(this);
        At<uint32_t>(e, 0x1c) = At<uint32_t>(src, 0x1c);
        At<uint32_t>(e, 0x20) = At<uint32_t>(src, 0x20);
        At<uint32_t>(e, 0x24) = At<uint32_t>(src, 0x24);
        At<uint32_t>(e, 0x28) = At<uint32_t>(src, 0x28);
        At<uint32_t>(e, 0x18) = At<uint32_t>(src, 0x18);
        RefNode* refs = &At<RefNode>(e, 0x30);
        while (refs->next)
        {
            RefNode* node = refs->next;
            RefNode* after = node->next;
            node->next = 0;
            RefNode* dead = refs->next;
            if (dead)
            {
                BSSimpleList_ExtraFollowerSwimBreadcrumb_RemoveAll(dead, 0, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Instance_cbuffer.Deallocate(dead, false);
            }
            refs->next = after;
        }
        refs->item = 0;
        for (RefNode* n = &At<RefNode>(src, 0x30); n; n = n->next)
        {
            if (n->item)
                BSSimpleList_ExtraFollowerSwimBreadcrumb_AddTail(refs, n, 0, 0);
        }
        break;
    }
    case 0x88:
        ExtraDataList_RemoveExtra_uchar(this, 0x88);
        for (uint32_t i = 0; i < At<uint32_t>(src, 0x28); ++i)
        {
            Triple* item = &At<Triple*>(src, 0x18)[i];
            ExtraDataList_AddAliasToExtraInstanceArray(this, item->a, item->b, item->c);
        }
        break;
    case 0x99:
    {
        BSExtraData* e = ExtraDataList_GetExtraData(this, 0x99);
        if (e)
        {
            CopyLinkFields(e, src);
            ExtraTextDisplayData_SetCustomName_ExtraDataObjects(e, src);
            goto merge_flags;
        merge_flags:
            e->flags |= src->flags;
        }
        else
        {
            BSExtraData* made = 0;
            void* mem = AllocateDefaultAlignedBytes(0x48);
            if (mem)
                made = ExtraTextDisplayData_ctor_BGSMessage(mem, At<void*>(src, 0x20), At<void*>(src, 0x28), At<uint32_t>(src, 0x30));
            ExtraTextDisplayData_SetCustomName_ExtraDataObjects(made, src);
            made->flags |= src->flags;
            ExtraDataList_AddExtra(this, made);
        }
        break;
    }
    case 0x91:
        ExtraDataList_SetLightFOV(this, At<float>(src, 0x18));
        ExtraDataList_SetLightFade(this, At<float>(src, 0x1c));
        ExtraDataList_SetLightEndDistanceCap(this, At<float>(src, 0x20));
        ExtraDataList_SetLightShadowDepthBias(this, At<float>(src, 0x24));
        ExtraDataList_SetLightSpotNearClip(this, At<float>(src, 0x28));
        ExtraDataList_SetLightVolumetricIntensity(this, At<float>(src, 0x2c));
        break;
    case 0x92:
        ExtraDataList_SetSceneExtra(this, At<void*>(src, 0x18));
        break;
    case 0x94:
        ExtraDataList_SetHeadTrackingWeight(this, At<float>(src, 0x18));
        break;
    case 0x97:
        ExtraDataList_SetFavorCost(this, At<float>(src, 0x18));
        break;
    case 0x48:
        ExtraDataList_SetStartingWorldOrCell(this, At<void*>(src, 0x18));
        break;
    case 0x9a:
        ExtraDataList_SetAlphaCutoff(this, At<uint8_t>(src, 0x18), At<uint8_t>(src, 0x19));
        break;
    case 0x7b:
    {
        uint32_t h = At<uint32_t>(src, 0x18);
        ExtraDataList_SetHorse(this, &h);
        break;
    }
    case 0x9d:
    {
        uint32_t h = At<uint32_t>(src, 0x18);
        ExtraDataList_SetForcedTarget(this, &h);
        break;
    }
    case 0xa3:
        ExtraDataList_SetLockList(this, At<void*>(src, 0x18));
        break;
    case 0xa4:
    {
        uint32_t h = At<uint32_t>(src, 0x18);
        ExtraDataList_SetForcedLandingMarker(this, &h);
        break;
    }
    case 0xa6:
        ExtraDataList_SetWaterEnvMap(this, BSFixedString_QString(&At<void*>(src, 0x20)));
        break;
    case 0x35:
        ExtraDataList_AddExtra(this, BGSObjectInstanceExtra_MakeCopy(src));
        break;
    case 0xaa:
    {
        ExtraDataList_SetWater(this, At<void*>(src, 0x18));
        BSExtraData* e = ExtraDataList_GetExtraData(this, 0xaa);
        if (!e)
        {
            TextData* text = At<TextData*>(src, 0x20);
            if (!text || text->size == 0)
                break;
            void* mem = AllocateDefaultAlignedBytes(0x28);
            if (mem)
                e = ExtraWaterData_ctor(mem, 0);
            else
                e = 0;
            ExtraDataList_AddExtra(this, e);
            if (!e)
                break;
        }
        void* old = At<void*>(e, 0x20);
        if (old)
        {
            BSCurrent_ActionArray_dtor(old);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(old, false);
        }
        void* copy = 0;
        if (At<TextData*>(src, 0x20) && At<TextData*>(src, 0x20)->used != 0)
        {
            copy = new TextCopy_BSCurrent_ActionArray_ctor_m128(At<TextData*>(src, 0x20)->c_str(), At<TextData*>(src, 0x20)->length(), 0x400);
        }
        At<void*>(e, 0x20) = copy;
        break;
    }
    case 0xb4:
        ExtraDataList_SetBendableSplineInfo(this, &At<uint32_t>(src, 0x1c), &At<uint32_t>(src, 0x18), &At<uint32_t>(src, 0x20),
                      &At<uint32_t>(src, 0x2c));
        break;
    case 0xc:
    {
        BSExtraData* e = ExtraDataList_GetExtraData(this, 0xc);
        if (!e)
        {
            void* mem = AllocateDefaultAlignedBytes(0x38);
            if (mem)
                e = ExtraKeywords_ctor(mem);
            else
                e = 0;
            ExtraDataList_AddExtra(this, e);
        }
        ExtraKeywords_Copy(e, src);
        break;
    }
    case 0xb9:
        ExtraDataList_SetMaterialSwap(this, At<void*>(src, 0x18));
        break;
    case 0xba:
    {
        BSExtraData* e = ExtraDataList_GetExtraData(this, 0xba);
        if (!e)
        {
            void* mem = AllocateDefaultAlignedBytes(0x28);
            if (mem)
                e = ExtraInstanceData_ctor_ExtraDataObjects(mem);
            else
                e = 0;
            ExtraDataList_AddExtra(this, e);
        }
        ExtraInstanceData_Copy(e, src);
        break;
    }
    case 0xa0:
    {
        ExtraFlags* e = (ExtraFlags*)ExtraDataList_GetExtraData(this, 0xa0);
        if (!e)
        {
            e = new ExtraFlags();
            ExtraDataList_AddExtra(this, e);
        }
        e->value = ((ExtraFlags*)src)->value;
        break;
    }
    case 0xbe:
    {
        ExtraProjectedDecalData* e = (ExtraProjectedDecalData*)ExtraDataList_GetExtraData(this, 0xbe);
        if (!e)
        {
            e = new ExtraProjectedDecalData();
            ExtraDataList_AddExtra(this, e);
        }
        e->scale = ((ExtraProjectedDecalData*)src)->scale;
        break;
    }
    case 0xc0:
    {
        ExtraRadioReceiver* e = (ExtraRadioReceiver*)ExtraDataList_GetExtraData(this, 0xc0);
        if (!e)
        {
            e = new ExtraRadioReceiver();
            ExtraDataList_AddExtra(this, e);
        }
        e->data = ((ExtraRadioReceiver*)src)->data;
        break;
    }
    case 0x82:
    {
        ExtraRadioRepeater* e = (ExtraRadioRepeater*)ExtraDataList_GetExtraData(this, 0x82);
        if (!e)
        {
            e = new ExtraRadioRepeater();
            ExtraDataList_AddExtra(this, e);
        }
        *e = *(ExtraRadioRepeater*)src;
        break;
    }
    case 0xc1:
    {
        BSExtraData* e = ExtraDataList_GetExtraData(this, 0xc1);
        if (!e)
        {
            void* mem = AllocateDefaultAlignedBytes(0x30);
            if (mem)
                e = ExtraCulledBone_ctor_ExtraDataList(mem);
            else
                e = 0;
            ExtraDataList_AddExtra(this, e);
        }
        ArrayView<Pair>* pairs = &At<ArrayView<Pair> >(src, 0x18);
        for (Pair* it = pairs->begin(), *last = pairs->end(); it != last; ++it)
            ExtraCulledBone_AddCulledBone(e, &it->a, &it->b);
        break;
    }
    case 0xc2:
    {
        ExtraActorValueStorage* e = (ExtraActorValueStorage*)ExtraDataList_GetExtraData(this, 0xc2);
        if (!e)
        {
            e = new ExtraActorValueStorage();
            ExtraDataList_AddExtra(this, e);
        }
        e->storage.CopyArraysLocked(((ExtraActorValueStorage*)src)->storage);
        break;
    }
    case 0xca:
    {
        ExtraDataList_SetInteriorLODWorldSpace(this, At<void*>(src, 0x18));
        BSExtraData* e = ExtraDataList_GetExtraData(this, 0xca);
        if (e)
        {
            At<uint32_t>(e, 0x20) = At<uint32_t>(src, 0x20);
            At<uint32_t>(e, 0x24) = At<uint32_t>(src, 0x24);
            At<uint32_t>(e, 0x28) = At<uint32_t>(src, 0x28);
        }
        break;
    }
    case 0x76:
        ExtraDataList_SetGodRays(this, At<void*>(src, 0x18));
        break;
    }
    save.Restore();
}
}   // namespace ns_ExtraDataList_AddExtraCopy

// @f4 0x140082240  shared/extradata/ExtraDataList.cpp:2249
namespace ns_ExtraDataList_CopyList {
// src: PC_PDB_2019 0x140082240 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, the lock policies)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_EXTRADATA = 0x5e
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (brief
// 026's verified form, 0x141c95bc0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};


// src: PDB 1.10.155 (members; the size, 0x18)
class BaseExtraList
{
public:
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// src: PDB 1.10.155 (the reference count of the BSIntrusiveRefCounted base, members, methods; the size, 0x28). The lock
// is locked through a const list as well, so it is mutable.
class ExtraDataList
{
public:
    void RemoveAllCopyableExtra(bool abDelete);
    void AddExtraCopy(BSExtraData* apCopy);
    void CopyList(const ExtraDataList* apCopy);

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;
};

// Makes this list a copy of another (in the game's extra data memory context, with the other list locked for reading
// and this one for writing): the copyable extra data are removed first, then a copy of each of the other list's extra
// data is added. The memory context's other arguments do not reach the code: written false, __FILE__ and __LINE__.
void ExtraDataList::CopyList(const ExtraDataList* apCopy)
{
    AutoMemContext memContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> copyLock(apCopy->ExtraRWLock);
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> listLock(ExtraRWLock);
    RemoveAllCopyableExtra(true);
    if (apCopy)
    {
        for (BSExtraData* pExtra = apCopy->ExtraData.pHead; pExtra; pExtra = pExtra->pNext)
            AddExtraCopy(pExtra);
    }
}
}   // namespace ns_ExtraDataList_CopyList

// @f4 0x140082310  shared/extradata/ExtraDataList.cpp:2519
namespace ns_ExtraDataList_DuplicateExtraListForContainer {
// src: PC_PDB_2019 0x140082310
// ExtraDataList::DuplicateExtraListForContainer (Shared/ExtraData/ExtraDataList.cpp): copies into this list the extra
// data of apCopy that an item keeps when it moves into a container, holding apCopy's lock for reading and this list's
// lock for writing, with the extra-data memory context set.

extern __declspec(thread) uint32_t etMemContextS;   // this thread's memory context

// Switches the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};


// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSExtraData, reduced)
class BSExtraData
{
public:
    uint8_t GetType() const { return cType; }

    void* pVtable;             // 00
    BSExtraData* pNext;        // 08
    uint16_t usFlags;          // 10
    uint8_t cType;             // 12
};

// src: PC_PDB_2019 (BaseExtraList, reduced)
class BaseExtraList
{
public:
    BSExtraData* pHead;        // 00
    BSExtraData** ppTail;      // 08
    uint8_t* pFlags;           // 10
};

// src: PC_PDB_2019 (ExtraDataList, 40 bytes)
class ExtraDataList
{
public:
    enum
    {
        kMemoryContextExtraData = 0x5E
    };

    void AddExtraCopy(BSExtraData* apExtra);
    void DuplicateExtraListForContainer(ExtraDataList* apCopy);

    volatile uint32_t uiRefCount;     // 00 BSIntrusiveRefCounted
    BaseExtraList ExtraData;          // 08
    BSReadWriteLock ExtraRWLock;      // 20
};

void ExtraDataList::DuplicateExtraListForContainer(ExtraDataList* apCopy)
{
    BSAutoReadLock readLock(&apCopy->ExtraRWLock);
    BSAutoWriteLock writeLock(&ExtraRWLock);
    MemoryContextScope memoryContext(kMemoryContextExtraData);
    for (BSExtraData* pExtra = apCopy->ExtraData.pHead; pExtra; pExtra = pExtra->pNext)
    {
        switch (pExtra->GetType())
        {
        case 0x0C:
        case 0x1C:
        case 0x21:
        case 0x22:
        case 0x23:
        case 0x24:
        case 0x25:
        case 0x27:
        case 0x28:
        case 0x2E:
        case 0x2F:
        case 0x35:
        case 0x3D:
        case 0x3E:
        case 0x46:
        case 0x49:
        case 0x88:
        case 0x8E:
        case 0x96:
        case 0x99:
        case 0x9B:
        case 0x9F:
        case 0xC9:
            AddExtraCopy(pExtra);
            break;
        default:
            break;
        }
    }
}
}   // namespace ns_ExtraDataList_DuplicateExtraListForContainer

// @f4 0x140082610  shared/extradata/ExtraDataList.cpp:2476
namespace ns_ExtraDataList_ClearListFor {
// src: PC_PDB_2019 0x140082610 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, the lock policy)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_EXTRADATA = 0x5e
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (brief
// 026's verified form, 0x141c95bc0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the enumerator this function uses, with its literal value)
enum EXTRA_DATA_TYPE
{
    EXTRA_FLAGS = 0xa0
};

// src: PDB 1.10.155 (the flag values this function uses, with their literal values)
enum EXTRA_FLAGS_ENUM
{
    EXTRA_FLAGS_SHOULD_CLEAR_MASK = 13,
    EXTRA_FLAGS_DO_NOT_CLEAR_MASK = 0x20
};


// src: PDB 1.10.155 (member, QFlag and SetFlag with their parameters; the size, 0x20). QFlag and SetFlag as the game's
// own copies show them (0x1400b3ab0, 0x1400b5e30).
class ExtraFlags : public BSExtraData
{
public:
    bool QFlag(EXTRA_FLAGS_ENUM aeFlag) const { return (uiFlags & aeFlag) != 0; }

    void SetFlag(EXTRA_FLAGS_ENUM aeFlag, bool abSet)
    {
        if (abSet)
            uiFlags |= aeFlag;
        else
            uiFlags &= ~aeFlag;
    }

    unsigned int uiFlags;
};

// src: PDB 1.10.155 (members, ClearHasExtra and its parameter; the size, 0x18). ClearHasExtra as the game's own copy
// shows it (0x14007fea0): the type's bit in the flag bytes is cleared.
class BaseExtraList
{
public:
    void ClearHasExtra(unsigned char acType)
    {
        if (pFlags)
        {
            unsigned int uiIndex = acType >> 3;
            if (uiIndex < 27)
                pFlags[uiIndex] &= ~(1 << (acType & 7));
        }
    }

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// src: PDB 1.10.155 (the reference count of the BSIntrusiveRefCounted base, members, the enumeration, ShouldClearFor,
// ClearListFor and their parameters; the size, 0x28)
class ExtraDataList
{
public:
    enum CLEAR_FOR
    {
        CF_CONTAINER = 0,
        CF_REFERENCE = 1
    };

    static bool ShouldClearFor(EXTRA_DATA_TYPE aeType, CLEAR_FOR aeFor);
    void ClearListFor(CLEAR_FOR aeFor);

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// Takes out of the list (locked for writing, in the game's extra data memory context) every extra data that should be
// cleared for the given use, and the flag data that does not carry the do-not-clear flag; flag data that does has its
// clearable flags dropped and stays. Each removed one has its type's flag cleared, the tail kept right, and is deleted.
// The memory context's other arguments do not reach the code: written false, __FILE__ and __LINE__.
void ExtraDataList::ClearListFor(CLEAR_FOR aeFor)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> listLock(ExtraRWLock);
    AutoMemContext memContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    BSExtraData** ppLink = &ExtraData.pHead;
    for (BSExtraData* pExtra = *ppLink; pExtra; pExtra = *ppLink)
    {
        ExtraFlags* pFlagData = pExtra->cEtype == EXTRA_FLAGS ? static_cast<ExtraFlags*>(pExtra) : 0;
        if (ShouldClearFor(static_cast<EXTRA_DATA_TYPE>(pExtra->cEtype), aeFor) ||
            (pFlagData && !pFlagData->QFlag(EXTRA_FLAGS_DO_NOT_CLEAR_MASK)))
        {
            if (&pExtra->pNext == ExtraData.ppTail)
                ExtraData.ppTail = ppLink;
            *ppLink = pExtra->pNext;
            ExtraData.ClearHasExtra(pExtra->cEtype);
            delete pExtra;
        }
        else
        {
            if (pFlagData)
                pFlagData->SetFlag(EXTRA_FLAGS_SHOULD_CLEAR_MASK, false);
            ppLink = &pExtra->pNext;
        }
    }
}
}   // namespace ns_ExtraDataList_ClearListFor

// @f4 0x140082770  shared/extradata/ExtraDataList.cpp:2656
namespace ns_ExtraDataList_CompareList {
class BSExtraData
{
public:
	virtual ~BSExtraData();
	virtual bool CompareImpl(const BSExtraData* apRhs) const;		// vtable +0x08
	virtual bool IsNotEqual(const BSExtraData* apRhs) const;		// vtable +0x10

	// Extras of different types never compare equal.
	bool Compare(const BSExtraData* apRhs) const
	{
		bool bResult = true;
		if (type == apRhs->type)
			bResult = CompareImpl(apRhs);
		return bResult;
	}

	BSExtraData* pNext;		// +0x08
	uint16_t usFlags;		// +0x10
	uint8_t type;			// +0x12
	uint8_t ucPad;			// +0x13
};


class BSAutoReadLock
{
public:
	BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
	~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

	BSReadWriteLock* pLock;
};

class BaseExtraList
{
public:
	BSExtraData* pFirst;		// +0x00
	uint64_t ullUnk08;		// +0x08
	uint64_t ullUnk10;		// +0x10
};

class ExtraDataList : public BSIntrusiveRefCounted
{
public:
	bool CompareList(const ExtraDataList& arCompare, bool (*apQualifyingFn)(const BSExtraData*)) const;
	BSExtraData* GetExtraData(uint8_t aeType) const;

	BaseExtraList ExtraData;			// +0x08
	mutable BSReadWriteLock ExtraRWLock;		// +0x20
};

// The default extra-data filter, which CompareList recognises by address.
extern "C" bool ComparisonQualifiers_UIQualifier(const BSExtraData* apExtraData);

// src: PC_PDB_2019 0x140082770
bool ExtraDataList::CompareList(const ExtraDataList& arCompare, bool (*apQualifyingFn)(const BSExtraData*)) const
{
	bool bDifferent = (this != &arCompare);
	bool bDefaultFn = (apQualifyingFn == ComparisonQualifiers_UIQualifier);
	if (bDifferent)
	{
		const ExtraDataList* pThis = this;
		const ExtraDataList* pOther = &arCompare;
		BSAutoReadLock otherLock(&arCompare.ExtraRWLock);
		BSAutoReadLock thisLock(&ExtraRWLock);

		bool bSecondPass = false;
		bDifferent = false;
		for (;;)
		{
			for (const BSExtraData* pData = pThis->ExtraData.pFirst; pData && !bDifferent; pData = pData->pNext)
			{
				if (!apQualifyingFn(pData))
					continue;

				const BSExtraData* pFound = pOther->GetExtraData(pData->type);
				bDifferent = !pFound || (bDefaultFn ? pFound->IsNotEqual(pData) : pFound->Compare(pData));
			}
			if (bSecondPass || bDifferent)
				break;

			// Second pass: the same walk with the two lists exchanged.
			bSecondPass = true;
			const ExtraDataList* pTemp = pOther;
			pOther = pThis;
			pThis = pTemp;
		}
	}
	return bDifferent;
}
}   // namespace ns_ExtraDataList_CompareList

// @f4 0x140085d70  shared/extradata/ExtraDataList.cpp:6459
namespace ns_ExtraDataList_SetStartingPositionPtr {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};


template <class T>
struct BSAutoWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

enum EXTRA_DATA_TYPE {
    kExtraData_StartingPosition = 0x0e
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};


// src: PC_PDB_2019 (class name)
class ExtraStartingPosition : public BSExtraData {
public:
    explicit ExtraStartingPosition(TESObjectREFR* apObject);
    virtual ~ExtraStartingPosition();

    char pad18[0x38 - 0x18];
};

// src: PC_PDB_2019 (class and member names)
class BaseExtraList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);

    bool HasType(uint8_t aeType) const
    {
        if (!pPresenceBits)
            return false;
        return ((pPresenceBits[aeType >> 3] >> (aeType % 8)) & 1) != 0;
    }

    BSExtraData* GetByType(uint8_t aeType) const
    {
        BSExtraData* pFound = nullptr;
        if (HasType(aeType)) {
            for (BSExtraData* pExtra = pHead; pExtra && !pFound; pExtra = pExtra->pNext) {
                if (pExtra->ucType == aeType) {
                    pFound = pExtra;
                }
            }
        }
        return pFound;
    }

    BSExtraData* pHead;        // 00
    BSExtraData** ppTail;      // 08
    uint8_t* pPresenceBits;    // 10
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    ExtraStartingPosition* SetStartingPositionPtr(TESObjectREFR* apObject);

    uint64_t uiRefCount;           // 00
    BaseExtraList ExtraData;       // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x140085d70
ExtraStartingPosition* ExtraDataList::SetStartingPositionPtr(TESObjectREFR* apObject)
{
    ScopedMemoryContext context(94);
    BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> kLock(ExtraRWLock);
    ExtraStartingPosition* pExtra = static_cast<ExtraStartingPosition*>(ExtraData.GetByType(kExtraData_StartingPosition));
    if (!pExtra) {
        pExtra = new ExtraStartingPosition(apObject);
        ExtraData.AddExtra(pExtra);
    }
    return pExtra;
}
}   // namespace ns_ExtraDataList_SetStartingPositionPtr

// @f4 0x140086640  shared/extradata/ExtraDataList.cpp:5957
namespace ns_ExtraDataList_SetRadioData {
// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of its scope under a memory context and restores the previous one at scope exit (the
// game wraps these context switches in a scope object; the name is reasoned).
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// One piece of extra data on a reference.
class BSExtraData
{
public:
    explicit BSExtraData(unsigned char aeType) : pNext(0), usFlags(0), eType(aeType) {}
    virtual ~BSExtraData();

    // Extra data comes from the engine heap.
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem) { MemoryManager::Instance().Deallocate(pvMem, false); }

    BSExtraData*   pNext;     // 0x08
    unsigned short usFlags;   // 0x10
    unsigned char  eType;     // 0x12
};

// A reference's radio settings (layout from the 2019 PC symbols).
struct RADIO_DATA
{
    // Q14: the game clears the flag together with the three unused bytes after it (one 8-byte store with the float
    // before it), so the last four bytes are cleared as a whole here.
    RADIO_DATA() : fRadioStation(0.0f), fMinWeakSignalRange(0.0f), fMaxWeakSignalRange(0.0f) { uiIgnoreDistanceCheckAndPad = 0; }
    void Copy(RADIO_DATA* apSource);

    float fRadioStation;          // 0x0
    float fMinWeakSignalRange;    // 0x4
    float fMaxWeakSignalRange;    // 0x8
    union
    {
        bool bIgnoreDistanceCheck;                  // 0xC
        unsigned int uiIgnoreDistanceCheckAndPad;   // 0xC, the flag and its padding
    };
};

class ExtraRadioData : public BSExtraData
{
public:
    enum { EXTRA_RADIO_DATA = 0x64 };

    ExtraRadioData() : BSExtraData(EXTRA_RADIO_DATA) {}
    virtual ~ExtraRadioData();

    RADIO_DATA Data;   // 0x18
};

class ExtraDataList;

// ExtraDataList::GetByType. The shared map binds that name with BSExtraData as a struct, the other members with it as
// a class, so this one call goes through its address.
BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* apList, unsigned char aeType);

class ExtraDataList
{
public:
    enum { MEMORY_CONTEXT_EXTRA_DATA = 0x5E };

    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(unsigned char aeType);
    void SetRadioData(RADIO_DATA* apData);
};

// src: PC_PDB_2019 0x140086640
void ExtraDataList::SetRadioData(RADIO_DATA* apData)
{
    MemoryContextScope memoryContext(MEMORY_CONTEXT_EXTRA_DATA);
    if (apData)
    {
        ExtraRadioData* pExtra = static_cast<ExtraRadioData*>(ExtraDataList_GetExtraData(this, ExtraRadioData::EXTRA_RADIO_DATA));
        if (!pExtra)
        {
            pExtra = new ExtraRadioData;
            AddExtra(pExtra);
        }
        pExtra->Data.Copy(apData);
    }
    else
    {
        RemoveExtra(ExtraRadioData::EXTRA_RADIO_DATA);
    }
}
}   // namespace ns_ExtraDataList_SetRadioData

// @f4 0x140086740  shared/extradata/ExtraDataList.cpp:6668
namespace ns_ExtraDataList_SetOwnership {
// The thread's current memory context.
extern __declspec(thread) int etMemContextS;

// Switches the thread's memory context for the lifetime of the object.
struct MemoryContextTracker {
    explicit MemoryContextTracker(int context) : savedContext(etMemContextS) { etMemContextS = context; }
    ~MemoryContextTracker() { etMemContextS = savedContext; }

    int savedContext;
};

class BSExtraData;

class MemoryManager {
    friend class BSExtraData;

public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// The memory manager's storage and its initialisation fence.
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// Set while the thread is loading a save game.
extern __declspec(thread) bool TESDataHandler_bSaveLoad;

class TESForm;

// The form's virtual function table (only the slot used here is named).
struct TESFormVTable {
    void* earlierEntries[51];
    void* (*GetCreatedData)(TESForm* apThis);
};

class TESForm {
public:
    bool IsCreated() const;
    void* GetCreatedData() { return vtable->GetCreatedData(this); }

    TESFormVTable* vtable;
};

class BSExtraData {
public:
    static void* operator new(size_t auiSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(auiSize, 0, false);
    }
    static void operator delete(void*) {}

    explicit BSExtraData(uint8_t aucType) : pNext(0), usFlags(0), ucType(aucType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// The owner of a reference.
class ExtraOwnership : public BSExtraData {
public:
    ExtraOwnership() : BSExtraData(0x21), kData() {}
    virtual ~ExtraOwnership();

    void SetOwner(TESForm* apOwner);

    struct Data { Data() : pOwner(0), iRequiredRank(0), bNoCrime(false) {} TESForm* pOwner; int iRequiredRank; bool bNoCrime; };
    Data kData;
};

class ExtraDataList {
public:
    enum { kOwnership = 0x21 };

    BSExtraData* ExtraDataList_GetExtraData(uint8_t aucType);  // GetByType
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aucType);
    void SetOwnership(TESForm* apOwner, bool abNoCrime);
};

// Sets the owner of the reference, or removes the ownership extra for no owner.  src: PC_PDB_2019 0x140086740
void ExtraDataList::SetOwnership(TESForm* apOwner, bool abNoCrime)
{
    if (!TESDataHandler_bSaveLoad && apOwner && apOwner->IsCreated() && !apOwner->GetCreatedData())
        return;

    MemoryContextTracker tracker(0x5e);
    if (apOwner) {
        ExtraOwnership* pExtra = static_cast<ExtraOwnership*>(ExtraDataList_GetExtraData(kOwnership));
        if (!pExtra) {
            pExtra = new ExtraOwnership();
            AddExtra(pExtra);
        }
        pExtra->SetOwner(apOwner);
        pExtra->kData.bNoCrime = abNoCrime;
    } else {
        RemoveExtra(kOwnership);
    }
}
}   // namespace ns_ExtraDataList_SetOwnership

// @f4 0x140086b90  shared/extradata/ExtraDataList.cpp:7050
namespace ns_ExtraDataList_SetShouldWear {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};


template <class T>
struct BSAutoWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

enum EXTRA_DATA_TYPE {
    kExtraData_ShouldWear = 0x96
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

// src: PC_PDB_2019 (class name)
class ExtraShouldWear : public BSExtraData {
public:
    ExtraShouldWear();
    virtual ~ExtraShouldWear();
};

// src: PC_PDB_2019 (class and member names)
class BaseExtraList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    BSExtraData* UnlinkExtra(uint8_t aeType);

    bool HasType(uint8_t aeType) const
    {
        if (!pPresenceBits)
            return false;
        return ((pPresenceBits[aeType >> 3] >> (aeType % 8)) & 1) != 0;
    }

    BSExtraData* GetByType(uint8_t aeType) const
    {
        BSExtraData* pFound = nullptr;
        if (HasType(aeType)) {
            for (BSExtraData* pExtra = pHead; pExtra && !pFound; pExtra = pExtra->pNext) {
                if (pExtra->ucType == aeType) {
                    pFound = pExtra;
                }
            }
        }
        return pFound;
    }

    BSExtraData* pHead;        // 00
    BSExtraData** ppTail;      // 08
    uint8_t* pPresenceBits;    // 10
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    void SetShouldWear(bool abShould);
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);

    uint64_t uiRefCount;           // 00
    BaseExtraList ExtraData;       // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x140086b90
void ExtraDataList::SetShouldWear(bool abShould)
{
    ScopedMemoryContext context(94);
    if (abShould) {
        if (!ExtraData.HasType(kExtraData_ShouldWear))
            AddExtra(new ExtraShouldWear());
    } else {
        RemoveExtra(kExtraData_ShouldWear);
    }
}
}   // namespace ns_ExtraDataList_SetShouldWear

// @f4 0x140086d60  shared/extradata/ExtraDataList.cpp:7063
namespace ns_ExtraDataList_SetCanNotWear {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};


template <class T>
struct BSAutoWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

enum EXTRA_DATA_TYPE {
    kExtraData_CannotWear = 0x3d
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

// src: PC_PDB_2019 (class name)
class ExtraCannotWear : public BSExtraData {
public:
    ExtraCannotWear();
    virtual ~ExtraCannotWear();
};

// src: PC_PDB_2019 (class and member names)
class BaseExtraList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    BSExtraData* UnlinkExtra(uint8_t aeType);

    bool HasType(uint8_t aeType) const
    {
        if (!pPresenceBits)
            return false;
        return ((pPresenceBits[aeType >> 3] >> (aeType % 8)) & 1) != 0;
    }

    BSExtraData* GetByType(uint8_t aeType) const
    {
        BSExtraData* pFound = nullptr;
        if (HasType(aeType)) {
            for (BSExtraData* pExtra = pHead; pExtra && !pFound; pExtra = pExtra->pNext) {
                if (pExtra->ucType == aeType) {
                    pFound = pExtra;
                }
            }
        }
        return pFound;
    }

    BSExtraData* pHead;        // 00
    BSExtraData** ppTail;      // 08
    uint8_t* pPresenceBits;    // 10
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    void SetCanNotWear(bool abCantWear);
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);

    uint64_t uiRefCount;           // 00
    BaseExtraList ExtraData;       // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x140086d60
void ExtraDataList::SetCanNotWear(bool abCantWear)
{
    ScopedMemoryContext context(94);
    if (abCantWear) {
        if (!ExtraData.HasType(kExtraData_CannotWear))
            AddExtra(new ExtraCannotWear());
    } else {
        RemoveExtra(kExtraData_CannotWear);
    }
}
}   // namespace ns_ExtraDataList_SetCanNotWear

// @f4 0x140086fb0  shared/extradata/ExtraDataList.cpp:6808
namespace ns_ExtraDataList_SetCount {
extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
};

// src: PC_PDB_2019 (ExtraCount)
class ExtraCount : public BSExtraData
{
public:
    ExtraCount(short aiCount) throw();

    char unk08[0x10];   // 08 (BSExtraData fields)
    short iCount;       // 18
};

// src: PC_PDB_2019 (EXTRA_DATA_TYPE)
enum EXTRA_DATA_TYPE
{
    kCount = 0x24
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void SetCount(short aiCount);

    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(unsigned char aeType);
};

// src: PC_PDB_2019 (ExtraDataList::GetByType returns struct BSExtraData*; class-key mismatch, so called by address)
BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* apList, unsigned char aeType);

// src: PC_PDB_2019 0x140086fb0
void ExtraDataList::SetCount(short aiCount)
{
    MemoryContextScope scope(0x5e);
    if ((unsigned short)aiCount > 1) {
        ExtraCount* pCount = (ExtraCount*)ExtraDataList_GetExtraData(this, kCount);
        if (pCount)
            pCount->iCount = aiCount;
        else
            AddExtra(new ExtraCount(aiCount));
    } else {
        RemoveExtra(kCount);
    }
}
}   // namespace ns_ExtraDataList_SetCount

// @f4 0x140087090  shared/extradata/ExtraDataList.cpp:6826
namespace ns_ExtraDataList_SetTimeLeft {
class ExtraDataList;
class MemoryManager;
class ExtraDataList {
public:
    BSExtraData * AddExtra(BSExtraData *);
    BSExtraData * GetExtraData(unsigned char) const;
    void SetTimeLeft(float afTimeLeft);
};
class MemoryManager {
    friend class ExtraDataList;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;

uint64_t ExtraTimeLeft_ctor(uint8_t *, float);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140087090
void ExtraDataList::SetTimeLeft(float afTimeLeft)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v3;
    uint8_t *this_00;

    MemoryContextScope ctx0(0x5e);
    v3 = ((uint8_t *)(((ExtraDataList *)(self))->GetExtraData('\'')));
    if (v3 != (uint8_t *)0x0) {
        *(float *)(v3 + 0x18) = afTimeLeft;
    }
    else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x20, 0, false)));
        v3 = (uint8_t *)0x0;
        ((ExtraDataList *)(self))->AddExtra((BSExtraData *)((this_00 != (uint8_t *)0x0 ? (uint8_t *)ExtraTimeLeft_ctor(this_00,afTimeLeft) : v3)));
    }
    return;
}
}   // namespace ns_ExtraDataList_SetTimeLeft

// @f4 0x140087230  shared/extradata/ExtraDataList.cpp:6851
namespace ns_ExtraDataList_SetSoul {
class ExtraDataList;
class MemoryManager;
enum SOUL_LEVEL {};
class ExtraDataList {
public:
    BSExtraData * AddExtra(BSExtraData *);
    BSExtraData * GetExtraData(unsigned char) const;
    void SetSoul(SOUL_LEVEL aeVal);
};
class MemoryManager {
    friend class ExtraDataList;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;

uint64_t ExtraSoul_ctor(uint8_t *, uint32_t);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140087230
void ExtraDataList::SetSoul(SOUL_LEVEL aeVal)
{
    uint8_t *self = (uint8_t *)this;
    uint32_t a1 = (uint32_t)aeVal;
    uint8_t *v2;
    uint8_t *this_00;

    MemoryContextScope ctx0(0x5e);
    v2 = ((uint8_t *)(((ExtraDataList *)(self))->GetExtraData(0x9c)));
    if (v2 != (uint8_t *)0x0) {
        v2[0x18] = ((uint8_t)(a1));
    }
    else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x20, 0, false)));
        v2 = (uint8_t *)0x0;
        ((ExtraDataList *)(self))->AddExtra((BSExtraData *)((this_00 != (uint8_t *)0x0 ? (uint8_t *)ExtraSoul_ctor(this_00,a1) : v2)));
    }
    return;
}
}   // namespace ns_ExtraDataList_SetSoul

// @f4 0x140087740  shared/extradata/ExtraDataList.cpp:6971
namespace ns_ExtraDataList_EndCreatureAwakeSound {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_140087740
{
    explicit ScopedMemoryContext_140087740(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140087740() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSReadWriteLock
{
    void BSReadWriteLock_LockForWrite() throw();   // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140087740
{
    explicit BSAutoWriteLock_140087740(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForWrite(); }
    ~BSAutoWriteLock_140087740() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Removed_140087740
{
    virtual void* Delete(uint32_t flags);
};

struct BSExtraData
{
    char pad00[0x12];
    uint8_t type;           // 0x12
    char pad13[5];
    char payload[8];        // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();

    char pad00[8];
    char chain[0x18];       // 0x08
    BSReadWriteLock lock;   // 0x20
public:
    void EndCreatureAwakeSound();
};

void BSSoundHandle_Stop(void* payload) throw();
void BSSoundHandle_Release(void* payload, uint8_t flag) throw();
Removed_140087740* BaseExtraList_UnlinkExtra(void* chain, uint8_t type) throw();

void ExtraDataList::EndCreatureAwakeSound()
{
    ScopedMemoryContext_140087740 scope(0x5e);
    BSExtraData* extra = GetByType(0x79);
    if (extra)
    {
        BSSoundHandle_Stop(extra->payload);
        BSSoundHandle_Release(extra->payload, 1);
        BSAutoWriteLock_140087740 guard(&lock);
        Removed_140087740* removed = BaseExtraList_UnlinkExtra(chain, extra->type);
        if (removed)
            removed->Delete(1);
    }
}
}   // namespace ns_ExtraDataList_EndCreatureAwakeSound

// @f4 0x140087ab0  shared/extradata/ExtraDataList.cpp:7093
namespace ns_ExtraDataList_SetPackageStartLocation {
// The thread's current memory context.
extern __declspec(thread) int etMemContextS;

// Switches the thread's memory context for the lifetime of the object.
struct MemoryContextTracker {
    explicit MemoryContextTracker(int context) : savedContext(etMemContextS) { etMemContextS = context; }
    ~MemoryContextTracker() { etMemContextS = savedContext; }

    int savedContext;
};

class BSExtraData;

class MemoryManager {
    friend class BSExtraData;

public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// The memory manager's storage and its initialisation fence.
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


class TESWorldSpace;

class BSExtraData {
public:
    static void* operator new(size_t auiSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(auiSize, 0, false);
    }
    static void operator delete(void*) {}

    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// Where a package starts: a world space or interior cell, a point and a rotation.
class ExtraPackageStartLocation : public BSExtraData {
public:
    ExtraPackageStartLocation(TESWorldSpace* apWorld, TESObjectCELL* apIntCell, const NiPoint3& aPt, float afzrotation);
    virtual ~ExtraPackageStartLocation();

    TESForm* pWorldOrCell;
    NiPoint3 kPos;
    float fZRot;
};

class ExtraDataList {
public:
    enum { kPackageStartLocation = 0x18 };

    BSExtraData* ExtraDataList_GetExtraData(uint8_t aucType);  // GetByType
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetPackageStartLocation(TESWorldSpace* apWorld, TESObjectCELL* apIntCell, const NiPoint3& aPt, float afzrotation);
};

// Sets where the reference's package starts, adding the extra when needed.  src: PC_PDB_2019 0x140087ab0
void ExtraDataList::SetPackageStartLocation(TESWorldSpace* apWorld, TESObjectCELL* apIntCell, const NiPoint3& aPt, float afzrotation)
{
    MemoryContextTracker tracker(0x5e);
    ExtraPackageStartLocation* pExtra = static_cast<ExtraPackageStartLocation*>(ExtraDataList_GetExtraData(kPackageStartLocation));
    if (!pExtra) {
        AddExtra(new ExtraPackageStartLocation(apWorld, apIntCell, aPt, afzrotation));
    } else {
        pExtra->pWorldOrCell = apWorld ? reinterpret_cast<TESForm*>(apWorld) : apIntCell;
        pExtra->kPos = aPt;
    }
}
}   // namespace ns_ExtraDataList_SetPackageStartLocation

// @f4 0x1400881a0  shared/extradata/ExtraDataList.cpp:8076
namespace ns_ExtraDataList_AddToPlayerCrimeList {
// the per-thread memory context id
extern __declspec(thread) int etMemContextS;


class Crime;

class ExtraPlayerCrimeList : public BSExtraData
{
public:
    ExtraPlayerCrimeList(Crime* pCrime);

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pv) { MemoryManager::Instance().Deallocate(pv, false); }

    BSSimpleList<Crime*>* pList;
};

struct MemoryContextGuard
{
    MemoryContextGuard(int iContext) : iOld(etMemContextS) { etMemContextS = iContext; }
    ~MemoryContextGuard() { etMemContextS = iOld; }

    int iOld;
};

class ExtraDataList
{
public:
    bool RemoveExtra(unsigned char ucType);
    BSExtraData* GetExtraData(unsigned char ucType) const;
    BSExtraData* AddExtra(BSExtraData* pExtra);
    void AddToPlayerCrimeList(Crime* pCrime, float fUnused);
};

template <class T>
struct SimpleListNode : public BSSimpleList<T>
{
    SimpleListNode(T item)
    {
        this->m_item = item;
        this->m_pkNext = 0;
    }

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pv) { MemoryManager::Instance().Deallocate(pv, false); }
};

template <class T>
__forceinline bool ListFind(const BSSimpleList<T>* pList, T item)
{
    for (const BSSimpleList<T>* pNode = pList; pNode; pNode = pNode->m_pkNext)
    {
        if (pNode->m_item == item)
            return true;
    }
    return false;
}

template <class T>
__forceinline void ListAddHead(BSSimpleList<T>* pList, T item)
{
    if (pList->m_item)
    {
        BSSimpleList<T>* pNode = new SimpleListNode<T>(pList->m_item);
        pNode->m_pkNext = pList->m_pkNext;
        pList->m_pkNext = pNode;
    }
    pList->m_item = item;
}

// src: PC_PDB_2019 0x1400881a0
void ExtraDataList::AddToPlayerCrimeList(Crime* apCrime, float fUnused)
{
    MemoryContextGuard kGuard(0x5e);
    ExtraPlayerCrimeList* pExtra = static_cast<ExtraPlayerCrimeList*>(GetExtraData(0x34));
    if (!pExtra)
    {
        AddExtra(new ExtraPlayerCrimeList(apCrime));
    }
    else if (!ListFind(pExtra->pList, apCrime) && apCrime)
    {
        ListAddHead(pExtra->pList, apCrime);
    }
}
}   // namespace ns_ExtraDataList_AddToPlayerCrimeList

// @f4 0x1400894f0  shared/extradata/ExtraDataList.cpp:11437
namespace ns_ExtraDataList_ClearMatchingTextData {
class BGSMessage;
class TESQuest;
class TESBoundObject;
class BGSObjectInstanceExtra;
class TBO_InstanceData;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* pObject;
    RefCount* pRefCount;
};

class BSExtraData {
public:
    virtual ~BSExtraData();

    uint32_t flags;
    uint32_t reserved;
    uint16_t type;
    uint8_t typeIndex;
    uint8_t padding[5];
};

// Restores the thread's allocation context when this scope ends.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t context)
        : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~ScopedMemoryContext() { etMemContextS = previousContext; }

    uint32_t previousContext;
};

class BGSObjectInstanceExtra : public BSExtraData {};

class ExtraTextData : public BSExtraData {
public:
    uint8_t reservedText[8];
    BGSMessage* pDisplayNameText;
    TESQuest* pOwnerQuest;
};

class ExtraTextDisplayData : public BSExtraData {
public:
    uint8_t reservedDisplay[8];
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> instanceData;
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t type) const;
    BSExtraData* UnlinkExtra(uint8_t type);

    BSSimpleList<BSExtraData*> extraList;
    uint32_t count;
};


template <>
struct BSAutoLockDefaultPolicy<BSReadWriteLock> {
    static void Lock(BSReadWriteLock& lock) { lock.LockForWrite(); }
    static void Unlock(BSReadWriteLock& lock) { lock.UnlockWrite(); }
};


class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BSExtraData* GetExtraData(uint8_t type) const;
    void ClearMatchingTextData(BGSMessage* apDisplayNameText, TESQuest* apOwnerQuest, TESBoundObject* apObject);
    void SetDisplayNameFromInstanceData(BGSObjectInstanceExtra* apInstanceExtra,
        TESBoundObject* apObject,
        const BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>& aInstanceData);

    BaseExtraList Extra;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 0x1400894f0
void ExtraDataList::ClearMatchingTextData(BGSMessage* apDisplayNameText,
    TESQuest* apOwnerQuest, TESBoundObject* apObject)
{
    ScopedMemoryContext context(0x5e);

    ExtraTextData* pTextData = static_cast<ExtraTextData*>(GetExtraData(0x99));
    if (pTextData && pTextData->pDisplayNameText == apDisplayNameText &&
        pTextData->pOwnerQuest == apOwnerQuest) {
        {
            BSAutoLock<BSReadWriteLock> lock(ExtraRWLock);
            BSExtraData* pRemoved = Extra.UnlinkExtra(pTextData->typeIndex);
            if (pRemoved)
                delete pRemoved;
        }

        if (apObject) {
            BGSObjectInstanceExtra* pInstanceExtra =
                static_cast<BGSObjectInstanceExtra*>(Extra.GetExtraData(0x35));
            ExtraTextDisplayData* pDisplayData =
                static_cast<ExtraTextDisplayData*>(Extra.GetExtraData(0xba));
            if (pInstanceExtra && pDisplayData)
                SetDisplayNameFromInstanceData(pInstanceExtra, apObject, pDisplayData->instanceData);
        }
    }
}
}   // namespace ns_ExtraDataList_ClearMatchingTextData

// @f4 0x140089910  shared/extradata/ExtraDataList.cpp:11634
namespace ns_ExtraDataList_RemoveLargeRefOwnerCell {
// src: PC_PDB_2019 0x140089910

extern __declspec(thread) uint32_t etMemContextS;



class BSExtraData {
public:
    virtual ~BSExtraData() throw();
    BSExtraData* next;     // +0x08
    uint16_t flags;        // +0x10
    uint8_t type;          // +0x12
    uint8_t pad13[5];      // +0x13
};

class ExtraLargeRefOwnerCells : public BSExtraData {
public:
    void RemoveOwner(TESForm* apForm) throw();

    BSTArrayHeapAllocator alloc; // +0x18
    BSTArrayBase base;           // +0x28
};



class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BSExtraData* GetExtraData(uint8_t aeType) const throw();
    void RemoveLargeRefOwnerCell(TESObjectCELL* apCell);

    BaseExtraList ExtraData;     // +0x08
    BSReadWriteLock ExtraRWLock; // +0x20
};

struct AutoAllocContext {
    uint32_t prev;
    explicit AutoAllocContext(uint32_t ctx) : prev(etMemContextS) { etMemContextS = ctx; }
    ~AutoAllocContext() { etMemContextS = prev; }
};

void ExtraDataList::RemoveLargeRefOwnerCell(TESObjectCELL* apCell)
{
    AutoAllocContext ctx(0x5e);
    if (apCell) {
        ExtraLargeRefOwnerCells* extra = static_cast<ExtraLargeRefOwnerCells*>(GetExtraData(0xa5));
        if (extra) {
            extra->RemoveOwner(apCell);
            if (extra->base.size == 0) {
                BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(ExtraRWLock);
                delete ExtraData.UnlinkExtra(extra->type);
            }
        }
    }
}
}   // namespace ns_ExtraDataList_RemoveLargeRefOwnerCell

// @f4 0x1400899e0  shared/extradata/ExtraDataList.cpp:17004
namespace ns_ExtraDataList_AddKeywordOverride {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};


template <class T>
struct BSAutoWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

enum EXTRA_DATA_TYPE {
    kExtraData_Keywords = 0x0c
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

class BGSKeyword;

// src: PC_PDB_2019 (class name)
class ExtraKeywords : public BSExtraData {
public:
    ExtraKeywords();
    virtual ~ExtraKeywords();

    void AddOverride(const BGSKeyword& arKeyword, bool aKeywordAdded);

    char pad18[0x38 - 0x18];
};

// src: PC_PDB_2019 (class and member names)
class BaseExtraList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);

    bool HasType(uint8_t aeType) const
    {
        if (!pPresenceBits)
            return false;
        return ((pPresenceBits[aeType >> 3] >> (aeType % 8)) & 1) != 0;
    }

    BSExtraData* GetByType(uint8_t aeType) const
    {
        BSExtraData* pFound = nullptr;
        if (HasType(aeType)) {
            for (BSExtraData* pExtra = pHead; pExtra && !pFound; pExtra = pExtra->pNext) {
                if (pExtra->ucType == aeType) {
                    pFound = pExtra;
                }
            }
        }
        return pFound;
    }

    BSExtraData* pHead;        // 00
    BSExtraData** ppTail;      // 08
    uint8_t* pPresenceBits;    // 10
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    void AddKeywordOverride(const BGSKeyword& arKeyword, bool aKeywordAdded);

    uint64_t uiRefCount;           // 00
    BaseExtraList ExtraData;       // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x1400899e0
void ExtraDataList::AddKeywordOverride(const BGSKeyword& arKeyword, bool aKeywordAdded)
{
    ScopedMemoryContext context(94);
    BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> kLock(ExtraRWLock);
    ExtraKeywords* pExtra = static_cast<ExtraKeywords*>(ExtraData.GetByType(kExtraData_Keywords));
    if (!pExtra) {
        pExtra = new ExtraKeywords();
        ExtraData.AddExtra(pExtra);
    }
    pExtra->AddOverride(arKeyword, aKeywordAdded);
}
}   // namespace ns_ExtraDataList_AddKeywordOverride

// @f4 0x140089b00  shared/extradata/ExtraDataList.cpp:17020
namespace ns_ExtraDataList_RemoveKeywordOverride {


// src: RTTI
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* next; // src: reasoned name
    uint16_t flags; // src: reasoned name
    uint8_t type; // src: reasoned name
};

// src: RTTI
class ExtraKeywords : public BSExtraData {
public:
    enum { TYPE = 0xC }; // src: reasoned name

    void RemoveOverride(const BGSKeyword& arKeyword); // src: PC_PDB_2019 0x1400c5120

    BSTArrayHeapAllocator overrideStorage; // src: reasoned name
    BSTArrayBase overrides; // src: reasoned name
};

// src: reasoned name
struct ExtraPresence {
    uint8_t firstTypes;
    uint8_t nextTypes;

    bool HasKeywords() const { // src: reasoned name
        uint8_t bits = nextTypes;
        bits >>= ExtraKeywords::TYPE % 8;
        bits &= 1;
        return bits != 0;
    }
};

// src: PC_PDB_2019 0x140089b00
class BaseExtraList {
public:
    BSExtraData* UnlinkExtra(uint8_t type); // src: PC_PDB_2019 0x140080530

    ExtraKeywords* GetKeywordData() const { // src: reasoned name
        ExtraKeywords* keywords = nullptr;
        for (BSExtraData* extra = HasKeywords() ? head : nullptr; extra && !keywords; extra = extra->next) {
            if (extra->type == ExtraKeywords::TYPE) {
                keywords = static_cast<ExtraKeywords*>(extra);
            }
        }
        return keywords;
    }

    bool HasKeywords() const { // src: reasoned name
        if (presence) {
            return presence->HasKeywords();
        }
        return false;
    }

    BSExtraData* head; // src: reasoned name
    BSExtraData** tail; // src: reasoned name
    ExtraPresence* presence; // src: reasoned name
};

// src: PC_PDB_2019 0x140089b00
class ExtraDataList : public BSIntrusiveRefCounted {
public:
    void RemoveKeywordOverride(const BGSKeyword& arKeyword);

private:
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 0x140089b00
void ExtraDataList::RemoveKeywordOverride(const BGSKeyword& arKeyword) {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(ExtraRWLock);
    ExtraKeywords* keywords = ExtraData.GetKeywordData();
    if (keywords) {
        keywords->RemoveOverride(arKeyword);
        if (keywords->overrides.size == 0) {
            delete ExtraData.UnlinkExtra(keywords->type);
        }
    }
}
}   // namespace ns_ExtraDataList_RemoveKeywordOverride

// @f4 0x140089bc0  shared/extradata/ExtraDataList.cpp:17065
namespace ns_ExtraDataList_GetKeywordOverride {



class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;  // +0x08
    uint16_t usFlags;
    uint8_t type;        // +0x12
};

class ExtraKeywords : public BSExtraData
{
public:
    bool GetOverride(const BGSKeyword& arKeyword, bool& arKeywordAdded) const;
};

struct PresenceBitfield
{
    uint8_t bits[0x18];

    bool HasType(uint32_t type) const { return (bits[type >> 3] >> (type & 7)) & 1; }
};

class BaseExtraList
{
public:
    bool HasType(uint32_t type) const
    {
        if (!pPresence)
            return false;
        return pPresence->HasType(type);
    }
    BSExtraData* GetByType(uint32_t type) const
    {
        BSExtraData* found = 0;
        if (HasType(type))
        {
            for (BSExtraData* data = pHead; data && !found; data = data->pNext)
            {
                if (data->type == type)
                    found = data;
            }
        }
        return found;
    }

    BSExtraData* pHead;           // +0x00
    BSExtraData** ppTail;         // +0x08
    PresenceBitfield* pPresence;  // +0x10
};


class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    bool GetKeywordOverride(const BGSKeyword& arKeyword, bool& arKeywordAdded) const;

    BaseExtraList ExtraData;                  // +0x08
    mutable BSReadWriteLock ExtraRWLock;      // +0x20
};

// src: PC_PDB_2019 0x140089bc0
bool ExtraDataList::GetKeywordOverride(const BGSKeyword& arKeyword, bool& arKeywordAdded) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(ExtraRWLock);
    const ExtraKeywords* keywords = static_cast<const ExtraKeywords*>(ExtraData.GetByType(0xC));
    bool result = keywords && keywords->GetOverride(arKeyword, arKeywordAdded);
    return result;
}
}   // namespace ns_ExtraDataList_GetKeywordOverride

// @f4 0x140089c70  shared/extradata/ExtraDataList.cpp:17040
namespace ns_ExtraDataList_ApplyKeywordOverrides_bool {
class BGSKeyword;


// One entry of an extra data list: a singly linked list node with a type byte.
class BSExtraData
{
public:
	virtual ~BSExtraData();

	BSExtraData* pNext;
	uint16_t usFlags;
	uint8_t ucType;
};

// src: PC_PDB_2019 (class ExtraKeywords: the keyword overrides of a reference).
class ExtraKeywords : public BSExtraData
{
public:
	bool ApplyOverrides(const BGSKeyword& arKeyword, bool aAlreadyFound) const;
};

enum
{
	EXTRA_KEYWORDS = 0x0C,
	EXTRA_PRESENCE_BYTES = 0x1B
};

// src: PC_PDB_2019 (class BaseExtraList, 0x18 bytes: the list head, the tail link and the presence bitfield).
class BaseExtraList
{
public:
	bool HasExtra(uint8_t aType) const
	{
		if (!pPresence)
			return false;
		const uint32_t uiIndex = aType >> 3;
		if (uiIndex >= EXTRA_PRESENCE_BYTES)
			return false;
		return ((pPresence[uiIndex] >> (aType & 7)) & 1) != 0;
	}

	BSExtraData* GetExtraData(uint8_t aType) const
	{
		BSExtraData* pFound = 0;
		if (HasExtra(aType))
		{
			for (BSExtraData* pExtra = pHead; pExtra && !pFound; pExtra = pExtra->pNext)
			{
				if (pExtra->ucType == aType)
					pFound = pExtra;
			}
		}
		return pFound;
	}

	BSExtraData* pHead;
	BSExtraData** ppTail;
	uint8_t* pPresence;
};

// src: PC_PDB_2019 (class ExtraDataList, 0x28 bytes: base BSIntrusiveRefCounted, ExtraData at 8, ExtraRWLock at 0x20).
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
	bool ApplyKeywordOverrides(const BGSKeyword& arKeyword, bool aAlreadyFound) const;

	BaseExtraList ExtraData;
	mutable BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 0x140089c70
bool ExtraDataList::ApplyKeywordOverrides(const BGSKeyword& arKeyword, bool aAlreadyFound) const
{
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(ExtraRWLock);
	const ExtraKeywords* pKeywords = static_cast<const ExtraKeywords*>(ExtraData.GetExtraData(EXTRA_KEYWORDS));
	if (pKeywords)
	{
		if (pKeywords->ApplyOverrides(arKeyword, aAlreadyFound))
			return true;
	}
	else if (aAlreadyFound)
	{
		return true;
	}
	return false;
}
}   // namespace ns_ExtraDataList_ApplyKeywordOverrides_bool

// @f4 0x14008a260  shared/extradata/ExtraDataList.cpp:17163
namespace ns_ExtraDataList_CreateInstanceData {
class TESBoundObject;
extern __declspec(thread) uint32_t etMemContextS;

struct AllocatorContext
{
    AllocatorContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~AllocatorContext() { etMemContextS = saved; }

    uint32_t saved;
};

void* AllocateDefaultAlignedBytes(size_t size);
void DispatchIfValid(const void* source, void* argument, void* result);


void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* a_lock) : lock(a_lock) { BSReadWriteLock_LockForWrite(lock); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class TBO_InstanceData
{
public:
    virtual void Destroy(uint32_t flags);

    long uiRefCount;
};

struct ObjectPtr
{
    ObjectPtr() : ptr(0) {}
    ~ObjectPtr()
    {
        TBO_InstanceData* old = ptr;
        if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
            old->Destroy(1);
    }

    TBO_InstanceData* ptr;
};

class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t usFlags;
    uint8_t type;
};

class ExtraBA : public BSExtraData
{
public:
    uint64_t unk18;
    void* value;
};

struct PresenceBits
{
    bool HasType(uint32_t extraType) const
    {
        return ((bits[extraType >> 3] >> (extraType & 7)) & 1) != 0;
    }

    uint8_t bits[0x18];
};

class BaseExtraList
{
public:
    BSExtraData* GetByTypeImpl(uint8_t extraType) const
    {
        BSExtraData* found = 0;
        bool present = false;
        if (presence)
            present = presence->HasType(extraType);
        if (present) {
            for (BSExtraData* data = head; data && !found; data = data->next) {
                if (data->type == extraType)
                    found = data;
            }
        }
        return found;
    }

    BSExtraData* head;
    BSExtraData** tail;
    PresenceBits* presence;
};

class ExtraDataList;
ExtraBA* ExtraInstanceData_ctor_TESBoundObject(void* memory, void* owner, TBO_InstanceData* object);
void BaseExtraList_AddExtra(BaseExtraList* list, BSExtraData* data);
void ExtraDataList_SetDisplayNameFromInstanceData(ExtraDataList* list, BSExtraData* source, void* owner, ObjectPtr* object);

class ExtraDataList
{
public:
    void* ExtraDataList_CreateInstanceData(TESBoundObject* owner, bool notify);

    uint64_t unk00;
    BaseExtraList extraData;
    BSReadWriteLock lock;
};

void* ExtraDataList::ExtraDataList_CreateInstanceData(TESBoundObject* apObject, bool abGenerateName)
{
    AllocatorContext context(0x5e);
    BSAutoWriteLock locker(&lock);
    ExtraBA* extra = static_cast<ExtraBA*>(extraData.GetByTypeImpl(0xba));
    if (!extra && apObject) {
        BSExtraData* source = extraData.GetByTypeImpl(0x35);
        if (source) {
            ObjectPtr spdata;
            DispatchIfValid(source, apObject, &spdata);
            if (spdata.ptr) {
                void* memory = AllocateDefaultAlignedBytes(sizeof(ExtraBA));
                extra = memory ? ExtraInstanceData_ctor_TESBoundObject(memory, apObject, spdata.ptr) : 0;
                BaseExtraList_AddExtra(&extraData, extra);
            }
            if (abGenerateName)
                ExtraDataList_SetDisplayNameFromInstanceData(this, source, apObject, &spdata);
        }
    }
    return extra ? extra->value : 0;
}
}   // namespace ns_ExtraDataList_CreateInstanceData

// @f4 0x14008a4c0  shared/extradata/ExtraDataList.cpp:17210
namespace ns_ExtraDataList_SetInstanceData {
// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}


// Reference-count policy of BSTSmartPointer.  src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object)
    {
        object->IncRef();
    }

    template <class T>
    static void Release(T* object)
    {
        if (object->DecRef() == 0) {
            object->DeleteThis(1);
        }
    }
};

// A reference-counted pointer.  src: PC_PDB_2019
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* other)
    {
        T* old = object;
        if (other != old) {
            if (other) {
                RefCountPolicy::Acquire(other);
            }
            object = other;
            if (old) {
                RefCountPolicy::Release(old);
            }
        }
        return *this;
    }

    T* object;
};

// Instance data of an object; reference counted.  src: PC_PDB_2019 (class name)
class TBO_InstanceData {
public:
    virtual void DeleteThis(uint32_t flags);

    void IncRef() { _InterlockedIncrement(&refCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;  // 08
};

class TESBoundObject;

// src: PC_PDB_2019 (EXTRA_DATA_TYPE; enumerator name reasoned)
enum EXTRA_DATA_TYPE {
    kExtraInstanceData = 0xBA
};

// One entry of an extra data list.  src: RTTI (BSExtraData)
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* next;  // 08
    uint16_t usFlags;
    uint8_t type;       // 12
};

// src: RTTI (ExtraInstanceData)
class ExtraInstanceData : public BSExtraData {
public:
    // src: PC_PDB_2019 0x1400c5c20
    ExtraInstanceData(const TESBoundObject* baseObject, TBO_InstanceData* instanceData);

    const TESBoundObject* baseObject;              // 18
    BSTSmartPointer<TBO_InstanceData> instanceData;  // 20
};

// Bit set of the extra data types present in a list.  src: PC_PDB_2019 (PresenceBitfield)
class PresenceBitfield {
public:
    bool HasType(uint32_t extraType) const
    {
        return ((bits[extraType >> 3] >> (extraType & 7)) & 1) != 0;
    }

    uint8_t bits[0x18];
};

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList {
public:
    BSExtraData* GetByTypeImpl(uint8_t extraType) const
    {
        BSExtraData* found = 0;
        bool present = false;
        if (presence)
            present = presence->HasType(extraType);
        if (present) {
            for (BSExtraData* data = head; data && !found; data = data->next) {
                if (data->type == extraType)
                    found = data;
            }
        }
        return found;
    }

    // src: PC_PDB_2019 0x140080410
    BSExtraData* AddExtra(BSExtraData* extra);

    BSExtraData* head;           // 00
    BSExtraData** tail;          // 08
    PresenceBitfield* presence;  // 10
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList {
public:
    // src: PC_PDB_2019 0x14008a4c0
    void SetInstanceData(TBO_InstanceData* apInstanceData, const TESBoundObject* apBaseObject);

    uint64_t unk00;
    BaseExtraList extraData;  // 08
    BSReadWriteLock lock;     // 20
};

// src: PC_PDB_2019 0x14008a4c0
void ExtraDataList::SetInstanceData(TBO_InstanceData* apInstanceData, const TESBoundObject* apBaseObject)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> locker(lock);
    ExtraInstanceData* extra = static_cast<ExtraInstanceData*>(extraData.GetByTypeImpl(kExtraInstanceData));
    if (extra) {
        extra->instanceData = apInstanceData;
        extra->baseObject = apBaseObject;
    } else {
        extraData.AddExtra(new (MemoryManager::Instance().Allocate(sizeof(ExtraInstanceData), 0, false)) ExtraInstanceData(apBaseObject, apInstanceData));
    }
}
}   // namespace ns_ExtraDataList_SetInstanceData

// @f4 0x14008abd0  shared/extradata/ExtraDataList.cpp:6040
namespace ns_ExtraDataList_SetOriginalReferenceExtra {
extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    uint32_t iHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<T, Handle>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


// src: PC_PDB_2019 (EXTRA_DATA_TYPE)
enum EXTRA_DATA_TYPE
{
    kOriginalReference = 0x20
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    BSExtraData(EXTRA_DATA_TYPE aeType) : pNext(0), usFlags(0), eType((unsigned char)aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }

    BSExtraData* pNext;         // 08
    unsigned short usFlags;     // 10
    unsigned char eType;        // 12
};

// src: PC_PDB_2019 (ExtraOriginalReference)
class ExtraOriginalReference : public BSExtraData
{
public:
    ExtraOriginalReference(BSPointerHandle<TESObjectREFR> ahRef) : BSExtraData(kOriginalReference), hRef(ahRef) {}
    virtual ~ExtraOriginalReference();

    BSPointerHandle<TESObjectREFR> hRef;   // 18
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void SetOriginalReferenceExtra(BSPointerHandle<TESObjectREFR> ahRef);

    BSExtraData* AddExtra(BSExtraData* apExtra);
};

// src: PC_PDB_2019 (ExtraDataList::GetByType returns struct BSExtraData*; class-key mismatch, so called by address)
BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* apList, unsigned char aeType);

// src: PC_PDB_2019 0x14008abd0 (Shared/ExtraData/ExtraDataList.cpp)
// Stores the original reference's handle in the list's ExtraOriginalReference, creating the extra data when needed.
void ExtraDataList::SetOriginalReferenceExtra(BSPointerHandle<TESObjectREFR> ahRef)
{
    MemoryContextScope scope(0x5e);
    ExtraOriginalReference* pExtra = (ExtraOriginalReference*)ExtraDataList_GetExtraData(this, kOriginalReference);
    if (pExtra)
        pExtra->hRef = ahRef;
    else
        AddExtra(new ExtraOriginalReference(ahRef));
}
}   // namespace ns_ExtraDataList_SetOriginalReferenceExtra

// @f4 0x14008c230  shared/extradata/ExtraDataList.cpp:8577
namespace ns_ExtraDataList_AddEnableStateChild {
// src: PC_PDB_2019 0x14008c230

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& arOther) const { return uiHandle == arOther.uiHandle; }
    operator bool() const { return uiHandle != 0; }

    uint32_t uiHandle;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;


class ExtraEnableStateChildren : public BSExtraData {
public:
    ExtraEnableStateChildren();
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

    BSSimpleList<ObjectRefHandle> kChildren;
};

template <class T>
struct SimpleListNode {
    SimpleListNode(const T& arItem) : m_item(arItem), m_pkNext(0) {}
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

    T m_item;
    BSSimpleList<T>* m_pkNext;
};

class ExtraDataList {
public:
    BSExtraData* ExtraDataList_GetExtraData(uint8_t aucType);  // GetByType (the game declares BSExtraData as a struct here)
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void AddEnableStateChild(ObjectRefHandle ahChild);

    uint32_t uiRefCount;
    uint8_t kExtraData[24];
    uint64_t kExtraRWLock;
};

template <class T>
__forceinline bool ListContains(BSSimpleList<T>* apList, const T& arItem)
{
    for (BSSimpleList<T>* pNode = apList; pNode; pNode = pNode->m_pkNext) {
        if (pNode->m_item == arItem)
            return true;
    }
    return false;
}

template <class T>
__forceinline void ListAddHead(BSSimpleList<T>* apList, const T& arItem)
{
    if (!apList->m_item) {
        apList->m_item = arItem;
    } else {
        BSSimpleList<T>* pNew = reinterpret_cast<BSSimpleList<T>*>(new SimpleListNode<T>(apList->m_item));
        pNew->m_pkNext = apList->m_pkNext;
        apList->m_pkNext = pNew;
        apList->m_item = arItem;
    }
}

void ExtraDataList::AddEnableStateChild(ObjectRefHandle ahChild)
{
    MemoryContextScope kScope(94);
    if (ahChild) {
        ExtraEnableStateChildren* pChildren = static_cast<ExtraEnableStateChildren*>(ExtraDataList_GetExtraData(0x37));
        if (!pChildren) {
            pChildren = new ExtraEnableStateChildren;
            AddExtra(pChildren);
        }
        if (!ListContains((&pChildren->kChildren), ahChild) && ahChild)
            ListAddHead((&pChildren->kChildren), ahChild);
    }
}
}   // namespace ns_ExtraDataList_AddEnableStateChild

// @f4 0x14008c390  shared/extradata/ExtraDataList.cpp:8597
namespace ns_ExtraDataList_RemoveEnableStateChild {
typedef uint64_t vfunc_t(...);

class BSExtraData;
class BaseExtraList;
class ExtraDataList;
void ExtraDataList_RemoveEnableStateChild(uint8_t *self,uint8_t *a2);
class BaseExtraList {
public:
    BSExtraData * UnlinkExtra(unsigned char);
};
class ExtraDataList {
public:
    BSExtraData * GetExtraData(unsigned char) const;
};

extern __declspec(thread) uint32_t etMemContextS;

void BSSimpleList_Remove(uint8_t *, uint8_t *, vfunc_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void ExtraDataList_RemoveEnableStateChild(uint8_t *self,uint8_t *ahChild)
{
    struct { uint8_t *v; } w_this_00;
    uint8_t *v2;

    MemoryContextScope ctx0(0x5e);
    if (*(int *)ahChild != 0) {
        v2 = ((uint8_t *)(((ExtraDataList *)(self))->GetExtraData('7')));
        if (v2 != (uint8_t *)0x0) {
            BSSimpleList_Remove((uint8_t *)(v2 + 0x18),ahChild, (vfunc_t *)0x0,(uint8_t *)0x0);
            if ((*(int64_t *)(v2 + 0x20) == 0) && (*(int *)(v2 + 0x18) == 0)) {
                w_this_00.v = (uint8_t *)(self + 0x20);
                ((BSReadWriteLock *)(w_this_00.v))->LockForWrite();
                v2 = ((uint8_t *)(((BaseExtraList *)((uint8_t *)(self + 8)))->UnlinkExtra((uint8_t)v2[0x12])));
                if (v2 != (uint8_t *)0x0) {
                    ((void (*)(uint8_t *, uint64_t))((vfunc_t *)**(uint64_t **)v2))(v2,1);
                }
                if (w_this_00.v != (uint8_t *)0x0) {
                    ((BSReadWriteLock *)(w_this_00.v))->UnlockWrite();
                }
            }
        }
        else {
        }
        return;
    }
    return;
}
}   // namespace ns_ExtraDataList_RemoveEnableStateChild

// @f4 0x14008c560  shared/extradata/ExtraDataList.cpp:8639
namespace ns_ExtraDataList_SetAttachRef {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern char MemoryManager_Instance_cbuffer[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
}

struct ScopedContextGuard {
    uint32_t saved;
    ScopedContextGuard(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~ScopedContextGuard() { etMemContextS = saved; }
};


template <uint32_t BITS, uint32_t GEN_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& other) {
        handle = other.handle;
        return *this;
    }

    uint32_t handle;
};


class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);

public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
};

class BSExtraData {
public:
    virtual ~BSExtraData() {}

    static void* operator new(size_t size) {
        return MemoryManager::GetSingleton()->Allocate(size, 0, false);
    }

    BSExtraData(uint8_t aType) : next(0), pad10(0), type(aType) {}

    BSExtraData* next;
    uint16_t pad10;
    uint8_t type;
};

class ExtraAttachRef : public BSExtraData {
public:
    ExtraAttachRef() : BSExtraData(0xac), attachRef() {}

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > attachRef;
};

class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* extra);
    bool RemoveExtra(uint8_t type);

    void SetAttachRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);

    uint8_t pad[40];
};

extern "C" BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* self, uint8_t type);

// src: PC_PDB_2019 0x14008c560
void ExtraDataList::SetAttachRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) {
    ScopedContextGuard guard(0x5e);

    if (ahRef.handle != 0) {
        ExtraAttachRef* extra = static_cast<ExtraAttachRef*>(ExtraDataList_GetExtraData(this, 0xac));
        if (!extra) {
            extra = new ExtraAttachRef();
            AddExtra(extra);
        }
        extra->attachRef = ahRef;
    } else {
        RemoveExtra(0xac);
    }
}
}   // namespace ns_ExtraDataList_SetAttachRef

// @f4 0x14008c760  shared/extradata/ExtraDataList.cpp:8687
namespace ns_ExtraDataList_SetAttachNodeInitialTransform {
// The thread's current memory context.
extern __declspec(thread) int etMemContextS;

// Switches the thread's memory context for the lifetime of the object.
struct MemoryContextTracker {
    explicit MemoryContextTracker(int context) : savedContext(etMemContextS) { etMemContextS = context; }
    ~MemoryContextTracker() { etMemContextS = savedContext; }

    int savedContext;
};

class BSExtraData;

class MemoryManager {
    friend class BSExtraData;

public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// The memory manager's storage and its initialisation fence.
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class NiPoint4 {
public:
    NiPoint4& operator=(const NiPoint4& arPt)
    {
        Set(arPt.x, arPt.y, arPt.z, arPt.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3 {
public:
    NiPoint4 entry[3];
};


class NiTransform {
public:
    NiTransform() : m_fScale(1.0f) {}

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class BSExtraData {
public:
    static void* operator new(size_t auiSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(auiSize, 0, false);
    }
    static void operator delete(void*) {}

    explicit BSExtraData(uint8_t aucType) : pNext(0), usFlags(0), ucType(aucType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// The references attached to this one, and the attach node's initial transform.
class ExtraAttachRefChildren : public BSExtraData {
public:
    struct Data {
        Data() : uiChildCount(0), pAttachNode(0) { kInitialTransform.m_fScale = -1.0f; }

        void* pChildren;
        NiTransform kInitialTransform;
        uint32_t uiChildCount;
        void* pAttachNode;
    };

    ExtraAttachRefChildren() : BSExtraData(0xad), kData() {}
    virtual ~ExtraAttachRefChildren();

    Data kData;
};

class ExtraDataList {
public:
    enum { kAttachRefChildren = 0xad };

    BSExtraData* ExtraDataList_GetExtraData(uint8_t aucType);  // GetByType
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetAttachNodeInitialTransform(const NiTransform& arTrans);
};

// Records the attach node's initial transform, adding the attach-children extra when needed.  src: PC_PDB_2019 0x14008c760
void ExtraDataList::SetAttachNodeInitialTransform(const NiTransform& arTrans)
{
    MemoryContextTracker tracker(0x5e);
    ExtraAttachRefChildren* pExtra = static_cast<ExtraAttachRefChildren*>(ExtraDataList_GetExtraData(kAttachRefChildren));
    if (!pExtra) {
        pExtra = new ExtraAttachRefChildren();
        AddExtra(pExtra);
    }
    pExtra->kData.kInitialTransform = arTrans;
}
}   // namespace ns_ExtraDataList_SetAttachNodeInitialTransform

// @f4 0x14008cdf0  shared/extradata/ExtraDataList.cpp:8897
namespace ns_ExtraDataList_RemoveDroppedItem {
extern __declspec(thread) uint32_t etMemContextS;


struct BSHandleRefObject {
    void** vtable;
    volatile long refCount;
};

class TESObjectREFR {
public:
    char pad0[0x20];
    BSHandleRefObject refObject;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw()
    {
        if (m_pObject) {
            BSHandleRefObject* ref = &m_pObject->refObject;
            long old = _InterlockedExchangeAdd(&ref->refCount, -1);
            if (((old - 1) & 0x3ff) == 0)
                ((void (*)(BSHandleRefObject*))ref->vtable[1])(ref);
        }
    }
};

template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(BSPointerHandle const&);
};

class HandleManager;

template <class T, class M = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
        NiPointer<T>& aOut) throw();
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DroppedItemHandle;

extern "C" void BSSimpleList_Remove(
    BSSimpleList<DroppedItemHandle>* list,
    DroppedItemHandle const& item,
    void (*callback)(BSSimpleList<DroppedItemHandle>*, void*),
    void* arg) throw();

class BSExtraData {
public:
    virtual ~BSExtraData() throw();
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
    uint8_t pad13[5];
};

class ExtraDroppedItemList : public BSExtraData {
public:
    BSSimpleList<DroppedItemHandle> DroppedItemList;
};

class BaseExtraList {
public:
    BSExtraData* UnlinkExtra(uint8_t aeType) throw();
    BSExtraData* pData;
    char pad[0x10];
};


class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BSExtraData* GetExtraData(uint8_t aeType) const throw();
    void RemoveDroppedItem(DroppedItemHandle ahItem);

    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

struct AutoAllocContext {
    uint32_t prev;
    explicit AutoAllocContext(uint32_t ctx) : prev(etMemContextS) { etMemContextS = ctx; }
    ~AutoAllocContext() { etMemContextS = prev; }
};

// src: PC_PDB_2019 0x14008cdf0
void ExtraDataList::RemoveDroppedItem(DroppedItemHandle ahItem)
{
    AutoAllocContext ctx(0x5e);
    {
        NiPointer<TESObjectREFR> item;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahItem, item);
        if (!item.m_pObject)
            return;
    }
    ExtraDroppedItemList* extra = static_cast<ExtraDroppedItemList*>(GetExtraData(0x39));
    if (extra) {
        BSSimpleList_Remove(&extra->DroppedItemList, ahItem, 0, 0);
        if (extra->DroppedItemList.m_pkNext == 0 && extra->DroppedItemList.m_item.m_handle == 0) {
            BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(ExtraRWLock);
            delete ExtraData.UnlinkExtra(extra->type);
        }
    }
}
}   // namespace ns_ExtraDataList_RemoveDroppedItem

// @f4 0x14008dda0  shared/extradata/ExtraDataList.cpp:9411
namespace ns_ExtraDataList_AddLinkedRefChild {
extern "C" __declspec(thread) unsigned int etMemContextS;

class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }
private:
    unsigned int uiPrevious;
};


template<unsigned int uiBits, unsigned int uiTagBits>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template<class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiHandle == arOther.kHandle.uiHandle; }
    Handle kHandle;
};


template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arpRef);
};

template<unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    __forceinline void* QBuffer() { return bLocal ? ucLocal : pHeap; }
    __forceinline const void* QBuffer() const { return bLocal ? ucLocal : pHeap; }
    __forceinline unsigned int QAllocSize() const { return uiCapacity; }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        unsigned char ucLocal[N];
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    __forceinline unsigned int Find(const T& arKey) const
    {
        unsigned int uiIndex = 0xffffffff;
        for (unsigned int i = 0; i < size && uiIndex == 0xffffffff; ++i)
        {
            if (static_cast<const T*>(this->QBuffer())[i] == arKey)
            {
                uiIndex = i;
            }
        }
        return uiIndex;
    }

    __forceinline void Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        unsigned int uiIdx = AddUninitialized(kFunctor, this->QAllocSize(), sizeof(T));
        if (uiIdx != 0xffffffff)
        {
            T* pDst = static_cast<T*>(this->QBuffer()) + uiIdx;
            if (pDst)
            {
                new (pDst) T(arItem);
            }
        }
    }
};

class BSExtraData
{
public:
    virtual ~BSExtraData();
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char ucType;
};

class ExtraLinkedRefChildren : public BSExtraData
{
public:
    struct LinkedRefChild
    {
        LinkedRefChild() {}
        LinkedRefChild(const LinkedRefChild& arOther) : pKeyword(arOther.pKeyword), hChild(arOther.hChild) {}

        BGSKeyword* pKeyword;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hChild;

        bool operator==(const LinkedRefChild& arOther) const
        {
            return pKeyword == arOther.pKeyword && hChild == arOther.hChild;
        }
    };

    ExtraLinkedRefChildren();

    BSTArray<LinkedRefChild, BSTSmallArrayHeapAllocator<16> > kChildren;
};

class ExtraDataList;
extern "C" BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* apList, unsigned char aeType);

class ExtraDataList
{
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void AddLinkedRefChild(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arChildHandle, BGSKeyword* apKeyword);
};

// src: PC_PDB_2019 0x14008dda0
void ExtraDataList::AddLinkedRefChild(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahChild, BGSKeyword* apKeyword)
{
    {
        NiPointer<TESObjectREFR> spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahChild, spRef);
        if (!spRef)
            return;
    }

    ScopedMemoryContext kMemCtx(0x5e);

    ExtraLinkedRefChildren* pExtra = static_cast<ExtraLinkedRefChildren*>(ExtraDataList_GetExtraData(this, 0x51));
    if (!pExtra)
    {
        pExtra = new ExtraLinkedRefChildren();
        AddExtra(pExtra);
    }

    ExtraLinkedRefChildren::LinkedRefChild kChild;
    kChild.pKeyword = apKeyword;
    kChild.hChild = ahChild;

    if (pExtra->kChildren.Find(kChild) == 0xffffffff)
    {
        pExtra->kChildren.Add(kChild);
    }
}
}   // namespace ns_ExtraDataList_AddLinkedRefChild

// @f4 0x14008e630  shared/extradata/ExtraDataList.cpp:9525
namespace ns_ExtraDataList_RemovePowerLink {
extern __declspec(thread) int32_t etMemContextS;

// Saves the thread's allocation context, switches it, and restores it.
struct ScopedAllocationContext
{
    void Enter(int32_t aiContext)
    {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }
    void Leave() { etMemContextS = iPrevious; }

    int32_t iPrevious;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apPtr) : pPtr(apPtr) {}
        ~iterator() {}

        T& operator*() const { return *pPtr; }
        T* operator->() const { return pPtr; }
        iterator& operator++()
        {
            ++pPtr;
            return *this;
        }
        bool operator!=(const iterator& aRhs) const { return pPtr != aRhs.pPtr; }

        T* pPtr;
    };

    iterator begin() { return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data)); }
    iterator end()
    {
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + this->size);
    }

    void Clear()
    {
        if (this->data)
            this->size = 0;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (auiCount == this->size)
        {
            Clear();
        }
        else
        {
            this->MoveItems(this->data, auiIndex, auiIndex + auiCount, this->size - auiIndex - auiCount, sizeof(T));
            this->size -= auiCount;
        }
    }

    iterator Erase(iterator aIter)
    {
        uint32_t index = static_cast<uint32_t>(aIter.pPtr - static_cast<T*>(this->data));
        Remove(index, 1);
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + index);
    }
};

class TESFileArray;
class TESObjectREFR
{
public:
    void* pVTable;
    TESFileArray* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
};


class ExtraPowerLinks : public BSExtraData
{
public:
    struct Link
    {
        uint32_t uiFormID;
        uint32_t uiLinkIndex;
    };

    BSTArray<Link> Links;
};

class ExtraDataList
{
public:
    BSExtraData* ExtraDataList_GetExtraData(uint8_t aucType);   // GetByType
    bool ExtraDataList_RemoveExtra_uchar(uint8_t aucType);           // RemoveExtra

    void ExtraDataList_RemovePowerLink(TESObjectREFR& arChild);

    void* pVTable;
};

// src: PC_PDB_2019 0x14008e630
void ExtraDataList::ExtraDataList_RemovePowerLink(TESObjectREFR& arChild)
{
    ExtraPowerLinks* pLinks = static_cast<ExtraPowerLinks*>(ExtraDataList_GetExtraData(0xd0));
    if (pLinks)
    {
        ScopedAllocationContext context;
        context.Enter(0x5e);
        BSTArray<ExtraPowerLinks::Link>& links = pLinks->Links;
        BSTArray<ExtraPowerLinks::Link>::iterator it = links.begin();
        // The array helper this loop comes from tests its own this pointer before each end() comparison.
        while (&links != 0 && it != links.end())
        {
            if (it->uiFormID == arChild.uiFormID)
                it = links.Erase(it);
            else
                ++it;
        }
        if (pLinks->Links.size == 0)
            ExtraDataList_RemoveExtra_uchar(0xd0);
        context.Leave();
    }
}
}   // namespace ns_ExtraDataList_RemovePowerLink

// @f4 0x14008ec40  shared/extradata/ExtraDataList.cpp:9702
namespace ns_ExtraDataList_RemoveActivateParent {

// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t etMemContextS;

// The memory contexts allocations are filed under. Only the one this function uses is listed; its enumerator name
// is reasoned.
enum MEM_CONTEXT
{
    MEM_CONTEXT_EXTRA_DATA = 0x5E
};

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
// src: shared symbol map ??0AutoMemContext@@QEAA@W4MEM_CONTEXT@@_NPEBDH@Z (the constructor, which the game inlines
// here). Its last three parameters leave no code in this build, so their defaults are reasoned.
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool = false, const char* = 0, int = 0) : uiPreviousContext(etMemContextS)
    {
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

typedef BSSimpleList<REF_ACTIVATE_DATA*> ActivateParentList;

// BSSimpleList<REF_ACTIVATE_DATA*>::Remove (BSSimpleList.h does not declare its members yet): takes the node holding
// arItem out of the list; the callback and its user data may be null.
void BSSimpleList_REF_ACTIVATE_DATA_Remove(ActivateParentList* apList, REF_ACTIVATE_DATA* const& arItem,
                   void (*apfnCallback)(ActivateParentList*, void*), void* apUserData);


// The references that activate this one when it is activated (member names reasoned).
struct ExtraActivateRef : public BSExtraData
{
    REF_ACTIVATE_DATA* GetData(TESObjectREFR* apRef);

    void* unk18;                      // 0x18
    ActivateParentList ParentsList;   // 0x20
};

class ExtraDataList
{
public:
    enum { EXTRA_ACTIVATE_REF = 0x52 };

    BSExtraData* GetByType(unsigned char aeType);
    bool RemoveExtra(unsigned char aeType);
    void RemoveActivateParent(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x14008ec40
void ExtraDataList::RemoveActivateParent(TESObjectREFR* apRef)
{
    if (apRef)
    {
        AutoMemContext memContext(MEM_CONTEXT_EXTRA_DATA);
        ExtraActivateRef* pExtra = static_cast<ExtraActivateRef*>(GetByType(EXTRA_ACTIVATE_REF));
        if (pExtra)
        {
            // Q14: the list's Remove takes its item by reference, and the game hands it a copy kept on the stack
            // while the pointer itself stays in a register for the delete; written here as an explicit copy.
            REF_ACTIVATE_DATA* pFound = pExtra->GetData(apRef);
            REF_ACTIVATE_DATA* pdata = pFound;
            if (pFound)
            {
                ActivateParentList& rList = pExtra->ParentsList;
                BSSimpleList_REF_ACTIVATE_DATA_Remove(&rList, pdata, 0, 0);
                ::operator delete(pFound);
                if (!rList.m_pkNext && !rList.m_item)
                    RemoveExtra(EXTRA_ACTIVATE_REF);
            }
        }
    }
}
}   // namespace ns_ExtraDataList_RemoveActivateParent

// @f4 0x1400900d0  shared/extradata/ExtraDataList.cpp:11047
namespace ns_ExtraDataList_SetAcousticParent {
class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

// The memory context of the calling thread: allocations are tagged with it.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for the lifetime of the scope.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

// The value of a handle that refers to nothing.
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}
    bool IsNull() const { return uiHandle == BSUntypedPointerHandle_21_5_hNull; }

    uint32_t uiHandle;
};


template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
};


enum { kAcousticParent = 0xbc };

class ExtraAcousticParent : public BSExtraData {
public:
    ExtraAcousticParent();

    BSPointerHandle<TESObjectREFR> hParentSpace;
};


class BaseExtraList {
public:
    BSExtraData* head;
    void* flags;
    void* tail;
};


// src: PC_PDB_2019 (40 bytes)
class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BSExtraData* ExtraDataList_GetExtraData(uint8_t type);
    BSExtraData* GetByType(uint8_t type) { return ExtraDataList_GetExtraData(type); }
    BSExtraData* AddExtra(BSExtraData* extra);
    bool RemoveExtra(uint8_t type);
    void SetAcousticParent(BSPointerHandle<TESObjectREFR> aParentSpace);

    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 0x1400900d0
void ExtraDataList::SetAcousticParent(BSPointerHandle<TESObjectREFR> aParentSpace)
{
    MemoryContextScope context(0x5e);
    if (!aParentSpace.IsNull()) {
        ExtraAcousticParent* pExtra = static_cast<ExtraAcousticParent*>(GetByType(kAcousticParent));
        if (!pExtra) {
            void* pMemory = MemoryManager::GetSingleton().Allocate(sizeof(ExtraAcousticParent), 0, false);
            pExtra = pMemory ? new (pMemory) ExtraAcousticParent : 0;
            AddExtra(pExtra);
        }
        pExtra->hParentSpace.uiHandle = aParentSpace.uiHandle;
    } else {
        RemoveExtra(kAcousticParent);
    }
}
}   // namespace ns_ExtraDataList_SetAcousticParent

// @f4 0x1400901f0  shared/extradata/ExtraDataList.cpp:11077
namespace ns_ExtraDataList_SetEncounterZone {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};


template <class T>
struct BSAutoWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

enum EXTRA_DATA_TYPE {
    kExtraData_EncounterZone = 0x70
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};


// src: PC_PDB_2019 (class name)
class ExtraEncounterZone : public BSExtraData {
public:
    ExtraEncounterZone();
    virtual ~ExtraEncounterZone();

    BGSEncounterZone* pEncZone;  // 18
};

// src: PC_PDB_2019 (class and member names)
class BaseExtraList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    BSExtraData* UnlinkExtra(uint8_t aeType);

    bool HasType(uint8_t aeType) const
    {
        if (!pPresenceBits)
            return false;
        return ((pPresenceBits[aeType >> 3] >> (aeType % 8)) & 1) != 0;
    }

    BSExtraData* GetByType(uint8_t aeType) const
    {
        BSExtraData* pFound = nullptr;
        if (HasType(aeType)) {
            for (BSExtraData* pExtra = pHead; pExtra && !pFound; pExtra = pExtra->pNext) {
                if (pExtra->ucType == aeType) {
                    pFound = pExtra;
                }
            }
        }
        return pFound;
    }

    BSExtraData* pHead;        // 00
    BSExtraData** ppTail;      // 08
    uint8_t* pPresenceBits;    // 10
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    void SetEncounterZone(BGSEncounterZone* apZone);

    uint64_t uiRefCount;           // 00
    BaseExtraList ExtraData;       // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x1400901f0
void ExtraDataList::SetEncounterZone(BGSEncounterZone* apZone)
{
    BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> kLock(ExtraRWLock);
    ScopedMemoryContext context(94);
    if (apZone) {
        ExtraEncounterZone* pExtra = static_cast<ExtraEncounterZone*>(ExtraData.GetByType(kExtraData_EncounterZone));
        if (pExtra) {
            pExtra->pEncZone = apZone;
        } else {
            pExtra = new ExtraEncounterZone();
            pExtra->pEncZone = apZone;
            ExtraData.AddExtra(pExtra);
        }
    } else if (ExtraData.HasType(kExtraData_EncounterZone)) {
        BSExtraData* pRemoved = ExtraData.UnlinkExtra(kExtraData_EncounterZone);
        if (pRemoved)
            delete pRemoved;
    }
}
}   // namespace ns_ExtraDataList_SetEncounterZone

// @f4 0x1400904a0  shared/extradata/ExtraDataList.cpp:11140
namespace ns_ExtraDataList_SetEditorLocation {
// The thread's current memory context.
extern __declspec(thread) int etMemContextS;

// Switches the thread's memory context for the lifetime of the object.
struct MemoryContextTracker {
    explicit MemoryContextTracker(int context) : savedContext(etMemContextS) { etMemContextS = context; }
    ~MemoryContextTracker() { etMemContextS = savedContext; }

    int savedContext;
};

class BSExtraData;

class MemoryManager {
    friend class BSExtraData;

public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// The memory manager's storage and its initialisation fence.
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// NiPoint3::ZERO
extern const NiPoint3 NiPoint3_ZERO;

class BGSLocation;

class BSExtraData {
public:
    static void* operator new(size_t auiSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(auiSize, 0, false);
    }
    static void operator delete(void*) {}

    BSExtraData() : pNext(0), usFlags(0), ucType(0) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// The editor placement of a reference and the location it was placed in.
class ExtraStartingPosition : public BSExtraData {
public:
    ExtraStartingPosition(BGSLocation* apLoc)
    {
        kPosition = kRotation = NiPoint3_ZERO;
        pLocation = apLoc;
    }
    virtual ~ExtraStartingPosition();

    NiPoint3 kPosition;
    NiPoint3 kRotation;
    BGSLocation* pLocation;
};

class ExtraDataList {
public:
    enum { kStartingPosition = 0x0e };

    BSExtraData* ExtraDataList_GetExtraData(uint8_t aucType);  // GetByType
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetEditorLocation(BGSLocation* apLoc);
};

// Sets the editor location of the reference, adding the starting-position extra when needed.  src: PC_PDB_2019 0x1400904a0
void ExtraDataList::SetEditorLocation(BGSLocation* apLoc)
{
    MemoryContextTracker tracker(0x5e);
    ExtraStartingPosition* pExtra = static_cast<ExtraStartingPosition*>(ExtraDataList_GetExtraData(kStartingPosition));
    if (pExtra)
        pExtra->pLocation = apLoc;
    else if (apLoc)
        AddExtra(new ExtraStartingPosition(apLoc));
}
}   // namespace ns_ExtraDataList_SetEditorLocation

// @f4 0x140090920  shared/extradata/ExtraDataList.cpp:11258
namespace ns_ExtraDataList_GetMultiBound {



class ExtraDataList
{
public:
    BSExtraData* GetExtraData(uint8_t acType) const;
    BSMultiBound* GetMultiBound();
};

// src: PC_PDB_2019 0x140090920
BSMultiBound* ExtraDataList::GetMultiBound()
{
    ExtraMultiBound* pExtra = static_cast<ExtraMultiBound*>(GetExtraData(0x5E));
    return pExtra ? pExtra->spBound : NiPointer<BSMultiBound>();
}
}   // namespace ns_ExtraDataList_GetMultiBound

// @f4 0x140090c80  shared/extradata/ExtraDataList.cpp:10522
namespace ns_ExtraDataList_GetPortal {
// src: PDB 1.10.155 (base)
// src: PDB 1.10.155 (base)
class BSOcclusionShape : public NiObject
{
};

// src: PDB 1.10.155 (base)
class BSOcclusionPlane : public BSOcclusionShape
{
};

// src: PDB 1.10.155 (base)
class BSPortal : public BSOcclusionPlane
{
};


// src: PDB 1.10.155 (member)
class ExtraPortal : public BSExtraData
{
public:
    NiPointer<BSPortal> spPortal;  // 18
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(uint8_t acType) const;
    BSPortal* GetPortal();
};

// src: PC_PDB_2019 0x140090c80
BSPortal* ExtraDataList::GetPortal()
{
    ExtraPortal* pExtra = static_cast<ExtraPortal*>(GetExtraData(0x74));
    return pExtra ? pExtra->spPortal : NiPointer<BSPortal>();
}
}   // namespace ns_ExtraDataList_GetPortal

// @f4 0x140090e70  shared/extradata/ExtraDataList.cpp:10554
namespace ns_ExtraDataList_GetRoom {
// An object shared through a reference count; the second virtual function destroys it.
class BSMultiBoundRoom {
public:
    virtual void Unk00() throw();
    virtual void DeleteThis() throw();

    void IncRef() throw() { _InterlockedIncrement(&refCount); }
    void DecRef() throw()
    {
        long count = _InterlockedDecrement(&refCount);
        if (IsZero(count)) {
            DeleteThis();
        }
    }

    volatile long refCount;

private:
    static bool IsZero(const long& count) throw() { return count == 0; }
};

// Holds one reference to a counted object.
struct CountedPointer {
    CountedPointer() throw() : object(0) {}
    CountedPointer(BSMultiBoundRoom* pointer) throw()
    {
        if (pointer) {
            pointer->IncRef();
        }
        object = pointer;
    }
    ~CountedPointer() throw()
    {
        if (object) {
            object->DecRef();
        }
    }
    operator BSMultiBoundRoom*() const throw() { return object; }

    BSMultiBoundRoom* object;
};

// An extra record that refers to a counted object.
struct ObjectExtra {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSMultiBoundRoom* object;
};

struct ExtraList;
ObjectExtra* ExtraDataList_GetExtraData(ExtraList* list, uint8_t type) throw();

// The object of the list's extra of type 0x75, or null when the list has no such extra.
BSMultiBoundRoom* ExtraDataList_GetRoom(ExtraList* list)
{
    ObjectExtra* extra = ExtraDataList_GetExtraData(list, 0x75);
    return extra ? CountedPointer(extra->object) : CountedPointer();
}
}   // namespace ns_ExtraDataList_GetRoom

// @f4 0x140091380  shared/extradata/ExtraDataList.cpp:10413
namespace ns_ExtraDataList_SetPortalLinkedRoomRef {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};


class TESObjectREFR;
class BSMultiBoundRoom;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;   // the invalid reference handle

// src: PC_PDB_2019 (BSExtraData; the portal-linked rooms' handles at 0x18)
struct BSExtraData
{
    void* pVTable;
    BSExtraData* pNext;
    char cType[8];
    unsigned int* pLinkedRefs;   // 0x18 ExtraPortalRefData
};

// src: PC_PDB_2019 (BSPortal: the two rooms at 0x130 and 0x138)
class BSPortal
{
public:
    char cPortalData[0x130];
    BSMultiBoundRoom* pRooms[2];   // 0x130
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aucType) throw();
    unsigned int* GetOrCreatePortalLinkedRefData() throw();   // (anonymous namespace)::GetOrCreatePortalLinkedRefData
    BSPortal* GetPortal() throw();
    BSPointerHandle<TESObjectREFR> ExtraDataList_GetMasterRoom() throw();   // ExtraDataList::GetMasterRoom (the map files it under another name)
    BSMultiBoundRoom* GetRoom() throw();

    void SetPortalLinkedRoomRef(int aiWhich, BSPointerHandle<TESObjectREFR> ahRef);
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20, the extra data at 0x100)
class TESObjectREFR
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cReferenceData[0x100 - 0x30];
    ExtraDataList* pExtraList;            // 0x100
};

// Files the thread's allocations under a memory context for its scope.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

    uint32_t uiPreviousContext;
};

// Links one side of the portal to the room of a reference (through its master room reference when it has one).
// src: PC_PDB_2019 0x140091380
void ExtraDataList::SetPortalLinkedRoomRef(int aiWhich, BSPointerHandle<TESObjectREFR> ahRef)
{
    ScopedMemoryContext kContext(0x5e);
    unsigned int* pLinkedRefs;
    if (ahRef.kHandle.uiBits != BSUntypedPointerHandle_21_5_hNull.kHandle.uiBits)
        pLinkedRefs = GetOrCreatePortalLinkedRefData();
    else
    {
        BSExtraData* pData = GetByType(0x73);
        pLinkedRefs = pData ? pData->pLinkedRefs : 0;
    }
    if (pLinkedRefs)
        pLinkedRefs[aiWhich] = ahRef.kHandle.uiBits;
    BSPortal* pPortal = GetPortal();
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    BSPointerHandle<TESObjectREFR> hmasterRoom = spref ? BSPointerHandle<TESObjectREFR>(spref->pExtraList->ExtraDataList_GetMasterRoom()) : BSUntypedPointerHandle_21_5_hNull;
    if (!hmasterRoom.kHandle.uiBits)
        hmasterRoom = ahRef;
    NiPointer<TESObjectREFR> spmasterRoomRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hmasterRoom, spmasterRoomRef);
    BSMultiBoundRoom* pRoom = spmasterRoomRef ? spmasterRoomRef->pExtraList->GetRoom() : 0;
    if (pPortal)
    {
        if (aiWhich == 0)
            pPortal->pRooms[0] = pRoom;
        else if (aiWhich == 1)
            pPortal->pRooms[1] = pRoom;
    }
}
}   // namespace ns_ExtraDataList_SetPortalLinkedRoomRef

// @f4 0x140091550  shared/extradata/ExtraDataList.cpp:10466
namespace ns_ExtraDataList_AddRoomLinkedRoomRef {
// src: PC_PDB_2019 (reference handle types and base class).

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int value; // src: reasoned from handle comparisons.
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        this->value = other.value;
        return *this;
    }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

// src: PC_PDB_2019 (room data and extra data class names).
class RoomRefData {
public:
    BSSimpleList<ObjectRefHandle> linkedPortals;
    BSSimpleList<ObjectRefHandle> linkedRooms;
};


class ExtraRoomRefData : public BSExtraData {
public:
    RoomRefData* roomData; // src: reasoned from the linked room lookup.
};

// src: PC_PDB_2019 (extra data lookup and room link interface).
class ExtraDataList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
    void AddRoomLinkedRoomRef(ObjectRefHandle ahRef);
};

extern MemoryManager MemoryManager_Instance_cbuffer; // src: PC_PDB_2019 (cbuffer).
extern unsigned int MemoryManager_Instance_uiinitFence; // src: PC_PDB_2019 (uiinitFence).
extern unsigned int BSUntypedPointerHandle_21_5_hNull;


extern "C" RoomRefData* GetOrCreateRoomRefData(ExtraDataList* extraData);

// src: PC_PDB_2019 (memory context guard).
enum MEM_CONTEXT { kRoomLinkMemoryContext = 94 }; // src: reasoned from the room link allocation.

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context, bool = false, const char* = nullptr, int = 0)
        : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    unsigned int previousContext;
};

// src: PC_PDB_2019 0x140091550
void ExtraDataList::AddRoomLinkedRoomRef(ObjectRefHandle ahRef)
{
    AutoMemContext memoryContext(kRoomLinkMemoryContext);

    RoomRefData* roomData;
    if (ahRef.value != BSUntypedPointerHandle_21_5_hNull) {
        roomData = GetOrCreateRoomRefData(this);
    } else {
        const unsigned char roomRefDataType = 0x77;
        ExtraRoomRefData* extra = static_cast<ExtraRoomRefData*>(GetExtraData(roomRefDataType));
        roomData = extra ? extra->roomData : nullptr;
    }

    if (roomData) {
        typedef BSSimpleList<ObjectRefHandle> RoomLink;
        bool alreadyLinked = false;
        for (const RoomLink* entry = &roomData->linkedRooms; entry; entry = entry->m_pkNext) {
            if (entry->m_item.value == ahRef.value) {
                alreadyLinked = true;
                break;
            }
        }

        if (!alreadyLinked && ahRef.value != 0) {
            RoomLink* rooms = &roomData->linkedRooms;
            if (rooms->m_item.value == 0) {
                rooms->m_item = ahRef;
            } else {
                RoomLink* next = static_cast<RoomLink*>(MemoryManager::Instance().Allocate(sizeof(RoomLink), 0, false));
                if (next) {
                    new (next) RoomLink;
                    next->m_item = rooms->m_item;
                    next->m_pkNext = nullptr;
                } else {
                    next = nullptr;
                }
                next->m_pkNext = rooms->m_pkNext;
                rooms->m_pkNext = next;
                rooms->m_item = ahRef;
            }
        }
    }
}
}   // namespace ns_ExtraDataList_AddRoomLinkedRoomRef

// @f4 0x140091af0  shared/extradata/ExtraDataList.cpp:10271
namespace ns_ExtraDataList_SetRoomLightingTemplate {
extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
};

class BGSLightingTemplate;

// src: PC_PDB_2019 (ROOM_REF_DATA, the room data an ExtraRoomRefData owns; reasoned field names)
class TESImageSpace;
struct RoomRefData
{
    RoomRefData()
        : iRoomCount(0), pRooms(0), iPortalCount(0), pPortals(0), bInitialized(false), pLightingTemplate(0), pOcclusion(0)
    {
    }

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }

    unsigned int iRoomCount;                    // 00
    void* pRooms;                               // 08
    unsigned int iPortalCount;                  // 10
    void* pPortals;                             // 18
    bool bInitialized;                          // 20
    BGSLightingTemplate* pLightingTemplate;     // 28
    TESImageSpace* pOcclusion;                           // 30
};

// src: PC_PDB_2019 (ExtraRoomRefData)
class ExtraRoomRefData : public BSExtraData
{
public:
    ExtraRoomRefData();

    char unk08[0x10];       // 08 (BSExtraData fields)
    RoomRefData* pData;   // 18
};

// src: PC_PDB_2019 (EXTRA_DATA_TYPE)
enum EXTRA_DATA_TYPE
{
    kRoomRefData = 0x77
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void SetRoomLightingTemplate(BGSLightingTemplate* apLightingTemplate);

    BSExtraData* AddExtra(BSExtraData* apExtra);
};

// src: PC_PDB_2019 (ExtraDataList::GetByType returns struct BSExtraData*; class-key mismatch, so called by address)
BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* apList, unsigned char aeType);

// src: PC_PDB_2019 0x140091af0 (Shared/ExtraData/ExtraDataList.cpp)
// Sets the lighting template of the reference's room data, adding the room extra data if needed.
void ExtraDataList::SetRoomLightingTemplate(BGSLightingTemplate* apLightingTemplate)
{
    MemoryContextScope scope(0x5e);
    if (apLightingTemplate)
    {
        ExtraRoomRefData* pExtra = (ExtraRoomRefData*)ExtraDataList_GetExtraData(this, kRoomRefData);
        if (!pExtra)
        {
            pExtra = new ExtraRoomRefData;
            pExtra->pData = new RoomRefData;
            AddExtra(pExtra);
        }
        pExtra->pData->pLightingTemplate = apLightingTemplate;
    }
}
}   // namespace ns_ExtraDataList_SetRoomLightingTemplate

// @f4 0x140091da0  shared/extradata/ExtraDataList.cpp:10196
namespace ns_ExtraDataList_SetPortalLinkedRefData {

struct BSExtraData
{
    BSExtraData(unsigned char aType) : pNext(0), usFlags(0), type(aType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    unsigned char type;
    uint8_t unk13;
    uint32_t unk14;
};

struct ExtraPortalRefData : public BSExtraData
{
    ExtraPortalRefData() : BSExtraData(0x73), linkedRef(0) {}

    void Clear();

    PortalLinkedRefData* linkedRef;
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aType);
    bool RemoveExtra(unsigned char aType);

    // src: PC_PDB_2019 0x140091da0
    void SetPortalLinkedRefData(PortalLinkedRefData* apData);
};

extern "C" BSExtraData* ExtraDataList_AddExtra(ExtraDataList* pList, BSExtraData* apData);

class MemoryManager
{
public:
    void* Allocate(unsigned __int64 aSize, unsigned int aAlignment, bool aAligned);
protected:
    friend class ExtraDataList;
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

extern __declspec(thread) uint32_t etMemContextS;
extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

struct PortalLockGuard
{
    PortalLockGuard() : saved(etMemContextS) { etMemContextS = 0x5e; }
    ~PortalLockGuard() { etMemContextS = saved; }
    uint32_t saved;
};

void ExtraDataList::SetPortalLinkedRefData(PortalLinkedRefData* apData)
{
    PortalLockGuard guard;
    if (apData) {
        ExtraPortalRefData* data = (ExtraPortalRefData*)GetByType(0x73);
        if (data != 0)
            data->Clear();
        else {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            ExtraPortalRefData* fresh = (ExtraPortalRefData*)((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(sizeof(ExtraPortalRefData), 0, false);
            ExtraPortalRefData* made = fresh ? new (fresh) ExtraPortalRefData() : 0;
            ExtraDataList_AddExtra(this, made);
            data = made;
        }
        data->linkedRef = apData;
    } else {
        RemoveExtra(0x73);
    }
}
}   // namespace ns_ExtraDataList_SetPortalLinkedRefData

// @f4 0x140093560  shared/extradata/ExtraDataList.cpp:10027
namespace ns_ExtraDataList_SetLitWaterRef {

extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
  unsigned saved;

public:
  explicit MemoryContext(unsigned context) : saved(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContext() { etMemContextS = saved; }
};
class BSAutoWriteLock {
  BSReadWriteLock *pLock;

public:
  explicit BSAutoWriteLock(BSReadWriteLock &lock) : pLock(&lock) {
    lock.LockForWrite();
  }
  ~BSAutoWriteLock() {
    if (pLock)
      pLock->UnlockWrite();
  }
};
class BSExtraData {
public:
  virtual ~BSExtraData();
  BSExtraData *pNext;
  unsigned short usFlags;
  unsigned char cEtype;
  explicit BSExtraData(unsigned char type)
      : pNext(0), usFlags(0), cEtype(type) {}
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
class BaseExtraList {
public:
  BSExtraData *pHead;
  BSExtraData **ppTail;
  unsigned char *pFlags;
  BSExtraData *UnlinkExtra(unsigned char);
};
typedef BSSimpleList<TESObjectREFR *> WaterRefList;
extern void BSSimpleList_TESObjectREFR_Remove(WaterRefList *, TESObjectREFR *const &,
                          void (*)(WaterRefList *, void *), void *);
template <class T> struct ListNode : BSSimpleList<T> {
  __forceinline void AddHead(T item) {
    if (item) {
      if (this->m_item) {
        BSSimpleList<T> *node = new ListNode<T>(this->m_item);
        node->m_pkNext = this->m_pkNext;
        this->m_pkNext = node;
      }
      this->m_item = item;
    }
  }

  ListNode() {
    this->m_item = 0;
    this->m_pkNext = 0;
  }
  explicit ListNode(const T &item) {
    this->m_item = item;
    this->m_pkNext = 0;
  }
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
class ExtraLitWaterRefs : public BSExtraData {
public:
  enum { Type = 0x81 };
  ListNode<TESObjectREFR *> RefList;
  ExtraLitWaterRefs() : BSExtraData(Type) {}
  virtual ~ExtraLitWaterRefs();
};
class ExtraDataList {
public:
  unsigned m_refCount;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  BSExtraData *GetExtraData(unsigned char type) const;
  BSExtraData *AddExtra(BSExtraData *);
  void SetLitWaterRef(TESObjectREFR *apRef, bool bValue);
};
// src: PC_PDB_2019 0x140093560
void ExtraDataList::SetLitWaterRef(TESObjectREFR *apRef, bool bValue) {
  TESObjectREFR *const ref = apRef;
  MemoryContext context(0x5e);
  ExtraLitWaterRefs *extra =
      static_cast<ExtraLitWaterRefs *>(GetExtraData(ExtraLitWaterRefs::Type));
  if (extra) {
    ListNode<TESObjectREFR *> &refs = extra->RefList;
    if (bValue) {
      for (WaterRefList *entry = &refs; entry; entry = entry->m_pkNext)
        if (entry->m_item == ref)
          return;
      refs.AddHead(ref);
    } else {
      BSSimpleList_TESObjectREFR_Remove(&refs, apRef, 0, 0);
      if (!refs.m_pkNext && !refs.m_item) {
        BSAutoWriteLock locked(ExtraRWLock);
        delete ExtraData.UnlinkExtra(extra->cEtype);
      }
    }
  } else if (bValue) {
    extra = new ExtraLitWaterRefs;
    AddExtra(extra);
    extra->RefList.AddHead(ref);
  }
}
}   // namespace ns_ExtraDataList_SetLitWaterRef

// @f4 0x140093cb0  shared/extradata/ExtraDataList.cpp:14810
namespace ns_ExtraDataList_SetExtraSayTopicInfoOnceADayExtra {
// the per-thread memory context id
extern __declspec(thread) int etMemContextS;


class SayOnceTopicInfos;

class ExtraSayTopicInfoOnceADay : public BSExtraData
{
public:
    ExtraSayTopicInfoOnceADay(SayOnceTopicInfos* pInfos);

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pv) { MemoryManager::Instance().Deallocate(pv, false); }

    BSSimpleList<SayOnceTopicInfos*>* pList;
};

struct MemoryContextGuard
{
    MemoryContextGuard(int iContext) : iOld(etMemContextS) { etMemContextS = iContext; }
    ~MemoryContextGuard() { etMemContextS = iOld; }

    int iOld;
};

class ExtraDataList
{
public:
    bool RemoveExtra(unsigned char ucType);
    BSExtraData* GetExtraData(unsigned char ucType) const;
    BSExtraData* AddExtra(BSExtraData* pExtra);
    void SetExtraSayTopicInfoOnceADayExtra(SayOnceTopicInfos* pInfos);
};

template <class T>
struct SimpleListNode : public BSSimpleList<T>
{
    SimpleListNode(T item)
    {
        this->m_item = item;
        this->m_pkNext = 0;
    }

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pv) { MemoryManager::Instance().Deallocate(pv, false); }
};

template <class T>
__forceinline bool ListFind(const BSSimpleList<T>* pList, T item)
{
    for (const BSSimpleList<T>* pNode = pList; pNode; pNode = pNode->m_pkNext)
    {
        if (pNode->m_item == item)
            return true;
    }
    return false;
}

template <class T>
__forceinline void ListAddHead(BSSimpleList<T>* pList, T item)
{
    if (pList->m_item)
    {
        BSSimpleList<T>* pNode = new SimpleListNode<T>(pList->m_item);
        pNode->m_pkNext = pList->m_pkNext;
        pList->m_pkNext = pNode;
    }
    pList->m_item = item;
}

// src: PC_PDB_2019 0x140093cb0
void ExtraDataList::SetExtraSayTopicInfoOnceADayExtra(SayOnceTopicInfos* apInfo)
{
    MemoryContextGuard kGuard(0x5e);
    if (!apInfo)
    {
        RemoveExtra(0x6f);
    }
    else
    {
        ExtraSayTopicInfoOnceADay* pExtra = static_cast<ExtraSayTopicInfoOnceADay*>(GetExtraData(0x6f));
        if (pExtra)
        {
            if (!ListFind(pExtra->pList, apInfo))
                ListAddHead(pExtra->pList, apInfo);
        }
        else
        {
            AddExtra(new ExtraSayTopicInfoOnceADay(apInfo));
        }
    }
}
}   // namespace ns_ExtraDataList_SetExtraSayTopicInfoOnceADayExtra

// @f4 0x1400941b0  shared/extradata/ExtraDataList.cpp:14919
namespace ns_ExtraDataList_SetPatrolRefInUse {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};


template <class T>
struct BSAutoWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

enum EXTRA_DATA_TYPE {
    kExtraData_PatrolRefInUseData = 0x84
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

// src: PC_PDB_2019 (class name)
class TESForm {
public:
    virtual ~TESForm();

    char pad08[0x14 - 0x08];
    uint32_t uiFormID;  // 14
};

// src: PC_PDB_2019 (class name)
class TESObjectREFR : public TESForm {
};

// src: PC_PDB_2019 (class name).  Reasoned field.
class ExtraPatrolRefInUseData : public BSExtraData {
public:
    explicit ExtraPatrolRefInUseData(TESObjectREFR* apUser);
    virtual ~ExtraPatrolRefInUseData();

    uint32_t uiUserID;  // 18
};

// src: PC_PDB_2019 (class and member names)
class BaseExtraList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    BSExtraData* UnlinkExtra(uint8_t aeType);

    bool HasType(uint8_t aeType) const
    {
        if (!pPresenceBits)
            return false;
        return ((pPresenceBits[aeType >> 3] >> (aeType % 8)) & 1) != 0;
    }

    BSExtraData* GetByType(uint8_t aeType) const
    {
        BSExtraData* pFound = nullptr;
        if (HasType(aeType)) {
            for (BSExtraData* pExtra = pHead; pExtra && !pFound; pExtra = pExtra->pNext) {
                if (pExtra->ucType == aeType) {
                    pFound = pExtra;
                }
            }
        }
        return pFound;
    }

    BSExtraData* pHead;        // 00
    BSExtraData** ppTail;      // 08
    uint8_t* pPresenceBits;    // 10
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    bool SetPatrolRefInUse(TESObjectREFR* apUser);

    uint64_t uiRefCount;           // 00
    BaseExtraList ExtraData;       // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x1400941b0
bool ExtraDataList::SetPatrolRefInUse(TESObjectREFR* apUser)
{
    ScopedMemoryContext context(94);
    BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> kLock(ExtraRWLock);
    bool bResult = false;
    if (apUser) {
        ExtraPatrolRefInUseData* pExtra = static_cast<ExtraPatrolRefInUseData*>(ExtraData.GetByType(kExtraData_PatrolRefInUseData));
        if (pExtra) {
            if (pExtra->uiUserID == apUser->uiFormID)
                bResult = true;
        } else {
            ExtraData.AddExtra(new ExtraPatrolRefInUseData(apUser));
            bResult = true;
        }
    } else {
        bResult = true;
        if (ExtraData.HasType(kExtraData_PatrolRefInUseData)) {
            BSExtraData* pRemoved = ExtraData.UnlinkExtra(kExtraData_PatrolRefInUseData);
            if (pRemoved)
                delete pRemoved;
        }
    }
    return bResult;
}
}   // namespace ns_ExtraDataList_SetPatrolRefInUse

// @f4 0x140094320  shared/extradata/ExtraDataList.cpp:14956
namespace ns_ExtraDataList_GetPatrolRefCanBeUsedBy {
// src: PC_PDB_2019 0x140094320 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, the lock policy)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_EXTRADATA = 0x5e
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (brief
// 026's verified form, 0x141c95bc0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the enumerator this function uses, with its literal value)
enum EXTRA_DATA_TYPE
{
    EXTRA_PATROL_REF_IN_USE_DATA = 0x84
};


// src: PDB 1.10.155 (member, GetCanBeUsedBy; the size, 0x20)
class ExtraPatrolRefInUseData : public BSExtraData
{
public:
    bool GetCanBeUsedBy(const TESObjectREFR* apUser);

    unsigned int User;
};

// src: PDB 1.10.155 (members, HasExtra, GetExtraData and their parameter; the size, 0x18). HasExtra and
// GetExtraData as the game's own copies show them (0x140080710, 0x140080680): the type's bit in the flag bytes, then
// the first extra data of that type in the list.
class BaseExtraList
{
public:
    bool HasExtra(unsigned char acType) const
    {
        if (pFlags)
        {
            unsigned int uiIndex = acType >> 3;
            if (uiIndex < 27)
                return (pFlags[uiIndex] & (1 << (acType & 7))) != 0;
        }
        return false;
    }

    BSExtraData* GetExtraData(unsigned char acType) const
    {
        BSExtraData* pFound = 0;
        if (HasExtra(acType))
        {
            for (BSExtraData* pExtra = pHead; pExtra && !pFound; pExtra = pExtra->pNext)
            {
                if (pExtra->cEtype == acType)
                    pFound = pExtra;
            }
        }
        return pFound;
    }


    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// src: PDB 1.10.155 (the reference count of the BSIntrusiveRefCounted base, members, GetPatrolRefCanBeUsedBy; the
// size, 0x28)
class ExtraDataList
{
public:
    bool GetPatrolRefCanBeUsedBy(const TESObjectREFR* apUser);

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// Whether the patrol reference may be used by the given reference (in the game's extra data memory context, with the
// list locked for reading): a patrol reference nobody is using may be used by anyone; otherwise its in-use data decides.
// The memory context's other arguments do not reach the code: written false, __FILE__ and __LINE__.
bool ExtraDataList::GetPatrolRefCanBeUsedBy(const TESObjectREFR* apUser)
{
    AutoMemContext memContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> listLock(ExtraRWLock);
    ExtraPatrolRefInUseData* pInUseData =
        static_cast<ExtraPatrolRefInUseData*>(ExtraData.GetExtraData(EXTRA_PATROL_REF_IN_USE_DATA));
    if (!pInUseData)
        return true;
    return pInUseData->GetCanBeUsedBy(apUser);
}
}   // namespace ns_ExtraDataList_GetPatrolRefCanBeUsedBy

// @f4 0x140094cc0  shared/extradata/ExtraDataList.cpp:7521
namespace ns_ExtraDataList_SetCell3D {
extern __declspec(thread) uint32_t etMemContextS;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;   // 0x08
};


class ExtraCell3D : public BSExtraData {
public:
    ExtraCell3D(NiRefObject* object);

    NiRefObject* object;   // 0x18
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct ExtraDataList {
    BSExtraData* GetByType(unsigned char type);
    void ExtraDataList_AddExtra(BSExtraData* extra);
    void ExtraDataList_RemoveExtra_uchar(unsigned char type);
    void ExtraDataList_SetCell3D(NiRefObject* object);
};

// Sets the cell's 3D on its ExtraCell3D, adding one when missing; a null object removes it.
void ExtraDataList::ExtraDataList_SetCell3D(NiRefObject* object)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x5e;
    if (object) {
        ExtraCell3D* extra = static_cast<ExtraCell3D*>(GetByType(2));
        if (extra) {
            NiRefObject* old = extra->object;
            if (old != object) {
                _InterlockedIncrement(&object->refCount);
                extra->object = object;
                if (old) {
                    long count = _InterlockedDecrement(&old->refCount);
                    if (count == 0)
                        old->DeleteThis();
                }
            }
        } else {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(ExtraCell3D), 0, false);
            ExtraCell3D* created = memory ? new (memory) ExtraCell3D(object) : 0;
            ExtraDataList_AddExtra(created);
        }
    } else {
        ExtraDataList_RemoveExtra_uchar(2);
    }
    etMemContextS = saved.value;
}
}   // namespace ns_ExtraDataList_SetCell3D

// @f4 0x140094dc0  shared/extradata/ExtraDataList.cpp:7537
namespace ns_ExtraDataList_GetCell3D {



class ExtraDataList
{
public:
    BSExtraData* GetExtraData(uint8_t acType) const;
    NiNode* GetCell3D();
};

// src: PC_PDB_2019 0x140094dc0
NiNode* ExtraDataList::GetCell3D()
{
    ExtraCell3D* pExtra = static_cast<ExtraCell3D*>(GetExtraData(2));
    return pExtra ? pExtra->spCellNode : NiPointer<NiNode>();
}
}   // namespace ns_ExtraDataList_GetCell3D

// @f4 0x140094e80  shared/extradata/ExtraDataList.cpp:7554
namespace ns_ExtraDataList_SetbhkWorld {
extern __declspec(thread) int etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

struct bhkWorld
{
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

class CellHfCollision;
struct ExtraHavok
{
    uint8_t type;
    uint8_t pad1[0x17];
    bhkWorld* world;
    CellHfCollision* pad20;
};

struct AutoMemContext
{
    int saved;
    AutoMemContext(int ctx)
    {
        saved = etMemContextS;
        etMemContextS = ctx;
    }
    ~AutoMemContext()
    {
        etMemContextS = saved;
    }
};

struct ExtraDataList
{
    void* vtbl;
    void ExtraDataList_SetbhkWorld(bhkWorld* apWorld);
};

void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
ExtraHavok* ExtraHavok_ctor(void* memory, bhkWorld* apWorld);
ExtraHavok* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
uint8_t ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, uint8_t type);
void* ExtraDataList_AddExtra(ExtraDataList* list, ExtraHavok* extra);

void ExtraDataList::ExtraDataList_SetbhkWorld(bhkWorld* apWorld)
{
    AutoMemContext ctx(0x5e);
    if (apWorld)
    {
        ExtraHavok* extra = ExtraDataList_GetExtraData(this, 1);
        if (extra)
        {
            bhkWorld* old = extra->world;
            if (old != apWorld)
            {
                _InterlockedIncrement(&apWorld->refCount);
                extra->world = apWorld;
                if (old)
                {
                    long count0 = _InterlockedDecrement(&old->refCount);
                    if (count0 == 0)
                        old->DeleteThis();
                }
            }
        }
        else
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(ExtraHavok), 0, 0);
            ExtraHavok* created = memory ? ExtraHavok_ctor(memory, apWorld) : 0;
            ExtraDataList_AddExtra(this, created);
        }
    }
    else
    {
        ExtraDataList_RemoveExtra_uchar(this, 1);
    }
}
}   // namespace ns_ExtraDataList_SetbhkWorld

// @f4 0x140094f80  shared/extradata/ExtraDataList.cpp:7574
namespace ns_ExtraDataList_GetbhkWorld {
// src: PDB 1.10.155 (base)
// src: PDB 1.10.155 (base)
class bhkWorld : public NiObject
{
};

// src: PDB 1.10.155 (base)
class CellHfCollision : public NiRefObject
{
};


// src: PDB 1.10.155 (members)
class ExtraHavok : public BSExtraData
{
public:
    NiPointer<bhkWorld> spWorld;                    // 18
    NiPointer<CellHfCollision> spCellHfCollision;   // 20
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(uint8_t acType) const;
    bhkWorld* GetbhkWorld() const;
};

// src: PC_PDB_2019 0x140094f80
bhkWorld* ExtraDataList::GetbhkWorld() const
{
    ExtraHavok* pExtra = static_cast<ExtraHavok*>(GetExtraData(1));
    return pExtra ? pExtra->spWorld : NiPointer<bhkWorld>();
}
}   // namespace ns_ExtraDataList_GetbhkWorld

// @f4 0x140095130  shared/extradata/ExtraDataList.cpp:7604
namespace ns_ExtraDataList_GetCellHfCollision {
// src: PDB 1.10.155 (base)
// src: PDB 1.10.155 (base)
class bhkWorld : public NiObject
{
};

// src: PDB 1.10.155 (base)
class CellHfCollision : public NiRefObject
{
};


// src: PDB 1.10.155 (members)
class ExtraHavok : public BSExtraData
{
public:
    NiPointer<bhkWorld> spWorld;                    // 18
    NiPointer<CellHfCollision> spCellHfCollision;   // 20
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(uint8_t acType) const;
    CellHfCollision* GetCellHfCollision() const;
};

// src: PC_PDB_2019 0x140095130
CellHfCollision* ExtraDataList::GetCellHfCollision() const
{
    ExtraHavok* pExtra = static_cast<ExtraHavok*>(GetExtraData(1));
    return pExtra ? pExtra->spCellHfCollision : NiPointer<CellHfCollision>();
}
}   // namespace ns_ExtraDataList_GetCellHfCollision

// @f4 0x1400951e0  shared/extradata/ExtraDataList.cpp:7613
namespace ns_ExtraDataList_SetRegionList {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext_1400951e0
{
    explicit ScopedMemoryContext_1400951e0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1400951e0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();


class ExtraRegionList : public BSExtraData
{
public:
    ExtraRegionList(TESRegionList* apList) throw();

    TESRegionList* pRegionList;     // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(uint8_t type) const throw();
    BSExtraData* AddExtra(BSExtraData* apExtra) throw();
    bool RemoveExtra(uint8_t type) throw();
    void SetRegionList(TESRegionList* apList);
};

// src: PC_PDB_2019 0x1400951e0
void ExtraDataList::SetRegionList(TESRegionList* apList)
{
    ScopedMemoryContext_1400951e0 scope(0x5e);
    if (apList)
    {
        ExtraRegionList* extra = (ExtraRegionList*)GetExtraData(4);
        if (extra)
        {
            TESRegionList* old = extra->pRegionList;
            if (old && old != apList)
                delete old;
            extra->pRegionList = apList;
        }
        else
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x20, 0, false);
            extra = memory ? new (memory) ExtraRegionList(apList) : 0;
            AddExtra(extra);
        }
    }
    else
    {
        RemoveExtra(4);
    }
}
}   // namespace ns_ExtraDataList_SetRegionList

// @f4 0x140095ab0  shared/extradata/ExtraDataList.cpp:11719
namespace ns_ExtraDataList_SetSavedAnimation {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const char str_SetSavedAnimation_is_being_called_when_t[];

struct ScopedMemoryContext_140095ab0
{
    explicit ScopedMemoryContext_140095ab0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140095ab0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

void SaveGameWarning(const char* fmt, ...);


class ExtraSavedAnimation : public BSExtraData
{
public:
    ExtraSavedAnimation() throw();
    void DeleteBuffer() throw();

    void* buffer;       // 0x18
};

class BGSLoadGameSubBuffer
{
public:
    void* Buffer;
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(uint8_t type) const throw();
    bool RemoveExtra(uint8_t type) throw();
    BSExtraData* AddExtra(BSExtraData* extra) throw();

    void SetSavedAnimation(const BGSLoadGameSubBuffer& arBuffer);
};

// src: PC_PDB_2019 0x140095ab0
void ExtraDataList::SetSavedAnimation(const BGSLoadGameSubBuffer& arBuffer)
{
    ScopedMemoryContext_140095ab0 scope(0x5e);
    if (!arBuffer.Buffer)
    {
        RemoveExtra(0x41);
        return;
    }
    ExtraSavedAnimation* extra = (ExtraSavedAnimation*)GetExtraData(0x41);
    if (extra)
    {
        SaveGameWarning(str_SetSavedAnimation_is_being_called_when_t);
        extra->DeleteBuffer();
    }
    else
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x20, 0, false);
        extra = memory ? new (memory) ExtraSavedAnimation() : 0;
        AddExtra(extra);
    }
    extra->buffer = arBuffer.Buffer;
}
}   // namespace ns_ExtraDataList_SetSavedAnimation

// @f4 0x1400961b0  shared/extradata/ExtraDataList.cpp:7289
namespace ns_ExtraDataList_SetStartingLocation {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
class BGSLocation;
class ExtraStartingPosition;


class ExtraStartingPosition : public BSExtraData {
public:
    NiPoint3 position;
    NiPoint3 angle;
    BGSLocation* location;
};

extern __declspec(thread) unsigned etMemContextS;

class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = previous; }
private:
    unsigned previous;
};

class ExtraDataList {
public:
    ExtraStartingPosition* SetStartingPositionPtr(TESObjectREFR* apObject);
    const NiPoint3& SetStartingLocation(TESObjectREFR*, const NiPoint3&, const NiPoint3&, BGSLocation*);
};

// src: PC_PDB_2019 0x1400961b0
const NiPoint3& ExtraDataList::SetStartingLocation(TESObjectREFR* apObject, const NiPoint3& arNewLocation,
    const NiPoint3& arNewAngle, BGSLocation* apLocation)
{
    ScopedMemoryContext memoryContext(0x5e);
    ExtraStartingPosition* extra = SetStartingPositionPtr(apObject);

    extra->position = arNewLocation;
    extra->angle = arNewAngle;
    extra->location = apLocation;

    return arNewLocation;
}
}   // namespace ns_ExtraDataList_SetStartingLocation

// @f4 0x140096550  shared/extradata/ExtraDataList.cpp:7385
namespace ns_ExtraDataList_SetAction {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct BSExtraData
{
    uint8_t pad00[0x12];
    uint8_t index;          // 0x12
    uint8_t pad13[5];
    uint8_t flags;          // 0x18
    uint8_t pad19[7];
    void* target;           // 0x20
};

class ExtraAction : public BSExtraData
{
public:
    ExtraAction(uint8_t flags);
    uint8_t pad28[0x10];
};

class BSReadWriteLock
{
public:
    void BSReadWriteLock_LockForWrite() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140096550
{
    explicit BSAutoWriteLock_140096550(BSReadWriteLock* l) throw() : lock(l) { lock->BSReadWriteLock_LockForWrite(); }
    ~BSAutoWriteLock_140096550() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Deletable_140096550
{
    virtual void* Delete(uint32_t flags);
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();

    uint8_t pad00[8];
    uint8_t table[0x18];        // 0x08
    BSReadWriteLock lock;       // 0x20
public:
    void SetAction(uint32_t value);
};

Deletable_140096550* BaseExtraList_UnlinkExtra(void* table, uint32_t key) throw();
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

void ExtraDataList::SetAction(uint32_t aeType)
{
    BSExtraData* extra = GetByType(0xd);
    if (extra)
    {
        uint32_t combined = extra->flags | aeType;
        if (combined == 1 && extra->target == 0)
        {
            BSAutoWriteLock_140096550 guard(&lock);
            Deletable_140096550* removed = BaseExtraList_UnlinkExtra(table, extra->index);
            if (removed)
                removed->Delete(1);
        }
        else
        {
            extra->flags = (uint8_t)combined;
        }
    }
    else if (aeType != OBJECT_ACTION_USE_DEFAULT)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x28, 0, false);
        extra = memory ? new (memory) ExtraAction((uint8_t)(aeType | 1)) : 0;
        ExtraDataList_AddExtra(this, extra);
    }
}
}   // namespace ns_ExtraDataList_SetAction

// @f4 0x140096650  shared/extradata/ExtraDataList.cpp:7401
namespace ns_ExtraDataList_ClearAction {
enum OBJECT_ACTION {};
enum EXTRA_DATA_TYPE { kAction = 13 };

class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t type;
};

class ExtraAction : public BSExtraData {
public:
    ExtraAction(uint8_t flags);

    uint8_t cFlags;
    TESObjectREFR* pActionRef;
};

class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}


class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForWrite(); }
    ~BSAutoWriteLock() { if (lock) lock->UnlockWrite(); }

    BSReadWriteLock* lock;
};

class BaseExtraList {
public:
    BSExtraData* UnlinkExtra(uint8_t type);

    BSExtraData* head;
    void* flags;
    void* tail;
};


// src: PC_PDB_2019 (layout from pack)
class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BSExtraData* GetExtraData(uint8_t type) const;
    BSExtraData* AddExtra(BSExtraData* extra);
    void ClearAction(OBJECT_ACTION aeType);

    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 0x140096650
void ExtraDataList::ClearAction(OBJECT_ACTION aeType) {
    ExtraAction* action = static_cast<ExtraAction*>(GetExtraData(kAction));
    if (action) {
        int flags = action->cFlags & ~aeType;
        if (flags == 1 && !action->pActionRef) {
            BSAutoWriteLock guard(&ExtraRWLock);
            BSExtraData* extra = ExtraData.UnlinkExtra(action->type);
            if (extra)
                delete extra;
        } else
            action->cFlags = static_cast<uint8_t>(flags);
    } else if (aeType == OBJECT_ACTION_USE_DEFAULT) {
        void* memory = MemoryManager::GetSingleton().Allocate(sizeof(ExtraAction), 0, false);
        AddExtra(memory ? new (memory) ExtraAction(0) : 0);
    }
}
}   // namespace ns_ExtraDataList_ClearAction

// @f4 0x1400969c0  shared/extradata/ExtraDataList.cpp:7464
namespace ns_ExtraDataList_SetActionAndRef {
extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};


// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};


// src: PC_PDB_2019 (BSExtraData, reduced)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory);

    BSExtraData* pNext;         // 08
    uint16_t usFlags;           // 10
    uint8_t eType;              // 12
};

// src: PC_PDB_2019 (OBJECT_ACTION)
enum OBJECT_ACTION
{
    OBJECT_ACTION_NONE = 0,
    OBJECT_ACTION_ACTIVATE = 1
};

// src: PC_PDB_2019 (ExtraAction)
class ExtraAction : public BSExtraData
{
public:
    enum { EXTRATYPE = 0xd };

    ExtraAction(unsigned char aucAction, TESObjectREFR* apRef) throw();

    unsigned char ucAction;       // 18
    TESObjectREFR* pActionRef;    // 20
};

// src: PC_PDB_2019 (BaseExtraList, reduced)
class BaseExtraList
{
public:
    BSExtraData* UnlinkExtra(unsigned char aeType) throw();

    BSExtraData* pHead;           // 00
    BSExtraData** ppTail;         // 08
    uint8_t* pPresenceFlags;      // 10
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSExtraData* AddExtra(BSExtraData* apExtra) throw();
    // ExtraDataList::GetByType (bound with a struct-keyed BSExtraData)
    BSExtraData* ExtraDataList_GetExtraData(unsigned char aeType) throw();

    void SetActionAndRef(OBJECT_ACTION aeType, TESObjectREFR* apRefIn);

    uint32_t uiRefCount;          // 00
    BaseExtraList ExtraData;      // 08
    BSReadWriteLock ExtraRWLock;  // 20
};

// src: PC_PDB_2019 0x1400969c0
void ExtraDataList::SetActionAndRef(OBJECT_ACTION aeType, TESObjectREFR* apRefIn)
{
    ExtraAction* pExtra = static_cast<ExtraAction*>(ExtraDataList_GetExtraData(ExtraAction::EXTRATYPE));
    if (pExtra)
    {
        int iAction = pExtra->ucAction | aeType;
        if (iAction == OBJECT_ACTION_ACTIVATE && !apRefIn)
        {
            BSAutoWriteLock locker(&ExtraRWLock);
            delete ExtraData.UnlinkExtra(pExtra->eType);
        }
        else
        {
            pExtra->ucAction = (unsigned char)iAction;
            pExtra->pActionRef = apRefIn;
        }
    }
    else if (aeType != OBJECT_ACTION_ACTIVATE || apRefIn)
    {
        AddExtra(new ExtraAction((unsigned char)(aeType | OBJECT_ACTION_ACTIVATE), apRefIn));
    }
}
}   // namespace ns_ExtraDataList_SetActionAndRef

// @f4 0x140096c10  shared/extradata/ExtraDataList.cpp:14489
namespace ns_ExtraDataList_AddFactionChangesExtra {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

struct BSExtraData;

class ExtraDataList {
public:
    void AddFactionChangesExtra();
    BSExtraData* GetByType(unsigned char type);
};

extern "C" {
BSExtraData* ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra);
void MemoryManager_UpdateInitState(char* buffer, unsigned int* fence);
void* ExtraFactionChanges_ctor_ExtraDataObjects(void* object);
}


struct ContextGuard {
    uint32_t saved;
    ContextGuard() : saved(etMemContextS) { etMemContextS = 94; }
    ~ContextGuard() { etMemContextS = saved; }
};

// src: PC_PDB_2019 0x140096c10
// Adds an ExtraFactionChanges record when this list does not already carry one.
void ExtraDataList::AddFactionChangesExtra()
{
    ContextGuard guard;

    if (!GetByType(0x5B)) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);

        BSExtraData* extra = reinterpret_cast<BSExtraData*>(MemoryManager_Instance_cbuffer.Allocate(0x40, 0, false));
        if (extra)
            extra = reinterpret_cast<BSExtraData*>(ExtraFactionChanges_ctor_ExtraDataObjects(extra));
        ExtraDataList_AddExtra(this, extra);
    }
}
}   // namespace ns_ExtraDataList_AddFactionChangesExtra

// @f4 0x140096dd0  shared/extradata/ExtraDataList.cpp:14530
namespace ns_ExtraDataList_AddCrimeFaction {
class TESFaction;

// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t etMemContextS;

// The memory contexts allocations are filed under. Only the one this function uses is listed; its enumerator name
// is reasoned.
enum MEM_CONTEXT
{
    MEM_CONTEXT_EXTRA_DATA = 0x5E
};

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
// src: shared symbol map ??0AutoMemContext@@QEAA@W4MEM_CONTEXT@@_NPEBDH@Z (the constructor, which the game inlines
// here). Its last three parameters leave no code in this build, so their defaults are reasoned.
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool = false, const char* = 0, int = 0) : uiPreviousContext(etMemContextS)
    {
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// One piece of extra data on a reference.
class BSExtraData
{
public:
    virtual ~BSExtraData();

    // Extra data comes from the engine heap.
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem) { MemoryManager::Instance().Deallocate(pvMem, false); }

    BSExtraData*   pNext;     // 0x08
    unsigned short usFlags;   // 0x10
    unsigned char  eType;     // 0x12
};

// A reference's own changes to its factions. Only the crime-faction override is used here; the member names are
// reasoned.
class ExtraFactionChanges : public BSExtraData
{
public:
    ExtraFactionChanges();

    bool        bRemoveCrimeFaction;   // 0x18: the reference has no crime faction, whatever its base form says
    void*       FactionChangesA_pBuffer;                 // 0x20
    void*       unk28;                 // 0x28
    void*       unk30;                 // 0x30
    TESFaction* pCrimeFaction;         // 0x38
};

class ExtraDataList;

// ExtraDataList::GetByType. The shared map binds that name with BSExtraData as a struct, the other members with it as
// a class, so this one call goes through its address.
BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* apList, unsigned char aeType);

class ExtraDataList
{
public:
    enum { EXTRA_FACTION_CHANGES = 0x5B };

    BSExtraData* AddExtra(BSExtraData* apExtra);
    void AddCrimeFaction(TESFaction* apFaction);
};

// src: PC_PDB_2019 0x140096dd0
void ExtraDataList::AddCrimeFaction(TESFaction* apFaction)
{
    AutoMemContext memContext(MEM_CONTEXT_EXTRA_DATA);
    ExtraFactionChanges* pExtra = static_cast<ExtraFactionChanges*>(ExtraDataList_GetExtraData(this, EXTRA_FACTION_CHANGES));
    if (!pExtra)
    {
        pExtra = new ExtraFactionChanges;
        AddExtra(pExtra);
    }
    if (!apFaction)
        pExtra->bRemoveCrimeFaction = true;
    pExtra->pCrimeFaction = apFaction;
}
}   // namespace ns_ExtraDataList_AddCrimeFaction

// @f4 0x1400971f0  shared/extradata/ExtraDataList.cpp:14570
namespace ns_ExtraDataList_SetActorCauseExtra {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};


template <class T>
struct BSAutoWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

enum EXTRA_DATA_TYPE {
    kExtraData_ActorCause = 0x5d
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

// src: PC_PDB_2019 (class name).  Reference count at +0x14.
class ActorCause {
public:
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount();

    char pad00[0x14];
    volatile long iRefCount;  // 14
};


// src: PC_PDB_2019 (class name)
class ExtraActorCause : public BSExtraData {
public:
    ExtraActorCause() : BSExtraData(kExtraData_ActorCause) {}
    virtual ~ExtraActorCause();

    NiPointer<ActorCause> spActorCause;  // 18
};

// src: PC_PDB_2019 (class and member names)
class BaseExtraList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    BSExtraData* UnlinkExtra(uint8_t aeType);

    bool HasType(uint8_t aeType) const
    {
        if (!pPresenceBits)
            return false;
        return ((pPresenceBits[aeType >> 3] >> (aeType % 8)) & 1) != 0;
    }

    BSExtraData* GetByType(uint8_t aeType) const
    {
        BSExtraData* pFound = nullptr;
        if (HasType(aeType)) {
            for (BSExtraData* pExtra = pHead; pExtra && !pFound; pExtra = pExtra->pNext) {
                if (pExtra->ucType == aeType) {
                    pFound = pExtra;
                }
            }
        }
        return pFound;
    }

    BSExtraData* pHead;        // 00
    BSExtraData** ppTail;      // 08
    uint8_t* pPresenceBits;    // 10
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    void SetActorCauseExtra(ActorCause* apActorCause);

    uint64_t uiRefCount;           // 00
    BaseExtraList ExtraData;       // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x1400971f0
void ExtraDataList::SetActorCauseExtra(ActorCause* apActorCause)
{
    ScopedMemoryContext context(94);
    BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> kLock(ExtraRWLock);
    if (!apActorCause) {
        if (ExtraData.HasType(kExtraData_ActorCause)) {
            BSExtraData* pRemoved = ExtraData.UnlinkExtra(kExtraData_ActorCause);
            if (pRemoved) {
                delete pRemoved;
            }
        }
    } else {
        ExtraActorCause* pExtra = static_cast<ExtraActorCause*>(ExtraData.GetByType(kExtraData_ActorCause));
        if (!pExtra) {
            pExtra = new ExtraActorCause();
            ExtraData.AddExtra(pExtra);
        }
        pExtra->spActorCause = apActorCause;
    }
}
}   // namespace ns_ExtraDataList_SetActorCauseExtra

// @f4 0x1400974c0  shared/extradata/ExtraDataList.cpp:14680
namespace ns_ExtraDataList_SetAmmoCount {
extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (EXTRA_DATA_TYPE)
enum EXTRA_DATA_TYPE
{
    kAmmo = 0x6a
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    BSExtraData(EXTRA_DATA_TYPE aeType) : pNext(0), usFlags(0), eType((unsigned char)aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }

    BSExtraData* pNext;         // 08
    unsigned short usFlags;     // 10
    unsigned char eType;        // 12
};

// src: PC_PDB_2019 (ExtraAmmo)
class ExtraAmmo : public BSExtraData
{
public:
    ExtraAmmo(unsigned int auiCount) : BSExtraData(kAmmo), uiCount(auiCount) {}
    virtual ~ExtraAmmo();

    unsigned int uiCount;       // 18
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void SetAmmoCount(unsigned int auiCount);

    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(unsigned char aeType);
};

// src: PC_PDB_2019 (ExtraDataList::GetExtraData returns struct BSExtraData*; class-key mismatch, so called by address)
BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* apList, unsigned char aeType);

// src: PC_PDB_2019 0x1400974c0 (Shared/ExtraData/ExtraDataList.cpp)
void ExtraDataList::SetAmmoCount(unsigned int auiCount)
{
    MemoryContextScope scope(0x5e);
    if (auiCount) {
        ExtraAmmo* pAmmo = (ExtraAmmo*)ExtraDataList_GetExtraData(this, kAmmo);
        if (pAmmo)
            pAmmo->uiCount = auiCount;
        else
            AddExtra(new ExtraAmmo(auiCount));
    } else {
        RemoveExtra(kAmmo);
    }
}
}   // namespace ns_ExtraDataList_SetAmmoCount

// @f4 0x1400975b0  shared/extradata/ExtraDataList.cpp:10650
namespace ns_ExtraDataList_AddGuard {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};


template <class T>
struct BSAutoWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

enum EXTRA_DATA_TYPE {
    kExtraData_GuardedRefData = 0x78
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};


// src: PC_PDB_2019 (class and member names)
class ExtraGuardedRefData : public BSExtraData {
public:
    ExtraGuardedRefData();
    virtual ~ExtraGuardedRefData();

    void AddGuard(Actor* apActor, unsigned __int64 aiTimestamp, bool abOldStyleGuardPackage);

    char pad18[0x30 - 0x18];
};

// src: PC_PDB_2019 (class and member names)
class BaseExtraList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);

    bool HasType(uint8_t aeType) const
    {
        if (!pPresenceBits)
            return false;
        return ((pPresenceBits[aeType >> 3] >> (aeType % 8)) & 1) != 0;
    }

    BSExtraData* GetByType(uint8_t aeType) const
    {
        BSExtraData* pFound = nullptr;
        if (HasType(aeType)) {
            for (BSExtraData* pExtra = pHead; pExtra && !pFound; pExtra = pExtra->pNext) {
                if (pExtra->ucType == aeType) {
                    pFound = pExtra;
                }
            }
        }
        return pFound;
    }

    BSExtraData* pHead;        // 00
    BSExtraData** ppTail;      // 08
    uint8_t* pPresenceBits;    // 10
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    void AddGuard(Actor* apActor, unsigned __int64 aiTimestamp, bool abOldStyleGuardPackage);

    uint64_t uiRefCount;           // 00
    BaseExtraList ExtraData;       // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x1400975b0
void ExtraDataList::AddGuard(Actor* apActor, unsigned __int64 aiTimestamp, bool abOldStyleGuardPackage)
{
    ScopedMemoryContext context(94);
    BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> kLock(ExtraRWLock);
    ExtraGuardedRefData* pExtra = static_cast<ExtraGuardedRefData*>(ExtraData.GetByType(kExtraData_GuardedRefData));
    if (!pExtra) {
        pExtra = new ExtraGuardedRefData();
        ExtraData.AddExtra(pExtra);
    }
    pExtra->AddGuard(apActor, aiTimestamp, abOldStyleGuardPackage);
}
}   // namespace ns_ExtraDataList_AddGuard

// @f4 0x1400976f0  shared/extradata/ExtraDataList.cpp:10667
namespace ns_ExtraDataList_RemoveGuard {
// src: PC_PDB_2019 0x1400976f0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, the lock policy)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_EXTRADATA = 0x5e
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (brief
// 026's verified form, 0x141c95bc0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the enumerator this function uses, with its literal value)
enum EXTRA_DATA_TYPE
{
    EXTRA_GUARDED_REF_DATA = 0x78
};



// src: PDB 1.10.155 (members, HasExtra, GetExtraData, UnlinkExtra and their parameter; the size, 0x18). HasExtra and
// GetExtraData as the game's own copies show them (0x140080710, 0x140080680): the type's bit in the flag bytes, then
// the first extra data of that type in the list.
class BaseExtraList
{
public:
    bool HasExtra(unsigned char acType) const
    {
        if (pFlags)
        {
            unsigned int uiIndex = acType >> 3;
            if (uiIndex < 27)
                return (pFlags[uiIndex] & (1 << (acType & 7))) != 0;
        }
        return false;
    }

    BSExtraData* GetExtraData(unsigned char acType) const
    {
        BSExtraData* pFound = 0;
        if (HasExtra(acType))
        {
            for (BSExtraData* pExtra = pHead; pExtra && !pFound; pExtra = pExtra->pNext)
            {
                if (pExtra->cEtype == acType)
                    pFound = pExtra;
            }
        }
        return pFound;
    }

    BSExtraData* UnlinkExtra(unsigned char acType);

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// src: PDB 1.10.155 (the reference count of the BSIntrusiveRefCounted base, members, RemoveGuard; the size, 0x28)
class ExtraDataList
{
public:
    void RemoveGuard(Actor* apActor);

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// Takes the actor off the reference's guards (in the game's extra data memory context, with the list locked for
// writing); guard data left with no guard is unlinked from the list and deleted. The memory context's other arguments
// do not reach the code: written false, __FILE__ and __LINE__.
void ExtraDataList::RemoveGuard(Actor* apActor)
{
    AutoMemContext memContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> listLock(ExtraRWLock);
    ExtraGuardedRefData* pGuardData = static_cast<ExtraGuardedRefData*>(ExtraData.GetExtraData(EXTRA_GUARDED_REF_DATA));
    if (pGuardData)
    {
        pGuardData->RemoveGuard(apActor);
        if (pGuardData->IsEmpty())
            delete ExtraData.UnlinkExtra(pGuardData->cEtype);
    }
}
}   // namespace ns_ExtraDataList_RemoveGuard

// @f4 0x1400983b0  shared/extradata/ExtraDataList.cpp:16060
namespace ns_ExtraDataList_SetExtraFlag {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};


template <class T>
struct BSAutoWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

enum EXTRA_DATA_TYPE {
    kExtraData_Flags = 0xa0
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

enum EXTRA_FLAGS_ENUM {
};

// src: PC_PDB_2019 (class name).  Reasoned field.
class ExtraFlags : public BSExtraData {
public:
    ExtraFlags() : BSExtraData(kExtraData_Flags), uiFlags(0) {}
    virtual ~ExtraFlags();

    uint32_t uiFlags;  // 18
};

// src: PC_PDB_2019 (class and member names)
class BaseExtraList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    BSExtraData* UnlinkExtra(uint8_t aeType);

    bool HasType(uint8_t aeType) const
    {
        if (!pPresenceBits)
            return false;
        return ((pPresenceBits[aeType >> 3] >> (aeType % 8)) & 1) != 0;
    }

    BSExtraData* GetByType(uint8_t aeType) const
    {
        BSExtraData* pFound = nullptr;
        if (HasType(aeType)) {
            for (BSExtraData* pExtra = pHead; pExtra && !pFound; pExtra = pExtra->pNext) {
                if (pExtra->ucType == aeType) {
                    pFound = pExtra;
                }
            }
        }
        return pFound;
    }

    BSExtraData* pHead;        // 00
    BSExtraData** ppTail;      // 08
    uint8_t* pPresenceBits;    // 10
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    void SetExtraFlag(EXTRA_FLAGS_ENUM aeFlag, bool abValue);

    uint64_t uiRefCount;           // 00
    BaseExtraList ExtraData;       // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x1400983b0
void ExtraDataList::SetExtraFlag(EXTRA_FLAGS_ENUM aeFlag, bool abValue)
{
    ScopedMemoryContext context(94);
    BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> kLock(ExtraRWLock);
    ExtraFlags* pExtra = static_cast<ExtraFlags*>(ExtraData.GetByType(kExtraData_Flags));
    if (pExtra) {
        if (abValue)
            pExtra->uiFlags |= aeFlag;
        else
            pExtra->uiFlags &= ~aeFlag;
        if (pExtra->uiFlags == 0) {
            BSExtraData* pRemoved = ExtraData.UnlinkExtra(pExtra->ucType);
            if (pRemoved)
                delete pRemoved;
        }
    } else if (abValue) {
        pExtra = new ExtraFlags();
        ExtraData.AddExtra(pExtra);
        pExtra->uiFlags |= aeFlag;
    }
}
}   // namespace ns_ExtraDataList_SetExtraFlag

// @f4 0x1400987f0  shared/extradata/ExtraDataList.cpp:15053
namespace ns_ExtraDataList_ForEachAliasInExtraInstanceArray {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = rEntry.pObject;
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    bool QFlag5() const { return ((iFormFlags >> 5) & 1) != 0; }

    TESFileArray* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class ExtraDataList;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // spExtraList (offset 0x100) is not in the shared headers yet.
    ExtraDataList* QExtraList() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + 0x100); }
};

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull; // the null reference handle

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}


// The reference an inventory item's extra data came from (type 0x1c).
struct ExtraReferenceHandle : public BSExtraData
{
    BSPointerHandle<TESObjectREFR> hContainerRef;
};

// The aliases a reference fills (type 0x88).
namespace TESObjectREFRDef
{
class IAliasFunctor;
}

struct ExtraAliasInstanceArray : public BSExtraData
{
    void ForEachAlias(TESObjectREFRDef::IAliasFunctor& arFunctor);

    void* pAliases;
    unsigned int uiCapacity;
    unsigned int uiCount;
};

class ExtraDataList
{
public:
    void ForEachAliasInExtraInstanceArray(TESObjectREFRDef::IAliasFunctor& arkFunctor) const;
    BSExtraData* GetExtraData(unsigned char aeType) const;
};

// src: PC_PDB_2019 0x1400987f0
void ExtraDataList::ForEachAliasInExtraInstanceArray(TESObjectREFRDef::IAliasFunctor& arkFunctor) const
{
    ExtraReferenceHandle* pRefHandle = static_cast<ExtraReferenceHandle*>(GetExtraData(0x1c));
    const BSPointerHandle<TESObjectREFR> hRef = pRefHandle ? BSPointerHandle<TESObjectREFR>(pRefHandle->hContainerRef)
                                                           : BSPointerHandle<TESObjectREFR>(BSUntypedPointerHandle_21_5_hNull);
    NiPointer<TESObjectREFR> spref = GetReference(hRef);
    ExtraAliasInstanceArray* pAliases;
    if (spref && spref->QFlag5())
        pAliases = static_cast<ExtraAliasInstanceArray*>(spref->QExtraList()->GetExtraData(0x88));
    else
        pAliases = static_cast<ExtraAliasInstanceArray*>(GetExtraData(0x88));
    if (pAliases)
        pAliases->ForEachAlias(arkFunctor);
}
}   // namespace ns_ExtraDataList_ForEachAliasInExtraInstanceArray

// @f4 0x1400989a0  shared/extradata/ExtraDataList.cpp:15422
namespace ns_ExtraDataList_HasQuestObjectAlias {


class ExtraDataList;

class TESFileArray;
class TESForm
{
public:
	virtual ~TESForm();
	TESFileArray* pSourceFiles;
	unsigned int iFormFlags;
	unsigned int iFormID;
	uint16_t sInGameFormFlags;
	uint8_t cFormType;
	bool GetFlag5() const { return ((iFormFlags >> 5) & 1) != 0; }
};

class TESObjectREFR : public TESForm
{
public:
	BSHandleRefObject handleRefObject;
	char pad30[0x100 - 0x30];
	ExtraDataList* pExtraList;
	void DecRefCount() { handleRefObject.DecRefCount(); }
};


template<int A, int B>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template<class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	H handle;
};


template<class T, class M>
class BSPointerHandleManagerInterface
{
public:
	static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& ptr);
};

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;


struct ExtraReferenceHandle : BSExtraData
{
	BSPointerHandle<TESObjectREFR> hRef;
};


class ExtraDataList
{
public:
	BSExtraData* GetByType(unsigned char type);
	bool HasQuestObjectAlias() const;
};

// src: PC_PDB_2019 0x1400989a0
bool ExtraDataList::HasQuestObjectAlias() const
{
	ExtraReferenceHandle* pExtra = (ExtraReferenceHandle*)const_cast<ExtraDataList*>(this)->GetByType(0x1c);
	BSPointerHandle<TESObjectREFR> handle = pExtra ? BSPointerHandle<TESObjectREFR>(pExtra->hRef) : BSPointerHandle<TESObjectREFR>(BSUntypedPointerHandle_21_5_hNull);
	NiPointer<TESObjectREFR> spref;
	BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
	ExtraAliasInstanceArray* pAliases;
	if (spref && spref->GetFlag5()) pAliases = (ExtraAliasInstanceArray*)spref->pExtraList->GetByType(0x88);
	else pAliases = (ExtraAliasInstanceArray*)const_cast<ExtraDataList*>(this)->GetByType(0x88);
	return pAliases && pAliases->HasQuestObject();
}
}   // namespace ns_ExtraDataList_HasQuestObjectAlias

// @f4 0x140098a70  shared/extradata/ExtraDataList.cpp:15438
namespace ns_ExtraDataList_HasAlias {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = rEntry.pObject;
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    bool QFlag5() const { return ((iFormFlags >> 5) & 1) != 0; }

    TESFileArray* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class ExtraDataList;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // spExtraList (offset 0x100) is not in the shared headers yet.
    ExtraDataList* QExtraList() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + 0x100); }
};

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull; // the null reference handle

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}


// The reference an inventory item's extra data came from (type 0x1c).
struct ExtraReferenceHandle : public BSExtraData
{
    BSPointerHandle<TESObjectREFR> hContainerRef;
};

// The aliases a reference fills (type 0x88).
// The alias instance array's heap block (pointer and capacity) and its count.
struct AliasInstanceBlock
{
    void* pAliases;
    unsigned int uiCapacity;
};

struct ExtraAliasInstanceArray : public BSExtraData
{
    AliasInstanceBlock kBlock;
    unsigned int uiCount;
};

class ExtraDataList
{
public:
    bool HasAlias() const;
    BSExtraData* GetExtraData(unsigned char aeType) const;
};

// src: PC_PDB_2019 0x140098a70
bool ExtraDataList::HasAlias() const
{
    ExtraReferenceHandle* pRefHandle = static_cast<ExtraReferenceHandle*>(GetExtraData(0x1c));
    const BSPointerHandle<TESObjectREFR> hRef = pRefHandle ? BSPointerHandle<TESObjectREFR>(pRefHandle->hContainerRef)
                                                           : BSPointerHandle<TESObjectREFR>(BSUntypedPointerHandle_21_5_hNull);
    NiPointer<TESObjectREFR> spref = GetReference(hRef);
    ExtraAliasInstanceArray* pAliases;
    if (spref && spref->QFlag5())
        pAliases = static_cast<ExtraAliasInstanceArray*>(spref->QExtraList()->GetExtraData(0x88));
    else
        pAliases = static_cast<ExtraAliasInstanceArray*>(GetExtraData(0x88));
    return pAliases && pAliases->uiCount != 0;
}
}   // namespace ns_ExtraDataList_HasAlias

// @f4 0x140099210  shared/extradata/ExtraDataList.cpp:16189
namespace ns_ExtraDataList_GetGrassHandleArray {
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);

static inline void* HeapAllocate(uint64_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
}


struct GrassInfo {
    uint8_t unk00[0x20];
};

class ExtraCellGrassData : public BSExtraData
{
public:
    ExtraCellGrassData();
    void* operator new(size_t, void* where) { return where; }
    void operator delete(void*, void*) {}

    GrassInfo info;         // +0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type);
    void AddExtra(BSExtraData* data) throw();
public:
    GrassInfo* GetGrassHandleArray(bool create);
};

GrassInfo* ExtraDataList::GetGrassHandleArray(bool abMustExist)
{
    ExtraCellGrassData* data = (ExtraCellGrassData*)GetByType(0xa7);
    if (!data) {
        if (abMustExist) {
            void* block = HeapAllocate(0x38);
            if (block)
                data = new (block) ExtraCellGrassData();
            else
                data = 0;
            AddExtra(data);
        }
        if (!data)
            return 0;
    }
    return &data->info;
}
}   // namespace ns_ExtraDataList_GetGrassHandleArray

// @f4 0x140099350  shared/extradata/ExtraDataList.cpp:16216
namespace ns_ExtraDataList_SetAddGrassTask {
typedef uint64_t vfunc_t(...);

class ExtraDataList;
class MemoryManager;
void ExtraDataList_SetAddGrassTask(uint8_t *self,uint8_t *a1);
class ExtraDataList {
public:
    BSExtraData * AddExtra(BSExtraData *);
    BSExtraData * GetExtraData(unsigned char) const;
};
class MemoryManager {
    friend void ExtraDataList_SetAddGrassTask(uint8_t *self,uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;

uint64_t ExtraCellGrassData_ctor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
inline uint32_t decref_28(uint8_t * v1, uint8_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*v1);
    if (count == 0) {
        ((void (*)(uint8_t *, uint64_t))((vfunc_t *)**(uint64_t **)v3))(v3,1);
    }
    return count;
}

void ExtraDataList_SetAddGrassTask(uint8_t *self,uint8_t *apTask)
{
    uint8_t *v1;
    uint8_t *v3;
    uint8_t *v4;
    uint8_t *this_00;

    MemoryContextScope ctx0(0x20);
    v4 = ((uint8_t *)(((ExtraDataList *)(self))->GetExtraData(0xa7)));
    if (v4 == (uint8_t *)0x0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x38, 0, false)));
        if (this_00 != (uint8_t *)0x0) {
            v4 = (uint8_t *)ExtraCellGrassData_ctor(this_00);
        }
        else {
            v4 = (uint8_t *)0x0;
        }
        ((ExtraDataList *)(self))->AddExtra((BSExtraData *)(v4));
    }
    v3 = *(uint8_t **)(v4 + 0x30);
    if (v3 != apTask) {
        if (apTask != (uint8_t *)0x0) {
            _InterlockedIncrement((long *)&((fields::AddCellGrassTask *)apTask)->iRefCount);
        }
        *(uint8_t **)(v4 + 0x30) = apTask;
        if (v3 != (uint8_t *)0x0) {
            v1 = v3 + 0x30;
            decref_28(v1, v3);
        }
    }
    return;
}
}   // namespace ns_ExtraDataList_SetAddGrassTask

// @f4 0x140099440  shared/extradata/ExtraDataList.cpp:16229
namespace ns_ExtraDataList_GetAddGrassTask {
class ExtraDataList;
struct AddCellGrassTask {
    virtual void DeleteThis(int a) = 0;
};

extern "C" void* ExtraDataList_GetExtraData(void*, uint8_t);

struct TaskPtr {
    AddCellGrassTask* p;

    TaskPtr(AddCellGrassTask* q) {
        if (q)
            _InterlockedIncrement((long*)((char*)q + 0x30));
        p = q;
    }
    TaskPtr(const TaskPtr& o) : p(o.p) {
        if (p)
            _InterlockedIncrement((long*)(p + 0x30));
    }
    ~TaskPtr() {
        AddCellGrassTask* q = p;
        if (q) {
            long n = _InterlockedDecrement((long*)((char*)q + 0x30));
            if (n == 0)
                q->DeleteThis(1);
        }
    }
    TaskPtr& operator=(const TaskPtr& o) {
        AddCellGrassTask* old = p;
        if (old != o.p) {
            if (o.p)
                _InterlockedIncrement((long*)((char*)o.p + 0x30));
            p = o.p;
            if (old) {
                long n = _InterlockedDecrement((long*)((char*)old + 0x30));
                if (n == 0)
                    old->DeleteThis(1);
            }
        }
        return *this;
    }
};

void ExtraDataList_GetAddGrassTask(ExtraDataList* self, TaskPtr& arTask)
{
    void* extra = ExtraDataList_GetExtraData(self, 0xa7);
    arTask = extra ? TaskPtr(*(AddCellGrassTask**)((char*)extra + 0x30)) : TaskPtr((AddCellGrassTask*)0);
}
}   // namespace ns_ExtraDataList_GetAddGrassTask

// @f4 0x1400995b0  shared/extradata/ExtraDataList.cpp:16264
namespace ns_ExtraDataList_SetInteraction {
extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class ExtraInteraction;

class MemoryManager {
    friend class ExtraInteraction;

protected:
    static void UpdateInitState(char* a_manager, uint32_t* a_state);

public:
    void* Allocate(unsigned __int64 a_size, uint32_t a_alignment, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern BSSpinLock ExtraInteraction_Lock;

class RefrInteraction;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };
typedef BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> InteractionPtr;

class BSExtraData {};

class ExtraInteraction : public BSExtraData {
public:
    explicit ExtraInteraction(const InteractionPtr& a_interaction);
    void* operator new(size_t a_size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
    }
    void operator delete(void* a_memory);

    uint8_t unk[0x30];
};

class ExtraDataList {
public:
    BSExtraData* ExtraDataList_GetExtraData(uint8_t a_type);   // GetByType (the shared map spells its class key differently)
    BSExtraData* AddExtra(BSExtraData* a_extra);
    bool RemoveExtra(uint8_t a_type);
    void SetInteraction(const InteractionPtr& arspInteraction);
};

// src: PC_PDB_2019 0x1400995b0
// Gives the list interaction data (type 0xa9) for the interaction, or removes it when there is none, under the
// extra-data lock with the memory context set to 0x5e.
void ExtraDataList::SetInteraction(const InteractionPtr& arspInteraction)
{
    MemoryContextScope context(0x5e);
    BSAutoLock<BSSpinLock> guard(ExtraInteraction_Lock);
    if (arspInteraction.ptr) {
        if (!ExtraDataList_GetExtraData(0xa9)) {
            AddExtra(new ExtraInteraction(arspInteraction));
        }
    } else {
        RemoveExtra(0xa9);
    }
}
}   // namespace ns_ExtraDataList_SetInteraction

// @f4 0x1400998b0  shared/extradata/ExtraDataList.cpp:16330
namespace ns_ExtraDataList_RemoveInteractionByRider {
template <unsigned int BITS, unsigned int GEN>
class BSUntypedPointerHandle {
public:
    bool operator==(const BSUntypedPointerHandle& arOther) const { return uiHandle == arOther.uiHandle; }
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
};


class RefrInteraction {
public:
    uint8_t pad00[0x10];
    BSPointerHandle<Actor> kRider;  // 10
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct IterBase { ~IterBase() {} };
    class Iterator : public IterBase {
    public:
        explicit Iterator(T* apCur = nullptr) : pCur(apCur) {}
        ~Iterator() {}
        bool operator!=(const Iterator& arOther) const { return pCur != arOther.pCur; }
        T& operator*() const { return *pCur; }
        Iterator& operator++() { ++pCur; return *this; }
        T* pCur;
    };

    void Remove(unsigned int auiIndex, unsigned int auiCount);

    Iterator begin() { return Iterator(this->size == 0 ? nullptr : static_cast<T*>(this->data)); }
    Iterator end() { return Iterator(this->size == 0 ? nullptr : static_cast<T*>(this->data) + this->size); }

    Iterator erase(Iterator aIt)
    {
        unsigned int uiIdx = static_cast<unsigned int>(aIt.pCur - static_cast<T*>(this->data));
        Remove(uiIdx, 1);
        if (this->size == 0) {
            return Iterator(nullptr);
        }
        return Iterator(static_cast<T*>(this->data) + uiIdx);
    }
};


class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock)
    {
        pLock->LockForWrite();
    }

    ~BSAutoWriteLock()
    {
        if (pLock) {
            pLock->UnlockWrite();
        }
    }

    BSReadWriteLock* pLock;
};

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;    // 08
    uint16_t usFlags;      // 10
    uint8_t ucType;        // 12
};

class ExtraInteraction : public BSExtraData {
public:
    BSTArray<BSTSmartPointer<RefrInteraction>> kInteractions;  // 18
};

class BaseExtraList {
public:
    BSExtraData* UnlinkExtra(uint8_t aeType);
    uint8_t pad00[0x18];
};

extern BSSpinLock ExtraInteraction_Lock;

class ExtraDataList;
BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* apList, uint8_t aeType);

class ExtraDataList {
public:
    void RemoveInteractionByRider(const BSPointerHandle<Actor>& arRider);

    uint8_t pad00[0x08];
    BaseExtraList kBaseList;  // 08..20
    BSReadWriteLock kLock;    // 20..28
};

void ExtraDataList::RemoveInteractionByRider(const BSPointerHandle<Actor>& arRiderHandle)
{
    BSAutoLock<BSSpinLock> kSpinLock(ExtraInteraction_Lock);
    ExtraInteraction* pExtra = static_cast<ExtraInteraction*>(ExtraDataList_GetExtraData(this, 0xA9));
    if (!pExtra) {
        return;
    }

    typedef BSTArray<BSTSmartPointer<RefrInteraction>> ArrType;
    ArrType::Iterator it = pExtra->kInteractions.begin();
    int iContinue = 1;
    while (it != pExtra->kInteractions.end() && iContinue == 1) {
        bool bMatch = ((*it)->kRider == arRiderHandle);
        iContinue = bMatch ? 0 : 1;
        if (bMatch) {
            it = pExtra->kInteractions.erase(it);
        } else {
            ++it;
        }
    }

    if (pExtra->kInteractions.size == 0) {
        BSAutoWriteLock kWriteLock(kLock);
        BSExtraData* pUnlinked = kBaseList.UnlinkExtra(pExtra->ucType);
        if (pUnlinked) {
            delete pUnlinked;
        }
    }
}
}   // namespace ns_ExtraDataList_RemoveInteractionByRider

// @f4 0x14009a800  shared/extradata/ExtraDataList.cpp:16844
namespace ns_ExtraDataList_SetBendableSplineInfo {
struct ExtraBendableSplineParams {
    const void* vtable;
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;
    uint8_t field_13;
    uint32_t field_14;
    float Data_fSlack;
    float Data_fThickness;
    float Data_HalfExtents_x;
    float Data_HalfExtents_y;
    float Data_HalfExtents_z;
    uint8_t Data_bEndDetached;
};

struct BSExtraData {
    virtual void Notify(int flag);
};

struct ExtraDataList {
    uint8_t field_00[8];
    uint8_t table[0x18];
    uint8_t lock[0x10];
    void SetBendableSplineInfo(const float* scale, const float* radius, const float* position, const uint8_t* mode);
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char BSExtraData_vftable;

ExtraBendableSplineParams* ExtraDataList_GetExtraData(ExtraDataList* owner, uint8_t type);
void ExtraDataList_AddExtra(ExtraDataList* owner, ExtraBendableSplineParams* data);
ExtraBendableSplineParams* ExtraBendableSplineParams_ctor(void* memory);
bool ExtraBendableSplineParams_IsDefault(ExtraBendableSplineParams* data);
void MemoryManager_UpdateInitState(void* heap, void* flag);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void BSReadWriteLock_LockForWrite(void* lock);
void BSReadWriteLock_UnlockWrite(void* lock);
BSExtraData* BaseExtraList_UnlinkExtra(void* table, uint8_t type);

struct AutoLock {
    void* lock;
    AutoLock(void* target) : lock(target) { BSReadWriteLock_LockForWrite(target); }
    ~AutoLock() { if (lock) BSReadWriteLock_UnlockWrite(lock); }
};

struct ProbeData {
    ExtraBendableSplineParams data;
    ProbeData() { ExtraBendableSplineParams_ctor(&data); }
    ~ProbeData() { data.vtable = &BSExtraData_vftable; }
};

void ExtraDataList::SetBendableSplineInfo(const float* apThickness, const float* apSlack, const float* apHalfExtents, const uint8_t* apDetachedEnd)
{
    ExtraBendableSplineParams* data = ExtraDataList_GetExtraData(this, 0xB4);
    if (!data) {
        ProbeData temp;
        if (apThickness) temp.data.Data_fThickness = *apThickness;
        if (apSlack) temp.data.Data_fSlack = *apSlack;
        if (apHalfExtents) {
            temp.data.Data_HalfExtents_x = apHalfExtents[0];
            temp.data.Data_HalfExtents_y = apHalfExtents[1];
            temp.data.Data_HalfExtents_z = apHalfExtents[2];
        }
        if (apDetachedEnd) temp.data.Data_bEndDetached = *apDetachedEnd;
        if (!ExtraBendableSplineParams_IsDefault(&temp.data)) {
            if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false);
            data = memory ? ExtraBendableSplineParams_ctor(memory) : 0;
            ExtraDataList_AddExtra(this, data);
        }
    }
    if (data) {
        if (apThickness) data->Data_fThickness = *apThickness;
        if (apSlack) data->Data_fSlack = *apSlack;
        if (apHalfExtents) {
            data->Data_HalfExtents_x = apHalfExtents[0];
            data->Data_HalfExtents_y = apHalfExtents[1];
            data->Data_HalfExtents_z = apHalfExtents[2];
        }
        if (apDetachedEnd) data->Data_bEndDetached = *apDetachedEnd;
        if (ExtraBendableSplineParams_IsDefault(data)) {
            AutoLock guard(lock);
            if (data) {
                BSExtraData* notified = BaseExtraList_UnlinkExtra(table, data->cEtype);
                if (notified) notified->Notify(1);
            }
        }
    }
}
}   // namespace ns_ExtraDataList_SetBendableSplineInfo

// @f4 0x14009aca0  shared/extradata/ExtraDataList.cpp:17124
namespace ns_ExtraDataList_GetInputEnableLayer {
// BSInputEnableLayer  // src: PDB 1.10.155
class BSInputEnableLayer
{
public:
    unsigned int DecRef();
    unsigned int uiLayerID;   // 0x00
    long uiRefCount;          // 0x04
};

// BSTSmartPointerIntrusiveRefCount<T>  // src: PDB 1.10.155
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }

    static void Release(T* pPtr)
    {
        if (pPtr && pPtr->DecRef() == 0)
            MemoryManager::Instance().Deallocate(pPtr, false);
    }
};

// BSTSmartPointer<T,RefManager>  // src: PDB 1.10.155
template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    T* pPtr;

    BSTSmartPointer() : pPtr(nullptr) {}
    BSTSmartPointer(T* pPtr) : pPtr(pPtr) { RefManager<T>::Acquire(pPtr); }
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr) { RefManager<T>::Acquire(rhs.pPtr); }
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    BSTSmartPointer& operator=(BSTSmartPointer&& rhs)
    {
        if (pPtr != rhs.pPtr)
        {
            T* pOld = pPtr;
            pPtr = rhs.pPtr;
            rhs.pPtr = pOld;
        }
        return *this;
    }
};


// ExtraInputEnableLayer  // src: PDB 1.10.155
struct ExtraInputEnableLayer : public BSExtraData
{
public:
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> pLayer;  // 0x18
};

// ExtraDataList  // src: PDB 1.10.155
class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aType);
    void GetInputEnableLayer(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>& arpLayer) const;
};

// src: PC_PDB_2019 0x14009aca0
void ExtraDataList::GetInputEnableLayer(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>& arpLayer) const
{
    ExtraInputEnableLayer* pExtraData = static_cast<ExtraInputEnableLayer*>(const_cast<ExtraDataList*>(this)->GetByType(0xBD));
    arpLayer = pExtraData ? pExtraData->pLayer : BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>();
}
}   // namespace ns_ExtraDataList_GetInputEnableLayer

// @f4 0x14009b670  shared/extradata/ExtraDataList.cpp:17607
namespace ns_ExtraDataList_RemoveIgnoredAttractionKeyword {
struct BGSKeyword;


extern void BSReadWriteLock_LockForWrite(BSReadWriteLock*);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock*);

template <class T>
struct BSAutoLockWritePolicy {
    static void Lock(T& lock) { BSReadWriteLock_LockForWrite(&lock); }
    static void Unlock(T& lock) { BSReadWriteLock_UnlockWrite(&lock); }
};

struct BSExtraData {
    virtual ~BSExtraData();
    BSExtraData* next;
    uint16_t pad10;
    uint8_t type;
};

struct ExtraIgnoredAttractionKeywords : BSExtraData {
    void* data;
    uint32_t capacity;
    uint32_t pad24;
    uint32_t size;
};

struct BaseExtraList {
    uint64_t pad00[3];
};

struct ExtraDataList {
    BSExtraData* GetByType(uint8_t type);
    uint64_t pad00;
    BaseExtraList baseExtraList;
    BSReadWriteLock rwLock;
    void RemoveIgnoredAttractionKeyword(const BGSKeyword* keyword);
};

extern BSExtraData* BaseExtraList_UnlinkExtra(BaseExtraList*, uint8_t);
extern bool RemoveFirstEqualFast_BGSKeyword_BSTArrayHeapAllocator_BGSKeyword(void*, const BGSKeyword* const&);

void ExtraDataList::RemoveIgnoredAttractionKeyword(const BGSKeyword* apKeyword)
{
    ExtraIgnoredAttractionKeywords* extra = (ExtraIgnoredAttractionKeywords*)GetByType(0xC8);
    if (extra) {
        RemoveFirstEqualFast_BGSKeyword_BSTArrayHeapAllocator_BGSKeyword(&extra->data, apKeyword);
        if (extra->size == 0) {
            BSAutoLock<BSReadWriteLock, BSAutoLockWritePolicy> lock(rwLock);
            BSExtraData* removed = BaseExtraList_UnlinkExtra(&baseExtraList, extra->type);
            delete removed;
        }
    }
}
}   // namespace ns_ExtraDataList_RemoveIgnoredAttractionKeyword

// @f4 0x1400a1cb0  shared/extradata/ExtraDataList.cpp:17727
namespace ns_ExtraDataList_SetFXPickNodes {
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
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

class NiNode;

class NiCollisionObject;

// Only the parts of the scene graph classes this function reads.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();                  // name is a guess

    unsigned int uiRefCount;
};

class NiObject : public NiRefObject
{
public:
    virtual const void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiObjectNET : public NiObject
{
public:
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
};

struct NiPoint4 { float x, y, z, w; };   // field names are guesses
struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    uint64_t uiUnknownB0;   // m_kWorldBound (NiBound), layout unknown
    uint64_t uiUnknownB8;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return usCount; }
    T& GetAt(unsigned int uiIndex) { return pItems[uiIndex]; }

    T* pItems;
    unsigned short usCapacity;
    unsigned short usCount;
    unsigned short usFilled;
    unsigned short usGrowStep;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }

    T* pEntry;
};

// The engine's array template, cut down to what this function uses.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<T*>(this->data); }
    iterator end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    uint32_t AddN(const T& arItem, uint32_t auiCount)
    {
        uint32_t uiOldSize = size;
        if (!SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, size + auiCount, sizeof(T)))
            return 0xFFFFFFFF;
        ConstructItems<const T&>(size, auiCount, arItem);
        size += auiCount;
        return uiOldSize;
    }

private:
    template <class Arg>
    void ConstructItems(uint32_t auiStart, uint32_t auiCount, Arg aArg)
    {
        T* pItem = static_cast<T*>(this->data) + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
            new (pItem) T(aArg);
    }
};

class ScrapHeap;

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page;

    template <class ArrayAllocator>
    bool CopyTo(BSTArray<T, ArrayAllocator>& arArray) const;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};


// src: RTTI (class ExtraFXPickNodes, 0x78 bytes from its allocation); array names are guesses
class ExtraFXPickNodes : public BSExtraData
{
public:
    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }

    ExtraFXPickNodes();

    BSTArray<NiAVObject*, BSTArrayHeapAllocator> NodesA;
    BSTArray<bool, BSTArrayHeapAllocator> FlagsA;
    BSTArray<float, BSTArrayHeapAllocator> ValuesA;
    BSTArray<float, BSTArrayHeapAllocator> OffsetsA;
};

class BaseExtraList
{
public:
    BSExtraData* pHead;    // name is a guess
    BSExtraData** ppTail;  // name is a guess
    void* pPresence;       // name is a guess
};


class ExtraDataList
{
public:
    bool RemoveExtra(unsigned char aeType);
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetFXPickNodes(BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 32>* apNodes);

    uint32_t uiRefCount;   // BSIntrusiveRefCounted
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 0x1400a1cb0
void ExtraDataList::SetFXPickNodes(BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 32>* apNodes)
{
    RemoveExtra(0xcc);
    if (apNodes) {
        ExtraFXPickNodes* pExtra = new ExtraFXPickNodes;
        AddExtra(pExtra);
        apNodes->CopyTo(pExtra->NodesA);
        pExtra->FlagsA.AddN(false, apNodes->Size);
        pExtra->ValuesA.AddN(0.0f, apNodes->Size);
        pExtra->OffsetsA.AddN(256.0f, apNodes->Size);

        uint32_t uiIndex = 0;
        BSTArray<NiAVObject*, BSTArrayHeapAllocator>& nodes = pExtra->NodesA;
        for (BSTArray<NiAVObject*, BSTArrayHeapAllocator>::iterator it = nodes.begin(), itEnd = nodes.end(); it != itEnd; ++it, ++uiIndex) {
            NiAVObject* pNode = *it;
            if (pNode->IsNode()) {
                NiNode* pAsNode = pNode->IsNode();
                if (pAsNode->m_kChildren.GetSize() > 0) {
                    NiAVObject* pChild = pAsNode->m_kChildren.GetAt(0);
                    if (pChild) {
                        float fOffset = pChild->m_kLocal.m_Translate.y - pNode->m_kLocal.m_Translate.y;
                        if (fOffset > 0.0f)
                            pExtra->OffsetsA[uiIndex] = fOffset;
                    }
                }
            }
        }
    }
}
}   // namespace ns_ExtraDataList_SetFXPickNodes

// @f4 0x1400a2630  shared/extradata/ExtraDataList.cpp:10343
namespace ns_GetMasterRoomRecurse {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;  // invalid reference handle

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

    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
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

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};


class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class TESBoundObject;
struct OBJ_REFR
{
    NiPoint3A rotation;  // inferred
    NiPoint3A position;  // inferred
    TESBoundObject* baseObject;  // inferred
};

class ExtraDataList;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};
class LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
};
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

typedef BSPointerHandle<TESObjectREFR> RoomHandle;
typedef BSSimpleList<RoomHandle> RoomList;


class RoomRefData
{
public:
    // Field names inferred from the room and portal accessors.
    RoomList portals;
    RoomList rooms;
    bool master;
};

class ExtraRoomRefData : public BSExtraData
{
public:
    RoomRefData* roomData;  // inferred
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aType);
};

struct BSTObjectArenaScrapAlloc;
template <class K, class V, class Entry, class Alloc, int Size, int Flags>
class BSTBTreePolicy
{
public:
    bool SetAtIfNotPresentImpl(const K& key, const V& value);
};

template <class K, class V, class Entry, class Alloc, int Size, int Flags>
class BSTBTree : public BSTBTreePolicy<K, V, Entry, Alloc, Size, Flags> {};

template <class T>
class BSTScrapSet
{
public:
    struct Entry;
    BSTBTree<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> Map;
};

namespace
{
// src: PC_PDB_2019 0x1400a2630
RoomHandle GetMasterRoomRecurse(ExtraDataList& arEList, BSTScrapSet<RoomHandle>& arRoomsTouchedMap)
{
    RoomHandle result;
    ExtraRoomRefData* extra = static_cast<ExtraRoomRefData*>(arEList.GetByType(0x77));
    if (extra)
    {
        RoomList* node = &extra->roomData->rooms;
        while (node && node->m_item.uiHandle && result.uiHandle == BSUntypedPointerHandle_21_5_hNull)
        {
            RoomHandle htest = node->m_item;
            NiPointer<TESObjectREFR> spref;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(htest, spref);
            if (spref)
            {
                ExtraRoomRefData* linked = static_cast<ExtraRoomRefData*>(spref->spExtraList.pPtr->GetByType(0x77));
                if (!linked || linked->roomData->master ||
                    (!linked->roomData->rooms.m_pkNext && !linked->roomData->rooms.m_item.uiHandle))
                    result = htest;
            }
            node = node->m_pkNext;
        }

        node = &extra->roomData->rooms;
        while (node && node->m_item.uiHandle && result.uiHandle == BSUntypedPointerHandle_21_5_hNull)
        {
            RoomHandle htest = node->m_item;
            NiPointer<TESObjectREFR> spref;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(htest, spref);
            if (spref && arRoomsTouchedMap.Map.SetAtIfNotPresentImpl(htest, htest))
                result = GetMasterRoomRecurse(*spref->spExtraList.pPtr, arRoomsTouchedMap);
            node = node->m_pkNext;
        }
    }
    return result;
}
}
}   // namespace ns_GetMasterRoomRecurse

// @f4 0x1400a28f0  shared/extradata/ExtraDataList.cpp:10449
namespace ns_GetOrCreateRoomRefData {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];

class MemoryManager {
protected:
    static void UpdateInitState(char* mem, uint32_t* state);
public:
    void* Allocate(uint64_t size, uint32_t align, bool aligned);
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
};

struct RoomRefList {
    uint32_t item;
    uint32_t pad04;
    void* next;
    RoomRefList() : item(0), next(nullptr) {}
};

class BGSLightingTemplate;
class TESImageSpace;
class RoomRefData {
public:
    RoomRefList portalList;
    RoomRefList roomList;
    uint8_t cMaster;
    uint8_t pad21[7];
    BGSLightingTemplate* pLightingTemplate;
    TESImageSpace* pImageSpace;

    RoomRefData()
        : cMaster(0)
        , pLightingTemplate(nullptr)
        , pImageSpace(nullptr) {}

    static void* operator new(size_t sz) {
        return MemoryManager::GetSingleton()->Allocate(sz, 0, false);
    }
};


class ExtraRoomRefData : public BSExtraData {
public:
    RoomRefData* data;

    ExtraRoomRefData(RoomRefData* d);

    static void* operator new(size_t sz) {
        return MemoryManager::GetSingleton()->Allocate(sz, 0, false);
    }
};

class ExtraDataList {
public:
    BSExtraData* GetByType(uint8_t type);
};

extern "C" BSExtraData* ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra);

RoomRefData* GetOrCreateRoomRefData(ExtraDataList* arExtra) {
    ExtraRoomRefData* extra = static_cast<ExtraRoomRefData*>(arExtra->GetByType(0x77));
    if (!extra) {
        extra = new ExtraRoomRefData(new RoomRefData());
        ExtraDataList_AddExtra(arExtra, extra);
    }
    RoomRefData* data = extra->data;
    if (!data) {
        data = new RoomRefData();
        extra->data = data;
    }
    return data;
}
}   // namespace ns_GetOrCreateRoomRefData

// @f4 0x1400a2db0  shared/extradata/ExtraDataList.cpp:15966
namespace ns_ExtraDataList_lambda_64c9473d_operator_call {
class BGSKeyword;
class ExtraDataList;
class ExtraLinkedRef;
struct SmartPtr;
class TESForm;
class TESObjectREFR;
bool ResolveHandle(unsigned int const *, SmartPtr &);
uint64_t ExtraDataList_lambda_64c9473d_operator_call(uint64_t *a1,uint64_t *a2);
class ExtraDataList {
public:
    BSExtraData * GetExtraData(unsigned char) const;
    bool RemovePromotedRefOwner(TESForm *);
};
class ExtraLinkedRef {
public:
    void SetLinkedRef(BGSKeyword *, TESObjectREFR *, bool);
    static bool IsTransientLinkedRefKeyword(BGSKeyword const *);
};

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

uint64_t ExtraDataList_lambda_64c9473d_operator_call(uint64_t *a1,uint64_t *arLink)
{
    uint8_t *self;
    uint8_t *v4;
    struct { int64_t v; } w_v5;
    bool v6;
    uint8_t *this_00;
    int64_t spref;

    spref = 0;
    ResolveHandle((unsigned int const *)((uint32_t *)(arLink + 1)), *(SmartPtr *)((uint8_t *)&spref));
    w_v5.v = spref;
    if (spref != 0) {
        v6 = ExtraLinkedRef::IsTransientLinkedRefKeyword((BGSKeyword const *)((uint8_t *)*arLink));
        if (!v6) {
            self = *(uint8_t **)(w_v5.v + 0x100);
            v4 = (uint8_t *)*arLink;
            MemoryContextScope ctx0(0x5e);
            this_00 = ((uint8_t *)(((ExtraDataList *)(self))->GetExtraData('P')));
            if (this_00 != (uint8_t *)0x0) {
                ((ExtraLinkedRef *)(this_00))->SetLinkedRef((BGSKeyword *)(v4), (TESObjectREFR *)((uint8_t *)0x0), false);
            }
        }
        ((ExtraDataList *)(*(uint8_t **)(w_v5.v + 0x100)))->RemovePromotedRefOwner((TESForm *)(*(uint8_t **)*a1));
        DecRefCount((uint8_t *)(w_v5.v + 0x20));
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExtraDataList_lambda_64c9473d_operator_call

// @f4 0x1400a3e70  bscore/BSTArray.inl:238
namespace ns_BSTArray_AppendTo_SubGraphData {
// src: PC_PDB_2019 0x1400a3e70

struct SubGraphData {
    SubGraphData(const SubGraphData& arSource);

    uint64_t Identifier_ulIdentifier;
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
    uint64_t GraphName_pData;
    uint64_t unk60;
    uint64_t unk68;
};


template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        Page() : pNext(0) {}

        char data[N * sizeof(T)];
        Page* pNext;
    };

    __forceinline Page* AllocatePage()
    {
        Page* pMem = pAvail;
        if (pMem)
            pAvail = pMem->pNext;
        else
            pMem = static_cast<Page*>(this->Allocate(sizeof(Page)));
        Page* pPage = new (pMem) Page;
        if (pPage) {
            *ppTail = pPage;
            ppTail = &pPage->pNext;
        }
        return pPage;
    }

    __forceinline void Add(const T& arValue)
    {
        if (!pCurr || pCurrAddPos == pCurr->data + sizeof(pCurr->data)) {
            Page* pPage = AllocatePage();
            pCurr = pPage;
            pCurrAddPos = reinterpret_cast<char*>(pPage);
            if (!pCurrHeadPos)
                pCurrHeadPos = reinterpret_cast<char*>(pPage);
        }
        char* pPos = pCurrAddPos;
        ++uiSize;
        pCurrAddPos = pPos + sizeof(T);
        new (pPos) T(arValue);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int uiSize;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    __forceinline void* QBuffer() { return (uiCapacity & 0x80000000) ? local : pHeap; }
    __forceinline const void* QBuffer() const
    {
        if (uiCapacity & 0x80000000)
            return local;
        else
            return pHeap;
    }

    unsigned int uiCapacity;
    union {
        void* pHeap;
        char local[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline T* data() { return static_cast<T*>(this->QBuffer()); }
    __forceinline const T* data() const { return static_cast<const T*>(this->QBuffer()); }

    template <class U, class Alloc, int N>
    bool AppendTo(BSTObjectArena<U, Alloc, N>& arDestObjectArena) const;

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return const_cast<BSTArray*>(this)->data();
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return data() + size;
    }
};

template <class T, class Allocator>
template <class U, class Alloc, int N>
bool BSTArray<T, Allocator>::AppendTo(BSTObjectArena<U, Alloc, N>& arDestObjectArena) const
{
    for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
        arDestObjectArena.Add(*it);
    return true;
}

template bool BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112> >::AppendTo<SubGraphData, BSTObjectArenaScrapAlloc, 32>(
    BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>&) const;
}   // namespace ns_BSTArray_AppendTo_SubGraphData

// @f4 0x1400a43c0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_ExtraPowerLinks {
struct Elem { uint32_t id; uint32_t pad; };
struct Inner { uint8_t pad00[0x14]; uint32_t targetId; };
struct Ctx {
    Inner* inner;
    int operator()(const Elem& e, bool& remove) const {
        remove = (e.id == inner->targetId);
        return 1;
    }
};

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem* Data() const { return static_cast<Elem*>(data); }

    struct Iter {
        Elem* ptr;
        Iter(Elem* p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx& ctx, bool fastRemove);
};

// Iterates array entries and removes elements matching the context identifier.
// src: PC_PDB_2019 0x1400a43c0
void Array::ForEachRemovable(Ctx& aFunctor, bool abRemoveFast) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = aFunctor(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (abRemoveFast) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Elem));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_ExtraPowerLinks

// @f4 0x1400a4510  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_RefrInteraction {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle handle;
};

class RefrInteraction : public SyncQueueObj
{
public:
    BSPointerHandle<Actor> hActor; // Inferred from the actor handle stored by the constructor.
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        T* object = pPtr;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator(const BSTArrayIterator& rhs) : pEntry(rhs.pEntry) {}
    ~BSTArrayIterator() {}
    BSTArrayIterator& operator=(const BSTArrayIterator& aRhs)
    {
        if (this != &aRhs)
            pEntry = aRhs.pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pEntry = GetData() + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i)
        {
            pEntry->~T();
            ++pEntry;
        }
    }
public:
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        uint32_t uiAfter = size - auiIndex - auiCount;
        if (uiAfter < uiMoveCount)
            uiMoveCount = uiAfter;
        DestructItems(auiIndex, auiCount);
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        RemoveFast(uiIndex, 1);
        if (!size)
            return iterator(0);
        return iterator(GetData() + uiIndex);
    }

    iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        Remove(uiIndex, 1);
        if (!size)
            return iterator(0);
        return iterator(GetData() + uiIndex);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

typedef BSTSmartPointer<RefrInteraction> InteractionPtr;
struct lambda_d55fd5cec22e87b015e1b64071368245
{
    const BSPointerHandle<Actor>& hActor;

    BSContainer::ForEachResult operator()(const InteractionPtr& interaction, bool& remove) const
    {
        remove = interaction->hActor.handle.uiHandle == hActor.handle.uiHandle;
        return remove ? BSContainer::Stop : BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x1400a4510
template <class T, class Allocator>
template <class Functor>
void BSTArray<T, Allocator>::ConditionalRemove(const Functor& aFunctor, bool abRemoveFast)
{
    iterator curr = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (curr != end() && eResult == BSContainer::Continue)
    {
        bool bshouldDelete = false;
        eResult = aFunctor(*curr, bshouldDelete);
        if (bshouldDelete)
        {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        }
        else
        {
            ++curr;
        }
    }
}

template void BSTArray<InteractionPtr, BSTArrayHeapAllocator>::ConditionalRemove(const lambda_d55fd5cec22e87b015e1b64071368245& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_RefrInteraction

// @f4 0x1400a46d0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_ff71207a {
struct Elem { void* ptr; uint64_t pad; };
struct Ctx {
    int operator()(const Elem& e, bool& remove) const {
        remove = (e.ptr == 0); return 1;
    }
};

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem* Data() const { return static_cast<Elem*>(data); }

    struct Iter {
        Elem* ptr;
        Iter(Elem* p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx& ctx, bool fastRemove);
};

// Iterates array entries and removes null pointer elements.
// src: PC_PDB_2019 0x1400a46d0
void Array::ForEachRemovable(Ctx& aFunctor, bool abRemoveFast) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = aFunctor(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (abRemoveFast) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Elem));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_ff71207a

// @f4 0x1400a5650  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_ForEachLinkedRefChildFunctor {
class BGSKeyword;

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
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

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

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (ExtraLinkedRefChildren)
class ExtraLinkedRefChildren
{
public:
    // src: PC_PDB_2019 (ExtraLinkedRefChildren::LinkedRefChild)
    // src: modding-community layout (the keyword, then the handle of the child reference)
    struct LinkedRefChild
    {
        BGSKeyword* pKeyword;                       // 00
        BSPointerHandle<TESObjectREFR> hRefChild;   // 08
    };
};

// src: reasoned name (the callback a walk over the linked-reference children reports each child to)
class ILinkedReferenceFunctor
{
public:
    virtual ~ILinkedReferenceFunctor();
    virtual void Visit(BGSKeyword* apKeyword, TESObjectREFR* apRefChild);
};

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::ForEachLinkedRefChildFunctor in ExtraDataList.cpp)
    // src: reasoned name (the member: the callback each child is handed to)
    struct ForEachLinkedRefChildFunctor
    {
        ILinkedReferenceFunctor* pVisitor;    // 00

        // Looks the child reference up and hands it with its keyword to the callback.
        BSContainer::ForEachResult operator()(const ExtraLinkedRefChildren::LinkedRefChild& arChild)
        {
            BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(arChild.hRefChild));
            pVisitor->Visit(arChild.pKeyword, spref);
            return BSContainer::kContinue;
        }
    };
}

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<16>)
// src: modding-community layout (the capacity with the local-buffer flag in its top bit, then the buffer)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    // src: reasoned name (the elements: the local buffer, or the heap block)
    void* GetBuffer() { return (capacity & 0x80000000) ? local : heap; }

    uint32_t capacity;          // 00
    union
    {
        void* heap;
        char local[N];
    };                          // 08
};


// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 18)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator begin()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->GetBuffer()));
    }

    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator end()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->GetBuffer()) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// Hands every linked-reference child to the functor in order and stops early when the functor asks to.
// src: PC_PDB_2019 0x1400a5650
template <>
template <>
BSContainer::ForEachResult
BSTArray<ExtraLinkedRefChildren::LinkedRefChild, BSTSmallArrayHeapAllocator<16> >::
    ForEach<ForEachLinkedRefChildFunctor>(ForEachLinkedRefChildFunctor& functor)
{
    iterator it = begin();
    iterator itEnd = end();
    for (; it != itEnd; ++it)
    {
        // Q14: the element is reached through a const reference to the iterator; dereferencing the iterator
        // directly keeps it in a register, where the game keeps it on the stack and reloads it after the release.
        const iterator& itCurrent = it;
        if (functor(*itCurrent) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_ForEachLinkedRefChildFunctor

// @f4 0x1400a5b50  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_aa2ddf94 {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class Actor;

template <uint32_t BitCount, uint32_t PageBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class HandleType>
class BSPointerHandle
{
public:
    HandleType handle;
};

class BSIntrusiveRefCounted
{
public:
    virtual ~BSIntrusiveRefCounted();

    volatile long m_refCount;
};

class RefrInteraction : public BSIntrusiveRefCounted
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > targetHandle;

    void RefrInteraction_Revert();
};

class Actor
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > Actor_GetActorHandle();
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : p(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRhs) : p(arRhs.p)
    {
        if (arRhs.p)
            _InterlockedIncrement(&arRhs.p->m_refCount);
    }
    ~BSTSmartPointer()
    {
        if (p && _InterlockedDecrement(&p->m_refCount) == 0)
            delete p;
    }

    T* operator->() const { return p; }
    operator T*() const { return p; }

private:
    T* p;
};

struct InteractionArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    typedef BSTSmartPointer<RefrInteraction> elem_t;
    struct iterator
    {
        elem_t* p;
        iterator(elem_t* ap) : p(ap) {}
        elem_t& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& o) const { return p != o.p; }
    };
    iterator begin() const
    {
        elem_t* r = 0;
        if (size)
            r = static_cast<elem_t*>(data);
        return iterator(r);
    }
    iterator end() const
    {
        elem_t* r = 0;
        if (size)
            r = static_cast<elem_t*>(data) + size;
        return iterator(r);
    }

    BSContainer::ForEachResult BSTArray_ForEach_lambda_aa2ddf94(const struct RevertInteractionFunctor& arFunctor);
};

struct RevertInteractionFunctor
{
    Actor* const* ppActor;

    BSContainer::ForEachResult operator()(BSTSmartPointer<RefrInteraction> spInteraction) const
    {
        if (spInteraction)
        {
            BSUntypedPointerHandle<21, 5> targetHandle = spInteraction->targetHandle.handle;
            if (targetHandle.handle == (*ppActor)->Actor_GetActorHandle().handle.handle)
                spInteraction->RefrInteraction_Revert();
        }
        return BSContainer::kContinue;
    }
};

// addr: 0x1400a5b50
// src: public symbol name, PC_PDB_2019 0x1400a5b50
BSContainer::ForEachResult InteractionArray::BSTArray_ForEach_lambda_aa2ddf94(const RevertInteractionFunctor& functor)
{
    iterator&& rBegin = begin();
    iterator pEnd = end();
    for (; rBegin != pEnd; ++rBegin)
    {
        if (functor(*rBegin) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_lambda_aa2ddf94

// @f4 0x1400a6280  shared/fileio/TESFile.h:638
namespace ns_TESFile_GetChunkDataStructStream_WORLD_LOCATION {
// Scrap-heap backed temporary buffer: the size is set first, then the storage is allocated.
struct ScrapBuffer
{
    ScrapBuffer(uint32_t a_size) :
        size(a_size)
    {
        BSStreamer_ScrapAllocator_Allocate();
    }
    ~ScrapBuffer() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate();
    void BSStreamer_ScrapAllocator_Free();

    void* data;      // 00
    uint32_t size;   // 08
};

// Scrap buffer plus a write position and the format version it was filled with.
struct ScrapStreamer
{
    ScrapStreamer(uint32_t a_size) :
        buffer(a_size)
    {}

    ScrapBuffer buffer;   // 00
    void* pLoc;        // 10
    uint16_t version;     // 18
};

bool TESFile_GetChunkData_uint(SaveSource* a_source, void* a_data, uint32_t a_size);
void WORLD_LOCATION_LoadFrom(void* a_target, ScrapStreamer* a_buffer);

bool TESFile_GetChunkDataStructStream_WORLD_LOCATION(SaveSource* a_source, void* aStruct)
{
    ScrapStreamer buffer(a_source->dataSize);
    buffer.pLoc = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_uint(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        WORLD_LOCATION_LoadFrom(aStruct, &buffer);
    }
    return result;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_WORLD_LOCATION

// @f4 0x1400a6300  shared/fileio/TESFile.h:638
namespace ns_TESFile_GetChunkDataStructStream_ExtraInteriorLODWorldspace {
// Scrap-heap backed temporary buffer: the size is set first, then the storage is allocated.
struct ScrapBuffer
{
    ScrapBuffer(uint32_t a_size) :
        size(a_size)
    {
        BSStreamer_ScrapAllocator_Allocate();
    }
    ~ScrapBuffer() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate();
    void BSStreamer_ScrapAllocator_Free();

    void* data;      // 00
    uint32_t size;   // 08
};

// Scrap buffer plus a write position and the format version it was filled with.
struct ScrapStreamer
{
    ScrapStreamer(uint32_t a_size) :
        buffer(a_size)
    {}

    ScrapBuffer buffer;   // 00
    void* pLoc;        // 10
    uint16_t version;     // 18
};

bool TESFile_GetChunkData_uint(SaveSource* a_source, void* a_data, uint32_t a_size);
void ExtraInteriorLODWorldspace_LoadFrom(void* a_target, ScrapStreamer* a_buffer);

bool TESFile_GetChunkDataStructStream_ExtraInteriorLODWorldspace(SaveSource* a_source, void* aStruct)
{
    ScrapStreamer buffer(a_source->dataSize);
    buffer.pLoc = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_uint(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        ExtraInteriorLODWorldspace_LoadFrom(aStruct, &buffer);
    }
    return result;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_ExtraInteriorLODWorldspace

// @f4 0x1400a8db0  shared/extradata/ExtraDataObjects.h:3099
namespace ns_ExtraAttachedArrows3D_ctor_ExtraDataList {
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
struct A1 : BSTArrayHeapAllocator { A1() { BSTArrayHeapAllocator_ctor(this); } };
struct B1 : BSTArrayBase { B1() { BSTArrayBase_ctor(this); } };
struct Arr : A1, B1 {};

struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraAttachedArrows3D : BSExtraData { Arr arr; unsigned int extra; ExtraAttachedArrows3D(); virtual ~ExtraAttachedArrows3D(); };
ExtraAttachedArrows3D::ExtraAttachedArrows3D() : BSExtraData(0x98), extra(0) {}
}   // namespace ns_ExtraAttachedArrows3D_ctor_ExtraDataList

// @f4 0x1400a8fe0  shared/extradata/ExtraDataCell.h:64
namespace ns_ExtraCombinedRefs_ctor {
void BSTArrayHeapAllocator_ctor(void* self) throw();
void BSTArrayBase_ctor(void* self) throw();
void BSTScatterTableBase_ctor_uint_BSTScatterTableHeapAllocator(void* self, uint32_t initialCount);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

extern char BSTScatterTableKernel_deadbeef_TESObjectREFR_BSTSetKeyValuePolicy;

class __declspec(novtable) BSExtraData
{
public:
    BSExtraData(uint8_t t) throw() : next(0), flags(0), type(t) {}
    virtual ~BSExtraData();

    BSExtraData* next;      // 0x08
    uint16_t flags;         // 0x10
    uint8_t type;           // 0x12
};

struct ScatterTable
{
    ScatterTable(uint32_t count) { BSTScatterTableBase_ctor_uint_BSTScatterTableHeapAllocator(this, count); }
    char data[0x28];
};

struct LocalCombinedRefIDMap
{
    LocalCombinedRefIDMap(uint32_t count) : table(count) {}
    char pad00[8];
    ScatterTable table;       // 0x08
};

struct UIntArray
{
    UIntArray(uint32_t reserve)
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, reserve, 4);
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class ExtraCombinedRefs : public BSExtraData
{
public:
    ExtraCombinedRefs(uint32_t auiInitialRefCount, uint32_t auiInitialKeyCount);
    virtual ~ExtraCombinedRefs();

    LocalCombinedRefIDMap CombinedRefIDMap;    // 0x18
    UIntArray KeyA;                       // 0x48
    char pad60[0x6c - 0x60];
    uint32_t setCount;                              // 0x6c
    uint32_t setFree;                               // 0x70
    uint32_t setIndex;                              // 0x74
    void* setSentinel;                              // 0x78
    void* setField80;                               // 0x80
    void* setEntries;                               // 0x88
};

// src: PC_PDB_2019 0x1400a8fe0
ExtraCombinedRefs::ExtraCombinedRefs(uint32_t auiInitialRefCount, uint32_t auiInitialKeyCount)
    : BSExtraData(0xc5), CombinedRefIDMap(auiInitialRefCount), KeyA(auiInitialKeyCount)
{
    setCount = 0;
    setFree = 0;
    setIndex = 0;
    setSentinel = &BSTScatterTableKernel_deadbeef_TESObjectREFR_BSTSetKeyValuePolicy;
    setEntries = 0;
}
}   // namespace ns_ExtraCombinedRefs_ctor

// @f4 0x1400a9190  shared/misc/Workshop.h:338
namespace ns_Workshop_ExtraData_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// One piece of extra data on a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

namespace Workshop {
// The workshop data of a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ExtraData : public BSExtraData {
public:
    ExtraData();

    ~ExtraData();
    void* workshop;
    BSTArray items;
    BSTArray links;
    uint32_t count;
    bool dirty;
};

// src: modding community (Buffout 4 PDB)
ExtraData::ExtraData() : BSExtraData(0xbf), workshop(0), count(0), dirty(false)
{
}
}
}   // namespace ns_Workshop_ExtraData_ctor

// @f4 0x1400a9390  shared/extradata/ExtraDataObjects.h:308
namespace ns_ExtraFollower_ctor {
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
struct A1 : BSTArrayHeapAllocator { A1() { BSTArrayHeapAllocator_ctor(this); } };
struct B1 : BSTArrayBase { B1() { BSTArrayBase_ctor(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraFollower : BSExtraData { Arr arr; ExtraFollower(); virtual ~ExtraFollower(); };
ExtraFollower::ExtraFollower() : BSExtraData(0x1d) {}
}   // namespace ns_ExtraFollower_ctor

// @f4 0x1400a96b0  shared/extradata/ExtraDataObjects.h:3564
namespace ns_ExtraKeywords_ctor {
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&arrayBase);
    }

private:
    Allocator allocator;
    BSTArrayBase arrayBase;
};

class BSReadWriteLock {
public:
    BSReadWriteLock();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

enum EXTRA_DATA_TYPE : uint8_t { kExtraKeywords = 0x0c };

class BSExtraData {
public:
    virtual ~BSExtraData();

protected:
    explicit BSExtraData(EXTRA_DATA_TYPE extraType) : next(nullptr), flags(0), type(extraType) {}

private:
    BSExtraData* next;
    uint16_t flags;
    EXTRA_DATA_TYPE type;
};

class ExtraKeywords : public BSExtraData {
public:
    ExtraKeywords();
    virtual ~ExtraKeywords();

private:
    struct Override {
        const BGSKeyword* keyword;
        bool disabled;
    };

    BSTArray<Override> overrides;
    BSReadWriteLock lock;
};

// src: PC_PDB_2019 0x1400a96b0
ExtraKeywords::ExtraKeywords() : BSExtraData(kExtraKeywords), lock(BSReadWriteLock()) {}
}   // namespace ns_ExtraKeywords_ctor

// @f4 0x1400a9710  shared/extradata/ExtraDataObjects.h:2666
namespace ns_ExtraLargeRefOwnerCells_ctor {
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
struct A1 : BSTArrayHeapAllocator { A1() { BSTArrayHeapAllocator_ctor(this); } };
struct B1 : BSTArrayBase { B1() { BSTArrayBase_ctor(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraLargeRefOwnerCells : BSExtraData { Arr arr; ExtraLargeRefOwnerCells(); virtual ~ExtraLargeRefOwnerCells(); };
ExtraLargeRefOwnerCells::ExtraLargeRefOwnerCells() : BSExtraData(0xa5) {}
}   // namespace ns_ExtraLargeRefOwnerCells_ctor

// @f4 0x1400a9a50  shared/extradata/ExtraDataObjects.h:3921
namespace ns_ExtraObjectBreakable_ctor {
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
struct A1 : BSTArrayHeapAllocator { A1() { BSTArrayHeapAllocator_ctor(this); } };
struct B1 : BSTArrayBase { B1() { BSTArrayBase_ctor(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraObjectBreakable : BSExtraData { Arr arr; ExtraObjectBreakable(); virtual ~ExtraObjectBreakable(); };
ExtraObjectBreakable::ExtraObjectBreakable() : BSExtraData(0xc6) {}
}   // namespace ns_ExtraObjectBreakable_ctor

// @f4 0x1400a9af0  shared/extradata/ExtraDataObjects.h:3948
namespace ns_ExtraObjectSavedDynamicIdles_ctor {
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
struct A1 : BSTArrayHeapAllocator { A1() { BSTArrayHeapAllocator_ctor(this); } };
struct B1 : BSTArrayBase { B1() { BSTArrayBase_ctor(this); } };
struct Arr : A1, B1 {};
void BSFixedString_ctor(void*);
struct Unk { void* p; Unk() { BSFixedString_ctor(this); } };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraObjectSavedDynamicIdles : BSExtraData { Arr arr; Unk u; ExtraObjectSavedDynamicIdles(); virtual ~ExtraObjectSavedDynamicIdles(); };
ExtraObjectSavedDynamicIdles::ExtraObjectSavedDynamicIdles() : BSExtraData(0xc7) {}
}   // namespace ns_ExtraObjectSavedDynamicIdles_ctor

// @f4 0x1400a9b40  shared/extradata/ExtraDataObjects.h:3963
namespace ns_ExtraObjectSavedUnrecoverableSubgraphs_ctor {
// ExtraObjectSavedUnrecoverableSubgraphs's constructor: an extra-data entry of type 0xd1 holding three empty
// small arrays (their inline storage flagged in use).
// src: RTTI (??_7ExtraObjectSavedUnrecoverableSubgraphs@@6B@)

class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), usFlags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t usFlags;
    uint8_t type;
};

void BSTArrayBase_ctor(BSTArrayBase* base);   // BSTArrayBase's constructor

// A small array's allocator: the capacity word (high bit set while the inline buffer is used), then the buffer.
template <uint32_t Count>
struct SmallAllocator {
    SmallAllocator() : capacity(0x80000000) {}

    uint32_t capacity;
    uint32_t pad04;
    void* buffer[Count];
};

template <uint32_t Count>
struct SmallArray {
    SmallArray() { BSTArrayBase_ctor(&base); }

    SmallAllocator<Count> allocator;
    BSTArrayBase base;
};

class ExtraObjectSavedUnrecoverableSubgraphs : public BSExtraData {
public:
    ExtraObjectSavedUnrecoverableSubgraphs();

    SmallArray<14> unk18;
    SmallArray<1> unk98;
    SmallArray<14> unkb0;
};

ExtraObjectSavedUnrecoverableSubgraphs::ExtraObjectSavedUnrecoverableSubgraphs() : BSExtraData(0xd1)
{
}
}   // namespace ns_ExtraObjectSavedUnrecoverableSubgraphs_ctor

// @f4 0x1400a9cd0  shared/extradata/ExtraDataObjects.h:1571
namespace ns_ExtraPoison_ctor {
class BSExtraData {
public:
  virtual ~BSExtraData();

protected:
  explicit BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
  BSExtraData *next;
  uint16_t flags;
  uint8_t type;
};
class AlchemyItem;
class ExtraPoison : public BSExtraData {
public:
  ExtraPoison(void *poison, uint32_t count);
  uint32_t count;
  AlchemyItem* poison;
};
extern void ExtraPoison_SetPoison(ExtraPoison *extra, void *poison);

// src: RTTI ExtraPoison and the extra-data type tag.
ExtraPoison::ExtraPoison(void *poison, uint32_t count)
    : BSExtraData(0x3E), count(count), poison(0) {
  ExtraPoison_SetPoison(this, poison);
}
}   // namespace ns_ExtraPoison_ctor

// @f4 0x1400a9d60  shared/extradata/ExtraDataObjects.h:1358
namespace ns_ExtraPowerLinks_ctor {
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
struct A1 : BSTArrayHeapAllocator { A1() { BSTArrayHeapAllocator_ctor(this); } };
struct B1 : BSTArrayBase { B1() { BSTArrayBase_ctor(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraPowerLinks : BSExtraData { Arr arr; ExtraPowerLinks(); virtual ~ExtraPowerLinks(); };
ExtraPowerLinks::ExtraPowerLinks() : BSExtraData(0xd0) {}
}   // namespace ns_ExtraPowerLinks_ctor

// @f4 0x1400a9fa0  shared/extradata/ExtraDataObjects.h:1449
namespace ns_ExtraReflectedRefs_ctor {
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
struct A1 : BSTArrayHeapAllocator { A1() { BSTArrayHeapAllocator_ctor(this); } };
struct B1 : BSTArrayBase { B1() { BSTArrayBase_ctor(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraReflectedRefs : BSExtraData { Arr arr; ExtraReflectedRefs(); virtual ~ExtraReflectedRefs(); };
ExtraReflectedRefs::ExtraReflectedRefs() : BSExtraData(0x61) {}
}   // namespace ns_ExtraReflectedRefs_ctor

// @f4 0x1400a9ff0  shared/extradata/ExtraDataObjects.h:1470
namespace ns_ExtraReflectorRefs_ctor {
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
struct A1 : BSTArrayHeapAllocator { A1() { BSTArrayHeapAllocator_ctor(this); } };
struct B1 : BSTArrayBase { B1() { BSTArrayBase_ctor(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraReflectorRefs : BSExtraData { Arr arr; ExtraReflectorRefs(); virtual ~ExtraReflectorRefs(); };
ExtraReflectorRefs::ExtraReflectorRefs() : BSExtraData(0x62) {}
}   // namespace ns_ExtraReflectorRefs_ctor

// @f4 0x1400abea0
namespace ns_ExtraCombinedRefs_dtor {
// addr: 0x1400abea0

extern void BSTScatterTableBase_dtor_TESObjectREFR_BSTSetKeyValuePolicy(void *p);
extern void BSTArrayBase_dtor(void *p);
extern void BSTArrayHeapAllocator_dtor(void *p);
extern void BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(void *p);

class BSExtraData;
class BSExtraData final {
public:
  virtual ~BSExtraData() {}
protected:
  BSExtraData* next;
  uint16_t flags;
  uint8_t type;
};

struct Obj20 {
  ~Obj20() { BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(this); }
  uint8_t data[0x28];
};

struct ArrayStorage {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase elements;
  ~ArrayStorage() {
    if (allocator.data) {
      allocator.Deallocate();
      elements.size = 0;
    }
    BSTArrayBase_dtor(&elements);
    BSTArrayHeapAllocator_dtor(&allocator);
  }
};

struct Obj68 {
  ~Obj68() { BSTScatterTableBase_dtor_TESObjectREFR_BSTSetKeyValuePolicy(this); }
  uint8_t data[8];
};

class ExtraCombinedRefs {
public:
  ~ExtraCombinedRefs() {}
private:
  BSExtraData base;
  uint8_t pad18[8];
  Obj20 obj20;
  ArrayStorage KeyA;
  uint8_t pad[8];
  Obj68 obj68;
};

// src: reasoned teardown of an extra-data object through member destructors.
void ExtraCombinedRefs_dtor(ExtraCombinedRefs *object) {
  object->~ExtraCombinedRefs();
}
}   // namespace ns_ExtraCombinedRefs_dtor

// @f4 0x1400ad7a0  shared/extradata/ExtraDataList.cpp:244
namespace ns_ForEachLinkedRefChildFunctor_operator_call {
// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870 (Actor), 0x14000ac90 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// What a container's visitor tells the loop after one item.  src: PC_PDB_2019 BSContainer::ForEachResult
namespace BSContainer {
enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

// Visits the references linked to a reference.  src: PC_PDB_2019 TESObjectREFRDef::ILinkedReferenceFunctor
namespace TESObjectREFRDef {
class ILinkedReferenceFunctor {
public:
    virtual ~ILinkedReferenceFunctor();
    virtual void operator()(BGSKeyword* apKeyword, TESObjectREFR* apRef) = 0;
};
}

// The linked children of a reference.  src: PC_PDB_2019 ExtraLinkedRefChildren
class ExtraLinkedRefChildren {
public:
    // src: PC_PDB_2019 ExtraLinkedRefChildren::LinkedRefChild
    struct LinkedRefChild {
        BGSKeyword* pKeyword;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hREFR;
    };
};

namespace {

// Hands each linked child to a linked-reference functor.  src: PC_PDB_2019 (ForEachLinkedRefChildFunctor)
class ForEachLinkedRefChildFunctor {
public:
    BSContainer::ForEachResult operator()(const ExtraLinkedRefChildren::LinkedRefChild& arLink);

    TESObjectREFRDef::ILinkedReferenceFunctor& rFunctor;
};

// src: PC_PDB_2019 0x1400ad7a0
BSContainer::ForEachResult ForEachLinkedRefChildFunctor::operator()(const ExtraLinkedRefChildren::LinkedRefChild& arLink)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arLink.hREFR, spref);
    rFunctor(arLink.pKeyword, spref);
    return BSContainer::FOR_EACH_CONTINUE;
}

}
}   // namespace ns_ForEachLinkedRefChildFunctor_operator_call

// @f4 0x1400b2970  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSTTuple_BSFixedString {
struct BSFixedString { ~BSFixedString(); void* data; };
struct StringPair { BSFixedString key; BSFixedString value; };
struct StringPairArray { StringPair* data; void DestroyRange(uint32_t index, uint32_t count); };
void StringPairArray::DestroyRange(uint32_t aiStartIndex, uint32_t aiCount) { StringPair* p = data + aiStartIndex; for (uint32_t i = 0; i < aiCount; i++) p[i].~StringPair(); }
}   // namespace ns_BSTArray_DestructItems_BSTTuple_BSFixedString

// @f4 0x1400b2a20  bscore/BSTArray.inl:1452
namespace ns_BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_DestructItems {
class BSTSmallArrayHeapAllocatorCore;
extern void BSTArrayBase_dtor(BSTArrayBase* self);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore* self);

class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};
class BSTSmallArrayHeapAllocatorCore {
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
    union {
        void* heap;
        unsigned char local[sizeof(void*)];
    } Buffer;
public:
    void* GetBuffer() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }
};
template<class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    ~BSTSmallArray() {
        if (GetBuffer()) {
            unsigned count = size;
            T* item = static_cast<T*>(GetBuffer());
            for (unsigned i = 0; i < count; ++i, ++item)
                item->~T();
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class BGSKeyword;
class BGSAnimationSubGraphDataSingleton {
public:
    enum Role : int;
};
struct SubGraphData {
    SubgraphIdentifier Identifier;
    BSTSmallArray<const BGSKeyword*, 1> ActorKeywordA, TargetKeywordA;
    BSTSmallArray<BSFixedString, 1> AnimationPathA;
    BGSAnimationSubGraphDataSingleton::Role eRole;
    BSFixedString GraphName;
    unsigned uiRank, uiOrder;
    unsigned short OwnedRaceIndex;
    bool bFirst;
};
template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned local : 1;
    union { void* heap; unsigned char buffer[Bytes]; };
    void* GetBuffer() { return local ? buffer : heap; }
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x1400b2a20
void BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112> >::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    SubGraphData* item = static_cast<SubGraphData*>(GetBuffer()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~SubGraphData();
}
}   // namespace ns_BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_DestructItems

// @f4 0x1400b6840  shared/formcomponents/TESTexture.h:51
namespace ns_TESTexture_SetTextureName {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class BSFixedString {
public:
    // BSFixedString::operator<<(char*)  // src: modding community (Buffout 4 PDB)
    void BSFixedString_operator_shl(char* value);
};

// src: RTTI (class key)
class TESTexture {
public:
    void SetTextureName(char* value);

    uint8_t pad00[0x8];
    BSFixedString bSFixedString;
};

// Forwards to the bSFixedString in memory context 98.  src: modding community (Buffout 4 PDB)
void TESTexture::SetTextureName(char* apTextureName)
{
    MemoryContextScope context(98);
    bSFixedString.BSFixedString_operator_shl(apTextureName);
}
}   // namespace ns_TESTexture_SetTextureName

// @f4 0x1429a6070  shared/extradata/ExtraDataList.cpp:15793
namespace ns_init_iMaxAttachedArrows {
// src: PC_PDB_2019 0x1429a6070: iMaxAttachedArrows. One definition, two functions: its dynamic initializer 0x1429a6070 and its atexit
// destructor 0x142b54400.
SettingT<GameSettingCollection> iMaxAttachedArrows("iMaxAttachedArrows", 3);
}   // namespace ns_init_iMaxAttachedArrows

// @f4 0x142b54400
// src: PC_PDB_2019 0x1429a6070: iMaxAttachedArrows. One definition, two functions: its dynamic initializer 0x1429a6070 and its atexit
// destructor 0x142b54400.
SettingT<GameSettingCollection> iMaxAttachedArrows("iMaxAttachedArrows", 3);
