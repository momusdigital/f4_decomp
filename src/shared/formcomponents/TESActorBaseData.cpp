// Functions of shared/formcomponents/TESActorBaseData in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <stdlib.h>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include <cstdint>
#include "BSScrapArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/BGSChangeFlags.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/ManagedObject.h"
#include "shared/PolymorphicObject.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/TableEntry.h"
#include "shared/BSTArrayIterator.h"
#include "shared/Form.h"
#include "shared/FACTION_RANK.h"
#include "MemoryManager.h"
#include "shared/NiTMapItem.h"
#include "Setting.h"
#include "types/TESFaction.h"
#include "types/ACTOR_BASE_DATA.h"
#include "types/ScrapHeap.h"
#include "types/TESFullName.h"
#include "types/TESReactionForm.h"
#include "types/FACTION_DATA.h"
#include "enums/PC_FACTION_FLAG.h"

// @f4 0x140147d40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESActorBaseData_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESActorBaseData_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESActorBaseData_lambda_3917b636_operator_call

// @f4 0x140147d90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESActorBaseData_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESActorBaseData_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESActorBaseData_lambda_4b841932_operator_call

// @f4 0x140147e00  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int TESActorBaseData_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x140147e60  bsmain/Setting.h:728
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int TESActorBaseData_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}

// @f4 0x140147ea0  shared/formcomponents/TESActorBaseData.cpp:66
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_FactionUtil_IntegrateFactionArrays {
// src: PC_PDB_2019 0x140147ea0
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class TESFaction;

struct FACTION_RANK
{
    TESFaction* pFaction;   // 0x0
    signed char cRank;      // 0x8
};

template<int V0> class BSTSmallArrayHeapAllocator;

template<> class BSTSmallArrayHeapAllocator<1024>
{
public:
    __forceinline void* QBuffer() { return (uiAllocSize & 0x80000000) ? LocalBuffer : pHeapBuffer; }

    unsigned int uiAllocSize;   // 0x0 (high bit: the local buffer is in use)
    union
    {
        void* pHeapBuffer;
        char LocalBuffer[1024];
    };
};


template<> class BSTArray<FACTION_RANK, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<FACTION_RANK> begin() { return BSTArrayIterator<FACTION_RANK>(size == 0 ? 0 : static_cast<FACTION_RANK*>(this->QBuffer())); }
    BSTArrayIterator<FACTION_RANK> end() { return BSTArrayIterator<FACTION_RANK>(size == 0 ? 0 : static_cast<FACTION_RANK*>(this->QBuffer()) + size); }
    BSTArrayIterator<const FACTION_RANK> begin() const { return BSTArrayIterator<const FACTION_RANK>(size == 0 ? 0 : static_cast<const FACTION_RANK*>(this->QBuffer())); }
    BSTArrayIterator<const FACTION_RANK> end() const { return BSTArrayIterator<const FACTION_RANK>(size == 0 ? 0 : static_cast<const FACTION_RANK*>(this->QBuffer()) + size); }
};

template<> class BSTArray<ns_FactionUtil_IntegrateFactionArrays::TESFaction*, ns_FactionUtil_IntegrateFactionArrays::BSTSmallArrayHeapAllocator<1024> > : public ns_FactionUtil_IntegrateFactionArrays::BSTSmallArrayHeapAllocator<1024>, public BSTArrayBase
{
public:
    unsigned int Add(ns_FactionUtil_IntegrateFactionArrays::TESFaction* const& arItem);
};

template<class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

namespace FactionUtil
{
    void CopyFactionArray(BSTSmallArray<TESFaction*, 128>& arDest, const BSTArray<FACTION_RANK, BSTArrayHeapAllocator>& arFactions);
    void IntegrateFactionArrays(BSTSmallArray<TESFaction*, 128>& arDest, const BSTArray<FACTION_RANK, BSTArrayHeapAllocator>& arFactions1A, const BSTArray<FACTION_RANK, BSTArrayHeapAllocator>& arFactions2A);
}

void FactionUtil::IntegrateFactionArrays(BSTSmallArray<TESFaction*, 128>& arDest, const BSTArray<FACTION_RANK, BSTArrayHeapAllocator>& arFactions1A, const BSTArray<FACTION_RANK, BSTArrayHeapAllocator>& arFactions2A)
{
    CopyFactionArray(arDest, arFactions1A);
    for (const FACTION_RANK& rrank : arFactions2A)
    {
        const unsigned int uiSize = arDest.size;
        if (rrank.cRank != -1)
        {
            unsigned int uiIndex = 0xFFFFFFFF;
            for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
            {
                if (static_cast<TESFaction**>(arDest.QBuffer())[i] == rrank.pFaction)
                    uiIndex = i;
            }
            if (uiIndex == 0xFFFFFFFF)
                arDest.Add(rrank.pFaction);
        }
        else
        {
            unsigned int uiIndex = 0xFFFFFFFF;
            for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
            {
                if (static_cast<TESFaction**>(arDest.QBuffer())[i] == rrank.pFaction)
                    uiIndex = i;
            }
            if (uiIndex != 0xFFFFFFFF)
            {
                unsigned int uiCount = 1;
                const unsigned int uiTail = uiSize - uiIndex - 1;
                if (uiTail < uiCount)
                    uiCount = uiTail;
                const unsigned int uiSource = uiSize - uiCount;
                arDest.MoveItems(arDest.QBuffer(), uiIndex, uiSource, uiCount, sizeof(TESFaction*));
                --arDest.size;
            }
        }
    }
}
}   // namespace ns_FactionUtil_IntegrateFactionArrays
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140148010  shared/formcomponents/TESActorBaseData.cpp:56
namespace ns_FactionUtil_CopyFactionArray {
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1024_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);

struct AllocatorFunctor {
    void* vftable;
    void* m_o08;
};

struct Elem16 {
    uint64_t m_o00;
    uint8_t m_o08;
    uint8_t m_o09[7];
};

void FactionUtil_CopyFactionArray(void* arDest, void* arFactionsA) {
    char* dst = (char*)arDest;
    char* src = (char*)arFactionsA;
    uint32_t count = *(uint32_t*)(src + 0x10);
    Elem16* end = nullptr;
    Elem16* begin = nullptr;
    if (count != 0) {
        begin = *(Elem16**)src;
        end = begin + count;
    }

    for (Elem16* it = begin; it != end; ++it) {
        if (it->m_o08 == 0xff) {
            continue;
        }

        uint32_t cap = *(uint32_t*)dst & 0x7fffffffu;

        AllocatorFunctor functor;
        functor.vftable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1024_vftable;
        functor.m_o08 = dst;

        uint32_t idx = BSTArrayBase_AddUninitialized(dst + 0x408, &functor, cap, 8);
        functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;

        if (idx != (uint32_t)-1) {
            uint64_t* base = (*(uint32_t*)dst & 0x80000000u) ? (uint64_t*)(dst + 8) : *(uint64_t**)(dst + 8);
            uint64_t* elem = base + idx;
            if (elem != nullptr) {
                *elem = it->m_o00;
            }
        }
    }
}
}   // namespace ns_FactionUtil_CopyFactionArray

// @f4 0x1401480f0  shared/formcomponents/TESActorBaseData.cpp:121
namespace ns_TESActorBaseData_ctor {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};

extern uint8_t TESActorBaseData_iBaseDisposition_uValue_str;

#pragma pack(push, 1)
class TESActorBaseData
{
public:
    TESActorBaseData();
    virtual ~TESActorBaseData();

    uint32_t flags;             // 0x08
    uint16_t low;               // 0x0c
    uint16_t high;              // 0x0e
    uint32_t pad10;
    uint16_t level;             // 0x14
    uint32_t pad16;
    uint16_t pad1a;
    uint32_t pad1c;
    uint64_t pad20;
    uint64_t pad28;
    uint64_t pad30;
    uint64_t pad38;
    uint64_t pad40;
    uint64_t pad48;
    LocalBSTArray<void*> array;    // 0x50
};
#pragma pack(pop)

TESActorBaseData::TESActorBaseData()
{
    flags = 0;
    low = 0;
    high = 1;
    pad10 = 0;
    level = TESActorBaseData_iBaseDisposition_uValue_str;
    pad28 = 0;
    pad20 = 0;
    pad30 = 0;
    pad38 = 0;
    pad48 = 0;
    pad40 = 0;
    pad16 = 0;
    pad1c = 0;
}
}   // namespace ns_TESActorBaseData_ctor

// @f4 0x1401481d0  shared/formcomponents/TESActorBaseData.cpp:138
namespace ns_TESActorBaseData_InitializeDataComponent {
struct TESActorBaseData;

#pragma pack(push, 1)
struct TESActorBaseData
{
	char pad00[0x8];
	unsigned int actorData_iActorBaseFlags;
	unsigned __int64 uc;
	unsigned short actorData_usBaseDisposition;
	unsigned int u16;
	char pad1a[0x2];
	unsigned int iChangeFlags;
	unsigned __int64 pDeathItem;
	unsigned __int64 pVoiceType;
	unsigned __int64 pBaseTemplateForm;
	unsigned __int64 ppTemplateFormA;
	unsigned __int64 pLegendChance;
	unsigned __int64 pLegendTemplate;
};
#pragma pack(pop)

extern unsigned char TESActorBaseData_iBaseDisposition_uValue_str;

void TESActorBaseData_InitializeDataComponent(TESActorBaseData* apThis)
{
	apThis->uc = 0x10000;
	apThis->actorData_iActorBaseFlags = 0;
	unsigned int v0 = TESActorBaseData_iBaseDisposition_uValue_str;
	apThis->pVoiceType = 0;
	apThis->pDeathItem = 0;
	apThis->pBaseTemplateForm = 0;
	apThis->ppTemplateFormA = 0;
	apThis->actorData_usBaseDisposition = (unsigned short)v0;
	apThis->pLegendTemplate = 0;
	apThis->pLegendChance = 0;
	apThis->u16 = 0;
	apThis->iChangeFlags = 0;
}
}   // namespace ns_TESActorBaseData_InitializeDataComponent

// @f4 0x140148210  shared/formcomponents/TESActorBaseData.cpp:163
namespace ns_TESActorBaseData_ClearDataComponent {
struct FactionRank;
struct MemoryManager;

struct BSTArrayHeapAllocator
{
    FactionRank* pBuffer;
    uint32_t iAllocSize;
};

struct FactionRanks
{
    BSTArrayHeapAllocator storage;
    uint32_t count;
    void Clear();
};

class TESLevItem;
class BGSVoiceType;
class TESGlobal;
struct TESActorBaseData
{
    const void* dispatch;
    uint32_t actorData_iActorBaseFlags;
    uint16_t actorData_sXPValueOffset;
    uint16_t actorData_sLevel;
    uint16_t actorData_usCalcLevelMin;
    uint16_t actorData_usCalcLevelMax;
    uint16_t actorData_usBaseDisposition;
    uint16_t actorData_sTemplateUseFlags;
    uint16_t actorData_sBleedoutOverride;
    uint16_t healthOffset;
    uint32_t iChangeFlags;
    TESLevItem* pDeathItem;
    BGSVoiceType* pVoiceType;
    TESForm* pBaseTemplateForm;
    void* ppTemplateFormA;
    TESGlobal* pLegendChance;
    TESForm* pLegendTemplate;
    FactionRanks factions;

    void TESActorBaseData_ClearDataComponent();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);
void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* storage);

inline void FreeTemplateForms(void* forms)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, forms, false);
}

inline void FactionRanks::Clear()
{
    if (storage.pBuffer)
    {
        BSTArrayHeapAllocator_Deallocate(&storage);
        count = 0;
    }
}

void TESActorBaseData::TESActorBaseData_ClearDataComponent()
{
    factions.Clear();
    FreeTemplateForms(ppTemplateFormA);
    ppTemplateFormA = 0;
}
}   // namespace ns_TESActorBaseData_ClearDataComponent

// @f4 0x140148490  shared/formcomponents/TESActorBaseData.cpp:940
namespace ns_TESActorBaseData_InitComponent {
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  const TESFileArray* sourceFiles;
  unsigned flags, formID;
  unsigned short changeFlags;
  unsigned char formType;
  bool isActorTemplate() const {
    enum { NPC = 45, LeveledNPC = 46 };
    return formType == NPC || formType == LeveledNPC;
  }
};
class TESGlobal : public TESForm {};
class TESLevItem : public TESForm {};
class BGSVoiceType : public TESForm {};
class TESFile;
extern TESFile *TESForm_GetFile(TESForm *, int);
extern void TESForm_AddCompileIndex(unsigned &, TESFile *);
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned mode) : previous(etMemContextS) {
    etMemContextS = mode;
  }
  void restore() const { etMemContextS = previous; }
};
struct FactionRank {
  TESFaction *faction;
  signed char rank;
};
struct FactionIterator {
  FactionRank *value;
  FactionIterator(FactionRank *p) : value(p) {}
  FactionRank *operator->() const { return value; }
  bool operator!=(const FactionIterator &other) const {
    return value != other.value;
  }
  FactionIterator &operator++() {
    ++value;
    return *this;
  }
};
struct FactionRanks : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  FactionRank *entries() const { return static_cast<FactionRank *>(data); }
  FactionRank *begin() const { return empty() ? 0 : entries(); }
  FactionRank *end() const { return empty() ? 0 : entries() + size; }
  FactionRank *erase(FactionRank *it) {
    unsigned index = static_cast<unsigned>(it - entries());
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, index, index + 1, size - index - 1, sizeof(FactionRank));
      --size;
    }
    if (!size)
      return 0;
    return entries() + index;
  }
};

template <class T> inline unsigned storedID(T *form) {
  return static_cast<unsigned>(reinterpret_cast<uintptr_t>(form));
}
template <class T> inline void linkFile(T *&form, TESFile *file, unsigned &id) {
  id = storedID(form);
  if (id) {
    TESForm_AddCompileIndex(id, file);
    form = dynamic_cast<T *>(TESForm_GetFormByNumericID(id));
  }
}
inline bool linkTemplate(TESForm *&form, TESForm *owner, unsigned &id) {
  id = storedID(form);
  if (id && owner) {
    TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
    form = TESForm_GetFormByNumericID(id);
    return form != 0;
  }
  return true;
}
class TESActorBaseData {
public:
  virtual ~TESActorBaseData();
  unsigned actorBaseFlags;
  short xpOffset;
  unsigned short level, minLevel, maxLevel, disposition, templateFlags;
  short bleedoutOverride;
  int changeFlags;
  TESLevItem *deathItem;
  BGSVoiceType *voiceType;
  TESForm *baseTemplateForm;
  TESForm **templateForms;
  TESGlobal *legendChance;
  TESForm *legendTemplate;
  FactionRanks factions;

