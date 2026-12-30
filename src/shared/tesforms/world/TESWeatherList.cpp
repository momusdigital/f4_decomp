// Functions of shared/tesforms/world/TESWeatherList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "types/TESWeather.h"
#include "types/TESWeatherList.h"

// @f4 0x14048f3c0  shared/tesforms/world/TESWeatherList.cpp:39
extern "C" {
    void TESWeatherList_FlushList(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
};

TargetObject* TESWeatherList_ctor(TargetObject* self) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;

    TESWeatherList_FlushList(self);

    return self;
}

// @f4 0x14048f3f0  shared/tesforms/world/TESWeatherList.cpp:49
void BSSimpleList_WeatherEntry_dtor(void*);
void TESWeatherList_FlushList(void*);

void TESWeatherList_dtor(void* apArg1)
{
    TESWeatherList_FlushList(apArg1);
    BSSimpleList_WeatherEntry_dtor(apArg1);
}

// @f4 0x14048f660  shared/tesforms/world/TESWeatherList.cpp:102
namespace ns_TESWeatherList_GetRandomWeather {
uint32_t BSRandom_UnsignedInt_uint(uint32_t count) throw();

struct TESGlobal
{
    char pad00[0x30];
    float value;                // 0x30
};

class TESWeather;
struct WeatherEntry
{
    TESWeather* pWeather;                // 0x00
    uint32_t uiChance;            // 0x08
    uint32_t pad0c;
    TESGlobal* pChanceVar; // 0x10

    static uint32_t GetWeight(const WeatherEntry* item)
    {
        if (!item)
            return 0;
        return item->GetWeightOf();
    }

    uint32_t GetWeightOf() const
    {
        if (pChanceVar)
            return (uint32_t)(int64_t)pChanceVar->value;
        return uiChance;
    }
};

struct TESWeatherList
{
    WeatherEntry* m_item;
    TESWeatherList* m_pkNext;
    TESWeather* GetRandomWeather();
};

TESWeather* TESWeatherList::GetRandomWeather()
{
    uint32_t total = 0;
    for (TESWeatherList* n = this; n; n = n->m_pkNext)
    {
        if (n->m_item)
            total += n->m_item->GetWeightOf();
    }
    if (!this || total == 0)
        return 0;

    uint32_t roll = BSRandom_UnsignedInt_uint(0xffffffff) % total;
    uint32_t low = 0;
    uint32_t high = 0xffffffff;
    WeatherEntry* item;
    for (TESWeatherList* n = this; n; n = n->m_pkNext)
    {
        item = n->m_item;
        uint32_t w = WeatherEntry::GetWeight(item);
        if (w)
        {
            high += w;
            if (low <= roll && roll <= high)
                break;
            low += w;
        }
    }
    if (item)
        return item->pWeather;
    return 0;
}
}   // namespace ns_TESWeatherList_GetRandomWeather

// @f4 0x14048f730  shared/tesforms/world/TESWeatherList.cpp:145
namespace ns_TESWeatherList_GetWeatherOfType {
// Weather type selection data, laid out as the game stores it.

struct TESGlobal
{
    char pad0[0x30];
    float fValue; // +0x30
};

struct WeatherEntry
{
    TESWeather* pWeather;  // +0x00
    unsigned int uiChance; // +0x08
    char padC[4];
    TESGlobal* pChanceVar; // +0x10
};


struct TESWeatherList
{
    WeatherEntry* m_item;     // +0x00
    TESWeatherList* m_pkNext; // +0x08
    TESWeather* GetWeatherOfType(unsigned int auiFlagNum);
};

// Picks the lowest-value weather of the requested type from a list chain.
// src: PDB 1.10.155 TESWeatherList::GetWeatherOfType
TESWeather* TESWeatherList::GetWeatherOfType(unsigned int auiFlagNum)
{
    TESWeather* pBestWeather = nullptr;
    unsigned int uiBestValue = 0xFFFFFFFFu;

    for (TESWeatherList* pNode = this; pNode != nullptr; pNode = pNode->m_pkNext)
    {
        WeatherEntry* pEntry = pNode->m_item;
        if (pEntry == nullptr)
            break;

        TESGlobal* pChanceVar = pEntry->pChanceVar;
        TESWeather* pWeather = pEntry->pWeather;
        __int64 fValue = (pChanceVar != nullptr) ? (__int64)pChanceVar->fValue
                                                 : (__int64)pEntry->uiChance;

        if (pWeather != nullptr
            && ((1 << auiFlagNum) & pWeather->ucWeatherData[11]) != 0
            && (unsigned int)fValue < uiBestValue)
        {
            pBestWeather = pWeather;
            uiBestValue = (unsigned int)fValue;
        }
    }

    return pBestWeather;
}
}   // namespace ns_TESWeatherList_GetWeatherOfType

