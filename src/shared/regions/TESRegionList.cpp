// Functions of shared/regions/TESRegionList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include <new>
#include "TESForm.h"
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <math.h>
#include "shared/ListNode.h"
#include "shared/NiColor.h"
#include "types/TESRegion.h"
#include "types/TESRegionDataList.h"
#include "types/TESRegionPointList.h"
#include "types/TESWeather.h"
#include "types/TESRegionPoint.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "types/TESRegionData.h"

// @f4 0x140292180  shared/regions/TESRegionList.cpp:43
namespace ns_TESRegionList_ctor {
// src: PC_PDB_2019 0x140292180
class BSSimpleListBase { public: void* pItem; void* pNext; BSSimpleListBase() : pItem(0), pNext(0) {} };

class Deletable {
public:
    virtual void* Destroy(unsigned int flags);
};

struct RegionSlot { Deletable* a; Deletable* b; };
extern RegionSlot TESRegionList_pCachedData[8];   // src: reasoned
extern int TESRegionList_iOwnLists;             // src: reasoned

class TESRegionList : public BSSimpleListBase {
public:
    bool bOwnsRegionMemory;
    TESRegionList(bool abOwnsRegionMemory);
    virtual ~TESRegionList();
};

TESRegionList::TESRegionList(bool abOwnsRegionMemory)
{
    bOwnsRegionMemory = abOwnsRegionMemory;
    if (abOwnsRegionMemory) {
        if (TESRegionList_iOwnLists == 0) {
            Deletable** s = &TESRegionList_pCachedData[0].b;
            for (long long n = 8; n != 0; --n, s += 2) {
                Deletable* p = s[-1];
                if (p) { s[-1] = 0; p->Destroy(1); }
                Deletable* q = s[0];
                if (q) { s[0] = 0; q->Destroy(1); }
            }
        }
        ++TESRegionList_iOwnLists;
    }
}
}   // namespace ns_TESRegionList_ctor

// @f4 0x1402922d0  shared/regions/TESRegionList.cpp:110

// src: reasoned name for a list node allocated through the engine heap
class AllocatedRegionNode : public BSSimpleList<TESRegion*> {
public:
    inline explicit AllocatedRegionNode(TESRegion* region)
    {
        m_pkNext = nullptr;
        m_item = region;
    }
};

// src: reasoned name for the inline operations on the region list base
class RegionListOperations : public BSSimpleList<TESRegion*> {
protected:
    typedef BSSimpleList<TESRegion*>* (*Allocator)(TESRegion**, void*);

    bool Contains(TESRegion* const& region) const
    {
        for (const BSSimpleList<TESRegion*>* node = this; node; node = node->m_pkNext) {
            if (node->m_item == region)
                return true;
        }
        return false;
    }

    bool AddHead(TESRegion* const& region, Allocator allocator, void* context)
    {
        if (m_item) {
            BSSimpleList<TESRegion*>* oldHead;
            if (allocator) {
                oldHead = allocator(&m_item, context);
            } else {
                void* storage = MemoryManager::Instance().Allocate(sizeof(AllocatedRegionNode), 0, false);
                oldHead = storage ? new (storage) AllocatedRegionNode(m_item) : nullptr;
            }
            oldHead->m_pkNext = m_pkNext;
            m_pkNext = oldHead;
            m_item = region;
            return true;
        }
        m_item = region;
        return true;
    }
};

// src: PC_PDB_2019 0x1402922d0
class TESRegionList : public RegionListOperations {
public:
    virtual ~TESRegionList();
    bool Add(TESRegion* apRegion);

private:
    bool bOwnsRegionMemory; // src: PC_PDB_2019
};

// src: PC_PDB_2019 0x1402922d0
bool TESRegionList::Add(TESRegion* apRegion)
{
    if (!apRegion)
        return false;
    if (Contains(apRegion))
        return true;
    return AddHead(apRegion, nullptr, nullptr);
}

