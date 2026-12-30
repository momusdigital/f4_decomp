// Functions of shared/formcomponents/BGSKeywordForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"
#include <stdint.h>
#include <intrin.h>
#include "shared/ManagedObject.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "types/BGSKeyword.h"
#include "types/BGSKeywordForm.h"
#include "types/TBO_InstanceData.h"
#include "enums/BSContainer.h"

// @f4 0x140140ee0  shared/formcomponents/BGSKeywordForm.cpp:519
namespace ns_IKeywordFormBase_dtor {
// Object whose vtable is installed here (src: RTTI IKeywordFormBase).
struct IKeywordFormBase {
    const void* const* vtable;
};

// vtable of IKeywordFormBase (src: RTTI .?AVIKeywordFormBase@@)
extern const void* const IKeywordFormBase_vftable[];

// src: RTTI (constructor of IKeywordFormBase with nothing to do but install its vtable)
void ConstructIKeywordFormBase(IKeywordFormBase* object)
{
    object->vtable = IKeywordFormBase_vftable;
}
}   // namespace ns_IKeywordFormBase_dtor

// @f4 0x140140f00  shared/formcomponents/BGSKeywordForm.cpp:46
namespace ns_BGSKeywordForm_ctor {
struct BGSKeywordForm
{
	void** pVtable;
	void** pVtable8;
	unsigned __int64 pKeywordsA;
	unsigned int uiNumKeywords;
};
extern void* BGSKeywordForm_vftable_BaseFormComponent[];
extern void* BGSKeywordForm_vftable_IKeywordFormBase[];

BGSKeywordForm* BGSKeywordForm_ctor(BGSKeywordForm* apThis)
{
	apThis->pVtable = BGSKeywordForm_vftable_BaseFormComponent;
	apThis->pVtable8 = BGSKeywordForm_vftable_IKeywordFormBase;
	apThis->pKeywordsA = 0;
	apThis->uiNumKeywords = 0;
	return apThis;
}
}   // namespace ns_BGSKeywordForm_ctor

// @f4 0x140140f30  shared/formcomponents/BGSKeywordForm.cpp:51
namespace ns_BGSKeywordForm_dtor {
struct BGSKeywordForm;

struct BGSKeywordForm
{
	void** pVtable;
	void** pVtable8;
	unsigned __int64 pKeywordsA;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BGSKeywordForm_vftable_BaseFormComponent[];
extern void* BGSKeywordForm_vftable_IKeywordFormBase[];
extern void* IKeywordFormBase_vftable[];
extern void* BaseFormComponent_vftable[];
void MemoryManager_UpdateInitState(void*, void*);

void BGSKeywordForm_dtor(BGSKeywordForm* apThis)
{
	unsigned __int64 u102 = apThis->pKeywordsA;
	apThis->pVtable = BGSKeywordForm_vftable_BaseFormComponent;
	apThis->pVtable8 = BGSKeywordForm_vftable_IKeywordFormBase;
	if (u102)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u102, false);
	}
	apThis->pVtable8 = IKeywordFormBase_vftable;
	apThis->pVtable = BaseFormComponent_vftable;
}
}   // namespace ns_BGSKeywordForm_dtor

// @f4 0x140140fb0  shared/formcomponents/BGSKeywordForm.cpp:59
// Does nothing (an empty override or callback).
void BGSKeywordForm_InitializeDataComponent()
{
}

// @f4 0x140140fc0  shared/formcomponents/BGSKeywordForm.cpp:64


// src: PC_PDB_2019 0x140140fc0
void BGSKeywordForm::ClearDataComponent()
{
    ClearAllKeywords();
}

// @f4 0x1401412d0  shared/formcomponents/BGSKeywordForm.cpp:174
// Does nothing (an empty override or callback).
void BGSKeywordForm_InitComponent()
{
}

// @f4 0x1401412e0  shared/formcomponents/BGSKeywordForm.cpp:215
inline void *QueryOptionalObject(void *object) {
  if (object) {
    typedef void *(*Query)(void *);
    return reinterpret_cast<Query>((*static_cast<void ***>(object))[1])(object);
  }
  return 0;
}