// @f4 0x14048f7a0  shared/tesforms/world/TESWeatherList.cpp:168
namespace ns_TESWeatherList_UsesWeather {
struct TESGlobal {
    uint8_t unk00[0x30];
    float value;
};

class TESWeather;
struct WeatherEntry {
    __forceinline uint32_t GetValue() const {
        return owner ? static_cast<uint32_t>(owner->value) : value;
    }

    TESWeather* pWeather;
    uint32_t value;
    uint32_t pad0c;
    TESGlobal* owner;
};

struct TESWeatherList {
    WeatherEntry* m_item;
    TESWeatherList* m_pkNext;
};

// Returns whether the list holds a nonzero entry for key.
uint32_t TESWeatherList_UsesWeather(const TESWeatherList* node, TESWeather* apWeather) {
    bool found = false;
    for (; !found && node && node->m_item; node = node->m_pkNext) {
        WeatherEntry* item = node->m_item;
        if (item->pWeather == apWeather && item->GetValue() != 0) {
            found = true;
        } else {
            found = false;
        }
    }
    return found;
}
}   // namespace ns_TESWeatherList_UsesWeather

// @f4 0x14048f7f0  shared/tesforms/world/TESWeatherList.cpp:180
namespace ns_TESWeatherList_LoadWeatherListChunk {
class TESFile {
public:
  char fileState[0x2b8];
  unsigned uiChunkSize;
};
class TESGlobal : public TESForm {};
class MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, size_t aSize,
                           unsigned auiAlignment, bool abAlignmentRequired);
extern void MemoryManager_Deallocate(MemoryManager *self, void *memory, bool aligned);
extern bool TESFile_GetChunkData_uint(TESFile *self, void *apData, unsigned auiMaxSize);
extern TESFile *TESForm_GetFile(const TESForm *self, int index);
extern void TESForm_AddCompileIndex(unsigned &id, TESFile *file);
extern TESForm *TESForm_GetFormByNumericID(unsigned id);
class MemoryManager {
public:
  static MemoryManager *GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
  }
};
struct WeatherEntry {
  TESWeather *pWeather;
  unsigned uiChance;
  TESGlobal *pChanceVar;
  WeatherEntry() : pWeather(0), uiChance(0), pChanceVar(0) {}
  static void *operator new(size_t size) throw() {
    return MemoryManager_Allocate(MemoryManager::GetSingleton(), size, 0, false);
  }
};
struct WeatherListNode : BSSimpleList<WeatherEntry *> {
  explicit WeatherListNode(WeatherEntry *const &item) {
    m_item = item;
    m_pkNext = 0;
  }
};
struct tmpWeatherEntry {
  unsigned weatherID, chance, globalID;
  tmpWeatherEntry() : weatherID(0), chance(0), globalID(0) {}
};
class TESWeatherList;
extern void TESWeatherList_FlushList(TESWeatherList *self);
extern void BSSimpleList_WeatherEntry_Sort(BSSimpleList<WeatherEntry *> *self,
                          int (*compare)(WeatherEntry *, WeatherEntry *));
extern int TESWeatherList_SortCompare(WeatherEntry *, WeatherEntry *);
class TESWeatherList : public BSSimpleList<WeatherEntry *> {
public:
  static void LoadWeatherListChunk(TESWeatherList *apWeatherList,
                                   TESFile *apFile, TESForm *pForm);
};