  void InitComponent(TESForm *owner);
};

// src: RTTI TESActorBaseData and public BaseFormComponent slot 4.
void TESActorBaseData::InitComponent(TESForm *owner) {
  MemoryContext context(98);
  TESFile *file = owner ? TESForm_GetFile(owner, -1) : 0;
  for (FactionIterator it = factions.begin(); it != factions.end();) {
    if (it->faction) {
      unsigned factionID = storedID(it->faction);
      TESForm_AddCompileIndex(factionID, file);
      it->faction = dynamic_cast<TESFaction *>(TESForm_GetFormByNumericID(factionID));
      if (it->faction) {
        ++it;
        continue;
      }
    }
    it = factions.erase(it.value);
  }

  unsigned tempID;
  linkFile(voiceType, file, tempID);
  linkFile(deathItem, file, tempID);
  if (linkTemplate(baseTemplateForm, owner, tempID) && baseTemplateForm &&
      !baseTemplateForm->isActorTemplate())
    baseTemplateForm = 0;
  if (linkTemplate(legendTemplate, owner, tempID) && legendTemplate &&
      !legendTemplate->isActorTemplate())
    legendTemplate = 0;
  tempID = storedID(legendChance);
  if (tempID && owner) {
    TESForm_AddCompileIndex(tempID, TESForm_GetFile(owner, -1));
    legendChance = dynamic_cast<TESGlobal *>(TESForm_GetFormByNumericID(tempID));
  }
  if (templateForms) {
    for (unsigned i = 0; i < 13; ++i) {
      if (linkTemplate(templateForms[i], owner, tempID) && templateForms[i] &&
          !templateForms[i]->isActorTemplate())
        templateForms[i] = 0;
    }
  }
  context.restore();
}
}   // namespace ns_TESActorBaseData_InitComponent

// @f4 0x1401487f0  shared/formcomponents/TESActorBaseData.cpp:236
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t ShiftRightWordAt16ByF(const uint16_t* fields) {
    return static_cast<uint32_t>(fields[11]) >> 0xf;
}

// @f4 0x140148800  shared/formcomponents/TESActorBaseData.cpp:242
struct FlaggedRecord
{
    const void* dispatch;
    void* owner;
    uint32_t identifier;
    uint16_t state;
    uint16_t flags;
};

void TESActorBaseData_SetCopiedTemplate(FlaggedRecord* record, bool enabled)
{
    const uint16_t enabledMask = 0x8000;
    if (enabled)
        record->flags |= enabledMask;
    else
        record->flags &= static_cast<uint16_t>(~enabledMask);
}

// @f4 0x140148820  shared/formcomponents/TESActorBaseData.cpp:251
namespace ns_TESActorBaseData_SetTemplateUseFlag {
// Reasoned: sets or clears one of the 16 flags (0x16); a negative index is ignored.
struct TESActorBaseData
{
    void TESActorBaseData_SetTemplateUseFlag(int32_t index, bool set);

    uint8_t  unk00[0x16];
    uint16_t actorData_sTemplateUseFlags; // 0x16
};

void TESActorBaseData::TESActorBaseData_SetTemplateUseFlag(int32_t aeFlag, bool abVal)
{
    if (aeFlag >= 0)
    {
        uint16_t mask = (uint16_t)(1 << aeFlag);
        if (abVal)
            actorData_sTemplateUseFlags |= mask;
        else
            actorData_sTemplateUseFlags &= ~mask;
    }
}
}   // namespace ns_TESActorBaseData_SetTemplateUseFlag

// @f4 0x140148850  shared/formcomponents/TESActorBaseData.cpp:267
// Reasoned: whether the given flag (0x16) is set; a negative index counts as set.
struct TESActorBaseData_GetTemplateUseFlag_Object
{
    bool TESActorBaseData_GetTemplateUseFlag(int32_t index) const;

    uint8_t  unk00[0x16];
    uint16_t flags; // 0x16
};

bool TESActorBaseData_GetTemplateUseFlag_Object::TESActorBaseData_GetTemplateUseFlag(int32_t index) const
{
    if (index >= 0)
        return (flags & (uint16_t)(1 << index)) ? true : false;
    return true;
}

// @f4 0x140148880  shared/formcomponents/TESActorBaseData.cpp:280
namespace ns_TESActorBaseData_QBaseTemplateForm {
struct TESActorBaseData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pDeathItem;
    uint64_t pVoiceType;
    TESForm* pBaseTemplateForm;
    TESForm* QBaseTemplateForm();
};

TESForm* TESActorBaseData::QBaseTemplateForm() {
    return pBaseTemplateForm;
}
}   // namespace ns_TESActorBaseData_QBaseTemplateForm

// @f4 0x140148890  shared/formcomponents/TESActorBaseData.cpp:286
namespace ns_TESActorBaseData_GetTemplateForm {
// addr: 0x140148890
// src: reasoned name

struct TESActorBaseData
{
    char pad000[0x16];
    uint16_t actorData_sTemplateUseFlags;
    char pad018[0x18];
    TESForm* pBaseTemplateForm;
    void** ppTemplateFormA;
    void* GetTemplateForm(int aeFlag);
};

void* TESActorBaseData::GetTemplateForm(int aeFlag)
{
    void* p = NULL;
    bool ok = true;
    if (aeFlag >= 0)
        ok = (actorData_sTemplateUseFlags & (uint16_t)(1 << aeFlag)) != 0;
    if (ok)
    {
        if (ppTemplateFormA)
            p = ppTemplateFormA[aeFlag];
        if (!p)
            p = pBaseTemplateForm;
    }
    return p;
}
}   // namespace ns_TESActorBaseData_GetTemplateForm

// @f4 0x1401488e0  shared/formcomponents/TESActorBaseData.cpp:302
namespace ns_TESActorBaseData_SetBaseTemplateForm {
struct TESActorBaseData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pDeathItem;
    uint64_t pVoiceType;
    void* pBaseTemplateForm;
    void SetBaseTemplateForm(TESForm* value);
};

void TESActorBaseData::SetBaseTemplateForm(TESForm* apTemplate) {
    pBaseTemplateForm = apTemplate;
}
}   // namespace ns_TESActorBaseData_SetBaseTemplateForm

// @f4 0x1401488f0  shared/formcomponents/TESActorBaseData.cpp:308
#pragma push_macro("LocalMemoryManager")
namespace ns_TESActorBaseData_SetTemplateForm {
// addr: 0x1401488f0
// src: reasoned from PC_PDB_2019 0x1401488f0

#define LocalMemoryManager MemoryManager

class TESForm;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class LocalMemoryManager {
public:
    static LocalMemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<LocalMemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abAligned) throw();
    void Deallocate(void* apMemory, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

// Which part of an actor base a template form supplies.
enum TEMPLATE_USE_FLAG {
    TEMPLATE_USE_FLAG_COUNT = 13
};

class TESLevItem;
class BGSVoiceType;
class TESActorBaseData {
public:
    // SetTemplateForm
    void TESActorBaseData_SetTemplateForm(TESForm* apTemplate, TEMPLATE_USE_FLAG aeFlag);

private:
    void* pVtbl;                            // +0x00
    uint8_t actorData[20];                  // +0x08
    int32_t iChangeFlags;                   // +0x1c
    TESLevItem* pDeathItem;                       // +0x20
    BGSVoiceType* pVoiceType;                       // +0x28
    TESForm* pBaseTemplateForm;   // +0x30
    TESForm** ppTemplateFormA;    // +0x38
};

// Stores the template form for one use flag. The per-flag table is allocated on
// first use and released again once every slot is empty.
void TESActorBaseData::TESActorBaseData_SetTemplateForm(TESForm* apTemplate, TEMPLATE_USE_FLAG aeFlag)
{
    if (aeFlag >= TEMPLATE_USE_FLAG_COUNT)
        return;

    if (apTemplate != nullptr)
    {
        if (ppTemplateFormA == nullptr)
        {
            ppTemplateFormA = (TESForm**)LocalMemoryManager::GetSingleton().Allocate(
                sizeof(TESForm*) * TEMPLATE_USE_FLAG_COUNT, 0, false);
            memset(ppTemplateFormA, 0, sizeof(TESForm*) * TEMPLATE_USE_FLAG_COUNT);
        }
        ppTemplateFormA[aeFlag] = apTemplate;
        return;
    }

    if (ppTemplateFormA == nullptr)
        return;

    ppTemplateFormA[aeFlag] = nullptr;
    bool bAnyRemaining = false;
    for (uint32_t i = 0; i < TEMPLATE_USE_FLAG_COUNT && !bAnyRemaining; ++i)
        bAnyRemaining = (ppTemplateFormA[i] != nullptr);
    if (bAnyRemaining)
        return;

    TESForm** ppOldForms = ppTemplateFormA;
    LocalMemoryManager::GetSingleton().Deallocate(ppOldForms, false);
    ppTemplateFormA = nullptr;
}
}   // namespace ns_TESActorBaseData_SetTemplateForm
#pragma pop_macro("LocalMemoryManager")

// @f4 0x140148a20  shared/formcomponents/TESActorBaseData.cpp:352
namespace ns_TESActorBaseData_GetUsesLeveledTemplate {
// Answers whether an actor base takes any of the checked template parts from a leveled character: with all parts
// checked the base template form alone may answer, otherwise each checked part's template form is tested in turn.
// An actor base that uses no template parts answers false.
// Names from the PDB (src: PDB 1.10.155): TESActorBaseData with GetUsesLeveledTemplate, actorData, pBaseTemplateForm
// and ppTemplateFormA, ACTOR_BASE_DATA with sTemplateUseFlags, TESForm's cFormType, LVLN_ID; class names also from RTTI.
// The types are private stand-ins until include/ has them, with offset names for the ranges this function does not
// touch.

// src: PDB 1.10.155
enum ENUM_FORM_ID
{
    LVLN_ID = 0x2E
};


// src: PDB 1.10.155 (member)
struct ACTOR_BASE_DATA
{
    uint8_t  unknown000[0xE];
    uint16_t sTemplateUseFlags;   // 0E
    uint8_t  unknown010[0x4];
};

// src: RTTI; members from PDB 1.10.155
class TESActorBaseData
{
public:
    bool GetUsesLeveledTemplate(uint32_t checkFlags) const;