// src: reasoned optional virtual result with a caller-provided fallback.
void *QueryObjectOrFallback(void *fallback, void *object) {
  void *value = QueryOptionalObject(object);
  return value ? value : fallback;
}

// @f4 0x1401413c0  shared/formcomponents/BGSKeywordForm.cpp:238
namespace ns_BGSKeywordForm_CollectAllKeywords {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;
class BGSKeyword;
class BGSKeywordForm;


// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1401413c0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x1401413c0 (parameter type)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const T& item)
    {
        Unknown1401413c0Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(item);
        }
    }
};

// The data of an instance of a template object.  src: PC_PDB_2019 0x1401413c0 (parameter type)
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    virtual BGSKeywordForm* GetKeywordData() const;
};


// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arOutKeywordA, const TBO_InstanceData* apData) const = 0;
};

// src: PC_PDB_2019 BGSKeywordForm
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    virtual BGSKeyword* Unknown38() const;

    void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arOutKeywordA, const TBO_InstanceData* apData) const;

    const BGSKeywordForm* GetDataKeywordForm(const TBO_InstanceData* apData) const
    {
        const BGSKeywordForm* pDataForm = apData->GetKeywordData();
        return pDataForm ? pDataForm : this;
    }

    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};

// src: PC_PDB_2019 0x1401413c0
void BGSKeywordForm::CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arOutKeywordA, const TBO_InstanceData* apData) const
{
    const BGSKeywordForm* pForm = apData ? GetDataKeywordForm(apData) : this;
    const BGSKeyword* pDefault = pForm->Unknown38();
    if (pDefault) {
        arOutKeywordA.Add(pDefault);
    }
    for (uint32_t i = 0; i < uiNumKeywords; ++i) {
        const BGSKeyword* pKeyword = pKeywordsA[i];
        arOutKeywordA.Add(pKeyword);
    }
}
}   // namespace ns_BGSKeywordForm_CollectAllKeywords

// @f4 0x1401414e0  shared/formcomponents/BGSKeywordForm.cpp:315
struct BGSKeywordForm_1414e0 {
    uint8_t unk00[0x18];
};

struct TESForm_1414e0 {
    uint8_t unk00[0x1A];
    uint8_t formType;

    // src: PC_PDB_2019 0x1401414e0
    static const BGSKeywordForm_1414e0* GetFormAsKeywordFormConst(const TESForm_1414e0* form);
};

const BGSKeywordForm_1414e0* TESForm_1414e0::GetFormAsKeywordFormConst(const TESForm_1414e0* form) {
    const BGSKeywordForm_1414e0* ret = 0;
    if (form) {
        switch (form->formType) {
        case 0x15:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x40);
            break;
        case 0x2D:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x158);
            break;
        case 0x11:
        case 0x18:
        case 0x19:
        case 0x1A:
        case 0x21:
        case 0x30:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x78);
            break;
        case 0x1D:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x208);
            break;
        case 0x2B:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x150);
            break;
        case 0x6B:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x30);
            break;
        case 0x1B:
        case 0x1C:
        case 0x20:
        case 0x29:
        case 0x2A:
        case 0x37:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0xD0);
            break;
        case 0x22:
        case 0x23:
        case 0x2F:
        case 0x36:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x128);
            break;
        case 0x2C:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x130);
            break;
        case 0x1E:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x140);
            break;
        case 0x1F:
        case 0x26:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0xF8);
            break;
        case 0x31:
        case 0x81:
            ret = (const BGSKeywordForm_1414e0*)((const uint8_t*)form + 0x68);
            break;
        default:
            break;
        }
    }
    return ret;
}

// @f4 0x140141640  shared/formcomponents/BGSKeywordForm.cpp:293
namespace ns_BGSKeywordForm_ClearAllKeywords {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext_140141640
{
    explicit ScopedMemoryContext_140141640(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140141640() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void Deallocate(void* block, bool aligned) throw();
};

struct BGSKeywordForm
{
    char pad00[0x10];
    void* pKeywordsA;                 // 0x10
    uint32_t uiNumKeywords;             // 0x18