// @f4 0x1402923b0  shared/regions/TESRegionList.cpp:126
namespace ns_TESRegionList_RemoveRL {
class TESFile;
class TESWorldSpace;


// MemoryManager::Instance() keeps its object in cbuffer behind uiinitFence (the shared header models the class, not
// its fields); the two protected members are reached by address.
extern unsigned char MemoryManager_Instance_cbuffer[];   // 0x1438cc980: MemoryManager::Instance()::cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // 0x1438cce00: MemoryManager::Instance()::uiinitFence
extern void MemoryManager_UpdateInitState(unsigned char* apBuffer, unsigned int* apInitFence);  // MemoryManager::UpdateInitState
extern void MemoryManager_Deallocate(void* apManager, void* apMemory, bool abAligned);     // MemoryManager::Deallocate
extern TESFile* TESForm_GetFile(TESForm* apOwner, int aIndex);  // TESForm::GetFile
extern bool TESFile_GetMaster(TESFile* apFile);                   // TESFile::GetMaster

// Q14: the base list's inline lookup and Remove, as members of a class on the base subobject (the shared header has no
// such member yet): a member call on the base takes this + 8 as it is, an address-of or a cast of this would test this.
// Remove's body is the list's own (its kept copy for TESObjectREFR* compiles to the same instructions).
template <class T>
class TESRegionListNodes : public BSSimpleList<T>
{
public:
    bool Contains(const T& apItem) const
    {
        const BSSimpleList<T>* pNode = this;
        while (pNode)
        {
            if (pNode->m_item == apItem)
                return true;
            pNode = pNode->m_pkNext;
        }
        return false;
    }

    void Remove(T const& apItem, DeallocateFunction apFreeFn, void* apArg)
    {
        if (!apItem)
            return;
        BSSimpleList<T>* pNext = m_pkNext;
        if (!pNext && !m_item)
            return;
        BSSimpleList<T>* pPrev = this;
        BSSimpleList<T>* pCur = this;
        while (pCur)
        {
            if (pCur->m_item == apItem)
                break;
            pPrev = pCur;
            pCur = pCur->m_pkNext;
        }
        if (!pCur)
            return;
        if (pCur == this)
        {
            if (pNext)
            {
                m_pkNext = pNext->m_pkNext;
                m_item = pNext->m_item;
                pNext->m_pkNext = nullptr;
                if (apFreeFn)
                {
                    apFreeFn(pNext, apArg);
                    return;
                }
                pNext->RemoveAll(nullptr, nullptr);
                // Q14: MemoryManager::Instance() spelled out: inside this many guarded exits the compiler keeps a call
                // to it, the game has it expanded here.
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pNext, false);
            }
            else
            {
                m_item = nullptr;
            }
        }
        else
        {
            pPrev->m_pkNext = pCur->m_pkNext;
            pCur->m_pkNext = nullptr;
            if (apFreeFn)
            {
                apFreeFn(pCur, apArg);
                return;
            }
            pCur->RemoveAll(nullptr, nullptr);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pCur, false);
        }
    }
};

// src: PC_PDB_2019 (layout: vftable at 0, BSSimpleList at 8, bOwnsRegionMemory at 0x18)
class TESRegionList : public TESRegionListNodes<TESRegion*>
{
public:
    virtual ~TESRegionList();

    TESRegion* Find(unsigned int auiFormID)
    {
        BSSimpleList<TESRegion*>* pNode = this;
        while (pNode)
        {
            if (pNode->m_item && pNode->m_item->iFormID == auiFormID)
                return pNode->m_item;
            pNode = pNode->m_pkNext;
        }
        return nullptr;
    }

    bool RemoveRL(TESRegion* apRegion);

    bool bOwnsRegionMemory;  // 0x18
};

// src: PC_PDB_2019 0x1402923b0
bool TESRegionList::RemoveRL(TESRegion* apRegion)
{
    if (!apRegion)
        return false;

    // Q14: the form id in a named local: as an argument expression the compiler would load it inside Find's loop.
    TESRegion* pRegion = apRegion;
    if (!Contains(apRegion))
    {
        unsigned int uiFormID = apRegion->iFormID;
        pRegion = Find(uiFormID);
    }
    if (pRegion)
    {
        if (bOwnsRegionMemory && TESForm_GetFile(pRegion, 0) && TESFile_GetMaster(TESForm_GetFile(pRegion, 0)))
        {
            pRegion->SetDelete(true);
            return true;
        }

        Remove(pRegion, nullptr, nullptr);
        return true;
    }
    return false;
}
}   // namespace ns_TESRegionList_RemoveRL