    uint8_t         unknown000[0x8];
    ACTOR_BASE_DATA actorData;           // 08
    uint8_t         unknown01C[0x14];
    TESForm*        pBaseTemplateForm;   // 30
    TESForm**       ppTemplateFormA;     // 38
};

bool TESActorBaseData::GetUsesLeveledTemplate(uint32_t aCheckFlags) const
{
    if (actorData.sTemplateUseFlags)
    {
        if (aCheckFlags == static_cast<uint32_t>(-1) && pBaseTemplateForm && pBaseTemplateForm->cFormType == LVLN_ID)
            return true;

        bool usesLeveled = false;
        if (ppTemplateFormA)
        {
            // one template form per template use flag
            for (uint32_t i = 0; i < 13 && !usesLeveled; ++i)
                usesLeveled = (aCheckFlags & (1 << i)) > 0 && ppTemplateFormA[i] && ppTemplateFormA[i]->cFormType == LVLN_ID;
        }
        return usesLeveled;
    }
    return false;
}
}   // namespace ns_TESActorBaseData_GetUsesLeveledTemplate

// @f4 0x140148a90  shared/formcomponents/TESActorBaseData.cpp:377
namespace ns_TESActorBaseData_GetUsesTemplate {
class TESForm;
struct TESActorBaseData {  // src: reasoned
    uint8_t pad0[0x16];
    uint16_t actorData_sTemplateUseFlags;
    uint8_t pad1[0x30 - 0x18];
    TESForm* pBaseTemplateForm;
    void** ppTemplateFormA;
    bool TESActorBaseData_GetUsesTemplate();
};

bool TESActorBaseData::TESActorBaseData_GetUsesTemplate()
{
    bool found = false;
    if (actorData_sTemplateUseFlags != 0) {
        found = pBaseTemplateForm != 0;
        if (!found) {
            void** p = ppTemplateFormA;
            if (p) {
                for (uint32_t i = 0; i < 13 && !found; i++)
                    found = p[i] != 0;
            }
        }
    }
    return found;
}
}   // namespace ns_TESActorBaseData_GetUsesTemplate

// @f4 0x140148ae0  shared/formcomponents/TESActorBaseData.cpp:397
// Attached object; only its type byte is read.
struct AttachedObject
{
    uint8_t headerData[0x1a];
    uint8_t type;  // 0x1a
};

// Container with one primary attachment and thirteen masked slots.
struct AttachmentSet
{
    uint8_t headerData[0x16];
    uint16_t count;                // 0x16
    uint8_t pad[0x18];
    AttachedObject* primary;       // 0x30
    AttachedObject** slots;        // 0x38
};

// True when the primary (for an all-slots mask) or any slot selected by mask holds a type 0x2e object.
bool TESActorBaseData_IsTemplateLeveled(const AttachmentSet* set, uint32_t mask)
{
    if (set->count)
    {
        if (mask == 0xffffffff && set->primary && set->primary->type == 0x2e)
            return true;

        AttachedObject** slots = set->slots;
        bool found = false;
        if (slots)
        {
            uint32_t index = 0;
            uint32_t bit = 1;
            for (; index < 13; ++index)
            {
                if (found)
                    break;
                found = (mask & bit) > 0 && *slots && (*slots)->type == 0x2e;
                bit = _rotl(bit, 1);
                ++slots;
            }
        }
        return found;
    }
    return false;
}

// @f4 0x140148b50  shared/formcomponents/TESActorBaseData.cpp:417
namespace ns_TESActorBaseData_ShouldCalcLegendary {
struct TESGlobal
{
    char pad[0x30];
    float fValue;       // 0x30
};

class TESForm;
struct TESActorBaseData
{
    char pad[0x40];
    TESGlobal* pLegendChance;   // 0x40
    TESForm* pLegendTemplate;                // 0x48
    bool ShouldCalcLegendary();
};

extern uint32_t uLegendaryRarity_uValue_str;
extern uint32_t uimundanecount;
extern void* pPlayer_2;

uint32_t PlayerCharacter_GetDifficultyLevel(void* p);
void GamePlayFormulas_GetDifficultyLegendaryMultipliers(uint32_t id, float* a, float* b);
uint32_t BSRandom_UnsignedInt_uint_2(uint32_t lo, uint32_t hi);

bool TESActorBaseData::ShouldCalcLegendary()
{
    float base = (float)uLegendaryRarity_uValue_str;
    float chance;
    if (pLegendChance)
        chance = pLegendChance->fValue;
    else
        chance = 0.0f;
    float chanceMult = 1.0f;
    float rarityMult = 1.0f;
    GamePlayFormulas_GetDifficultyLegendaryMultipliers(PlayerCharacter_GetDifficultyLevel(pPlayer_2), &chanceMult, &rarityMult);
    chance = chance * chanceMult;
    ++uimundanecount;
    if (uimundanecount > (uint32_t)(int64_t)(rarityMult * base))
    {
        if (pLegendTemplate && pLegendChance)
        {
            if (!((float)BSRandom_UnsignedInt_uint_2(0, 100) >= chance))
            {
                uimundanecount = 0;
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_TESActorBaseData_ShouldCalcLegendary

// @f4 0x140149410  shared/formcomponents/TESActorBaseData.cpp:601
#pragma push_macro("checkedmap")
#pragma push_macro("checkedmap_m_uiHashSize")
#pragma push_macro("checkedmap_m_ppkHashTable")
#pragma push_macro("checkedmap_at_18")
#pragma push_macro("S8_TESActorBaseData")
#pragma push_macro("icalldepth")
namespace ns_TESActorBaseData_HasCircularTemplateHierarchy {
extern "C" uint64_t NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_vftable;
extern "C" uint64_t NiTMap_TESForm_bool_vftable;
extern "C" char atexit_TESActorBaseData_HasCircularTemplateHierarchy_checkedmap[];
extern "C" uint8_t uimundanecount[];
#define checkedmap (*(uint64_t*)(uimundanecount + 0x8))
#define checkedmap_m_uiHashSize (*(uint32_t*)(uimundanecount + 0x10))
#define checkedmap_m_ppkHashTable (*(uint64_t*)(uimundanecount + 0x18))
#define checkedmap_at_18 (*(uint32_t*)(uimundanecount + 0x20))
#define S8_TESActorBaseData (*(uint32_t*)(uimundanecount + 0x28))
#define icalldepth (*(uint32_t*)(uimundanecount + 0x2c))

void* NiMalloc_uint64(uint64_t size);
void atexit_atonexit(void* cleanup);
void NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_SetAt(void* map, void* key, bool value);
void TESActorBaseData_lambda_8357fd8f_operator_call(bool** result, void* form);
void NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_RemoveAll(void* map);

struct Actor
{
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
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
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    void* templateForm;
    void** templates;
};

struct MapItem
{
    MapItem* next;
    void* key;
    uint8_t value;
};

struct MapVTable
{
    void* unk00;
    uint32_t (*getIndex)(void* map, void* key);
    bool (*compare)(void* map, void* key1, void* key2);
};

struct MapObject
{
    MapVTable* vtable;
};

bool TESActorBaseData_HasCircularTemplateHierarchy(Actor* apBase)
{
    uint64_t slot = 0;
    uint32_t flags = S8_TESActorBaseData;

    if ((flags & 1) == 0)
    {
        checkedmap_m_uiHashSize = 0x25;
        S8_TESActorBaseData = flags | 1;
        checkedmap = reinterpret_cast<uint64_t>(&NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_vftable);
        checkedmap_at_18 = static_cast<uint32_t>(slot);
        void* buckets = NiMalloc_uint64(0x128);
        checkedmap_m_ppkHashTable = reinterpret_cast<uint64_t>(buckets);
        memset(buckets, 0, static_cast<size_t>(checkedmap_m_uiHashSize) * 8);
        checkedmap = reinterpret_cast<uint64_t>(&NiTMap_TESForm_bool_vftable);
        atexit_atonexit(&atexit_TESActorBaseData_HasCircularTemplateHierarchy_checkedmap);
    }

    bool bretval = false;

    if (apBase->templateForm == 0 && apBase->templates == 0)
        return false;

    ++icalldepth;
    NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_SetAt(&checkedmap, apBase, true);

    bool* checktemplatefunc = &bretval;
    if (apBase->templateForm != 0)
        TESActorBaseData_lambda_8357fd8f_operator_call(&checktemplatefunc, apBase->templateForm);

    if (apBase->templates != 0)
    {
        MapObject* map = reinterpret_cast<MapObject*>(&checkedmap);
        uint64_t remaining = 13;

        while (remaining != 0)
        {
            void* templ = apBase->templates[slot];
            if (templ != 0)
            {
                uint32_t itemIndex = map->vtable->getIndex(map, templ);
                MapItem* item = reinterpret_cast<MapItem**>(checkedmap_m_ppkHashTable)[itemIndex];

                while (item != 0)
                {
                    if (map->vtable->compare(map, templ, item->key))
                    {
                        if (item->value != 0)
                            bretval = true;
                        else
                            bretval = TESActorBaseData_HasCircularTemplateHierarchy(reinterpret_cast<Actor*>(templ));
                        break;
                    }
                    item = item->next;
                }

                if (item == 0)
                    bretval = TESActorBaseData_HasCircularTemplateHierarchy(reinterpret_cast<Actor*>(templ));
            }

            ++slot;
            --remaining;
        }
    }

    --icalldepth;
    if (icalldepth == 0)
        NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_RemoveAll(&checkedmap);

    return bretval;
}
}   // namespace ns_TESActorBaseData_HasCircularTemplateHierarchy
#pragma pop_macro("checkedmap")
#pragma pop_macro("checkedmap_m_uiHashSize")
#pragma pop_macro("checkedmap_m_ppkHashTable")
#pragma pop_macro("checkedmap_at_18")
#pragma pop_macro("S8_TESActorBaseData")
#pragma pop_macro("icalldepth")

// @f4 0x1401495d0  shared/formcomponents/TESActorBaseData.cpp:653
namespace ns_TESActorBaseData_IsActorBaseInTemplateHierarchy {
struct Node {
    uint8_t unk00[0x1a];
    uint8_t type;
};

struct TESActorBase {
    uint8_t unk00[0x98];
    Node* pBaseTemplateForm;
    Node** ppTemplateFormA;
};

bool TESActorBaseData_IsActorBaseInTemplateHierarchy(Node* self, TESActorBase* container);

bool TESActorBaseData_IsActorBaseInTemplateHierarchy(Node* apCheckBase, TESActorBase* apBase)
{
    bool found = false;
    Node* child = apBase->pBaseTemplateForm;
    if (child != 0) {
        if (child == apCheckBase) {
            found = true;
        } else if (child->type == 0x2d) {
            found = TESActorBaseData_IsActorBaseInTemplateHierarchy(apCheckBase, (TESActorBase*)child);
        }
    }
    if (apBase->ppTemplateFormA != 0) {
        for (uint32_t i = 0; i < 0xd; ++i) {
            if (found)
                break;
            Node* slot = apBase->ppTemplateFormA[i];
            if (slot != 0) {
                if (slot == apCheckBase) {
                    found = true;
                } else if (slot->type == 0x2d) {
                    found = TESActorBaseData_IsActorBaseInTemplateHierarchy(apCheckBase, (TESActorBase*)slot);
                }
            }
        }
    }
    return found;
}
}   // namespace ns_TESActorBaseData_IsActorBaseInTemplateHierarchy

// @f4 0x140149690  shared/formcomponents/TESActorBaseData.cpp:686
namespace ns_TESActorBaseData_GetLeveledTemplateForFlagInHierarchy {

struct TESActorBase : Form
{
    uint8_t templateState[0x7e - sizeof(Form)];
    uint16_t actorData_sTemplateUseFlags;
    uint64_t templateMetadata[3];
    Form* pBaseTemplateForm;
    Form** ppTemplateFormA;

    Form* TESActorBaseData_GetLeveledTemplateForFlagInHierarchy(int32_t slot) const;

    Form* GetTemplate(int32_t slot) const
    {
        Form* source = 0;
        bool useTemplate = true;
        if (slot >= 0)
        {
            useTemplate = UsesTemplate(slot);
        }
        if (useTemplate)
        {
            if (ppTemplateFormA)
            {
                source = ppTemplateFormA[slot];
            }
            if (!source)
            {
                source = pBaseTemplateForm;
            }
        }
        return source;
    }

    bool UsesTemplate(int32_t slot) const
    {
        const uint16_t mask = static_cast<uint16_t>(1u << slot);
        return (actorData_sTemplateUseFlags & mask) ? true : false;
    }
};

Form* TESActorBaseData_GetLeveledTemplateForFlagInHierarchy(const TESActorBase* form, int32_t slot);

Form* TESActorBase::TESActorBaseData_GetLeveledTemplateForFlagInHierarchy(int32_t aeFlag) const
{
    Form* source = GetTemplate(aeFlag);
    if (source)
    {
        const uint8_t templatedFormType = 0x2d;
        const uint8_t terminalFormType = 0x2e;
        const uint8_t formType = source->formType;
        if (formType == templatedFormType)
        {
            return ns_TESActorBaseData_GetLeveledTemplateForFlagInHierarchy::TESActorBaseData_GetLeveledTemplateForFlagInHierarchy(static_cast<const TESActorBase*>(source), aeFlag);
        }
        if (formType != terminalFormType)
        {
            source = 0;
        }
    }
    return source;
}
}   // namespace ns_TESActorBaseData_GetLeveledTemplateForFlagInHierarchy

// @f4 0x140149700  shared/formcomponents/TESActorBaseData.cpp:1086
// The record that holds the part at 0x68 (virtual 0x68).
class TESActorBaseData_SetFlags_Outer
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();    virtual void Notify(int32_t kind);
};

// Reasoned: a part that stores a value and tells its record (kind 2).
struct TESActorBaseData_SetFlags_Part
{
    uint64_t unk00;
    uint32_t value; // 0x08
};

void TESActorBaseData_SetFlags(TESActorBaseData_SetFlags_Part* part, uint32_t value)
{
    part->value = value;
    TESActorBaseData_SetFlags_Outer* outer = reinterpret_cast<TESActorBaseData_SetFlags_Outer*>(reinterpret_cast<char*>(part) - 0x68);
    if (outer)
        outer->Notify(2);
}

// @f4 0x140149720  shared/formcomponents/TESActorBaseData.cpp:1094
namespace ns_TESActorBaseData_SetFlagBit {
// Sets or clears one flag bit of the actor base data. For the first flag, and when a record is
// set, it also tells the owning form that it changed (marking the save game change when one exists).

class TESForm {
public:
    virtual ~TESForm();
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
    virtual void MarkChanged(uint32_t flags);       // +0x68
    virtual void MarkChangedForSave(uint32_t flags);  // +0x70
    uint8_t unk08[0x60];
};

class TESActorBaseData {
public:
    virtual ~TESActorBaseData();
    void SetFlag(uint32_t mask, bool value, bool notify);
    uint32_t flags;  // +0x08
};

class TESNPC : public TESForm, public TESActorBaseData {
};

class BGSSaveLoadGame {
public:
    bool GetChange(TESForm* form, BGSChangeFlags flags);
};

extern BGSSaveLoadGame* pSaveLoadGame;

// src: RTTI (class names); reasoned name for the member
void TESActorBaseData::SetFlag(uint32_t aiFlag, bool abVal, bool abAddChange)
{
    bool current = (flags & aiFlag) != 0;
    if (current != abVal) {
        if (aiFlag == 1) {
            TESForm* form = dynamic_cast<TESForm*>(this);
            if (form) {
                BGSChangeFlags change = { 0x1000000 };
                bool changed = pSaveLoadGame->GetChange(form, change);
                TESNPC* npc = static_cast<TESNPC*>(this);
                if (!changed) {
                    if (npc)
                        npc->MarkChanged(0x1000000);
                } else {
                    if (npc)
                        npc->MarkChangedForSave(0x1000000);
                }
            }
        } else if (abAddChange) {
            TESNPC* npc = static_cast<TESNPC*>(this);
            if (npc)
                npc->MarkChanged(2);
        }
    }
    if (abVal)
        flags |= aiFlag;
    else
        flags &= ~aiFlag;
}
}   // namespace ns_TESActorBaseData_SetFlagBit

// @f4 0x1401497f0  shared/formcomponents/TESActorBaseData.cpp:1152
namespace ns_TESActorBaseData_GetLevel {
// src: PC_PDB_2019 0x1401497f0

extern float real_3a83126f;                   // level multiplier
extern struct PlayerCharacter* pPlayer_2; // player singleton

struct TESNPC;

struct PlayerCharacter
{
    uint8_t pad00[0xe0];
    TESNPC* actorBase;                        // 0xe0
};

struct TESActorBaseData
{
    void* vtable;                             // 0x00
    uint32_t flags;                           // 0x08
    uint16_t actorData_sXPValueOffset;                           // 0x0c
    uint16_t level;                           // 0x0e
    uint16_t calcMinLevel;                    // 0x10
    uint16_t calcMaxLevel;                    // 0x12

    unsigned short GetLevel() const;
};

struct TESNpcHead
{
    void* vtable;                             // 0x00
    uint8_t pad[0x60];                        // 0x08
};

struct TESNPC : TESNpcHead, TESActorBaseData
{
};

unsigned short TESActorBaseData::GetLevel() const
{
    const bool pcLevelMult = ((this->flags >> 7) & 1) != 0;
    unsigned short level = this->level;

    if (pcLevelMult) {
        float mult = (float)level * real_3a83126f;

        TESNPC* npc = pPlayer_2->actorBase;
        TESActorBaseData* base = npc;
        if (base != 0) {
            level = (unsigned short)((float)base->level * mult);
        }

        if (this->calcMinLevel != 0 && level < this->calcMinLevel) {
            return this->calcMinLevel;
        }

        if (this->calcMaxLevel != 0 && level > this->calcMaxLevel) {
            level = this->calcMaxLevel;
        }
    }

    return level;
}
}   // namespace ns_TESActorBaseData_GetLevel

// @f4 0x140149870  shared/formcomponents/TESActorBaseData.cpp:1186
// src: reasoned — updates a component word and marks its containing form
// changed.
void SetFormComponentWord7(void *component, uint16_t value) {
  uint8_t *data = static_cast<uint8_t *>(component);
  *reinterpret_cast<uint16_t *>(data + 0xE) = value;
  void *form = data - 0x68;
  if (form) {
    typedef void (*AddChange)(void *form, uint32_t flags);
    AddChange *methods = *static_cast<AddChange **>(form);
    methods[13](form, 2);
  }
}

// @f4 0x140149890  shared/formcomponents/TESActorBaseData.cpp:1123
// src: reasoned — updates a component word and marks its containing form
// changed.
void SetFormComponentWord8(void *component, uint16_t value) {
  uint8_t *data = static_cast<uint8_t *>(component);
  *reinterpret_cast<uint16_t *>(data + 0x10) = value;
  void *form = data - 0x68;
  if (form) {
    typedef void (*AddChange)(void *form, uint32_t flags);
    AddChange *methods = *static_cast<AddChange **>(form);
    methods[13](form, 2);
  }
}

// @f4 0x1401498b0  shared/formcomponents/TESActorBaseData.cpp:1132
// src: reasoned — updates a component word and marks its containing form
// changed.
void SetFormComponentWord9(void *component, uint16_t value) {
  uint8_t *data = static_cast<uint8_t *>(component);
  *reinterpret_cast<uint16_t *>(data + 0x12) = value;
  void *form = data - 0x68;
  if (form) {
    typedef void (*AddChange)(void *form, uint32_t flags);
    AddChange *methods = *static_cast<AddChange **>(form);
    methods[13](form, 2);
  }
}

// @f4 0x1401498d0  shared/formcomponents/TESActorBaseData.cpp:1141
// src: reasoned — updates a component word and marks its containing form
// changed.
void SetFormComponentWord10(void *component, uint16_t value) {
  uint8_t *data = static_cast<uint8_t *>(component);
  *reinterpret_cast<uint16_t *>(data + 0x14) = value;
  void *form = data - 0x68;
  if (form) {
    typedef void (*AddChange)(void *form, uint32_t flags);
    AddChange *methods = *static_cast<AddChange **>(form);
    methods[13](form, 2);
  }
}

// @f4 0x1401498f0  shared/formcomponents/TESActorBaseData.cpp:1197
// src: reasoned — updates a component word and marks its containing form
// changed.
void SetFormComponentWord6(void *component, uint16_t value) {
  uint8_t *data = static_cast<uint8_t *>(component);
  *reinterpret_cast<uint16_t *>(data + 0xC) = value;
  void *form = data - 0x68;
  if (form) {
    typedef void (*AddChange)(void *form, uint32_t flags);
    AddChange *methods = *static_cast<AddChange **>(form);
    methods[13](form, 2);
  }
}

// @f4 0x140149910  shared/formcomponents/TESActorBaseData.cpp:1212
namespace ns_TESActorBaseData_GetFactionReaction {

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    __forceinline iterator begin() throw()
    {
        T* first;
        if (!size)
            first = 0;
        else
            first = static_cast<T*>(this->data);
        return iterator(first);
    }

    __forceinline iterator end() throw()
    {
        T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<T*>(this->data) + size;
        return iterator(last);
    }
};





struct FACTION_RANK {
    TESFaction* pFaction;
    signed char cRank;
};


class TESActorBase;

class TESActorBaseData : public BaseFormComponent {
public:
    int GetFactionReaction(TESActorBase* apActorBase, int& airank) throw();

    ACTOR_BASE_DATA actorData;
    int iChangeFlags;
    TESForm* pDeathItem;
    TESForm* pVoiceType;
    TESForm* pBaseTemplateForm;
    TESForm** ppTemplateFormA;
    TESForm* pLegendChance;
    TESForm* pLegendTemplate;
    BSTArray<FACTION_RANK> FactionsA;
};

class TESBoundAnimObject : public TESForm {
public:
    char boundObjectData[0x48];
};

class TESActorBase : public TESBoundAnimObject, public TESActorBaseData {
};

class PlayerCharacter;
TESActorBase* Actor_GetActorBase(PlayerCharacter* apActor) throw();
extern PlayerCharacter* pPlayer_2;

// src: PC_PDB_2019 0x140149910
int TESActorBaseData::GetFactionReaction(TESActorBase* apActorBase, int& airank) throw()
{
    int iBestReaction = 0;
    int iBestRank = 0;
    int iWorstRank = 0;
    int iWorstReaction = 10000;

    for (FACTION_RANK& mine : FactionsA) {
        for (FACTION_RANK& theirs : apActorBase->FactionsA) {
            if (theirs.cRank > -1) {
                if ((unsigned char)(theirs.pFaction->data.iFlags >> 2) & 1) {
                    if (apActorBase == Actor_GetActorBase(pPlayer_2))
                        continue;
                }
                int iReaction = mine.pFaction->GetReaction(theirs.pFaction);
                if (theirs.pFaction == mine.pFaction && iBestReaction < iReaction) {
                    iBestRank = theirs.cRank;
                    iBestReaction = iReaction;
                } else if (iReaction != 0 && iWorstReaction > iReaction) {
                    iWorstRank = theirs.cRank;
                    iWorstReaction = iReaction;
                }
            }
        }
    }

    if (iBestReaction != 0) {
        airank = iBestRank;
        return iBestReaction;
    }
    if (iWorstReaction != 10000) {
        airank = iWorstRank;
        return iWorstReaction;
    }
    return 0;
}
}   // namespace ns_TESActorBaseData_GetFactionReaction

// @f4 0x140149a80  shared/formcomponents/TESActorBaseData.cpp:866
namespace ns_TESActorBaseData_GetFactionRank {
struct TESFaction // src: reasoned
{
    uint64_t unk00[11];
    uint32_t data;

    bool HasFlag2() const
    {
        return ( ( data >> 2 ) & 1 ) != 0;
    }
};

struct ObjectByteEntry // src: reasoned
{
    TESFaction* object;
    uint8_t value;
};

struct TESActorBaseData // src: reasoned
{
    uint64_t unk00[10];
    ObjectByteEntry* FactionsA_pBuffer;
    uint32_t FactionsA_iAllocSize;
    uint32_t unk5C;
    uint32_t FactionsA_iSize;

    bool empty() const
    {
        return FactionsA_iSize == 0;
    }

    ObjectByteEntry* begin() const
    {
        return empty() ? nullptr : FactionsA_pBuffer;
    }

    ObjectByteEntry* end() const
    {
        return empty() ? nullptr : ( FactionsA_pBuffer + FactionsA_iSize );
    }

    uint8_t TESActorBaseData_GetFactionRank( const TESFaction* target, bool filterFlag ) const;
};

uint8_t TESActorBaseData::TESActorBaseData_GetFactionRank( const TESFaction* apFactionC, bool abPC ) const
{
    ObjectByteEntry* it = begin();
    ObjectByteEntry* last = end();
    while ( it != last )
    {
        TESFaction* obj = it->object;
        if ( apFactionC == obj && ( !abPC || !obj->HasFlag2() ) )
        {
            return it->value;
        }
        ++it;
    }
    return 0xfe;
}
}   // namespace ns_TESActorBaseData_GetFactionRank

// @f4 0x140149c80  shared/formcomponents/TESActorBaseData.cpp:2952
void TESActorBaseData_SetVoiceType(unsigned char* object, uint64_t value)
{
    *reinterpret_cast<uint64_t*>(object + 0x28) = value;
}

// @f4 0x140149c90  shared/formcomponents/TESActorBaseData.cpp:2800
// The record that holds the part at 0x68 (virtual 0x68).
class TESActorBaseData_AddFormChange_Outer
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();    virtual void Run();
};

struct TESActorBaseData_AddFormChange_Inner;

// Reasoned: runs the record a part belongs to (both may be NULL).
void TESActorBaseData_AddFormChange(TESActorBaseData_AddFormChange_Inner* part)
{
    if (part)
    {
        TESActorBaseData_AddFormChange_Outer* outer = reinterpret_cast<TESActorBaseData_AddFormChange_Outer*>(reinterpret_cast<char*>(part) - 0x68);
        if (outer)
            outer->Run();
    }
}

// @f4 0x140149cb0  shared/formcomponents/TESActorBaseData.cpp:2811
// The record that holds the part at 0x68 (virtual 0x70).
class TESActorBaseData_RemoveFormChange_Outer
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();    virtual void Run();
};

struct TESActorBaseData_RemoveFormChange_Inner;

// Reasoned: runs the record a part belongs to (both may be NULL).
void TESActorBaseData_RemoveFormChange(TESActorBaseData_RemoveFormChange_Inner* part)
{
    if (part)
    {
        TESActorBaseData_RemoveFormChange_Outer* outer = reinterpret_cast<TESActorBaseData_RemoveFormChange_Outer*>(reinterpret_cast<char*>(part) - 0x68);
        if (outer)
            outer->Run();
    }
}

// @f4 0x140149cd0  shared/formcomponents/TESActorBaseData.cpp:2822
namespace ns_TESActorBaseData_AddChangeFlags {
// Stand-in for the owner class until include/ defines it.
struct TESActorBaseData {
    uint8_t unknown0[0x1c];
    int iChangeFlags;
    void AddChangeFlags(int value);
};

// Merges the incoming flags into the object's field.
void TESActorBaseData::AddChangeFlags(int aiChangeFlags)
{
    iChangeFlags |= aiChangeFlags;
}
}   // namespace ns_TESActorBaseData_AddChangeFlags

// @f4 0x140149ce0  shared/formcomponents/TESActorBaseData.cpp:2827
namespace ns_TESActorBaseData_RemoveChangeFlags {
// The object this accessor works on; the flags it clears live in the 32-bit word at 0x1c.
struct TESActorBaseData {
    uint64_t unk00;   // 0x00
    uint64_t unk08;   // 0x08
    uint64_t unk10;   // 0x10
    uint32_t unk18;   // 0x18
    uint32_t iChangeFlags;   // 0x1c
    void RemoveChangeFlags(int mask);
};

// Clears the given flag bits.
void TESActorBaseData::RemoveChangeFlags(int aiChangeFlags)
{
    iChangeFlags &= ~aiChangeFlags;
}
}   // namespace ns_TESActorBaseData_RemoveChangeFlags

// @f4 0x140149cf0  shared/formcomponents/TESActorBaseData.cpp:2835
namespace ns_TESActorBaseData_SaveGame {

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    void SaveDataEndian(const void* data, unsigned int size, unsigned int elementSize, unsigned int flags);
    void SaveVariableSizedValue(unsigned int value);
    void SaveFormID(const TESForm* form, unsigned int flags);