    void BGSKeywordForm_ClearAllKeywords();
};

void BGSKeywordForm::BGSKeywordForm_ClearAllKeywords()
{
    ScopedMemoryContext_140141640 scope(0x62);
    void* block = pKeywordsA;
    if (block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(block, false);
        pKeywordsA = 0;
    }
    uiNumKeywords = 0;
}
}   // namespace ns_BGSKeywordForm_ClearAllKeywords

// @f4 0x140141840  shared/formcomponents/BGSKeywordForm.cpp:277
namespace ns_BGSKeywordForm_RemoveKeyword {
extern "C" uint32_t KeywordIndex(void* self, void* item);

struct BGSKeywordForm {
    uint64_t unk00;
    uint64_t unk08;
    void** pKeywordsA;
    uint32_t uiNumKeywords;
    uint32_t pad1c;
};

extern "C" void BGSKeywordForm_RemoveKeyword(BGSKeywordForm* self, BGSKeyword* apKeyword)
{
    if (apKeyword == nullptr) {
        return;
    }
    uint32_t index = KeywordIndex(self, apKeyword);
    if (index != 0xFFFFFFFF) {
        uint32_t count = self->uiNumKeywords;
        void** data = self->pKeywordsA;
        void* last = data[count - 1];
        data[index] = last;
        --self->uiNumKeywords;
    }
}
}   // namespace ns_BGSKeywordForm_RemoveKeyword

// @f4 0x140141880  shared/formcomponents/BGSKeywordForm.cpp:461
namespace ns_BGSKeywordForm_ModKeywords {
struct TESBoundObject; // src: PDB 1.10.155






struct KeywordContainer // src: reasoned
{
  unsigned char pad[0x78];
  BGSKeywordForm keywordForm; // 0x78
};

struct TESBoundObject : TESForm // src: PDB 1.10.155
{
  unsigned char pad[0x198];
  KeywordContainer *keywordData; // 0x1b8
};


union DATATYPE // src: PDB 1.10.155
{
  BGSKeyword *pform;
  unsigned __int64 fakeBSFixedString;
};

struct Mod // src: PDB 1.10.155 (BGSMod::Property::Mod)
{
  DATATYPE Data; // 0x00
  unsigned int uiTarget : 11; // 0x08
  unsigned int eOp : 2;
  unsigned int eType : 3;
  short sStep; // 0x0c
};

typedef BGSKeywordForm *(*GetKeywordDataFn)(TBO_InstanceData *, const Mod *, const TESBoundObject *, __int64);
typedef BGSKeywordForm *(*GetKeywordData1Fn)(TBO_InstanceData *);
typedef void (*InstanceFn)(TBO_InstanceData *);
typedef void (*CopyComponentFn)(BGSKeywordForm *, BaseFormComponent *);
typedef BGSKeyword *(*GetDefaultKeywordFn)(BGSKeywordForm *);

TESForm *BGSKeywordForm_GetFormAsKeywordFormConst(const TESBoundObject *apObj);
void BGSKeywordForm_ClearAllKeywords(BGSKeywordForm *form);
void BGSKeywordForm_AddKeyword(BGSKeywordForm *form, BGSKeyword *keyword);
void BGSKeywordForm_RemoveKeyword(BGSKeywordForm *form, BGSKeyword *keyword);

// Adds or removes a keyword on the form's instance data. // src: PDB 1.10.155 (BGSKeywordForm::ModKeywords)
void BGSKeywordForm_ModKeywords(TBO_InstanceData& arData, const Mod *arMod, const TESBoundObject *apObj, __int64 acRank)
{
  BGSKeyword *pform = arMod->Data.pform;
  if (pform == nullptr || pform->cFormType != 4)
    return;

  void **getVtable = *(void ***)&arData;
  BGSKeywordForm *keywords = ((GetKeywordDataFn)getVtable[1])(&arData, arMod, apObj, acRank);
  if (keywords == nullptr)
  {
    if (arMod->eOp == 1)
      return;
    void **createVtable = *(void ***)&arData;
    ((InstanceFn)createVtable[3])(&arData);
    void **getVtable2 = *(void ***)&arData;
    keywords = ((GetKeywordData1Fn)getVtable2[1])(&arData);

    TESForm *source = BGSKeywordForm_GetFormAsKeywordFormConst(apObj);
    if (source != nullptr)
    {
      void **formVtable = *(void ***)keywords;
      ((CopyComponentFn)formVtable[6])(keywords, source);
      if (apObj->cFormType == 45)
      {
        KeywordContainer *container = apObj->keywordData;
        if (container != nullptr)
        {
          for (unsigned int i = 0; i < container->keywordForm.uiNumKeywords; ++i)
          {
            BGSKeyword *keyword = container->keywordForm.pKeywordsA[i];
            if (keyword != nullptr)
              BGSKeywordForm_AddKeyword(keywords, keyword);
          }
          BGSKeywordForm *keywordForm = &container->keywordForm;
          void **keywordVtable = *(void ***)keywordForm;
          BGSKeyword *defaultKeyword = ((GetDefaultKeywordFn)keywordVtable[7])(keywordForm);
          if (defaultKeyword != nullptr)
            BGSKeywordForm_AddKeyword(keywords, defaultKeyword);
        }
      }
    }
  }

  if (keywords == nullptr)
    return;

  int op = static_cast<int>(arMod->eOp);
  switch (op)
  {
  case 0:
    BGSKeywordForm_ClearAllKeywords(keywords);
    // fall through
  case 2:
    BGSKeywordForm_AddKeyword(keywords, pform);
    break;
  case 1:
    BGSKeywordForm_RemoveKeyword(keywords, pform);
    break;
  }

  if (keywords->uiNumKeywords == 0)
  {
    void **deleteVtable = *(void ***)&arData;
    ((InstanceFn)deleteVtable[2])(&arData);
  }
}
}   // namespace ns_BGSKeywordForm_ModKeywords

// @f4 0x1401419f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSKeywordForm_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSKeywordForm_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSKeywordForm_lambda_3917b636_operator_call

// @f4 0x140141a40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSKeywordForm_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSKeywordForm_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSKeywordForm_lambda_4b841932_operator_call

// @f4 0x140141aa0  shared/formcomponents/BGSKeywordForm.cpp:483
namespace ns_BGSKeywordForm_lambda_2134234a_operator_call {
void BGSKeywordForm_AddKeyword(void* target, void* source);

int BGSKeywordForm_lambda_2134234a_operator_call(void*** handle, void* apKey)
{
    if (apKey != 0)
        BGSKeywordForm_AddKeyword(**handle, apKey);
    return BSContainer::Continue;
}
}   // namespace ns_BGSKeywordForm_lambda_2134234a_operator_call

// @f4 0x140141ae0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSKeywordForm_lambda_cbc57b4b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSKeywordForm_lambda_cbc57b4b_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSKeywordForm_lambda_cbc57b4b_operator_call

// @f4 0x140141b60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSKeywordForm_lambda_f07b6d61_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSKeywordForm_lambda_f07b6d61_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSKeywordForm_lambda_f07b6d61_operator_call

// @f4 0x140141be0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSKeywordForm_lambda_a2001931_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSKeywordForm_lambda_a2001931_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSKeywordForm_lambda_a2001931_operator_call

// @f4 0x140141c70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSKeywordForm_lambda_7ab1aec4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool BGSKeywordForm_lambda_7ab1aec4_operator_call(void* context, void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSKeywordForm_lambda_7ab1aec4_operator_call

// @f4 0x140141c90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSKeywordForm_lambda_7ab1aec4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSKeywordForm_lambda_7ab1aec4_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSKeywordForm_lambda_7ab1aec4_helper_func_cdecl

// @f4 0x140141cc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSKeywordForm_lambda_824e76f5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSKeywordForm_lambda_824e76f5_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSKeywordForm_lambda_824e76f5_operator_call

// @f4 0x140141d10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSKeywordForm_lambda_824e76f5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSKeywordForm_lambda_824e76f5_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSKeywordForm_lambda_824e76f5_helper_func_cdecl

// @f4 0x140141d90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSKeywordForm_lambda_0cf9b78a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSKeywordForm_lambda_0cf9b78a_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSKeywordForm_lambda_0cf9b78a_operator_call

// @f4 0x140141de0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSKeywordForm_lambda_0cf9b78a_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x140141e40  shared/formcomponents/BGSKeywordForm.h:64
namespace ns_BGSKeywordForm_ForEachKeyword_FindKeywordFTor {
// Forward declarations


struct BGSKeywordForm // src: PDB 1.10.155
{
  void *vtable1; // offset 0x0 (BaseFormComponent vtable)
  void *vtable2; // offset 0x8 (IKeywordFormBase vtable)
  BGSKeyword **pKeywordsA; // offset 0x10
  unsigned int uiNumKeywords; // offset 0x18
};

struct FindKeywordFTor // src: PDB 1.10.155
{
  BGSKeyword *pKeyword; // offset 0x0
  int uiIndex; // offset 0x8
  unsigned int uiRunningIndex; // offset 0xc
};

void BGSKeywordForm_ForEachKeyword_FindKeywordFTor(BGSKeywordForm *form, FindKeywordFTor *arFunc)
{
  unsigned int idx = 0;
  if (form->uiNumKeywords > 0)
  {
    BGSKeyword *pKeyword = arFunc->pKeyword;
    unsigned int uiRunningIndex = arFunc->uiRunningIndex;
    do
    {
      int notFound = 1;
      if (form->pKeywordsA[idx] == pKeyword)
      {
        notFound = 0;
        arFunc->uiIndex = uiRunningIndex;
      }
      arFunc->uiRunningIndex = ++uiRunningIndex;
      if (notFound != 1)
        idx = form->uiNumKeywords;
      idx = idx + 1;
    }
    while (idx < form->uiNumKeywords);
  }
  const BGSKeyword *defaultKeyword = ((const BGSKeyword *(*)(BGSKeywordForm *))((void **)form->vtable1)[0x38 / 8])(form);
  if (defaultKeyword != nullptr)
  {
    if (defaultKeyword == arFunc->pKeyword)
      arFunc->uiIndex = arFunc->uiRunningIndex;
    ++arFunc->uiRunningIndex;
  }
}
}   // namespace ns_BGSKeywordForm_ForEachKeyword_FindKeywordFTor

// @f4 0x140141eb0  shared/formcomponents/BGSKeywordForm.h:81
namespace ns_BGSKeywordForm_ForEachKeyword_lambda_2134234a {
struct Visitor;
struct VisitedForm;
void BGSKeywordForm_AddKeyword(Visitor* visitor, VisitedForm* form);

struct VisitorHolder {
    Visitor* visitor;
};

struct VisitContext {
    VisitorHolder* holder;
};

class BGSKeywordForm {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual VisitedForm* GetExtra();