// src: PC_PDB_2019 0x14048f7f0
void TESWeatherList::LoadWeatherListChunk(TESWeatherList *apWeatherList,
                                          TESFile *apFile, TESForm *pForm) {
  if (!apFile || !apWeatherList || !pForm)
    return;
  unsigned count =
      static_cast<unsigned>(apFile->uiChunkSize / sizeof(tmpWeatherEntry));
  if (count) {
    TESWeatherList_FlushList(apWeatherList);
    tmpWeatherEntry *entries = new tmpWeatherEntry[count];
    TESFile_GetChunkData_uint(apFile, entries, count * sizeof(tmpWeatherEntry));
    for (unsigned i = 0; i < count; ++i) {
      TESWeather *weather = reinterpret_cast<TESWeather *>(
          static_cast<uintptr_t>(entries[i].weatherID));
      unsigned uitempint =
          static_cast<unsigned>(reinterpret_cast<uintptr_t>(weather));
      if (uitempint) {
        TESForm_AddCompileIndex(uitempint, TESForm_GetFile(pForm, -1));
        weather = dynamic_cast<TESWeather *>(TESForm_GetFormByNumericID(uitempint));
      }
      if (weather) {
        TESGlobal *global = reinterpret_cast<TESGlobal *>(
            static_cast<uintptr_t>(entries[i].globalID));
        uitempint = static_cast<unsigned>(reinterpret_cast<uintptr_t>(global));
        if (uitempint) {
          TESForm_AddCompileIndex(uitempint, TESForm_GetFile(pForm, -1));
          global = dynamic_cast<TESGlobal *>(TESForm_GetFormByNumericID(uitempint));
        }
        WeatherEntry *entry = new WeatherEntry;
        if (entry) {
          if (apWeatherList->m_item) {
            typedef BSSimpleList<WeatherEntry *> Node;
            if (MemoryManager_Instance_uiinitFence != 2)
              MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void *storage =
                MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer),
                              sizeof(Node), 0, false);
            Node *node = new (storage) WeatherListNode(apWeatherList->m_item);
            node->m_pkNext = apWeatherList->m_pkNext;
            apWeatherList->m_pkNext = node;
            apWeatherList->m_item = entry;
          } else {
            apWeatherList->m_item = entry;
          }
        }
        apWeatherList->m_item->pWeather = weather;
        apWeatherList->m_item->uiChance = entries[i].chance;
        apWeatherList->m_item->pChanceVar = global;
      }
    }
    BSSimpleList_WeatherEntry_Sort(apWeatherList, TESWeatherList_SortCompare);
    MemoryManager_Deallocate(MemoryManager::GetSingleton(), entries, false);
  }
}
}   // namespace ns_TESWeatherList_LoadWeatherListChunk