    void SaveByte(unsigned char value)
    {
        const unsigned int end = position + 1;
        if (end > capacity)
            ExpandBuffer(end);
        buffer[position] = value;
        position = end;
    }

protected:
    void ExpandBuffer(unsigned int capacity);

private:
    unsigned char* buffer;
    unsigned int capacity;
    unsigned int position;
};

#pragma pack(push, 1)
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
    unsigned char header[3];
    unsigned int changeFlags;

public:
    enum ChangeFlag { kActorBaseData = 1, kFactions = 6 };
    bool HasChange(ChangeFlag change) const { return (changeFlags >> change & 1) != 0; }
};
#pragma pack(pop)


struct FACTION_RANK {
    TESForm* faction;
    signed char rank;
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

class TESActorBaseData {
public:
    virtual ~TESActorBaseData();
    void SaveGame(BGSSaveFormBuffer* saveBuffer);

private:
    ACTOR_BASE_DATA actorData;
    unsigned char beforeFactions[0x50 - 8 - sizeof(ACTOR_BASE_DATA)];
    BSTArray<FACTION_RANK> factions;
};

// src: PC_PDB_2019 0x140149cf0
void TESActorBaseData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    if (apSaveGameBuffer->HasChange(BGSSaveFormBuffer::kActorBaseData))
        apSaveGameBuffer->SaveDataEndian(&actorData, sizeof(actorData), 1, 0);

    if (apSaveGameBuffer->HasChange(BGSSaveFormBuffer::kFactions)) {
        const unsigned int count = &factions ? factions.size : 0;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        for (unsigned int index = 0; index < count; ++index) {
            const FACTION_RANK& rank = factions[index];
            apSaveGameBuffer->SaveFormID(rank.faction, 0);
            apSaveGameBuffer->SaveByte(static_cast<unsigned char>(rank.rank));
        }
    }
}
}   // namespace ns_TESActorBaseData_SaveGame

// @f4 0x14014a0d0  shared/formcomponents/TESActorBaseData.cpp:2903
namespace ns_TESActorBaseData_SetPCFactionFlags {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (TESFaction: its flags at 0x58)
class TESFaction
{
public:
    bool IsFlag2Set() const { return ((uiFlags >> 2) & 1) != 0; }

    char cTESFaction[0x58];
    unsigned int uiFlags;
};

// src: PC_PDB_2019 (FACTION_RANK, 16 bytes)
struct FACTION_RANK
{
    TESFaction* pFaction;
    signed char cRank;
};

enum PC_FACTION_FLAG
{
};

// src: PC_PDB_2019 (TESActorBaseData, 104 bytes: FactionsA at 0x50)
class TESActorBaseData
{
public:
    void SetPCFactionFlags(PC_FACTION_FLAG aeflag);

    void* pVTable;
    char cData[0x48];
    BSTArray<FACTION_RANK> FactionsA;
};

// src: PC_PDB_2019 (TESActorBase: its TESActorBaseData at 0x68)
class TESActorBase
{
public:
    char cTESActorBase[0x68];
    TESActorBaseData kActorBaseData;
};

// src: PC_PDB_2019 (Actor::GetActorBase)
class Actor
{
public:
    TESActorBase* GetActorBase() const;
};

extern Actor* pPlayer_2;   // the player

// The faction flag setters of TESActorBaseData.cpp, by PC_FACTION_FLAG.
void SetFactionPCMurder(TESFaction* apFaction);
void SetFactionPCAttack(TESFaction* apFaction);
void SetFactionPCAnEnemy(TESFaction* apFaction);

// The rank the actor base data has in the faction: -1 when it is listed with no rank, -2 when it is not listed (a faction
// with flag 2 never counts).
inline signed char GetFactionRank(const TESActorBaseData& arData, const TESFaction* apFaction)
{
    for (BSTArray<FACTION_RANK>::const_iterator it = arData.FactionsA.begin(), itEnd = arData.FactionsA.end(); it != itEnd; ++it)
    {
        if (apFaction == it->pFaction && !it->pFaction->IsFlag2Set())
            return it->cRank;
    }
    return -2;
}

// Sets a faction flag on each faction of the actor base, except those the player is listed in with no rank.
// src: PC_PDB_2019 0x14014a0d0
void TESActorBaseData::SetPCFactionFlags(PC_FACTION_FLAG aeflag)
{
    void (*pSetFlag)(TESFaction*) = 0;
    switch (aeflag)
    {
    case PC_FACTIONFLAG_MURDER:
        pSetFlag = &SetFactionPCMurder;
        break;
    case PC_FACTIONFLAG_ATTACK:
        pSetFlag = &SetFactionPCAttack;
        break;
    case PC_FACTIONFLAG_PLAYER_IS_ENEMY:
        pSetFlag = &SetFactionPCAnEnemy;
        break;
    }
    if (pSetFlag)
    {
        for (BSTArray<FACTION_RANK>::const_iterator it = FactionsA.begin(), itEnd = FactionsA.end(); it != itEnd; ++it)
        {
            TESFaction* pFaction = it->pFaction;
            if (pFaction && GetFactionRank(pPlayer_2->GetActorBase()->kActorBaseData, pFaction) != -1)
                pSetFlag(it->pFaction);
        }
    }
}
}   // namespace ns_TESActorBaseData_SetPCFactionFlags