    void BGSKeywordForm_ForEachKeyword_lambda_2134234a(VisitContext* context);

    uint64_t unk08;
    VisitedForm** pKeywordsA;
    uint32_t uiNumKeywords;
};

// Visits every form and the extra one.
void BGSKeywordForm::BGSKeywordForm_ForEachKeyword_lambda_2134234a(VisitContext* arFunc) {
    for (uint32_t i = 0; i < uiNumKeywords; ++i) {
        VisitedForm* form = pKeywordsA[i];
        if (form) {
            BGSKeywordForm_AddKeyword(arFunc->holder->visitor, form);
        }
    }
    VisitedForm* extra = GetExtra();
    if (extra) {
        BGSKeywordForm_AddKeyword(arFunc->holder->visitor, extra);
    }
}
}   // namespace ns_BGSKeywordForm_ForEachKeyword_lambda_2134234a

// @f4 0x140141f68
struct BGSKeywordFormPrimaryBase_140141f68 {
    virtual ~BGSKeywordFormPrimaryBase_140141f68();
};

struct BGSKeywordFormSecondaryBase_140141f68 {
    virtual ~BGSKeywordFormSecondaryBase_140141f68();
};



template <class T>
void InstantiateVtable_140141f68() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140141f68<BGSKeywordForm>();

// @f4 0x140141f80
namespace ns_BGSKeywordForm_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSKeywordForm_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSKeywordForm_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSKeywordForm_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSKeywordForm_scalar_deleting_dtor

// @f4 0x140141fe0
namespace ns_IKeywordFormBase_scalar_deleting_dtor {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* mgr, uint32_t* initFlag);
void MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);