// @f4 0x1402925f0  shared/regions/TESRegionList.cpp:162
namespace ns_TESRegionList_Clear {
// TESRegionList::Clear  // src: PDB 1.10.155

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern "C" void BSSimpleList_TESRegion_RemoveAll(void* a1, void* a2, void* a3);
extern "C" void MemoryManager_UpdateInitState(void* a1, void* a2);
extern "C" void MemoryManager_Deallocate(void* a1, void* a2, void* a3);

struct TESRegion
{
    void** vtable;
};

struct RegionListNode
{
    TESRegion* m_item;         // 0x00
    RegionListNode* m_pkNext;  // 0x08
};

struct TESRegionList
{
    void* vftable;                // 0x00
    TESRegion* m_item;            // 0x08
    RegionListNode* m_pkNext;     // 0x10
    bool bOwnsRegionMemory;       // 0x18
    void Clear();
};

void TESRegionList::Clear()
{
    TESRegion* region = m_item;
    if (region == nullptr)
        return;

    for (; region != nullptr; region = m_item)
    {
        RegionListNode* node = m_pkNext;
        if (node != nullptr)
        {
            m_pkNext = node->m_pkNext;
            m_item = node->m_item;
            node->m_pkNext = nullptr;
            BSSimpleList_TESRegion_RemoveAll(node, nullptr, nullptr);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, node, nullptr);
        }
        else
        {
            m_item = nullptr;
        }

        if (bOwnsRegionMemory && region != nullptr)
            ((void (*)(TESRegion*, int))region->vtable[0])(region, 1);
    }
}
}   // namespace ns_TESRegionList_Clear

// @f4 0x1402926b0  shared/regions/TESRegionList.cpp:319
namespace ns_TESRegionList_Find_uint {

// A node of a singly linked list whose first node is stored inline.
struct ListNode {
    TESRegion* item;
    ListNode* next;
};

struct TESRegionList {
    void* unk00;
    ListNode items;
    TESRegion* Find(uint32_t id);
};

// The item with the id in the owner's list, or nothing.
TESRegion* TESRegionList::Find(uint32_t aiID)
{
    if (!this)
        return nullptr;
    for (ListNode* node = &items; node; node = node->next) {
        TESRegion* item = node->item;
        if (item && item->iFormID == aiID)
            return item;
    }
    return nullptr;
}
}   // namespace ns_TESRegionList_Find_uint

// @f4 0x1402926e0  shared/regions/TESRegionList.cpp:338
namespace ns_TESRegionList_Find_BSStringT {
class TESRegionList;
extern char str_empty[];
extern "C" void* TESRegionList_Find_char(void* self, const char* s);

void* TESRegionList_Find_BSStringT(TESRegionList* self, const char** apName)
{
    if (!apName)
        return nullptr;
    const char* r = *apName;
    const char* s = r ? r : str_empty;
    return TESRegionList_Find_char(self, s);
}
}   // namespace ns_TESRegionList_Find_BSStringT

// @f4 0x140292710  shared/regions/TESRegionList.cpp:351
namespace ns_TESRegionList_Find_char {
class TESRegion {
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
    virtual void Unk32();
    virtual void Unk33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetName();
};

// A singly linked list node.  src: modding community (BSSimpleList)
struct NamedNode {
    TESRegion* item;
    NamedNode* next;
};

struct TESRegionList {
    uint64_t unk00;
    NamedNode head;
    TESRegion* Find(const char* name);
};

// Returns the list's form named name (case-insensitive), or null.
TESRegion*TESRegionList::Find(const char* apName) {
    NamedNode* node = this ? &head : 0;
    if (apName && node) {
        do {
            TESRegion* item = node->item;
            if (item && !_stricmp(item->GetName(), apName)) {
                return node->item;
            }
            node = node->next;
        } while (node);
    }
    return 0;
}
}   // namespace ns_TESRegionList_Find_char