// @f4 0x14014a1e0  shared/formcomponents/TESActorBaseData.cpp:2934
namespace ns_TESActorBaseData_IsInFaction {
struct Entry {
    uint64_t key;
    int8_t value;
    char pad[7];
};

struct TESActorBaseData {
    char pad[0x50];
    Entry* FactionsA_pBuffer;
    uint32_t FactionsA_iAllocSize;
    uint32_t pad2;
    uint32_t FactionsA_iSize;
    bool IsInFaction(uint64_t key);
};

bool TESActorBaseData::IsInFaction(uint64_t apFaction)
{
    Entry* last = 0;
    Entry* it = last;
    uint32_t n = FactionsA_iSize;
    if (n != 0) {
        it = FactionsA_pBuffer;
        last = it + n;
    }
    bool found = false;
    for (; it != last; ++it) {
        if (apFaction == it->key) {
            found = it->value > -1;
            break;
        }
    }
    return found;
}
}   // namespace ns_TESActorBaseData_IsInFaction

// @f4 0x14014a230  shared/formcomponents/TESActorBaseData.cpp:172
// The thread-local state word at .tls offset 0x9c0.  src: data in the executable
extern "C" { extern __declspec(thread) uint32_t etMemContextS; }

// The saved thread-local state.  src: reasoned name
struct TlsState {
    uint32_t m_uSaved;   // +0x00
};

// The object whose field is cleared.  src: reasoned name
struct GuardObject {
    uint8_t m_pad00[0x50];
    void* m_pField50;      // +0x50
    uint8_t m_pad58[8];
    uint32_t m_uField60;   // +0x60
};

// Guards the thread-local state while clearing the field.  src: reasoned name
void TESActorBaseData_ClearFactions(GuardObject* self)
{
    TlsState state;
    state.m_uSaved = etMemContextS;
    etMemContextS = 0x62;

    if (self->m_pField50)
        self->m_uField60 = 0;

    etMemContextS = state.m_uSaved;
}

// @f4 0x14014a270  shared/formcomponents/TESActorBaseData.cpp:179
namespace ns_TESActorBaseData_CopyFactions {
extern __declspec(thread) int32_t etMemContextS;


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear() {
        if (data) {
            size = 0;
        }
    }

    template <class U, class V>
    bool CopyTo(BSTArray<U, V>& dest) const;
};

struct ACTOR_BASE_DATA {
    uint32_t flags;
    uint16_t magickaOffset;
    uint16_t staminaOffset;
    uint16_t level;
    uint16_t calcMinLevel;
    uint16_t calcMaxLevel;
    uint16_t speedMult;
    uint16_t baseDisposition;
    uint16_t templateFlags;
};


class TESLevItem;
class BGSVoiceType;
class TESGlobal;

class TESActorBaseData : public BaseFormComponent {
public:
    ACTOR_BASE_DATA actorData;
    int32_t iChangeFlags;
    TESLevItem* pDeathItem;
    BGSVoiceType* pVoiceType;
    TESForm* pBaseTemplateForm;
    TESForm** ppTemplateFormA;
    TESGlobal* pLegendChance;
    TESForm* pLegendTemplate;
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionsA;

protected:
    void CopyFactions(TESActorBaseData const& arCopyFrom);
};

struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context) {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() {
        etMemContextS = previous;
    }
};

// src: PC_PDB_2019 0x14014a270
void TESActorBaseData::CopyFactions(TESActorBaseData const& arCopyFrom) {
    AllocationContextScope scope;
    scope.Enter(0x62);

    BSTArray<FACTION_RANK, BSTArrayHeapAllocator>* factions = &FactionsA;
    factions->Clear();

    etMemContextS = 0x62;
    arCopyFrom.FactionsA.CopyTo<FACTION_RANK, BSTArrayHeapAllocator>(*factions);
    scope.Leave();
}
}   // namespace ns_TESActorBaseData_CopyFactions

// @f4 0x14014a320  shared/formcomponents/TESActorBaseData.cpp:615
namespace ns_TESActorBaseData_lambda_8357fd8f_operator_call {
struct FormMap;

struct FormEntry
{
    FormEntry* next;
    TESForm* key;
    bool value;
};

struct FormMapDispatch
{
    void* destroy;
    uint32_t (*BucketFor)(FormMap* map, TESForm* form);
    bool (*KeysEqual)(FormMap* map, TESForm* left, TESForm* right);
};

struct FormMap
{
    const FormMapDispatch* dispatch;
    uint32_t bucketCount;
    FormEntry** buckets;

    bool HasTrueValue(TESForm* form)
    {
        uint32_t index = dispatch->BucketFor(this, form);
        FormEntry* entry = buckets[index];
        while (entry)
        {
            if (dispatch->KeysEqual(this, form, entry->key))
                return entry->value;
            entry = entry->next;
        }
        return false;
    }
};

struct FormQuery
{
    bool* result;
};

extern FormMap checkedmap;
bool TESActorBaseData_HasCircularTemplateHierarchy(TESForm* form);

void TESActorBaseData_lambda_8357fd8f_operator_call(FormQuery* query, TESForm* apTemplate)
{
    if (checkedmap.HasTrueValue(apTemplate))
        *query->result = true;
    else
        *query->result = TESActorBaseData_HasCircularTemplateHierarchy(apTemplate);
}
}   // namespace ns_TESActorBaseData_lambda_8357fd8f_operator_call

// @f4 0x14014a3f0  shared/formcomponents/TESActorBaseData.cpp:657
namespace ns_TESActorBaseData_lambda_94e5e77e_operator_call {
uint64_t TESActorBaseData_IsActorBaseInTemplateHierarchy(uint64_t);

void TESActorBaseData_lambda_94e5e77e_operator_call(uint64_t self, uint64_t apTemplate)
{
    if (!(apTemplate == 0)) {
        const uint64_t value101 = *reinterpret_cast<const uint64_t*>(self);
        const uint64_t value161 = *reinterpret_cast<const uint64_t*>(value101);
        if (!(apTemplate != value161)) {
            const uint64_t value241 = *reinterpret_cast<const uint64_t*>(self + 0x8);
            *reinterpret_cast<uint8_t*>(value241) = 1;
        } else {
            const uint8_t value371 = *reinterpret_cast<const uint8_t*>(apTemplate + 0x1a);
            if (!(value371 != 0x2d)) {
                const uint64_t callResult431 = TESActorBaseData_IsActorBaseInTemplateHierarchy(value161);
                const uint64_t value481 = *reinterpret_cast<const uint64_t*>(self + 0x8);
                *reinterpret_cast<uint8_t*>(value481) = static_cast<uint8_t>(callResult431);
            }
        }
    }
}
}   // namespace ns_TESActorBaseData_lambda_94e5e77e_operator_call

// @f4 0x14014a4c0  shared/formcomponents/TESActorBaseData.cpp:2889
namespace ns_SetFactionPCAttack {
void TESFaction_SetFlag(void*, unsigned, bool);

void SetFactionPCAttack(void* apfac)
{
    TESFaction_SetFlag(apfac, 0x10, true);
}
}   // namespace ns_SetFactionPCAttack

// @f4 0x14014a4e0  shared/formcomponents/TESActorBaseData.cpp:2893
namespace ns_SetFactionPCMurder {
void TESFaction_SetFlag(void*, unsigned, bool);

void SetFactionPCMurder(void* apfac)
{
    TESFaction_SetFlag(apfac, 0x20, true);
}
}   // namespace ns_SetFactionPCMurder

// @f4 0x14014a500  shared/formcomponents/TESActorBaseData.cpp:2897
namespace ns_SetFactionPCAnEnemy {

void SetFactionPCAnEnemy(TESFaction* apfac)
{
    apfac->SetPCAnEnemy(true, true);
}
}   // namespace ns_SetFactionPCAnEnemy

// @f4 0x14014a530  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESActorBaseData_lambda_169b9149_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESActorBaseData_lambda_169b9149_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESActorBaseData_lambda_169b9149_operator_call

// @f4 0x14014a5b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESActorBaseData_lambda_479fe448_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESActorBaseData_lambda_479fe448_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESActorBaseData_lambda_479fe448_operator_call

// @f4 0x14014a640  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESActorBaseData_lambda_91d0013b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESActorBaseData_lambda_91d0013b_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESActorBaseData_lambda_91d0013b_operator_call

// @f4 0x14014a690  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESActorBaseData_lambda_91d0013b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESActorBaseData_lambda_91d0013b_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESActorBaseData_lambda_91d0013b_helper_func_cdecl

// @f4 0x14014a710  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESActorBaseData_lambda_ac45c175_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool TESActorBaseData_lambda_ac45c175_operator_call(void* context, void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESActorBaseData_lambda_ac45c175_operator_call

// @f4 0x14014a730  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESActorBaseData_lambda_ac45c175_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESActorBaseData_lambda_ac45c175_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESActorBaseData_lambda_ac45c175_helper_func_cdecl

// @f4 0x14014a780  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESLevCharacter_TESActorBaseData: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESLevCharacter_TESActorBaseData(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x14014a7a0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_TESLevCharacter_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_TESLevCharacter_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_TESLevCharacter_BSIntToType

// @f4 0x14014a960  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_FACTION_RANK {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// One 16-byte item of the array.
struct Unknown_Item {
    uint64_t unk00;
    uint64_t unk08;
};