class IKeywordFormBase {  // src: RTTI
public:
    virtual ~IKeywordFormBase() {}

    static void FreeData(void* ptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
    }
};

IKeywordFormBase* IKeywordFormBase_scalar_deleting_dtor(IKeywordFormBase* self, uint32_t flags) {  // src: RTTI
    self->IKeywordFormBase::~IKeywordFormBase();
    if (flags & 1) {
        IKeywordFormBase::FreeData(self);
    }
    return self;
}
}   // namespace ns_IKeywordFormBase_scalar_deleting_dtor

// @f4 0x140142070  shared/formcomponents/BGSKeywordForm.cpp:204
namespace ns_KeywordIndex {
// addr: 0x140142070
// src: reasoned from keyword array lookup with virtual fallback
struct KeywordForm_140142070 { void** vtable; char pad[8]; void** arr; unsigned int count; };
int KeywordIndex(KeywordForm_140142070* arKW, void* apKeyword) {
    unsigned int count = arKW->count;
    int found = -1;
    unsigned int i = 0;
    unsigned int n = 0;
    if (count) {
        void** arr = arKW->arr;
        do {
            unsigned int keep = 1;
            if (arr[n] == apKeyword) { keep = 0; found = (int)i; }
            ++i;
            if (keep != 1) n = count;
            ++n;
        } while (n < count);
    }
    void* p = reinterpret_cast<BGSKeywordForm*>(arKW)->GetDefaultKeyword();
    if (p && p == apKeyword) found = (int)i;
    return found;
}
}   // namespace ns_KeywordIndex