// @f4 0x140292780  shared/regions/TESRegionList.cpp:372
namespace ns_TESRegionList_HasData {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint64_t TESRegionDataList_Find(uint64_t, uint32_t);

uint8_t TESRegionList_HasData(int64_t self,uint32_t aeFind,bool abValidate)
{
  int64_t *value1;
  char value2;
  int64_t *value3;

  if (self != 0) {
    for (value1 = (int64_t *)(self + 8); (value1 != (int64_t *)0x0 && (*value1 != 0));
        value1 = (int64_t *)value1[1]) {
      value3 = (int64_t *)TESRegionDataList_Find((uint64_t)(*(uint64_t *)(*value1 + 0x20)), (uint32_t)(aeFind));
      if ((value3 != (int64_t *)0x0) &&
         ((abValidate == '\0' || (value2 = (char)(((Callback1R)(*(uint64_t *)(*value3 + 0x38))))((uint64_t)(value3)), value2 != '\0')))) {
        return 1;
      }
    }
  }
  return 0;
}
}   // namespace ns_TESRegionList_HasData

// @f4 0x140292850  shared/regions/TESRegionList.cpp:454
namespace ns_TESRegionList_GetDerivedData_NiPoint2 {
struct Local18;

struct Local18
{
	float f0;
	float f4;
};


void TESRegionPoint_ctor(void*);
void TESRegionList_GetDerivedData_TESRegionPoint(unsigned __int64, unsigned int, void*, unsigned __int64);

void TESRegionList_GetDerivedData_NiPoint2(unsigned __int64 auiArg0, unsigned int aeFind, const NiPoint2& apArg2, unsigned __int64 apWorldSpace)
{
	Local18 kLocal18;
	TESRegionPoint_ctor(&kLocal18);
	float v0 = apArg2.x;
	float v1 = apArg2.y;
	kLocal18.f0 = v0;
	kLocal18.f4 = v1;
	TESRegionList_GetDerivedData_TESRegionPoint(auiArg0, (unsigned int)aeFind, &kLocal18, apWorldSpace);
}
}   // namespace ns_TESRegionList_GetDerivedData_NiPoint2

// @f4 0x1402928c0  shared/regions/TESRegionList.cpp:471
namespace ns_TESRegionList_GetDerivedData_NiPoint3 {
struct Local18;

struct Local18
{
	float f0;
	float f4;
};


void TESRegionPoint_ctor(void*);
void TESRegionList_GetDerivedData_TESRegionPoint(unsigned __int64, unsigned int, void*, unsigned __int64);

void TESRegionList_GetDerivedData_NiPoint3(unsigned __int64 auiArg0, unsigned int aeFind, const NiPoint3& apArg2, unsigned __int64 apWorldSpace)
{
	Local18 kLocal18;
	TESRegionPoint_ctor(&kLocal18);
	float v0 = apArg2.x;
	float v1 = apArg2.y;
	kLocal18.f0 = v0;
	kLocal18.f4 = v1;
	TESRegionList_GetDerivedData_TESRegionPoint(auiArg0, (unsigned int)aeFind, &kLocal18, apWorldSpace);
}
}   // namespace ns_TESRegionList_GetDerivedData_NiPoint3