// @f4 0x14048faf0  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESWeather_DEFINED")
namespace ns_TESForm_InitItemTT_TESWeather_TESForm_DefaultFormIDResolver_TESWeather {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESWeather_DEFINED
#define F4_FORM_REFERENCE_TESWeather_DEFINED
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_TESWeather_TESForm_DefaultFormIDResolver_TESWeather(FormReference<TESWeather>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<TESWeather*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_TESWeather_TESForm_DefaultFormIDResolver_TESWeather
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESWeather_DEFINED")

// @f4 0x14048fb90  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_TESWeather_operator_call {

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESWeather.
TESWeather* TESForm_DefaultFormIDResolver_TESWeather_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<TESWeather*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESWeather_operator_call

// @f4 0x14048fbc0  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_WeatherEntry_AddTail {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode {
    explicit ListNode(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode* next;  // 08

    void BSSimpleList_WeatherEntry_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode::BSSimpleList_WeatherEntry_AddTail(void* const& value, ListNode* (*apAllocateFn)(void* value, void* apArg), void* apArg)
{
    if (value == NULL)
    {
        return;
    }
    ListNode* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (apAllocateFn != NULL)
        {
            node->next = apAllocateFn(value, apArg);
            return;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(ListNode), 0, false);
        node->next = memory ? new (memory) ListNode(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace ns_BSSimpleList_WeatherEntry_AddTail

// @f4 0x14048fc90  bscore/BSSimpleList.inl:295
struct WeatherEntry;

// Real name: BSSimpleList<WeatherEntry*>::BubbleSort(int (*)(WeatherEntry*, WeatherEntry*)), a private member
// that the shared BSSimpleList.h does not declare yet, so it is written here as a free function over the list head.
// The game's sort keeps pPrev/pCurr across passes (it never rewinds them), so only the first pass does any work.
// src: PC_PDB_2019 0x14048fc90
void BSSimpleList_WeatherEntry_BubbleSort(BSSimpleList<WeatherEntry*>* apThis, int (*apCompareFn)(WeatherEntry*, WeatherEntry*))
{
    BSSimpleList<WeatherEntry*>* pPrev = 0;
    BSSimpleList<WeatherEntry*>* pCurr = apThis;

    if (!apThis)
        return;

    unsigned int uiCount = 0;
    for (BSSimpleList<WeatherEntry*>* pNode = apThis; pNode; pNode = pNode->m_pkNext) {
        if (pNode->m_item)
            ++uiCount;
    }

    bool bSwapped = true;
    while (uiCount != 0) {
        if (!bSwapped)
            break;
        bSwapped = false;
        while (pCurr) {
            if (pPrev) {
                WeatherEntry* pCurrItem = pCurr->m_item;
                WeatherEntry* pPrevItem = pPrev->m_item;
                if (apCompareFn(pPrevItem, pCurrItem) > 0) {
                    if (pPrevItem)
                        pCurr->m_item = pPrevItem;
                    if (pCurrItem)
                        pPrev->m_item = pCurrItem;
                    bSwapped = true;
                }
            }
            pPrev = pCurr;
            pCurr = pCurr->m_pkNext;
        }
        --uiCount;
    }
}

// @f4 0x14048fdc0  bscore/BSSimpleList.inl:269
// src: PC_PDB_2019 0x14048fdc0
struct WeatherEntry;

void BSSimpleList_WeatherEntry_ShellSort(void* self, WeatherEntry** apArray, int (*aCompare)(WeatherEntry*, WeatherEntry*), int aiCount)
{
    int n = aiCount - 1;
    int h = 1;
    while (h <= n / 9)
        h = 3 * h + 1;
    for (; h > 0; h /= 3) {
        for (int i = h; i <= n; i++) {
            WeatherEntry* v = apArray[i];
            int j = i;
            while (j >= h && aCompare(v, apArray[j - h]) < 0) {
                apArray[j] = apArray[j - h];
                j -= h;
            }
            apArray[j] = v;
        }
    }
}

// @f4 0x14048ff30  bscore/BSSimpleList.inl:410
namespace ns_BSSimpleList_WeatherEntry_Sort {
// BSSimpleList<WeatherEntry*>::Sort(int (*)(WeatherEntry*, WeatherEntry*))
// src: PC_PDB_2019 0x14048ff30
//
// Sorts the list in place with the supplied comparison function. The entries are
// copied into a temporary array, sorted with ShellSort, and the list is rebuilt
// from the sorted array. The list node is the first parameter of this free form
// of the member function.

struct WeatherEntry;

typedef int (*WeatherEntryCompare)(WeatherEntry*, WeatherEntry*);
typedef BSSimpleList<WeatherEntry*> WeatherList;

extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

void BSSimpleList_WeatherEntry_RemoveAll(WeatherList* apList, void (*apFn)(WeatherList*, void*), void* apArg);
void BSSimpleList_WeatherEntry_BubbleSort(WeatherList* apList, WeatherEntryCompare apCompareFn);
void BSSimpleList_WeatherEntry_ShellSort(WeatherList* apList, WeatherEntry** apArray, WeatherEntryCompare apCompareFn, int aCount);
void* MemoryManager_Allocate(void* apManager, unsigned __int64 aSize, unsigned int aAlign, bool abFlag);
void MemoryManager_Deallocate(void* apManager, void* apBlock, bool abFlag);
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);
void MemoryManager_AutoScrapBuffer_ctor_uint64(void** apBuffer, unsigned __int64 aSize, unsigned __int64 aAlign);
void MemoryManager_AutoScrapBuffer_dtor(void** apBuffer);

void BSSimpleList_WeatherEntry_Sort(WeatherList* apList, WeatherEntryCompare apCompareFn)
{
    int count = 0;
    WeatherList* pNode = apList;
    while (pNode) {
        if (pNode->m_item)
            ++count;
        pNode = pNode->m_pkNext;
    }

    void* pBuffer;
    MemoryManager_AutoScrapBuffer_ctor_uint64(&pBuffer, (count + 1) * sizeof(WeatherEntry*), 8);
    WeatherEntry** pArray = (WeatherEntry**)pBuffer;

    if (!pArray) {
        BSSimpleList_WeatherEntry_BubbleSort(apList, apCompareFn);
    } else {
        pNode = apList;
        __int64 i = 0;
        while (i < count) {
            pArray[i++] = pNode->m_item;
            pNode = pNode->m_pkNext;
        }

        BSSimpleList_WeatherEntry_ShellSort(apList, pArray, apCompareFn, count);

        while (apList->m_pkNext) {
            WeatherList* pNext = apList->m_pkNext->m_pkNext;
            apList->m_pkNext->m_pkNext = nullptr;
            WeatherList* pOld = apList->m_pkNext;
            if (pOld) {
                BSSimpleList_WeatherEntry_RemoveAll(pOld, nullptr, nullptr);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pOld, false);
            }
            apList->m_pkNext = pNext;
        }

        apList->m_item = nullptr;
        WeatherList* pPrev = nullptr;
        pNode = apList;
        for (i = 0; i < count; ++i) {
            if (i > 0) {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                pNode = (WeatherList*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, false);
                if (!pNode) {
                    pNode = nullptr;
                } else {
                    pNode->m_item = pArray[i];
                    pNode->m_pkNext = nullptr;
                }
            } else {
                pNode->m_item = pArray[i];
                pNode->m_pkNext = nullptr;
            }
            if (pPrev)
                pPrev->m_pkNext = pNode;
            pPrev = pNode;
        }
    }

    MemoryManager_AutoScrapBuffer_dtor(&pBuffer);
}
}   // namespace ns_BSSimpleList_WeatherEntry_Sort

// @f4 0x1404900d0  shared/tesforms/world/TESWeatherList.h:109

struct WeatherEntry { unsigned char unknown[8]; unsigned key; };

int TESWeatherList::SortCompare(WeatherEntry* left, WeatherEntry* right)
{
    if (left->key > right->key) return -1;
    return left->key < right->key;
}