// A BSTArray of 16-byte items on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown_Item T;

    Unknown_Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown_Iterator<const T>(first);
    }
    Unknown_Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown_Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        return BSTArrayBase_SetAllocSize(this, functor, capacity, count, sizeof(T));
    }

    void BSTArray_FACTION_RANK_BSTArrayHeapAllocator_SetSize(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool BSTArray_CopyTo_FACTION_RANK(const Unknown_Array* source, Unknown_Array* arDestArray)
{
    bool result = true;
    if (arDestArray->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            arDestArray->Data()[i++] = item;
        }
        arDestArray->BSTArray_FACTION_RANK_BSTArrayHeapAllocator_SetSize(source->size);
    } else if (arDestArray->capacity >= source->size || arDestArray->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = arDestArray->size;
        for (auto& item : *source) {
            if (i < count) {
                arDestArray->Data()[i] = item;
                ++i;
            } else {
                arDestArray->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace ns_BSTArray_CopyTo_FACTION_RANK

// @f4 0x14014ab00  bscore/bstarrayalg.h:197
uint32_t Find_TESFaction(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 0x408);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}

// @f4 0x14014ab60  bscore/bstarrayalg.h:220
namespace ns_Find_TESFaction_BSTSmallArrayHeapAllocator_1024_TESFaction {
struct TESFaction;  // src: PDB 1.10.155

// BSTArray<TESFaction*, BSTSmallArrayHeapAllocator<1024>> // src: PDB 1.10.155
struct BSTArray_TESFaction_1024 {
    union {
        struct {
            uint32_t uiAllocSize : 31;
            uint32_t uiUsingInternalBuffer : 1;
            union {
                unsigned char InternalA[8];
                void* pExternal;
            } Buffer;
        } Core;
        unsigned char BufferSpaceExtension[1032];
    } ExtendedBuffer;
    uint32_t size;
};

// Find<TESFaction*, BSTSmallArrayHeapAllocator<1024>, TESFaction*>  // src: PDB 1.10.155
int Find_TESFaction_BSTSmallArrayHeapAllocator_1024_TESFaction(const BSTArray_TESFaction_1024* arArray, TESFaction* const* arValue)
{
    uint32_t iSize = arArray->size;
    int result = -1;
    uint32_t i = 0;

    if (iSize == 0)
        goto done;
    void** pBuffer;
scan:
    if (result != -1)
        goto done;
    if (arArray->ExtendedBuffer.Core.uiUsingInternalBuffer)
        pBuffer = (void**)arArray->ExtendedBuffer.Core.Buffer.InternalA;
    else
        pBuffer = (void**)arArray->ExtendedBuffer.Core.Buffer.pExternal;
    if (pBuffer[i] == (void*)*arValue)
        result = (int)i;
    ++i;
    if (i < iSize)
        goto scan;
done:
    return result;
}
}   // namespace ns_Find_TESFaction_BSTSmallArrayHeapAllocator_1024_TESFaction

// @f4 0x14014abc0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    Node* found = 0;
    if (apTable) {
        Node* nd = &apTable[(capacity - 1) & auiHashValue];
        if (nd && nd->next) {
            do {
                if (nd->key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData

// @f4 0x14014ac40  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESGlobal_DEFINED")
namespace ns_TESForm_InitItemTT_TESGlobal_TESForm_DefaultFormIDResolver_TESGlobal {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESGlobal_DEFINED
#define F4_FORM_REFERENCE_TESGlobal_DEFINED
class TESGlobal : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_TESGlobal_TESForm_DefaultFormIDResolver_TESGlobal(FormReference<TESGlobal>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<TESGlobal*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_TESGlobal_TESForm_DefaultFormIDResolver_TESGlobal
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESGlobal_DEFINED")

// @f4 0x14014acc0  bscore/bstarrayalg.h:305
bool IsInArray_TESFaction(uint8_t* arr, const uint64_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 0x408);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}

// @f4 0x14014ad30  bscore/bstarrayalg.h:310
bool IsInArray_TESFaction_BSTSmallArrayHeapAllocator_1024_TESFaction(uint8_t* arr, const uint64_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 1032);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}

// @f4 0x14014ada0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESLevCharacter {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable_TESLevCharacter(Map* m, DestroyFn aFunctor, bool abFreeMemory) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                aFunctor(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESLevCharacter

// @f4 0x14014ae40  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_TESLevCharacter(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESLevCharacter(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData

// @f4 0x14014afb0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData {
void BSTScatterTableBase_Rehash_TESLevCharacter(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TESLevCharacter(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData

// @f4 0x14014b040  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_CALCED_OBJECT_ctor_uint {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_CALCED_OBJECT_ctor_uint(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 88);
    return storage;
}
}   // namespace ns_BSScrapArray_CALCED_OBJECT_ctor_uint
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14014b0b0  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_ctor_uint {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_ctor_uint(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 88);
    return storage;
}
}   // namespace ns_BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_ctor_uint
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14014b140  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_TESLevCharacter_TESForm_ctor {
void BSTScatterTableBase_ctor_TESLevCharacter(void* apThis);

void* BSTDefaultScrapScatterTable_TESLevCharacter_TESForm_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_TESLevCharacter(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_TESLevCharacter_TESForm_ctor

// @f4 0x14014b160  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_TESLevCharacter {
void BSTScatterTableBase_ctor_TESLevCharacter(void*);

void* BSTHashMapBase_ctor_TESLevCharacter(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_TESLevCharacter(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_TESLevCharacter

// @f4 0x14014b180  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_TESLevCharacter {
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_TESLevCharacter;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[2];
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

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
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
      sentinel(&BSTScatterTableKernel_deadbeef_TESLevCharacter),
      lastFreeIndex(capacity)
{
    storage.entries = auiSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (auiSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_TESLevCharacter

// @f4 0x14014b310  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_TESLevCharacter {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_TESLevCharacter(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_TESLevCharacter

// @f4 0x14014b350  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_TESLevCharacter_TESForm_ctor {
void BSTScatterTableBase_ctor_TESLevCharacter(void*);

void* BSTScrapHashMap_TESLevCharacter_TESForm_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_TESLevCharacter(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_TESLevCharacter_TESForm_ctor

// @f4 0x14014b370  gamebryo/corelibs/nimain/nitmap.h:66
namespace ns_NiTMap_TESForm_bool_ctor {
class TESForm;
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* NiMalloc_uint64(unsigned int size);
void* memset_2(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(NiMalloc_uint64(hashSize * 8));
        memset_2(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }
    virtual ~NiTMapBase();

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<K, V> >, K, V>
{
public:
    NiTMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTMap@PEAVTESForm@@_N@@6B@)
template <>
NiTMap<TESForm*, bool>::NiTMap(unsigned int hashSize) : NiTMapBase<DFALL<NiTMapItem<TESForm*, bool> >, TESForm*, bool>(hashSize)
{
}
}   // namespace ns_NiTMap_TESForm_bool_ctor

// @f4 0x14014b3d0  gamebryo/corelibs/nimain/nitmapbase.inl:21
namespace ns_NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_ctor {
extern "C" void *NiMalloc_uint64(unsigned int bytes);
extern "C" char NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_vftable;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_ctor(unsigned int buckets_);
};

MapStub *MapStub::NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_ctor(unsigned int uiHashSize)
{
    this->bucketCount = uiHashSize;
    this->vtable = &NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_vftable;
    this->size = 0;

    void *table = NiMalloc_uint64(uiHashSize * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace ns_NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_ctor

// @f4 0x14014b430  bscore/BSTArray.inl:155
namespace ns_BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_dtor {
// Heap storage of an array: the element buffer and its capacity.
struct ArrayStorage
{
    void* reserved00;
    void* data;
    uint32_t capacity;
    uint32_t reserved14;

    void BSScrapArrayAllocator_Deallocate();
};

// Element count of an array.
struct ArrayCount
{
    uint32_t size;
    uint32_t reserved04;

    void BSTArrayBase_dtor();
};

// Array owned by each element; released when the element is destroyed.
struct OwnedArray
{
    ArrayStorage storage;
    ArrayCount count;

    void Release()
    {
        if (storage.data)
        {
            storage.BSScrapArrayAllocator_Deallocate();
            count.size = 0;
        }
        count.BSTArrayBase_dtor();
    }
};

// Named part of an element, released through its own routine.
struct ElementName
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;

    void ContainerItemExtra_dtor();
};

struct ArrayElement
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    ElementName name;
    OwnedArray children;

    void Release()
    {
        children.Release();
        name.ContainerItemExtra_dtor();
    }
};

struct ElementArray
{
    ArrayStorage storage;
    ArrayCount count;

    void BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_dtor();
};

void ElementArray::BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_dtor()
{
    ArrayElement* element = static_cast<ArrayElement*>(storage.data);
    if (element)
    {
        const uint32_t size = count.size;
        if (size)
        {
            size_t remaining = size;
            do
            {
                element->Release();
                ++element;
            } while (--remaining);
        }
        storage.BSScrapArrayAllocator_Deallocate();
        count.size = 0;
    }
    count.BSTArrayBase_dtor();
}
}   // namespace ns_BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_dtor

// @f4 0x14014b4f0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESLevCharacter {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESLevCharacter(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor_TESLevCharacter(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_TESLevCharacter(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESLevCharacter

// @f4 0x14014b5e0  gamebryo/corelibs/nimain/nitmap.inl:17
namespace ns_NiTMap_TESForm_bool_dtor {
// NiTMap<TESForm*, bool> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_TESForm_bool {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const NiTMap_TESForm_bool_vftable[];
extern const void* const NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_vftable[];
// RemoveAll of this map type
void NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_RemoveAll(NiTMap_TESForm_bool* map);
// NiFree
void NiFree_NiMemoryDefines(void* memory);

// src: RTTI: destructor of NiTMap<TESForm*, bool> (NiTMapBase destructor inlined)
void DestroyNiTMap_TESForm_bool(NiTMap_TESForm_bool* map)
{
    map->vtable = NiTMap_TESForm_bool_vftable;
    NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_RemoveAll(map);
    map->vtable = NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_vftable;
    NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_RemoveAll(map);
    NiFree_NiMemoryDefines(map->m_ppkHashTable);
}
}   // namespace ns_NiTMap_TESForm_bool_dtor

// @f4 0x14014b620  gamebryo/corelibs/nimain/nitmapbase.inl:34
namespace ns_NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_dtor {
uint64_t NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_RemoveAll();
uint64_t NiFree_NiMemoryDefines(uint64_t);

extern unsigned char NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_vftable[];

uint64_t NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_vftable);
    NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_RemoveAll();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    return NiFree_NiMemoryDefines(value3);
}
}   // namespace ns_NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_dtor

// @f4 0x14014b650
namespace ns_CALCED_OBJECT_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);

struct ScrapAllocator {
    void BSScrapArrayAllocator_Deallocate();

    void* allocator;
    void* data;
    uint32_t capacity;
};

template <class T>
struct ScrapArray : ScrapAllocator, BSTArrayBase {
    __forceinline void Destroy() {
        if (data) {
            BSScrapArrayAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

struct ContainerItemExtra {
    void ContainerItemExtra_dtor();
    uint8_t unk00[0x20];
};

struct CALCED_OBJECT {
    void CALCED_OBJECT_dtor();

    uint8_t unk00[0x18];
    ContainerItemExtra member;
    ScrapArray<void*> items;
};

// Destroys the scrap array and the member at +0x18.
void CALCED_OBJECT::CALCED_OBJECT_dtor() {
    items.Destroy();
    member.ContainerItemExtra_dtor();
}
}   // namespace ns_CALCED_OBJECT_dtor

// @f4 0x14014b6e0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_TESGlobal_operator_call {
class TESGlobal : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and TESGlobal; looks up a form and checks the requested type.
TESGlobal* LookupGlobalForm(void* context, const uint32_t* auiID)
{
    (void)context;
    return dynamic_cast<TESGlobal*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESGlobal_operator_call

// @f4 0x14014b710
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_1024 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTArrayBase_IAllocatorFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_1024(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTArrayBase_IAllocatorFunctor_vftable;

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
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_1024

// @f4 0x14014b760
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESLevCharacter {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<TESLevCharacter*, TESForm*>: one slot of the hash table.
struct TESLevCharacterTESFormEntry {
    void* key;
    void* value;
    TESLevCharacterTESFormEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    TESLevCharacterTESFormEntry* BSTScatterTableEntry_scalar_deleting_dtor_TESLevCharacter(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
TESLevCharacterTESFormEntry* TESLevCharacterTESFormEntry::BSTScatterTableEntry_scalar_deleting_dtor_TESLevCharacter(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESLevCharacter

// @f4 0x14014b7b0
namespace ns_NiTMap_TESForm_bool_scalar_deleting_dtor {
void NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_RemoveAll(void* map);
void NiFree_NiMemoryDefines(void* storage);
extern const void* const NiTMap_TESForm_bool_vftable[];
extern const void* const NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapTESFormBool; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapTESFormBool(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTMap_TESForm_bool_vftable;
    NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_RemoveAll(object);
    *static_cast<const void* const**>(object) = NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_vftable;
    NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_RemoveAll(object);
    NiFree_NiMemoryDefines(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiTMap_TESForm_bool_scalar_deleting_dtor

// @f4 0x14014b830
namespace ns_NiTMapBase_scalar_deleting_dtor_TESForm {
struct MemoryManager;
struct FormMapEntry;

struct FormMap
{
    const void* const* vtable;
    uint32_t bucketCount;
    FormMapEntry** buckets;
    uint32_t entryCount;
};

extern const void* const NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_RemoveAll(FormMap* map);
void NiFree_NiMemoryDefines(void* memory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeMap(FormMap* map)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, map, false);
}

FormMap* NiTMapBase_scalar_deleting_dtor_TESForm(FormMap* map, uint32_t deletionFlags)
{
    map->vtable = NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_vftable;
    NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_RemoveAll(map);
    NiFree_NiMemoryDefines(map->buckets);
    if (deletionFlags & 1)
        FreeMap(map);
    return map;
}
}   // namespace ns_NiTMapBase_scalar_deleting_dtor_TESForm

// @f4 0x14014b930
namespace ns_TESActorBaseData_scalar_deleting_dtor {
extern const unsigned char BaseFormComponent_vftable[];
extern const unsigned char TESActorBaseData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void TESActorBaseData_ClearDataComponent(void* component);
void MemoryManager_Deallocate(void* manager, void* memory, bool noFree);
void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PDB 1.10.155
struct TESActorBaseData {
    void* vftable;
    unsigned char unk_08[0x48];
    BSTArrayHeapAllocator FactionsA;
    BSTArrayBase FactionsABase;
};

// TESActorBaseData::`scalar deleting destructor'  src: PDB 1.10.155
TESActorBaseData* TESActorBaseData_scalar_deleting_dtor(TESActorBaseData* self, int flag) {
    self->vftable = (void*)TESActorBaseData_vftable;
    TESActorBaseData_ClearDataComponent(self);
    if (self->FactionsA.data != nullptr) {
        self->FactionsA.Deallocate();
        self->FactionsABase.size = 0;
    }
    BSTArrayBase_dtor(&self->FactionsABase);
    BSTArrayHeapAllocator_dtor(&self->FactionsA);
    self->vftable = (void*)BaseFormComponent_vftable;
    if ((flag & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_TESActorBaseData_scalar_deleting_dtor

// @f4 0x14014b9d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_Add {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<1024> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to 128 pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0x408
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_Add(SmallPointerArray* array, void* const& aValue)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_Add

// @f4 0x14014ba50  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_AddUninitialized {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x400>, public BSTArrayBase {
public:
    uint32_t BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x400> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_AddUninitialized

// @f4 0x14014ba90  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1024_Allocate {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1024_Allocate(Obj* self, int auiSize, int auiElemSize) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, auiSize, auiElemSize, 1024); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1024_Allocate

// @f4 0x14014baa0  bscore/bstscraphashmap.h:38
extern "C" {
    void ScrapHeap_Allocate(void* rcx, uint64_t rdx, uint32_t r8);
}

struct TargetObject {
    void* ptr;
};

void BSTScatterTableScrapAllocator_Allocate(TargetObject* rcx, uint32_t edx) {
    void* rcx_val = rcx->ptr;
    uint64_t rdx = (uint64_t)edx;
    rdx = (rdx + rdx * 2) << 3;
    uint32_t r8 = 0x10;

    ScrapHeap_Allocate(rcx_val, rdx, r8);
}

// @f4 0x14014bac0  bscore/BSTSmallArray.inl:36
namespace ns_BSTSmallArrayHeapAllocator_1024_Allocate {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_1024_Allocate(void* apArg1, void* auiMinNewSize, void* auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, auiMinNewSize, auiElemSize, 0x400);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_1024_Allocate

// @f4 0x14014bad0  gamebryo/corelibs/nimain/nitdefaultallocator.h:30
namespace ns_DFALL_NiTMapItem_TESForm_bool_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* DFALL_NiTMapItem_TESForm_bool_Allocate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 24, 0, false);
}
}   // namespace ns_DFALL_NiTMapItem_TESForm_bool_Allocate

// @f4 0x14014bb10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_Clear {
// Heap storage of an array: the element buffer and its capacity.
struct ArrayStorage
{
    void* reserved00;
    void* data;
    uint32_t capacity;
    uint32_t reserved14;

    void BSScrapArrayAllocator_Deallocate();
};

// Element count of an array.
struct ArrayCount
{
    uint32_t size;
    uint32_t reserved04;

    void BSTArrayBase_dtor();
};

// Array owned by each element; released when the element is destroyed.
struct OwnedArray
{
    ArrayStorage storage;
    ArrayCount count;

    void Release()
    {
        if (storage.data)
        {
            storage.BSScrapArrayAllocator_Deallocate();
            count.size = 0;
        }
        count.BSTArrayBase_dtor();
    }
};

// Named part of an element, released through its own routine.
struct ElementName
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;

    void ContainerItemExtra_dtor();
};

struct ArrayElement
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    ElementName name;
    OwnedArray children;

    void Release()
    {
        children.Release();
        name.ContainerItemExtra_dtor();
    }
};

struct ElementArray
{
    ArrayStorage storage;
    ArrayCount count;

    void BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_Clear(bool freeStorage);
};

// Releases every element and empties the array; freeStorage also returns the element buffer.
void ElementArray::BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    ArrayElement* elements = static_cast<ArrayElement*>(storage.data);
    if (elements)
    {
        uint32_t size = count.size;
        for (uint32_t index = 0; index < size; ++index)
        {
            elements[index].Release();
        }
        if (abFreeMemory)
        {
            storage.BSScrapArrayAllocator_Deallocate();
        }
        count.size = 0;
    }
}
}   // namespace ns_BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_Clear

// @f4 0x14014bba0  gamebryo/corelibs/nimain/nitmapbase.inl:197
// Does nothing (an empty override or callback).
void NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_ClearValue()
{
}

// @f4 0x14014bbb0  bscore/BSTScatterTable.h:209
void BSTScatterTableKernel_ConstructEntry_TESLevCharacter(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        void* ptr = *(void**)apArg3;
        *(void**)apArg1 = ptr;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}

// @f4 0x14014bbd0  shared/formcomponents/TESActorBaseData.h:184
// Does nothing (an empty override or callback).
void TESActorBaseData_CopyFromTemplateForms()
{
}

// @f4 0x14014bbe0  bscore/BSTArray.h:847
struct Self {
    long long unk00;
    void* ptr;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* p);

// src: reasoned — tail-call BSTSmallArrayHeapAllocatorCore_Deallocate with the pointer field at offset 8
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1024_Deallocate(Self* self)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(self->ptr);
}

// @f4 0x14014bbf0  bscore/bstscraphashmap.h:43
namespace ns_BSTScatterTableScrapAllocator_Deallocate_TESLevCharacter {
void ScrapHeap_Deallocate(void*);

void BSTScatterTableScrapAllocator_Deallocate_TESLevCharacter(void* apArg1)
{
    ScrapHeap_Deallocate(*(void**)apArg1);
}
}   // namespace ns_BSTScatterTableScrapAllocator_Deallocate_TESLevCharacter

// @f4 0x14014bc10  gamebryo/corelibs/nimain/nitdefaultallocator.h:34
namespace ns_DFALL_NiTMapItem_TESForm_bool_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void DFALL_NiTMapItem_TESForm_bool_Deallocate(void*, void* p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
}
}   // namespace ns_DFALL_NiTMapItem_TESForm_bool_Deallocate

// @f4 0x14014bc50  gamebryo/corelibs/nimain/nitmap.inl:33
namespace ns_NiTMap_TESForm_bool_DeleteItem {

template<class Key, class Value>
struct NiTMapItem {
    NiTMapItem* next;
    Key key;
    Value value;
};

template<class Key, class Value> class NiTMap;

template<>
class NiTMap<TESForm*, bool> {
public:
    void DeleteItem(NiTMapItem<TESForm*, bool>* item);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initializationState);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

// RTTI: NiTMap<TESForm*, bool>, slot 6 (free_value).
void NiTMap<TESForm*, bool>::DeleteItem(NiTMapItem<TESForm*, bool>* pkItem)
{
    pkItem->value = false;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkItem, false);
}
}   // namespace ns_NiTMap_TESForm_bool_DeleteItem

// @f4 0x14014bcb0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_DestructItems {
class ScrapHeap;

extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
private:
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

class TESBoundObject;
class TESGlobal;
class BGSKeyword;
class ContainerItemExtra;
extern void ContainerItemExtra_dtor(ContainerItemExtra*) throw();

class ContainerItemExtra {
public:
    ~ContainerItemExtra() { ContainerItemExtra_dtor(this); }
    TESForm* ownerForm;
    union {
        TESGlobal* ownerGlobal;
        int ownerRank;
    } conditional;
    float healthMult;
};

template<class T, class U> struct BSTTuple {
    T first;
    U second;
};

struct INSTANCE_FILTER {
    unsigned levelOverride;
    unsigned char tierStartLevel;
    unsigned char altLevelsPerTier;
    bool epic;
    BSTArray<BSTTuple<BGSKeyword*, unsigned>, BSScrapArrayAllocator> keywordChances;
};

struct CALCED_OBJECT {
    TESBoundObject* object;
    const char* overrideName;
    int count;
    ContainerItemExtra itemExtra;
    INSTANCE_FILTER instanceFilter;
};

template<>
// src: PC_PDB_2019 0x14014bcb0
void BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    CALCED_OBJECT* next = static_cast<CALCED_OBJECT*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~CALCED_OBJECT();
}
}   // namespace ns_BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_DestructItems

// @f4 0x14014bd30  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData_2

// @f4 0x14014bd90  gamebryo/corelibs/nimain/nitmapbase.inl:148
namespace ns_NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_GetAt {
struct Cls {
    void** vtable;
    uint8_t unk08[8];
    void** buckets;
};

extern "C" bool NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_GetAt(Cls* self, void* key, uint8_t* val)
{
    uint32_t hash = reinterpret_cast<uint32_t(*)(Cls*)>(self->vtable[1])(self);
    void* node = self->buckets[hash];
    if (node != nullptr) {
        do {
            void* value = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 8);
            if (reinterpret_cast<bool(*)(Cls*, void*, void*)>(self->vtable[2])(self, key, value)) {
                *val = *(reinterpret_cast<uint8_t*>(node) + 0x10);
                return true;
            }
            node = *reinterpret_cast<void**>(node);
        } while (node != nullptr);
    }
    return false;
}
}   // namespace ns_NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_GetAt

// @f4 0x14014be10  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TESLevCharacter {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_TESLevCharacter(HashTable *table, const void **aKey, uint64_t *aValue)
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
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESLevCharacter

// @f4 0x14014bf00  shared/formcomponents/TESActorBaseData.h:305
// Reasoned: the top bit of the word at 0x08.
struct TESActorBaseData_GetInvulnerable_Object
{
    bool TESActorBaseData_GetInvulnerable() const;

    uint64_t unk00;
    int32_t  flags; // 0x08
};

bool TESActorBaseData_GetInvulnerable_Object::TESActorBaseData_GetInvulnerable() const
{
    return (flags & (int32_t)0x80000000) != 0;
}

// @f4 0x14014bf10  shared/formcomponents/TESActorBaseData.h:298
namespace ns_TESActorBaseData_GetIsGhost {
// Tells whether the actor base is a ghost: actor base flag bit 29.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 FormComponents.h.
struct ACTOR_BASE_DATA
{
    uint32_t actorBaseFlags;
};

// src: RTTI (TESActorBaseData); the target is its GetIsGhost (src: CommonLibF4 FormComponents.h, slot 08).
class TESActorBaseData
{
public:
    virtual ~TESActorBaseData();

    bool GetIsGhost() const;

    ACTOR_BASE_DATA actorData;
};

bool TESActorBaseData::GetIsGhost() const
{
    return ((actorData.actorBaseFlags >> 29) & 1) ? true : false;
}
}   // namespace ns_TESActorBaseData_GetIsGhost

// @f4 0x14014bf20  shared/formcomponents/TESActorBaseData.h:319
namespace ns_TESActorBaseData_GetLevelExact {
struct TESActorBaseData {
    uint64_t unk00;
    uint32_t actorData_iActorBaseFlags;
    uint16_t actorData_sXPValueOffset;
    uint16_t actorData_sLevel;
    unsigned int GetLevelExact();
};

unsigned int TESActorBaseData::GetLevelExact() {
    return actorData_sLevel;
}
}   // namespace ns_TESActorBaseData_GetLevelExact

// @f4 0x14014bf30  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESLevCharacter {
// BSTScatterTableEntry<TESLevCharacter*, TESForm*>: one slot of the hash table.
struct TESLevCharacterTESFormEntry {
    void* key;
    void* value;
    TESLevCharacterTESFormEntry* next;
};

// BSTScatterTableKernel for keys TESLevCharacter* and values TESForm*: the counts of a hash table.
struct TESLevCharacterTESFormEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESLevCharacterTESFormEntry* BSTScatterTableKernel_GetNewEntry_TESLevCharacter(TESLevCharacterTESFormEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESLevCharacterTESFormEntry* TESLevCharacterTESFormEntryKernel::BSTScatterTableKernel_GetNewEntry_TESLevCharacter(TESLevCharacterTESFormEntry* apTable)
{
    TESLevCharacterTESFormEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESLevCharacter

// @f4 0x14014bfc0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_TESLevCharacter_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_TESLevCharacter_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_TESLevCharacter_Hash

// @f4 0x14014c030  bscore/BSTArray.inl:1486
namespace ns_BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_InitialReserve {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 88);
}
}   // namespace ns_BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_InitialReserve

// @f4 0x14014c0a0  gamebryo/corelibs/nimain/nitmapbase.inl:181
namespace ns_NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_IsKeysEqual {
// The map's key type.  src: RTTI (NiTMapItem<TESForm*, bool>)
class TESForm;

// Stand-in for NiTMapBase<DFALL<NiTMapItem<TESForm*, bool>>, TESForm*, bool>,
// modelling only its key-equality virtual (vtable slot 2).  src: RTTI (class key)
class NiTMapBase_TESForm_bool {
public:
    // src: reasoned name (Gamebryo NiTMapBase key-equality virtual; RTTI owner)
    virtual bool CompareKeys(TESForm* lhs, TESForm* rhs);
};

// Reports whether two map keys are the same form.
bool NiTMapBase_TESForm_bool::CompareKeys(TESForm* key1, TESForm* key2) {
    return key1 == key2;
}
}   // namespace ns_NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_IsKeysEqual

// @f4 0x14014c0b0  gamebryo/corelibs/nimain/nitmapbase.inl:171
unsigned int NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_KeyToHashIndex(char* apThis, unsigned __int64 auiKey)
{
	return static_cast<unsigned int>(auiKey % *reinterpret_cast<unsigned int*>(apThis + 8));
}

// @f4 0x14014c0c0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_MoveItems {
extern "C" void BSTArrayBase_MoveItems(BSTArrayBase* self, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

struct Array {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    uint8_t unk10[0x3F8];
    BSTArrayBase base;
};

extern "C" void BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_MoveItems(Array* self, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    void* items;
    if ((self->flags & 0x80000000U) != 0) {
        items = &self->data;
    } else {
        items = self->data;
    }
    BSTArrayBase_MoveItems(&self->base, items, aiDestIndex, aiSrcIndex, aiCount, 8);
}
}   // namespace ns_BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_MoveItems

// @f4 0x14014c100  gamebryo/corelibs/nimain/nitmap.inl:26
namespace ns_NiTMap_TESForm_bool_NewItem {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

template <class Key, class Value>
class NiTMap;


// src: RTTI and modding community, map item allocation.
NiTMapItem<TESForm*, bool>* NiTMap_TESForm_bool_NewItem(NiTMap<TESForm*, bool>*)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return static_cast<NiTMapItem<TESForm*, bool>*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiTMapItem<TESForm*, bool>), 0, false));
}
}   // namespace ns_NiTMap_TESForm_bool_NewItem

// @f4 0x14014c140  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESLevCharacter {
void BSTScatterTableKernel_NoOpFunctor_TESLevCharacter()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESLevCharacter

// @f4 0x14014c150  bscore/BSTArray.inl:367
int BSTArray_FACTION_RANK_BSTArrayHeapAllocator_QAllocSize(int* record)
{
    return record[2];
}

// @f4 0x14014c160  bscore/BSTSmallArray.inl:28
unsigned BSTSmallArrayHeapAllocator_1024_QAllocSize(unsigned* value) {
    return *value & 0x7FFFFFFFu;
}

// @f4 0x14014c170  bscore/BSTSmallArray.inl:68
namespace ns_BSTSmallArrayHeapAllocator_1024_QBuffer_TESActorBaseData {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_1024_QBuffer_TESActorBaseData();
};

void* Cls::BSTSmallArrayHeapAllocator_1024_QBuffer_TESActorBaseData()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_1024_QBuffer_TESActorBaseData

// @f4 0x14014c190  bscore/BSTSmallArray.inl:77
namespace ns_BSTSmallArrayHeapAllocator_1024_QBuffer_TESActorBaseData_2 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_1024_QBuffer_TESActorBaseData_2();
};

void* Cls::BSTSmallArrayHeapAllocator_1024_QBuffer_TESActorBaseData_2()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_1024_QBuffer_TESActorBaseData_2

// @f4 0x14014c1b0  shared/formcomponents/TESActorBaseData.h:166
struct Record
{
    unsigned __int64 unk00;
    unsigned int flags;
};
unsigned char TESActorBaseData_QCalcForAllTemplates(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 9);
    return static_cast<unsigned char>(bits & 0x1ULL);
}

// @f4 0x14014c1c0  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_TESLevCharacter_TESForm_QKey(void* owner)
{
    return owner;
}

// @f4 0x14014c1d0  bscore/BSTScatterTable.h:77
// Returns its argument unchanged.
void* BSTScatterTableEntry_QKey_TESLevCharacter(void* value)
{
    return value;
}

// @f4 0x14014c1e0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESLevCharacter {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_TESLevCharacter[];

void* BSTScatterTableKernel_QTerminatorAddr_TESLevCharacter()
{
    return BSTScatterTableKernel_deadbeef_TESLevCharacter;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESLevCharacter

// @f4 0x14014c1f0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_TESLevCharacter_TESForm_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_TESLevCharacter_TESForm_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESLevCharacter_TESForm_QValue

// @f4 0x14014c200  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_TESLevCharacter {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_TESLevCharacter(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TESLevCharacter

// @f4 0x14014c210  shared/formcomponents/TESActorBaseData.h:353
struct TESActorBaseData {
    uint64_t unk00;
    uint32_t actorData_iActorBaseFlags;
    uint16_t actorData_sXPValueOffset;
    unsigned int QXPValueOffset();
};

unsigned int TESActorBaseData::QXPValueOffset() {
    return actorData_sXPValueOffset;
}

// @f4 0x14014c280  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESLevCharacter {
// Element of the hashed array (0x18 bytes).
struct Node {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_TESLevCharacter();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_uint64(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData_2(Cls*, Node*, int, Node*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls::BSTScatterTableBase_Rehash_TESLevCharacter()
{
    uint32_t count = f04;
    Node* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node* data = (Node*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_uint64(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData_2(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESLevCharacter

// @f4 0x14014c350  gamebryo/corelibs/nimain/nitmapbase.inl:130
namespace ns_NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_RemoveAll {
// src: New Vegas Hash-map clear; second address reference.
struct MapEntry
{
    MapEntry* next;
};
struct PointerMap
{
    virtual void vf00();
    virtual void KeyToHashIndex();
    virtual void IsKeysEqual();
    virtual void SetValue();
    virtual void ClearValue(MapEntry*);
    virtual void NewItem();
    virtual void DeleteItem(MapEntry*);

    unsigned int m_uiHashSize;
    MapEntry** m_ppkHashTable;
    int m_kAllocator_m_uiCount;

    void __thiscall NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_RemoveAll();
};
void __thiscall PointerMap::NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_RemoveAll()
{
    unsigned int index;

    for (index = 0; index < this->m_uiHashSize; ++index)
    {
        while (this->m_ppkHashTable[index] != 0)
        {
            MapEntry* item = this->m_ppkHashTable[index];
            this->m_ppkHashTable[index] = this->m_ppkHashTable[index]->next;
            this->ClearValue(item);
            this->DeleteItem(item);
        }
    }

    this->m_kAllocator_m_uiCount = 0;
}
}   // namespace ns_NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_RemoveAll

// @f4 0x14014c400  bscore/BSTArray.inl:1146
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSize8(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x408);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0x8);
    entries->size -= count;
}

// @f4 0x14014c4a0  bscore/BSTArray.inl:451
namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_FACTION_RANK_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_FACTION_RANK_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 16);
}
}   // namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14014c4f0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESLevCharacter(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESLevCharacter(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData_2

// @f4 0x14014c640  gamebryo/corelibs/nimain/nitmapbase.inl:53
namespace ns_NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_SetAt {
// Reference: FNV nitmapbase.cpp insertion; target key is 64-bit and value is one byte.
struct Node {Node* next;unsigned __int64 key;unsigned char value;};
struct Map {virtual void slot0();virtual unsigned int Hash(unsigned __int64);virtual bool Equals(unsigned __int64,unsigned __int64);virtual void Initialize(Node*,unsigned __int64,unsigned char);virtual void ClearValue();virtual Node* Allocate();unsigned int buckets;Node** table;unsigned int count;void NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_SetAt(unsigned __int64,unsigned char);};
void Map::NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_SetAt(unsigned __int64 key,unsigned char val){unsigned int index=Hash(key);Node* item=table[index];while(item){if(Equals(key,item->key)){item->value=val;return;}item=item->next;}item=Allocate();Initialize(item,key,val);item->next=table[index];table[index]=item;++count;}
}   // namespace ns_NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_SetAt

// @f4 0x14014c710  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESLevCharacter(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TESLevCharacter(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESLevCharacter_TESForm_TESActorBaseData_2

// @f4 0x14014c800  gamebryo/corelibs/nimain/nitmapbase.inl:189
// src: RTTI vtable NiTMapBase_VDFALL_VNiTMapItem_PEAVTESForm slot 3

struct NiTMapItemStore
{
    char pad[8];
    void* value;
    uint8_t flag;
};

void NiTMapBase_VDFALL_VNiTMapItem_PEAVTESForm_vf3(void* self, NiTMapItemStore* item, void* value, bool flag)
{
    item->value = value;
    item->flag = flag;
}

// @f4 0x1429ab260  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESActorBaseData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESActorBaseData();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESActorBaseData() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESActorBaseData);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESActorBaseData

// @f4 0x1429ab290  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESActorBaseData(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429ab2a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESActorBaseData {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESActorBaseData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESActorBaseData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESActorBaseData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESActorBaseData

// @f4 0x1429ab2b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESActorBaseData {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESActorBaseData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESActorBaseData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESActorBaseData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESActorBaseData

// @f4 0x1429ab2c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESActorBaseData {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESActorBaseData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESActorBaseData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESActorBaseData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESActorBaseData

// @f4 0x1429ab2d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESActorBaseData {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESActorBaseData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESActorBaseData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESActorBaseData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESActorBaseData

// @f4 0x1429ab2e0  shared/formcomponents/TESActorBaseData.cpp:90
namespace ns_init_TESActorBaseData_fAlignEvilMaxKarma {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting TESActorBaseData_fAlignEvilMaxKarma;
void DestroyGameSetting_fAlignEvilMaxKarma();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fAlignEvilMaxKarma"
void InitGameSetting_fAlignEvilMaxKarma()
{
    GameSettingCollection::Register(&TESActorBaseData_fAlignEvilMaxKarma, -250.0f);
    atexit_atonexit(DestroyGameSetting_fAlignEvilMaxKarma);
}
}   // namespace ns_init_TESActorBaseData_fAlignEvilMaxKarma

// @f4 0x1429ab3c0  shared/formcomponents/TESActorBaseData.cpp:92
namespace ns_init_TESActorBaseData_fAlignVeryEvilMaxKarma {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting TESActorBaseData_fAlignVeryEvilMaxKarma;
void DestroyGameSetting_fAlignVeryEvilMaxKarma();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fAlignVeryEvilMaxKarma"
void InitGameSetting_fAlignVeryEvilMaxKarma()
{
    GameSettingCollection::Register(&TESActorBaseData_fAlignVeryEvilMaxKarma, -750.0f);
    atexit_atonexit(DestroyGameSetting_fAlignVeryEvilMaxKarma);
}
}   // namespace ns_init_TESActorBaseData_fAlignVeryEvilMaxKarma

// @f4 0x1429ab430  shared/formcomponents/TESActorBaseData.cpp:93
namespace ns_init_TESActorBaseData_fAlignVeryGoodMinKarma {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting TESActorBaseData_fAlignVeryGoodMinKarma;
void DestroyGameSetting_fAlignVeryGoodMinKarma();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fAlignVeryGoodMinKarma"
void InitGameSetting_fAlignVeryGoodMinKarma()
{
    GameSettingCollection::Register(&TESActorBaseData_fAlignVeryGoodMinKarma, 750.0f);
    atexit_atonexit(DestroyGameSetting_fAlignVeryGoodMinKarma);
}
}   // namespace ns_init_TESActorBaseData_fAlignVeryGoodMinKarma

// @f4 0x1429ab4a0  shared/formcomponents/TESActorBaseData.cpp:88
namespace ns_init_TESActorBaseData_iBaseDisposition {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESActorBaseData_iBaseDisposition[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESActorBaseData_iBaseDisposition();
int atexit_atonexit(void (*callback)());

// src: string iBaseDisposition; registers the game setting and its exit handler.
int RegisterIBaseDisposition() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESActorBaseData_iBaseDisposition);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESActorBaseData_iBaseDisposition);
}
}   // namespace ns_init_TESActorBaseData_iBaseDisposition

// @f4 0x1429ab500  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESActorBaseData {
extern float DEG_1_TESActorBaseData;
extern float DEG_15_TESActorBaseData;

// Derives one global setting from another at startup.
void init_DEG_15_TESActorBaseData()
{
    DEG_15_TESActorBaseData = DEG_1_TESActorBaseData * 15.0f;
}
}   // namespace ns_init_DEG_15_TESActorBaseData

// @f4 0x1429ab520  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESActorBaseData {
extern float DEG_TO_RAD_TESActorBaseData;
extern float DEG_1_TESActorBaseData;

void init_DEG_1_TESActorBaseData()
{
    DEG_1_TESActorBaseData = DEG_TO_RAD_TESActorBaseData;
}
}   // namespace ns_init_DEG_1_TESActorBaseData

// @f4 0x1429ab540  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESActorBaseData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESActorBaseData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESActorBaseData, 0);
}

// @f4 0x1429ab550  shared/formcomponents/TESActorBaseData.cpp:100
namespace ns_init_FallBackLeveledActorBase {
extern unsigned char FallBackLeveledActorBase[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_FallBackLeveledActorBase();

void init_FallBackLeveledActorBase()
{
    BGSDefaultObject_ctor(FallBackLeveledActorBase, "FallBackLeveledActorBase_DO", 0x2d, "If a leveled actor fails to calculate a base object in game, use this instead.");
    atexit_atonexit(atexit_FallBackLeveledActorBase);
}
}   // namespace ns_init_FallBackLeveledActorBase

// @f4 0x1429ab670  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESActorBaseData {
extern float fHk2BSScaleSC_TESActorBaseData;
extern float fBS2HkScaleSC_TESActorBaseData;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_TESActorBaseData()
{
    fBS2HkScaleSC_TESActorBaseData = 1.0f / fHk2BSScaleSC_TESActorBaseData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESActorBaseData

// @f4 0x1429ab690  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESActorBaseData {
extern float DEG_15_TESActorBaseData;
extern float fMaxAngleToConsiderForwardC_TESActorBaseData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESActorBaseData()
{
    fMaxAngleToConsiderForwardC_TESActorBaseData = DEG_15_TESActorBaseData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESActorBaseData

// @f4 0x1429ab6b0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESActorBaseData {
extern float DEG_1_TESActorBaseData;
extern float fSmallAngleS_TESActorBaseData;

void init_Movement_Constants_fSmallAngleS_TESActorBaseData()
{
    fSmallAngleS_TESActorBaseData = DEG_1_TESActorBaseData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESActorBaseData

// @f4 0x1429ab6d0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESActorBaseData {
extern float DEG_1_TESActorBaseData;
extern float fSmallAngleSpeedS_TESActorBaseData;

void init_Movement_Constants_fSmallAngleSpeedS_TESActorBaseData()
{
    fSmallAngleSpeedS_TESActorBaseData = DEG_1_TESActorBaseData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESActorBaseData

// @f4 0x1429ab750  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESActorBaseData {
extern "C" float fBS2HkScaleSC_TESActorBaseData;
extern "C" float vBS2HkScaleSC_TESActorBaseData;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESActorBaseData;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESActorBaseData;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESActorBaseData()
{
    float v = fBS2HkScaleSC_TESActorBaseData;
    vBS2HkScaleSC_TESActorBaseData = v;
    vBS2HkScaleSC_m128_f32_1_TESActorBaseData = v;
    vBS2HkScaleSC_m128_f32_2_TESActorBaseData = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESActorBaseData

// @f4 0x1429ab780  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESActorBaseData {
extern "C" float fHk2BSScaleSC_TESActorBaseData;
extern "C" float vHk2BSScaleSC_TESActorBaseData;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESActorBaseData;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESActorBaseData;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESActorBaseData()
{
    float v = fHk2BSScaleSC_TESActorBaseData;
    vHk2BSScaleSC_TESActorBaseData = v;
    vHk2BSScaleSC_m128_f32_1_TESActorBaseData = v;
    vHk2BSScaleSC_m128_f32_2_TESActorBaseData = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESActorBaseData

// @f4 0x142b57590
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESActorBaseData {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESActorBaseData

// @f4 0x142b575f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESActorBaseData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESActorBaseData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESActorBaseData

// @f4 0x142b57600
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESActorBaseData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESActorBaseData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESActorBaseData

// @f4 0x142b57610
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESActorBaseData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESActorBaseData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESActorBaseData

// @f4 0x142b57620
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESActorBaseData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESActorBaseData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESActorBaseData

// @f4 0x142b57630
namespace ns_atexit_TESActorBaseData_fAlignEvilMaxKarma {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fAlignEvilMaxKarma".
extern SettingT<GameSettingCollection> TESActorBaseData_fAlignEvilMaxKarma;

// Exit-time destructor of the game setting "fAlignEvilMaxKarma".  src: STRING "fAlignEvilMaxKarma" (the setting's key)
void DestroyGameSetting_fAlignEvilMaxKarma()
{
    TESActorBaseData_fAlignEvilMaxKarma.~SettingT();
}
}   // namespace ns_atexit_TESActorBaseData_fAlignEvilMaxKarma

// @f4 0x142b57670
namespace ns_atexit_TESActorBaseData_fAlignGoodMinKarma {

template <class T>
struct SettingT {
    virtual void slot0();
    virtual void Add();
    virtual void slot2();
};

struct SettingRegistrar {
    virtual void slot0();
    virtual void Add();
    virtual void registerSetting(SettingT<GameSettingCollection>*);
};

extern SettingT<GameSettingCollection> TESActorBaseData_fAlignGoodMinKarma;
extern SettingRegistrar* SettingT_GameSettingCollection_pCollection;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(SettingT<GameSettingCollection>*);

void atexit_TESActorBaseData_fAlignGoodMinKarma()
{
    TESActorBaseData_fAlignGoodMinKarma.SettingT<GameSettingCollection>::SettingT();
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->registerSetting(&TESActorBaseData_fAlignGoodMinKarma);
    Setting_dtor(&TESActorBaseData_fAlignGoodMinKarma);
}
}   // namespace ns_atexit_TESActorBaseData_fAlignGoodMinKarma

// @f4 0x142b576b0
namespace ns_atexit_TESActorBaseData_fAlignVeryEvilMaxKarma {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fAlignVeryEvilMaxKarma".
extern SettingT<GameSettingCollection> TESActorBaseData_fAlignVeryEvilMaxKarma;

// Exit-time destructor of the game setting "fAlignVeryEvilMaxKarma".  src: STRING "fAlignVeryEvilMaxKarma" (the setting's key)
void DestroyGameSetting_fAlignVeryEvilMaxKarma()
{
    TESActorBaseData_fAlignVeryEvilMaxKarma.~SettingT();
}
}   // namespace ns_atexit_TESActorBaseData_fAlignVeryEvilMaxKarma

// @f4 0x142b576f0
namespace ns_atexit_TESActorBaseData_fAlignVeryGoodMinKarma {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fAlignVeryGoodMinKarma".
extern SettingT<GameSettingCollection> TESActorBaseData_fAlignVeryGoodMinKarma;

// Exit-time destructor of the game setting "fAlignVeryGoodMinKarma".  src: STRING "fAlignVeryGoodMinKarma" (the setting's key)
void DestroyGameSetting_fAlignVeryGoodMinKarma()
{
    TESActorBaseData_fAlignVeryGoodMinKarma.~SettingT();
}
}   // namespace ns_atexit_TESActorBaseData_fAlignVeryGoodMinKarma

// @f4 0x142b57730
namespace ns_atexit_TESActorBaseData_iBaseDisposition {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "iBaseDisposition".
extern SettingT<GameSettingCollection> TESActorBaseData_iBaseDisposition;

// Exit-time destructor of the game setting "iBaseDisposition".  src: STRING "iBaseDisposition" (the setting's key)
void DestroyGameSetting_iBaseDisposition()
{
    TESActorBaseData_iBaseDisposition.~SettingT();
}
}   // namespace ns_atexit_TESActorBaseData_iBaseDisposition

// @f4 0x142b57770
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FallBackLeveledActorBase;
void BGSDefaultObject_dtor(void *object);

void atexit_FallBackLeveledActorBase() { BGSDefaultObject_dtor(&FallBackLeveledActorBase); }

// @f4 0x142b57780
namespace ns_atexit_TESActorBaseData_HasCircularTemplateHierarchy_checkedmap {
struct MapNode;

struct FormMap
{
    const void* dispatch;
    uint32_t bucketCount;
    MapNode** buckets;
    uint32_t entryCount;
};

extern FormMap checkedmap;
extern const void* const NiTMap_TESForm_bool_vftable[];
extern const void* const NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_vftable[];

void NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_RemoveAll(FormMap* map);
void NiFree_NiMemoryDefines(MapNode** buckets);

void atexit_TESActorBaseData_HasCircularTemplateHierarchy_checkedmap()
{
    checkedmap.dispatch = NiTMap_TESForm_bool_vftable;
    NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_RemoveAll(&checkedmap);
    checkedmap.dispatch = NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_vftable;
    NiTMapBase_DFALL_NiTMapItem_TESForm_bool_TESForm_bool_RemoveAll(&checkedmap);
    return NiFree_NiMemoryDefines(checkedmap.buckets);
}
}   // namespace ns_atexit_TESActorBaseData_HasCircularTemplateHierarchy_checkedmap