// @f4 0x140292930  shared/regions/TESRegionList.cpp:488
namespace ns_TESRegionList_GetDerivedData_TESRegionPoint {
class TESWorldSpace;
class TESRegionDataList;

enum REGION_DATA_ID {};

template <class T> struct ListIterator {
    BSSimpleList<T>* node;

    operator bool() const { return node != 0; }
    T operator*() const { return node->m_item; }
    ListIterator& operator++() {
        node = node->m_pkNext;
        return *this;
    }
};

class TESRegion : public TESForm {
public:
    bool TestFlag(unsigned int bit) const {
        return (static_cast<unsigned char>(iFormFlags >> bit) & 1) != 0;
    }
    TESRegionDataList* pDataList;
    BSSimpleList<TESRegionPointList*>* pPointLists;
    TESWorldSpace* pWorldSpace;
};


typedef BSSimpleList<TESRegion*> RegionNode;
// Each detached node runs its destructor before the allocator releases its memory.
extern void BSSimpleList_TESRegion_dtor(RegionNode*);
class TESRegionDataList {
public:
    TESRegionData* Find(REGION_DATA_ID);
};


template <class List> static __forceinline void ClearRegionNodes(List& head) {
    while (head.m_pkNext) {
        RegionNode* next = head.m_pkNext->m_pkNext;
        head.m_pkNext->m_pkNext = 0;
        RegionNode* node = head.m_pkNext;
        if (node) {
            BSSimpleList_TESRegion_dtor(node);
            MemoryManager::Instance().Deallocate(node, false);
        }
        head.m_pkNext = next;
    }
    head.m_item = 0;
}

class TESRegionList : public RegionNode {
public:
    static void* operator new(size_t bytes) throw() {
        return MemoryManager::Instance().Allocate(bytes, 0, false);
    }
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    static RegionNode Empty() {
        RegionNode head = {0, 0};
        return head;
    }
    explicit TESRegionList(bool own) : RegionNode(Empty()), bOwnsRegionMemory(own) {}
    bool Add(TESRegion*);
    virtual ~TESRegionList();
    bool bOwnsRegionMemory;
    TESRegionData* GetDerivedData(REGION_DATA_ID aeFind, TESRegionPoint* apPoint,
                                  const TESWorldSpace* apWorldSpace);
};

static inline bool SameRegions(const TESRegionList* cached, const TESRegionList* current) {
    const RegionNode* a = cached;
    const RegionNode* b = current;
    if (a && b) {
        do {
            if (a->m_item != b->m_item)
                return false;
            a = a->m_pkNext;
            b = b->m_pkNext;
        } while (a && b);
        return !a && !b;
    }
    return false;
}

struct DerivedRegionCache {
    TESRegionData* data;
    TESRegionList* regions;
};
extern DerivedRegionCache TESRegionList_pCachedData[];

// src: PC_PDB_2019 0x140292930
TESRegionData* TESRegionList::GetDerivedData(REGION_DATA_ID aeFind, TESRegionPoint* apPoint,
                                             const TESWorldSpace* apWorldSpace) {
    TESRegionData* highest = 0;
    TESRegionData* result = 0;
    unsigned short priority = 0;
    bool overriding = false;
    ListIterator<TESRegion*> current = {this};
    TESRegionList* regions = new TESRegionList(false);
    for (; current && *current; ++current) {
        TESRegion* region = *current;
        if (region->TestFlag(5) || (apWorldSpace && apWorldSpace != region->pWorldSpace))
            continue;
        TESRegionData* data = region->pDataList->Find(aeFind);
        if (!data || data->bIgnore)
            continue;
        if (apPoint) {
            ListIterator<TESRegionPointList*> area = {region->pPointLists};
            for (; area && *area; ++area) {
                if ((*area)->IsInsideRegion(apPoint)) {
                    regions->Add(region);
                    break;
                }
            }
        } else {
            regions->Add(region);
        }
    }

    if (TESRegionList_pCachedData[aeFind].data && TESRegionList_pCachedData[aeFind].regions &&
        SameRegions(TESRegionList_pCachedData[aeFind].regions, regions)) {
        ClearRegionNodes(*regions);
        delete regions;
        result = TESRegionList_pCachedData[aeFind].data;
    } else {
        TESRegionData* oldData = TESRegionList_pCachedData[aeFind].data;
        if (oldData) {
            TESRegionList_pCachedData[aeFind].data = 0;
            delete oldData;
        }
        TESRegionList* oldRegions = TESRegionList_pCachedData[aeFind].regions;
        if (oldRegions) {
            TESRegionList_pCachedData[aeFind].regions = 0;
            delete oldRegions;
        }

        ListIterator<TESRegion*> it = {regions};
        while (it && *it) {
            TESRegionData* data = (*it)->pDataList->Find(aeFind);
            if (!data) {
                ++it;
                continue;
            }
            if (data->bOverride) {
                overriding = true;
                if (result) {
                    delete result;
                    result = 0;
                }
                if (data->cPriority > priority) {
                    highest = data;
                    priority = data->cPriority;
                }
            } else if (!overriding) {
                if (result) {
                    unsigned int count = 0;
                    for (RegionNode* item = regions; item; item = item->m_pkNext)
                        if (item->m_item)
                            ++count;
                    result->BlendInto(data, count);
                } else {
                    result = data->Copy();
                }
            }
            ++it;
        }

        if (overriding)
            result = highest->Copy();
        if (result) {
            delete TESRegionList_pCachedData[aeFind].data;
            TESRegionList_pCachedData[aeFind].data = result;
            if (TESRegionList_pCachedData[aeFind].regions) {
                ClearRegionNodes<RegionNode>(*TESRegionList_pCachedData[aeFind].regions);
                delete TESRegionList_pCachedData[aeFind].regions;
            }
            TESRegionList_pCachedData[aeFind].regions = regions;
            regions = 0;
        }

        if (regions) {
            ClearRegionNodes<RegionNode>(*regions);
            delete regions;
        }
    }
    return result;
}
}   // namespace ns_TESRegionList_GetDerivedData_TESRegionPoint

// @f4 0x140292dd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESRegionList_lambda_f10ab772_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESRegionList_lambda_f10ab772_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESRegionList_lambda_f10ab772_operator_call

// @f4 0x140292e60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRegionList_lambda_278cbd02_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESRegionList_lambda_278cbd02_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESRegionList_lambda_278cbd02_operator_call

// @f4 0x140292e80  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESRegionList_lambda_278cbd02_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140292ec0  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_TESRegion_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_TESRegion_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_TESRegion_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_TESRegion_dtor

// @f4 0x140292f60
namespace ns_BSSimpleList_TESRegion_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_TESRegion_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_TESRegion_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_TESRegion_scalar_deleting_dtor(int flags)
{
    BSSimpleList_TESRegion_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_TESRegion_scalar_deleting_dtor

// @f4 0x140292fc0
namespace ns_TESRegionList_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESRegionList_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESRegionList_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESRegionList_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESRegionList_scalar_deleting_dtor

// @f4 0x1402930b0  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_TESRegion_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_TESRegion_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_TESRegion_Remove(ListNode* list, void* const* item, NodeDeleter apDeallocateFn, void* apArg)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (apDeallocateFn)
                apDeallocateFn(second, apArg);
            else
            {
                BSSimpleList_TESRegion_RemoveAll(second, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (apDeallocateFn)
            apDeallocateFn(node, apArg);
        else
        {
            BSSimpleList_TESRegion_RemoveAll(node, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        }
    }
}
}   // namespace ns_BSSimpleList_TESRegion_Remove

// @f4 0x1402931e0  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_TESRegion_RemoveAll {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDisposer)(ListNode* node, void* context);

inline void FreeListNode(ListNode* node)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
}

void BSSimpleList_TESRegion_RemoveAll(ListNode* head, NodeDisposer apDeallocateFn, void* apArg)
{
    while (head->next)
    {
        ListNode* following = head->next->next;
        head->next->next = 0;
        if (apDeallocateFn)
        {
            apDeallocateFn(head->next, apArg);
        }
        else if (ListNode* node = head->next)
        {
            BSSimpleList_TESRegion_RemoveAll(node, 0, 0);
            FreeListNode(node);
        }
        head->next = following;
    }
    head->item = 0;
}
}   // namespace ns_BSSimpleList_TESRegion_RemoveAll

// @f4 0x1402932b0  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_TESRegion_RemoveHead {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void BSSimpleList_TESRegion_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_TESRegion_RemoveHead(ItemList* list, NodeCallback apDeallocateFn, void* apArg)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (apDeallocateFn != NULL)
        {
            apDeallocateFn(node, apArg);
        }
        else
        {
            BSSimpleList_TESRegion_RemoveAll(node, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace ns_BSSimpleList_TESRegion_RemoveHead