// @f4 0x1429aad10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSKeywordForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSKeywordForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSKeywordForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSKeywordForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSKeywordForm

// @f4 0x1429aad20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSKeywordForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSKeywordForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSKeywordForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSKeywordForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSKeywordForm

// @f4 0x1429aad30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSKeywordForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSKeywordForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSKeywordForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSKeywordForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSKeywordForm

// @f4 0x1429aad40  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSKeywordForm {
extern float DEG_1_BGSKeywordForm;
extern float DEG_15_BGSKeywordForm;

// Derives one global setting from another at startup.
void init_DEG_15_BGSKeywordForm()
{
    DEG_15_BGSKeywordForm = DEG_1_BGSKeywordForm * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSKeywordForm

// @f4 0x1429aad60  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSKeywordForm {
extern float DEG_TO_RAD_BGSKeywordForm;
extern float DEG_1_BGSKeywordForm;

void init_DEG_1_BGSKeywordForm()
{
    DEG_1_BGSKeywordForm = DEG_TO_RAD_BGSKeywordForm;
}
}   // namespace ns_init_DEG_1_BGSKeywordForm

// @f4 0x1429aad80  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSKeywordForm[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSKeywordForm()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSKeywordForm, 0);
}

// @f4 0x1429aad90  bspathfinding/MovementDefines.h:247
extern float DEG_15_BGSKeywordForm;
extern float fMaxAngleToConsiderForwardC_BGSKeywordForm;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSKeywordForm()
{
    fMaxAngleToConsiderForwardC_BGSKeywordForm = DEG_15_BGSKeywordForm;
}

// @f4 0x1429aadb0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSKeywordForm {
extern float DEG_1_BGSKeywordForm;
extern float fSmallAngleS_BGSKeywordForm;

void init_Movement_Constants_fSmallAngleS_BGSKeywordForm()
{
    fSmallAngleS_BGSKeywordForm = DEG_1_BGSKeywordForm;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSKeywordForm

// @f4 0x1429aadd0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSKeywordForm {
extern float DEG_1_BGSKeywordForm;
extern float fSmallAngleSpeedS_BGSKeywordForm;

void init_Movement_Constants_fSmallAngleSpeedS_BGSKeywordForm()
{
    fSmallAngleSpeedS_BGSKeywordForm = DEG_1_BGSKeywordForm;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSKeywordForm

// @f4 0x142b57360
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSKeywordForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSKeywordForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSKeywordForm

// @f4 0x142b57370
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSKeywordForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSKeywordForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSKeywordForm

// @f4 0x142b57380
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSKeywordForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSKeywordForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSKeywordForm
