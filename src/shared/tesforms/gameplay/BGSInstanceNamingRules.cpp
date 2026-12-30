// Functions of shared/tesforms/gameplay/BGSInstanceNamingRules in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include <string.h>
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"
#include <float.h>
#include "shared/FixedString.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "shared/BGSLocalizedString.h"
#include "types/BGSKeywordForm.h"
#include "types/TBO_InstanceData.h"
#include "types/BSFixedStringCS.h"
#include "types/BGSKeyword.h"
#include "enums/BSContainer.h"

// @f4 0x1402d25a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSInstanceNamingRules_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSInstanceNamingRules_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSInstanceNamingRules_lambda_3917b636_operator_call

// @f4 0x1402d25f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSInstanceNamingRules_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSInstanceNamingRules_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSInstanceNamingRules_lambda_4b841932_operator_call

// @f4 0x1402d2640  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:44
namespace ns_BGSInstanceNamingRules_ctor {
uint64_t TESForm_ctor(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSTArrayHeapAllocator_ctor(uint64_t);
uint64_t BSTArrayBase_ctor(uint64_t);

extern unsigned char BGSInstanceNamingRules_vftable[];

uint64_t BGSInstanceNamingRules_ctor(uint64_t self, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    TESForm_ctor(self, arg2, arg3, arg4);
    *reinterpret_cast<uint32_t*>(self + 0x20) = 0;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BGSInstanceNamingRules_vftable);
    uint64_t loopValue1 = self + 0x28;
    uint32_t loopValue2 = 9;
    for (;;) {
        BSTArrayHeapAllocator_ctor(loopValue1);
        BSTArrayBase_ctor(loopValue1 + 0x10);
        loopValue1 = (loopValue1 + 0x18);
        loopValue2 = (loopValue2 - 1);
        if (!(static_cast<int32_t>(loopValue2) >= 0)) {
            break;
        }
    }
    BSTArrayHeapAllocator_ctor(self + 0x118);
    BSTArrayBase_ctor(self + 0x128);
    *reinterpret_cast<uint8_t*>(self + 0x1a) = 0x93;
    return self;
}
}   // namespace ns_BGSInstanceNamingRules_ctor

// @f4 0x1402d26c0  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:50
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
};


void BGSInstanceNamingRules_InitializeData(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s8();
    return;
}

// @f4 0x1402d26d0  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:56
namespace ns_BGSInstanceNamingRules_InitItemImpl {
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
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};


// src: PC_PDB_2019 (BGSInstanceNamingRules, 304 bytes: pRuleSetA[10] at 0x28)
class BGSInstanceNamingRules : public TESForm
{
public:
    enum
    {
        RULE_SET_COUNT = 10,
    };

    // One naming rule (0x38 bytes): its text, then the keywords it needs.  src: PC_PDB_2019 (layout from the offsets used)
    struct Rule
    {
        BSFixedString strText;
        BGSKeywordForm kKeywords;
        char cRule[0x38 - 0x28];
    };

    typedef BSTArray<Rule> RuleSet;

    template <class F>
    void ForEachRuleSet(const F& arFunctor);

    virtual void InitItemImpl();

    unsigned int eType;
    unsigned int uiPad24;
    RuleSet pRuleSetA[RULE_SET_COUNT];
};

// Visits every rule of every rule set until the functor stops.
template <class F>
void BGSInstanceNamingRules::ForEachRuleSet(const F& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int i = 0; eResult == BSContainer::Continue && i < RULE_SET_COUNT; ++i)
        eResult = pRuleSetA[i].ForEach(arFunctor);
}

// Whether the form has been initialized (form flag 0x8).
inline bool IsFormInitialized(const TESForm* apForm)
{
    return ((apForm->iFormFlags >> 3) & 1) != 0;
}

// The lambda in BGSInstanceNamingRules.cpp that initializes the keywords of every rule: what it captures.
class InitRuleKeywordsFunctor
{
public:
    BSContainer::ForEachResult operator()(BGSInstanceNamingRules::Rule& arRule) const
    {
        arRule.kKeywords.InitComponent(pThis);
        return BSContainer::Continue;
    }

    BGSInstanceNamingRules* pThis;
};

// Initializes the keywords of the rules once the forms are loaded.
// src: PC_PDB_2019 0x1402d26d0
void BGSInstanceNamingRules::InitItemImpl()
{
    if (!IsFormInitialized(this))
    {
        const InitRuleKeywordsFunctor func = { this };
        ForEachRuleSet(func);
    }
}
}   // namespace ns_BGSInstanceNamingRules_InitItemImpl

// @f4 0x1402d2770  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:74
namespace ns_BGSInstanceNamingRules_ClearData {
class ElemBase_BSFixedStringCS_dtor
{
public:
    ~ElemBase_BSFixedStringCS_dtor() throw();
    char pad[8];
};

class ElemMember_BGSKeywordForm_dtor
{
public:
    ~ElemMember_BGSKeywordForm_dtor() throw();
    char pad[0x30];
};

class NamingElem : public ElemBase_BSFixedStringCS_dtor
{
public:
    ElemMember_BGSKeywordForm_dtor member;    // 0x08
};

class NamingArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;                  // 0x10
    uint32_t pad;
};

// src: RTTI
class BGSInstanceNamingRules
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void ClearData();

    char pad[0x18];
    uint32_t count;                     // 0x20
    char pad2[4];
    NamingArray arrays[10];   // 0x28
};

void BGSInstanceNamingRules::ClearData()
{
    count = 0;
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= 10)
        {
            done = true;
        }
        else
        {
            NamingArray* array = &arrays[i];
            NamingElem* element = (NamingElem*)array->data;
            if (element)
            {
                uint32_t n = array->base.size;
                for (uint32_t j = 0; j < n; ++j)
                    element[j].~NamingElem();
                array->Deallocate();
                array->base.size = 0;
            }
            ++i;
        }
    }
}
}   // namespace ns_BGSInstanceNamingRules_ClearData

// @f4 0x1402d2bd0  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:175
namespace ns_BGSInstanceNamingRules_Copy {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::SetAllocSize)
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);

// The localized text of a rule.  src: PC_PDB_2019 BGSLocalizedString
class Unknown_Name {
public:
    void* unk00;
};

// src: f4decomp_symbols.json (BSFixedStringCS::operator=)
void BSFixedStringCS_operator_assign(Unknown_Name* name, const Unknown_Name* source);

// The keywords of a rule.  src: PC_PDB_2019 BGSKeywordForm
class BGSKeywordForm {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk28();
    virtual void Unk30(const BGSKeywordForm* source);

    uint64_t unk08;
    uint64_t pKeywordsA;
    uint64_t unk18;
};

// One naming rule.  src: PC_PDB_2019 BGSInstanceNamingRules::RuleData
struct Unknown_Rule {
    Unknown_Rule& operator=(const Unknown_Rule& source)
    {
        BSFixedStringCS_operator_assign(&strText, &source.strText);
        KeywordList.Unk30(&source.KeywordList);
        fCompareVal = source.fCompareVal;
        ucPropertyBridgeArrayIndex = source.ucPropertyBridgeArrayIndex;
        ucOperator = source.ucOperator;
        usIndex = source.usIndex;
        bRevert = source.bRevert;
        return *this;
    }

    Unknown_Name strText;
    BGSKeywordForm KeywordList;
    float fCompareVal;
    uint8_t ucPropertyBridgeArrayIndex;
    uint8_t ucOperator;
    uint16_t usIndex;
    bool bRevert;
};

// A BSTArray<BGSInstanceNamingRules::RuleData>.  src: PC_PDB_2019 BGSInstanceNamingRules::RuleSet
class RuleSet {
public:
    Unknown_Rule& At(uint32_t index) { return static_cast<Unknown_Rule*>(unk00.data)[index]; }

    Unknown_Rule* begin()
    {
        Unknown_Rule* first;
        if (unk10.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Unknown_Rule*>(unk00.data);
        }
        return first;
    }
    Unknown_Rule* end()
    {
        Unknown_Rule* last;
        if (unk10.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Rule*>(unk00.data) + unk10.size;
        }
        return last;
    }

    void BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_SetSize(uint32_t count);
    void BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_Add(const Unknown_Rule* entry);

    // Copies the rules into dest.
    bool CopyTo(RuleSet* dest)
    {
        if (dest->unk10.size >= unk10.size) {
            uint32_t index = 0;
            for (Unknown_Rule* it = begin(), *last = end(); it != last; ++it) {
                dest->At(index++) = *it;
            }
            dest->BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_SetSize(unk10.size);
            return true;
        }
        if (dest->unk00.capacity < unk10.size) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &dest->unk00;
            bool ok = BSTArrayBase_SetAllocSize(&dest->unk10, reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), dest->unk00.capacity, unk10.size, sizeof(Unknown_Rule));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (!ok) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t destCount = dest->unk10.size;
        for (Unknown_Rule* it = begin(), *last = end(); it != last; ++it) {
            if (index < destCount) {
                dest->At(index++) = *it;
            } else {
                dest->BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_Add(it);
            }
        }
        return true;
    }

    BSTArrayHeapAllocator unk00;
    BSTArrayBase unk10;
};

// The base of every form.  src: f4decomp_symbols.json (TESForm::CopyAllComponents)
class TESFileArray;
class TESForm {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk28();
    virtual void Unk30();
    virtual void InitializeData();
    virtual void ClearData();

    void CopyAllComponents(TESForm* apCopy);

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// src: PC_PDB_2019 BGSInstanceNamingRules
class BGSInstanceNamingRules : public TESForm {
public:
    virtual void Copy(TESForm* apCopy);

    uint32_t eType;
    RuleSet pRuleSetA[10];
};

// Copies the components, the type and the ten rule sets of another naming-rules form.
// src: PC_PDB_2019 0x1402d2bd0
void BGSInstanceNamingRules::Copy(TESForm* apCopy)
{
    ClearData();
    CopyAllComponents(apCopy);
    if (apCopy && apCopy->formType == 0x93) {
        BGSInstanceNamingRules* source = static_cast<BGSInstanceNamingRules*>(apCopy);
        eType = source->eType;
        for (uint32_t i = 0; i < 10; ++i) {
            RuleSet& dest = pRuleSetA[i];
            RuleSet& src = source->pRuleSetA[i];
            src.CopyTo(&dest);
        }
    }
}
}   // namespace ns_BGSInstanceNamingRules_Copy

// @f4 0x1402d2fc0  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:199
namespace ns_BGSInstanceNamingRules_RuleData_ctor {
struct RuleData
{
    char pad00[0x08];
    char member08[0x20];    // 0x08
    uint32_t field28;       // 0x28
    uint32_t field2c;       // 0x2c
    uint8_t field30;        // 0x30
};

void BGSLocalizedString_ctor(void* self) throw();
void BGSKeywordForm_ctor(void* self) throw();

RuleData* BGSInstanceNamingRules_RuleData_ctor(RuleData* self)
{
    BGSLocalizedString_ctor(self);
    BGSKeywordForm_ctor(self->member08);
    self->field2c = 0x271000ff;
    self->field30 = 0;
    self->field28 = 0;
    return self;
}
}   // namespace ns_BGSInstanceNamingRules_RuleData_ctor

// @f4 0x1402d3000  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:211
namespace ns_BGSInstanceNamingRules_RuleData_ctor_TESFile {
struct RuleData;


struct RuleData
{
	char pad00[0x8];
	BGSKeywordForm k8;
	unsigned int u28;
	unsigned int u2c;
	unsigned char u30;
};

void BGSLocalizedString_ctor();
void BGSKeywordForm_ctor(void*);
void BGSLocalizedString_LoadChunk(RuleData*, unsigned __int64);

RuleData* BGSInstanceNamingRules_RuleData_ctor_TESFile(RuleData* apThis, unsigned __int64 arFile)
{
	BGSLocalizedString_ctor();
	BGSKeywordForm_ctor(&apThis->k8);
	apThis->u2c = 0x271000ff;
	apThis->u30 = 0;
	apThis->u28 = 0;
	BGSLocalizedString_LoadChunk(apThis, arFile);
	return apThis;
}
}   // namespace ns_BGSInstanceNamingRules_RuleData_ctor_TESFile

// @f4 0x1402d3050  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:228
namespace ns_BGSInstanceNamingRules_RuleData_ctor_2 {
uint64_t BSFixedStringCS_ctor_2();
uint64_t BGSKeywordForm_ctor(uint64_t);
typedef uint64_t (*MemberCallback_52)(uint64_t, uint64_t);

uint64_t BGSInstanceNamingRules_RuleData_ctor_2(uint64_t self, uint64_t arCopy)
{
    BSFixedStringCS_ctor_2();
    BGSKeywordForm_ctor(self + 0x8);
    const uint32_t value351 = *reinterpret_cast<const uint32_t*>(arCopy + 0x28);
    *reinterpret_cast<uint32_t*>(self + 0x28) = value351;
    const uint8_t value451 = *reinterpret_cast<const uint8_t*>(arCopy + 0x2c);
    *reinterpret_cast<uint8_t*>(self + 0x2c) = static_cast<uint8_t>(static_cast<uint32_t>(value451));
    const uint8_t value561 = *reinterpret_cast<const uint8_t*>(arCopy + 0x2d);
    *reinterpret_cast<uint8_t*>(self + 0x2d) = static_cast<uint8_t>(static_cast<uint32_t>(value561));
    const uint16_t value631 = *reinterpret_cast<const uint16_t*>(arCopy + 0x2e);
    *reinterpret_cast<uint16_t*>(self + 0x2e) = static_cast<uint16_t>(static_cast<uint32_t>(value631));
    const uint8_t value711 = *reinterpret_cast<const uint8_t*>(arCopy + 0x30);
    *reinterpret_cast<uint8_t*>(self + 0x30) = static_cast<uint8_t>(static_cast<uint32_t>(value711));
    const uint64_t value781 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    (*reinterpret_cast<const MemberCallback_52*>(value781 + 0x30))(self + 0x8, arCopy + 0x8);
    return self;
}
}   // namespace ns_BGSInstanceNamingRules_RuleData_ctor_2

// @f4 0x1402d30c0  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:233
namespace ns_BGSInstanceNamingRules_RuleData_operator_assign {
void BSFixedStringCS_operator_assign(void* dest, const void* source); // assigns the name string

// src: reasoned (a polymorphic member with an assignment in slot 6)
class BGSKeywordForm
{
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Assign(const BGSKeywordForm* other); // slot 6

    uint8_t unk08[0x18];
};

// src: reasoned
struct Record
{
    Record& operator=(const Record& other);

    uint8_t        name[8]; // 0x00
    BGSKeywordForm part;    // 0x08
    uint32_t       value;   // 0x28
    bool           flag2C;  // 0x2C
    bool           flag2D;  // 0x2D
    uint16_t       unk2E;   // 0x2E
    bool           flag30;  // 0x30
};

// Assignment.
Record& Record::operator=(const Record& other)
{
    BSFixedStringCS_operator_assign(name, other.name);
    part.Assign(&other.part);
    value = other.value;
    flag2C = other.flag2C;
    flag2D = other.flag2D;
    unk2E = other.unk2E;
    flag30 = other.flag30;
    return *this;
}
}   // namespace ns_BGSInstanceNamingRules_RuleData_operator_assign

// @f4 0x1402d3120  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:273
namespace ns_BGSInstanceNamingRules_GenerateName {
struct TESBoundObject;
struct BGSInstanceNamingRules;

struct TESBoundObject
{
    uint8_t pad0[0x1a];
    unsigned char cFormType;
};


struct RuleSet : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct StackObj30
{
    bool* m0;
    void** m8;
    TBO_InstanceData** m10;
    const BGSInstanceNamingRules* m18;
    const TESBoundObject* m20;
    void* m28;
    bool* m30;
};

struct BGSInstanceNamingRules
{
    uint8_t pad0[0x20];
    int m20;
    uint8_t pad24[0x4];
    RuleSet pRuleSetA[10];

    bool GenerateName(const TESBoundObject& arObj, TBO_InstanceData* apInstanceData, void* arOut) const;
};

void* TESForm_GetFormComponent(const void*, int);
int BGSInstanceNamingRules_lambda_95f940ff_operator_call(void*, void*);

bool BGSInstanceNamingRules::GenerateName(const TESBoundObject& arObj, TBO_InstanceData* apInstanceData, void* arOut) const
{
    bool bvalidName = false;
    if (apInstanceData == 0 || arObj.cFormType != m20)
    {
        return false;
    }

    void* pkeywordForm = apInstanceData->GetKeywordData();
    if (pkeywordForm == 0)
    {
        pkeywordForm = TESForm_GetFormComponent(&arObj, 0x44574b43);
        if (pkeywordForm == 0)
        {
            return bvalidName;
        }
    }

    for (int i = 0; i < 10; ++i)
    {
        bool bok = false;
        StackObj30 tmp4;
        tmp4.m0 = &bok;
        tmp4.m8 = &pkeywordForm;
        tmp4.m10 = &apInstanceData;
        tmp4.m18 = this;
        tmp4.m20 = &arObj;
        tmp4.m28 = arOut;
        tmp4.m30 = &bvalidName;

        const RuleSet& rules = pRuleSetA[i];
        void* begin = rules.size == 0 ? 0 : rules.data;
        void* end = rules.size == 0 ? 0 : (uint8_t*)rules.data + (uint64_t)rules.size * 0x38;
        for (void* cur = begin; cur != end; cur = (uint8_t*)cur + 0x38)
        {
            if (BGSInstanceNamingRules_lambda_95f940ff_operator_call(&tmp4, cur) != 1)
            {
                break;
            }
        }
    }

    return bvalidName;
}
}   // namespace ns_BGSInstanceNamingRules_GenerateName

// @f4 0x1402d32a0  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:251
namespace ns_BGSInstanceNamingRules_RuleSet_InsertNewData {
// One record of the sorted table. Only the 16-bit sort key is read here; the
// record is 0x38 bytes and the key sits at offset 0x2e.
struct TableRecord {
    uint8_t bytes00[0x2e];
    uint16_t key;
    uint8_t bytes30[8];
};

// The table: a heap block and its capacity, then the live element count.
struct RuleSet {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint32_t InsertNewData(uint16_t key);
};

void BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_Insert(RuleSet* table, uint32_t index);

// Finds where a key belongs in the sorted table, makes room for it and stores
// the key in the new record. Returns the record index.
uint32_t RuleSet::InsertNewData(uint16_t ausNewDataIndex)
{
    uint32_t index = 0;

    for (; index < base.size; ++index)
    {
        if (((TableRecord*)allocator.data)[index].key > ausNewDataIndex)
            break;
    }

    BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_Insert(this, index);
    ((TableRecord*)allocator.data)[index].key = ausNewDataIndex;
    return index;
}
}   // namespace ns_BGSInstanceNamingRules_RuleSet_InsertNewData

// @f4 0x1402d3310  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:384
namespace ns_BGSInstanceNamingRules_MergeWith {
// addr: 0x1402d3310

// src: PC_PDB_2019 0x1402d3310
// src: public symbol name, PC_PDB_2019 0x1402d3310
// BGSInstanceNamingRules::MergeWith: merges every rule of the source form's ten rule sets into this
// form's own sets, remembers the form it merged from and marks this form as changed.

// The form base of every game object; only its change notification is used here.
class TESForm
{
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual void Unused40();
    virtual void Unused48();
    virtual void Unused50();
    virtual void Unused58();
    virtual void Unused60();
    virtual void MarkChanged(uint32_t auiFlags);   // 0x68
    virtual void Unused70();

    uint8_t aucUnk08[0x18];   // 0x08
};


class BGSInstanceNamingRules;

// The capture of the rule merge visitor: the form to merge into and the rule set in progress.
struct RuleMergeContext
{
    BGSInstanceNamingRules* pForm;   // 0x00
    uint32_t* puiRuleSet;            // 0x08
};

class BGSInstanceNamingRules : public TESForm
{
public:
    // One naming rule of a rule set.
    struct RuleData
    {
        void* pName;      // 0x00
        void* pUnk08;     // 0x08
        void* pUnk10;     // 0x10
        void* pUnk18;     // 0x18
        void* pUnk20;     // 0x20
        uint32_t uiUnk28; // 0x28
        uint8_t bUnk2C;   // 0x2c
        uint8_t bUnk2D;   // 0x2d
        uint16_t usUnk2E; // 0x2e
        uint8_t bUnk30;   // 0x30
        uint8_t bUnk31;   // 0x31
        uint32_t uiUnk34; // 0x34
    };

    typedef BSTArray<RuleData, BSTArrayHeapAllocator> RuleSet;

    uint32_t eType;            // 0x20
    RuleSet pRuleSetA[10];     // 0x28
    BSTArray<BGSInstanceNamingRules const*, BSTArrayHeapAllocator> MergeSourceA;   // 0x118

    void BGSInstanceNamingRules_MergeWith(BGSInstanceNamingRules const& arSourceForm);   // MergeWith
};

// The save game manager, the singleton that decides whether a merge is recorded.
class BGSSaveLoadGame
{
public:
    uint8_t aucUnk00[0x360];   // 0x00
    uint32_t uiFlags360;       // 0x360
};

extern BGSSaveLoadGame* pSaveLoadGame;

// The rule merge visitor, one rule at a time; it returns 1 when the rule was taken.
int BGSInstanceNamingRules_lambda_586ec1f8_operator_call(RuleMergeContext& arContext, BGSInstanceNamingRules::RuleData const& arRule);

inline bool TestFlagBit(uint32_t auiFlags, uint32_t auiBit)
{
    return ((auiFlags >> auiBit) & 1) != 0;
}

void BGSInstanceNamingRules::BGSInstanceNamingRules_MergeWith(BGSInstanceNamingRules const& arSourceForm)
{
    uint32_t uiruleset = 0;
    if (uiruleset < 10)
    {
        RuleMergeContext kContext = { this, &uiruleset };
        do
        {
            RuleSet const& kRuleSet = arSourceForm.pRuleSetA[uiruleset];
            RuleData const* pRule = kRuleSet.size == 0 ? nullptr : static_cast<RuleData const*>(kRuleSet.data);
            RuleData const* pRuleEnd = kRuleSet.size == 0 ? nullptr : static_cast<RuleData const*>(kRuleSet.data) + kRuleSet.size;
            while (pRule != pRuleEnd)
            {
                if (BGSInstanceNamingRules_lambda_586ec1f8_operator_call(kContext, *pRule) != 1)
                    break;
                ++pRule;
            }
        } while (++uiruleset < 10);
    }

    // Bit 1 of the save manager's flag word: merges are not recorded while it is set.
    if (!TestFlagBit(pSaveLoadGame->uiFlags360, 1))
    {
        BSTArray<BGSInstanceNamingRules const*, BSTArrayHeapAllocator>& kSources = MergeSourceA;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(&kSources);
        uint32_t uiIndex = kSources.BSTArrayBase::AddUninitialized(kFunctor, kSources.capacity,
            sizeof(BGSInstanceNamingRules const*));
        BGSInstanceNamingRules const** ppItem =
            &static_cast<BGSInstanceNamingRules const**>(kSources.data)[uiIndex];
        if (ppItem)
            *ppItem = &arSourceForm;

        MarkChanged(0x80000000);
    }
}
}   // namespace ns_BGSInstanceNamingRules_MergeWith

// @f4 0x1402d3420  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:410
void BGSSaveGameBuffer_SaveFormID_TESForm(void* stream, void* elem, int flag);
void BGSSaveGameBuffer_SaveVariableSizedValue(void* stream, uint32_t count);

class BGSInstanceNamingRules {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void SaveGame(void* stream);

    char pad08[0x110];
    BSTArrayHeapAllocator storage;
    BSTArrayBase countInfo;
};
void BGSInstanceNamingRules::SaveGame(void* stream)
{
    BSTArrayHeapAllocator* arr = &storage;
    uint32_t count = arr ? countInfo.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(stream, count);
    size_t offset = 0;
    for (uint32_t i = 0; i < count; ++i, offset += sizeof(void*))
        BGSSaveGameBuffer_SaveFormID_TESForm(stream, *reinterpret_cast<void**>(static_cast<char*>(storage.data) + offset), 0);
}

// @f4 0x1402d34a0  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:417
#pragma push_macro("LocalBGSInstanceNamingRules")
#pragma push_macro("LocalBGSLoadFormBuffer")
#pragma push_macro("LocalBGSLoadFormData")
#pragma push_macro("LocalBGSLoadGameBuffer")
#pragma push_macro("LocalBSTArray")
#pragma push_macro("LocalTESForm")
namespace ns_BGSInstanceNamingRules_LoadGame {
// addr: 0x1402d34a0
// src: PC_PDB_2019 0x1402d34a0
// src: public symbol BGSInstanceNamingRules::LoadGame

#define LocalTESForm TESForm
#define LocalBGSInstanceNamingRules BGSInstanceNamingRules
#define LocalBGSLoadGameBuffer BGSLoadGameBuffer
#define LocalBGSLoadFormData BGSLoadFormData
#define LocalBGSLoadFormBuffer BGSLoadFormBuffer
#define LocalBSTArray BSTArray

class TESForm
{
public:
	virtual ~TESForm();
	static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class LocalBGSLoadGameBuffer
{
public:
	unsigned int LoadVariableSizedValue();
	bool LoadFormID(unsigned int& aruiFormID);

	template <class T>
	bool LoadFormID(T*& arpForm)
	{
		unsigned int uiFormID = 0;
		bool bResult = LoadFormID(uiFormID);
		arpForm = dynamic_cast<T*>(TESForm::GetFormByNumericID(uiFormID));
		return bResult;
	}
};

class LocalBGSLoadFormData
{
public:
	char pad[40];
};

class BGSLoadFormBuffer : public LocalBGSLoadGameBuffer, public LocalBGSLoadFormData
{
};

template <class T, class Allocator>
class LocalBSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	bool SetSize(unsigned int auiSize);

	T* GetBuffer()
	{
		return static_cast<T*>(data);
	}

	T& operator[](unsigned int auiIndex)
	{
		return GetBuffer()[auiIndex];
	}
};

class BGSInstanceNamingRules : public TESForm
{
public:
	virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

	char pad_0008[0x118 - 0x08];
	LocalBSTArray<const BGSInstanceNamingRules*, BSTArrayHeapAllocator> MergeSourceA;
};

void BGSInstanceNamingRules::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
	unsigned int uiCount = apLoadGameBuffer->LoadVariableSizedValue();
	MergeSourceA.SetSize(uiCount);

	for (unsigned int i = 0; i < uiCount; ++i)
	{
		apLoadGameBuffer->LoadFormID(MergeSourceA[i]);
	}
}
}   // namespace ns_BGSInstanceNamingRules_LoadGame
#pragma pop_macro("LocalBGSInstanceNamingRules")
#pragma pop_macro("LocalBGSLoadFormBuffer")
#pragma pop_macro("LocalBGSLoadFormData")
#pragma pop_macro("LocalBGSLoadGameBuffer")
#pragma pop_macro("LocalBSTArray")
#pragma pop_macro("LocalTESForm")

// @f4 0x1402d3550  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:424
namespace ns_BGSInstanceNamingRules_InitLoadGame {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// The buffer a saved form is read from.  src: modding community (Buffout 4 PDB)
class BGSLoadFormBuffer;

// The rules that name an object from its mods.  src: RTTI
class BGSInstanceNamingRules {
public:
    // BGSInstanceNamingRules::MergeWith  // src: modding community (Buffout 4 PDB)
    void BGSInstanceNamingRules_MergeWith(BGSInstanceNamingRules& other);
    // BGSInstanceNamingRules::InitLoadGame  // src: modding community (Buffout 4 PDB)
    void InitLoadGame(BGSLoadFormBuffer* buffer);

    uint8_t pad000[0x118];  // src: reasoned (the merged rules start at +0x118)
    PointerArray<BGSInstanceNamingRules> mergeRules;
};

// Merges in every rules object of the list.
void BGSInstanceNamingRules::InitLoadGame(BGSLoadFormBuffer*)
{
    for (BGSInstanceNamingRules* rules : mergeRules) {
        if (rules) {
            BGSInstanceNamingRules_MergeWith(*rules);
        }
    }
}
}   // namespace ns_BGSInstanceNamingRules_InitLoadGame

// @f4 0x1402d35c0  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:438
namespace ns_BGSInstanceNamingRules_Revert {
// Releases the array's entries.  src: traced callee
extern "C" void BGSInstanceNamingRules_ForEachRuleSet_lambda_915ea2a9(void* self, void* pOut);

// The instance naming rules.  src: RTTI (BGSInstanceNamingRules)
struct BGSInstanceNamingRules {
    uint8_t m_pad000[0x118];
    BSTArrayHeapAllocator m_allocator;   // +0x118
    BSTArrayBase m_base;                 // +0x128
};

// Releases the rule array.  src: RTTI (BGSInstanceNamingRules, virtual slot 21)
void BGSInstanceNamingRules_Revert(BGSInstanceNamingRules* self)
{
    uint64_t uOut;
    BGSInstanceNamingRules_ForEachRuleSet_lambda_915ea2a9(self, &uOut);

    BSTArrayHeapAllocator* pAllocator = &self->m_allocator;
    if (pAllocator->data) {
        pAllocator->Deallocate();
        ((BSTArrayBase*)((char*)pAllocator + 0x10))->size = 0;
    }
}
}   // namespace ns_BGSInstanceNamingRules_Revert

// @f4 0x1402d3610  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:60
namespace ns_BGSInstanceNamingRules_lambda_bc039cda_operator_call {
class BGSKeywordForm
{
public:
    virtual void unknown000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(void* source);
};

struct Entry
{
    uint8_t unknown000[8];
    BGSKeywordForm element;
    uint8_t InitializeDataComponent[0x28];
};

struct ItemArray
{
    Entry* entries;
    uint8_t GetFormComponentType[8];
    uint32_t count;
};

class Processor
{
public:
    uint32_t BGSInstanceNamingRules_lambda_bc039cda_operator_call(ItemArray* array);
    void* source;
};

uint32_t Processor::BGSInstanceNamingRules_lambda_bc039cda_operator_call(ItemArray* arRuleSet)
{
    Entry* begin = arRuleSet->count == 0 ? 0 : arRuleSet->entries;
    Entry* end = arRuleSet->count == 0 ? 0 : arRuleSet->entries + arRuleSet->count;
    for (Entry* entry = begin; entry != end; ++entry)
    {
        entry->element.InitComponent(source);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSInstanceNamingRules_lambda_bc039cda_operator_call

// @f4 0x1402d3690  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:62
namespace ns_BGSInstanceNamingRules_lambda_76c3c6ee_operator_call {
// The handler interface whose fourth slot is invoked.
struct BGSKeywordForm
{
    virtual void slot0();     // 0x00
    virtual void slot1();     // 0x08
    virtual void slot2();     // 0x10
    virtual void slot3();     // 0x18
    virtual void slot4(void* value);   // 0x20
};

// The second input embeds the handler at +0x08.
struct Holder
{
    unsigned char pad08[8];
    BGSKeywordForm handler;          // 0x08
};

// The first input's first member points at a node with a value.
struct Node
{
    void* value;              // 0x00
};

struct Source
{
    Node* node;               // 0x00
};

// Forwards the source value to the holder's handler.
extern "C" int32_t BGSInstanceNamingRules_lambda_76c3c6ee_operator_call(Source* source, Holder* arRuleData)
{
    arRuleData->handler.slot4(source->node->value);
    return BSContainer::Continue;
}
}   // namespace ns_BGSInstanceNamingRules_lambda_76c3c6ee_operator_call

// @f4 0x1402d36c0  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:78
namespace ns_BGSInstanceNamingRules_lambda_d40a7e52_operator_call {
void BGSKeywordForm_dtor(uint64_t);
void BSFixedStringCS_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

uint64_t BGSInstanceNamingRules_lambda_d40a7e52_operator_call(uint64_t self,int64_t *arRuleSet)

{
  int64_t value1;
  uint64_t value2;

  value1 = *arRuleSet;
  if (value1 != 0) {
    if (*(uint32_t *)(arRuleSet + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(arRuleSet + 2);
      do {
        BGSKeywordForm_dtor((uint64_t)(value1 + 8));
        BSFixedStringCS_dtor((uint64_t)(value1));
        value1 = value1 + 0x38;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(arRuleSet));
    *(uint32_t *)(arRuleSet + 2) = 0;
  }
  return BSContainer::Continue;
}
}   // namespace ns_BGSInstanceNamingRules_lambda_d40a7e52_operator_call

// @f4 0x1402d3730  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:78
namespace ns_BGSInstanceNamingRules_lambda_d40a7e52_helper_func_cdecl {
// Payload of an entry; torn down by BGSKeywordForm_dtor.
struct EntryData
{
    uint8_t bytes[0x30];
};

void BGSKeywordForm_dtor(EntryData* data);
void BSFixedStringCS_dtor(FixedString* name);

// A named 0x38-byte array element.
struct NamedEntry
{
    FixedString name;  // 0x00
    EntryData data;    // 0x08

    ~NamedEntry()
    {
        BGSKeywordForm_dtor(&data);
        BSFixedStringCS_dtor(&name);
    }
};

// BSTArray<NamedEntry>: the shared heap block followed by the element count.
struct RuleSet : BSTArrayHeapAllocator, BSTArrayBase
{
    NamedEntry* items() const { return static_cast<NamedEntry*>(data); }

    int BGSInstanceNamingRules_lambda_d40a7e52_helper_func_cdecl();
};

// Destroys count elements starting at elements.
inline void DestroyElements(NamedEntry* elements, uint32_t count)
{
    for (uint32_t index = 0; index < count; ++index)
        elements[index].~NamedEntry();
}

// Destroys every element and frees the block; always reports success.
int RuleSet::BGSInstanceNamingRules_lambda_d40a7e52_helper_func_cdecl()
{
    if (data)
    {
        DestroyElements(items(), size);
        Deallocate();
        size = 0;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSInstanceNamingRules_lambda_d40a7e52_helper_func_cdecl

// @f4 0x1402d3a70  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:298
namespace ns_BGSInstanceNamingRules_lambda_ce548e73_operator_call {
struct BGSKeywordForm
{
    virtual void unknown000();
    virtual bool GetFormComponentType(void* context, void* value);
};

struct VirtualTarget
{
    uint8_t unknown000[0x8];
    BGSKeywordForm object;
};

struct Holder
{
    VirtualTarget* target;
};

struct Object
{
    uint8_t* result;
    Holder* holder;
    void** argument;
};

bool BGSInstanceNamingRules_lambda_ce548e73_operator_call(Object* object, void* apKeyword)
{
    Holder* holder = object->holder;
    VirtualTarget* target = holder->target;
    bool succeeded = target->object.GetFormComponentType(apKeyword, *object->argument);
    *object->result = succeeded;
    return *object->result != 0;
}
}   // namespace ns_BGSInstanceNamingRules_lambda_ce548e73_operator_call

// @f4 0x1402d3ad0  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:388
namespace ns_BGSInstanceNamingRules_lambda_586ec1f8_operator_call {
struct BGSKeywordForm {
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk28();
    virtual void Assign(const BGSKeywordForm* other);
    uint8_t unk08Fields[0x18];
};

struct Entry {
    void* ref;
    BGSKeywordForm payload;
    uint32_t unk28;
    uint8_t unk2c;
    uint8_t unk2d;
    uint16_t key;
    uint8_t flag;
};

class Table : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;
};

struct Container {
    uint8_t unk00[0x28];
    Table tables[1];
};

struct Owner {
    Container* container;
    uint32_t* tableIndex;
};

extern "C" void BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_Insert(Table* table, uint32_t index);
extern "C" void BSFixedStringCS_operator_assign(void** dest, void** source);

// src: PC_PDB_2019 0x1402d3ad0
int BGSInstanceNamingRules_lambda_586ec1f8_operator_call(Owner* owner, Entry* arSourceData)
{
    uint16_t key = arSourceData->key;
    uint32_t index = 0;
    Table* table = &owner->container->tables[*owner->tableIndex];
    uint32_t count = table->base.size;
    for (; index < count; ++index) {
        if (((Entry*)table->data)[index].key > key)
            break;
    }
    BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_Insert(table, index);
    ((Entry*)table->data)[index].key = key;

    uint32_t tableNumber = *owner->tableIndex;
    Table* current = &owner->container->tables[tableNumber];
    uint64_t scaled = (uint64_t)tableNumber * 3;
    if (index < *(uint32_t*)((uint8_t*)owner->container + scaled * 8 + 0x38)) {
        Entry* slot = (Entry*)(*(uintptr_t*)((uint8_t*)owner->container + scaled * 8 + 0x28) + (uintptr_t)index * 0x38);
        BSFixedStringCS_operator_assign(&slot->ref, &arSourceData->ref);
        slot->payload.Assign(&arSourceData->payload);
        slot->unk28 = arSourceData->unk28;
        slot->unk2c = arSourceData->unk2c;
        slot->unk2d = arSourceData->unk2d;
        slot->key = arSourceData->key;
        slot->flag = arSourceData->flag;
        Table* last = &owner->container->tables[*owner->tableIndex];
        ((Entry*)last->data)[index].flag = 1;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSInstanceNamingRules_lambda_586ec1f8_operator_call

// @f4 0x1402d3bf0  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:427
namespace ns_BGSInstanceNamingRules_lambda_aa119120_operator_call {
class BGSInstanceNamingRules; // src: PDB 1.10.155

void BGSInstanceNamingRules_MergeWith(BGSInstanceNamingRules* apTarget, const BGSInstanceNamingRules* apSource);

// Closure run for every rule set while merging; captures the rule set it merges into.
// src: PDB 1.10.155 (lambda_aa119120cd2552c89cbe341dd0beed52)
struct lambda_aa119120cd2552c89cbe341dd0beed52
{
	BGSInstanceNamingRules* pTarget;

	__int64 operator()(const BGSInstanceNamingRules* apSource) const;
};

// Merges another rule set into the captured one and reports the walk as continuing.
__int64 lambda_aa119120cd2552c89cbe341dd0beed52::operator()(const BGSInstanceNamingRules* apSource) const
{
	if (apSource != nullptr)
		BGSInstanceNamingRules_MergeWith(pTarget, apSource);
	return 1;
}
}   // namespace ns_BGSInstanceNamingRules_lambda_aa119120_operator_call

// @f4 0x1402d3c20  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:440
namespace ns_BGSInstanceNamingRules_lambda_915ea2a9_operator_call {
// addr: 0x1402d3c20

// src: public symbol name, PC_PDB_2019 0x1402d3c20
// <lambda_915ea2a94c5821c3c3831bc98b3d0a1c>::operator() (Shared/TESForms/Gameplay/BGSInstanceNamingRules.cpp):
// removes every rule marked for removal from one rule set.

namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum LocalForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>, only what this function uses)
template <class T, class Allocator>
class LocalBSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 (iterator over the array's items)
    class LocalIterator
    {
    public:
        LocalIterator(LocalBSTArray& arArray, unsigned int auiIndex) : pItem(arArray.size == 0 ? 0 : (T*)arArray.data + auiIndex) {}
        LocalIterator(LocalBSTArray& arArray) : pItem(arArray.size == 0 ? 0 : (T*)arArray.data + arArray.size) {}
        ~LocalIterator() {}

        bool operator!=(const LocalIterator& aOther) const { return pItem != aOther.pItem; }
        T* operator->() const { return pItem; }
        LocalIterator& operator++()
        {
            ++pItem;
            return *this;
        }

        T* pItem;
    };

    // BSTArray::Remove
    void BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_Remove(unsigned int auiIndex, unsigned int auiCount) throw();
};

// src: PC_PDB_2019
class LocalBGSInstanceNamingRules
{
public:
    // src: PC_PDB_2019 (one naming rule, only what this function uses)
    class RuleData
    {
    public:
        char pad00[0x30];
        bool bRemove;    // 30
        char pad31[0x7];
    };
};

typedef LocalBSTArray<LocalBGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator> RuleDataArray;

// src: PC_PDB_2019 (the lambda object, it captures nothing used here)
class Lambda
{
public:
    BSContainer::LocalForEachResult BGSInstanceNamingRules_lambda_915ea2a9_operator_call(RuleDataArray& arRuleSet) const;
};

BSContainer::LocalForEachResult Lambda::BGSInstanceNamingRules_lambda_915ea2a9_operator_call(RuleDataArray& arRuleSet) const
{
    RuleDataArray::LocalIterator it(arRuleSet, 0);
    while (true && it != RuleDataArray::LocalIterator(arRuleSet)) {
        if (it->bRemove) {
            unsigned int uiIndex = (unsigned int)(it.pItem - (LocalBGSInstanceNamingRules::RuleData*)arRuleSet.data);
            arRuleSet.BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_Remove(uiIndex, 1);
            it = RuleDataArray::LocalIterator(arRuleSet, uiIndex);
        } else {
            ++it;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BGSInstanceNamingRules_lambda_915ea2a9_operator_call

// @f4 0x1402d3d60  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:463
namespace ns_BGSInstanceNamingRulesUtils_WriteToBuffer {
// Current write position inside the shared instance-naming buffer.
extern char* BGSInstanceNamingRulesUtils_pCurrentTarget;

// Appends a piece of text to the shared instance-naming buffer, taking the
// length from the source when the caller passes none. Provenance: reasoned
// name from the nearby BGSInstanceNamingRules symbols.
void BGSInstanceNamingRulesUtils_WriteToBuffer(const char* apSource, rsize_t auiSourceLen,
                   bool abPrefixWithDelimiter)
{
    char* pcDestination;

    if (abPrefixWithDelimiter) {
        *BGSInstanceNamingRulesUtils_pCurrentTarget = 9;
        pcDestination = ++BGSInstanceNamingRulesUtils_pCurrentTarget;
    } else {
        pcDestination = BGSInstanceNamingRulesUtils_pCurrentTarget;
    }

    if (auiSourceLen == 0)
        auiSourceLen = strlen(apSource);

    memcpy_s(pcDestination, auiSourceLen, apSource, auiSourceLen);
    BGSInstanceNamingRulesUtils_pCurrentTarget += auiSourceLen;
}
}   // namespace ns_BGSInstanceNamingRulesUtils_WriteToBuffer

// @f4 0x1402d3de0  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:496
namespace ns_BGSInstanceNamingRules_lambda_24a47a5a_operator_call {
// <lambda_24a47a5a9de3211060debabf5c36fa47>::operator()  // src: PDB 1.10.155
// Walks every rule of the ten instance-naming rule sets and stops as soon as
// the per-rule visitor reports that it no longer wants entries.

// BGSInstanceNamingRules::RuleData (56 bytes)  // src: PDB 1.10.155
struct RuleData
{
    char data[0x38];
};

// BGSInstanceNamingRules::RuleSet (BSTArray<RuleData, BSTArrayHeapAllocator>)  // src: PDB 1.10.155
struct RuleSet : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct BGSInstanceNamingRules
{
    char pad00[0x1a];
    unsigned char cFormType;   // 0x1a  src: PDB 1.10.155 (TESForm::cFormType)
    char pad1B[0x0d];
    RuleSet pRuleSetA[10];     // 0x28  src: PDB 1.10.155
};

struct TESForm
{
    void* __vftable;  // 0x00
};

// The state handed to each per-rule visitor.  src: reasoned
struct RulePieceVisit
{
    BGSInstanceNamingRules** ppInr;      // 0x00
    unsigned int* puiCurrentPiece;       // 0x08
    void* __vftable;                     // 0x10
};

// <lambda_eec7ad35124284c478f03556ad053f99>::operator()  // src: PDB 1.10.155
int BGSInstanceNamingRules_lambda_eec7ad35_operator_call(RulePieceVisit* apVisit, RuleData* apData);

int BGSInstanceNamingRules_lambda_24a47a5a_operator_call(TESForm* apForm, BGSInstanceNamingRules* apRules)
{
    unsigned int uiCurrentPiece = 0;
    if (apRules != nullptr && apRules->cFormType == 0x93)
    {
        BGSInstanceNamingRules* pInr = apRules;
        do
        {
            RulePieceVisit visit;
            visit.ppInr = &pInr;
            visit.puiCurrentPiece = &uiCurrentPiece;
            visit.__vftable = apForm->__vftable;

            RuleSet& rules = pInr->pRuleSetA[uiCurrentPiece];
            RuleData* pBuffer;
            if (rules.size == 0)
                pBuffer = nullptr;
            else
                pBuffer = static_cast<RuleData*>(rules.data);
            RuleData* pEnd;
            if (rules.size == 0)
                pEnd = nullptr;
            else
                pEnd = static_cast<RuleData*>(rules.data) + rules.size;
            for (; pBuffer != pEnd; ++pBuffer)
            {
                if (BGSInstanceNamingRules_lambda_eec7ad35_operator_call(&visit, pBuffer) != 1)
                    break;
            }
        } while (++uiCurrentPiece != 10);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSInstanceNamingRules_lambda_24a47a5a_operator_call

// @f4 0x1402d3ef0  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:505
namespace ns_BGSInstanceNamingRules_lambda_eec7ad35_operator_call {
// Writes one tab-separated text line for a record (form name, editor text,
// id, number, localized text, list entry, kind name, value) into a scratch
// buffer and sends it to the output stream, then a line break.


extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

class BSString
{
public:
    BSString() : data(0), size(0), capacity(0) {}
    char*    data;
    uint16_t size;
    uint16_t capacity;
};

int FormatBSString(BSString* out, const char* fmt, ...);
extern "C" __declspec(dllimport) char* _itoa(int value, char* buffer, int radix);
int FormatTextBuffer(char* buffer, uint64_t size, const char* fmt, ...);

namespace detail
{
    template <class T, bool I>
    class BSFixedString
    {
    public:
        void* data;
    };
}

const char* GetTextAfterLocalizationId(const detail::BSFixedString<char, true>& text);

struct ScrapBuffer
{
    char* data;
};

void MemoryManager_AutoScrapBuffer_ctor_uint64(ScrapBuffer* buffer, uint64_t size, uint32_t alignment);
void MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);

class BridgeI
{
public:
    virtual uint32_t GetCount();
    virtual void GetPropertyIndex(); virtual void GetPropertyName(); virtual void GetPropertyDisplayName();
    virtual void GetPropertyDisplayNameGS(); virtual void GetPropertyDisplayScale(); virtual void GetPropertyHigherIsBad();
    virtual const char* GetName(uint32_t index);   // +0x38
};

class IFormFactory
{
public:
    virtual void v00(); virtual void Create(); virtual void GetFormName(); virtual void GetFormID();
    virtual void GetObjectName(); virtual void GetObjectType(); virtual void GetObjectCategory();
    virtual BridgeI* GetList();                    // +0x38
};

class NamedObject
{
public:
    virtual void v00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void v05(); virtual void v06(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void v50(); virtual void v51();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual uint32_t GetNameLength();               // +0x1C8
    virtual const char* GetName();                  // +0x1D0

    void*    owner;
    void*    files;
    uint64_t flags;
    uint8_t  kind;                                  // +0x20
};

class Stream
{
public:
    virtual void v00(); virtual void DoOpen(); virtual void DoClose(); virtual void DoGetKey();
    virtual void DoGetInfo(); virtual void DoClone(); virtual void DoRead(); virtual void DoReadAt();
    virtual void Write(const void* data, uint64_t size, uint64_t* written);   // +0x40

    uint32_t uiTotalSize;
    uint32_t uiFlags;                                 // +0x0C
};

struct OutFile
{
    Stream* stream;
};

struct LineContext
{
    NamedObject** object;
    uint32_t*     id;
    OutFile*      file;
};

struct RecordSub
{
    void*     vtable;
    void*     owner;
    void**    entries;
    uint32_t  entryCount;
};

struct Record
{
    detail::BSFixedString<char, true> text;   // +0x00
    RecordSub sub;                            // +0x08
    float     value;                          // +0x28
    uint8_t   entryIndex;                     // +0x2C
    uint8_t   kindIndex;                      // +0x2D
    uint16_t  number;                         // +0x2E
};

extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern char* BGSInstanceNamingRulesUtils_pCurrentTarget;
extern const char* BGSInstanceNamingRulesUtils_OperatorTextA[];
extern "C" const char str_u[];
extern "C" const char str_empty[];
extern "C" const char str_empty_19[];
extern "C" const char str_empty_20[];

const char* TESDataHandler_GetFormName(void* handler, uint8_t kind);
IFormFactory* IFormFactory_GetFormFactory(uint8_t kind);
void BGSKeywordForm_ForEachKeyword_lambda_58078e5e(RecordSub* sub, bool* out);

static inline void AddText(const char* text, uint64_t length)
{
    if (!length)
        length = strlen(text);
    memcpy_s(BGSInstanceNamingRulesUtils_pCurrentTarget, length, text, length);
    BGSInstanceNamingRulesUtils_pCurrentTarget += length;
}

static inline void AddField(const char* text, uint64_t length)
{
    *BGSInstanceNamingRulesUtils_pCurrentTarget = '\t';
    ++BGSInstanceNamingRulesUtils_pCurrentTarget;
    AddText(text, length);
}

static inline char* FormatValue(float number)
{
    BSString text;
    FormatBSString(&text, "%.4f", (double)number);
    return text.data;
}

int BGSInstanceNamingRules_lambda_eec7ad35_operator_call(LineContext* context, Record* record)
{
    uint64_t uibytesWritten;
    ScrapBuffer buff;
    char priorityAsString[8];
    MemoryManager_AutoScrapBuffer_ctor_uint64(&buff, 0x200, 8);
    BGSInstanceNamingRulesUtils_pCurrentTarget = buff.data;

    uint8_t kind = (*context->object)->kind;
    AddText(TESDataHandler_GetFormName(BSTSingletonSDMBase_pinstanceS_TESDataHandler, kind), 0);
    uint64_t length = (*context->object)->GetNameLength();
    AddField((*context->object)->GetName(), length);

    char idText[4] = { 0 };
    FormatTextBuffer(idText, 4, str_u, *context->id);
    AddField(idText, 0);

    _itoa(record->number, priorityAsString, 10);
    AddField(priorityAsString, 0);

    AddField(GetTextAfterLocalizationId(record->text), 0);

    IFormFactory* owner = IFormFactory_GetFormFactory((*context->object)->kind);
    BridgeI* list;
    uint32_t index;
    if (owner && (list = owner->GetList()) != 0 && (index = record->entryIndex) < list->GetCount())
    {
        AddField(list->GetName(index), 0);
        AddField(BGSInstanceNamingRulesUtils_OperatorTextA[record->kindIndex], 0);
        char* data = FormatValue(record->value);
        AddField(data ? data : str_empty, 0);
        if (data)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
        }
    }
    else
    {
        AddField(str_empty_19, 1);
        AddField(str_empty_19, 1);
        AddField(str_empty_19, 1);
    }

    bool extra;
    BGSKeywordForm_ForEachKeyword_lambda_58078e5e(&record->sub, &extra);

    uibytesWritten = 0;
    Stream* stream = context->file->stream;
    if (stream->uiFlags & 1)
        stream->Write(buff.data, BGSInstanceNamingRulesUtils_pCurrentTarget - buff.data, &uibytesWritten);
    stream = context->file->stream;
    if (stream->uiFlags & 1)
        stream->Write(str_empty_20, 2, &uibytesWritten);

    MemoryManager_AutoScrapBuffer_dtor(&buff);
    return BSContainer::Continue;
}
}   // namespace ns_BGSInstanceNamingRules_lambda_eec7ad35_operator_call

// @f4 0x1402d43f0  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:555
namespace ns_BGSInstanceNamingRules_lambda_58078e5e_operator_call {
struct SerializedValue;
struct StringValue;

struct StringValueDispatch
{
    void (*otherOperations[57])();
    uint32_t (*length)(StringValue* value);
    const char* (*text)(StringValue* value);
};

struct StringValue
{
    const StringValueDispatch* dispatch;
};

extern unsigned char* BGSInstanceNamingRulesUtils_pCurrentTarget;

int BGSInstanceNamingRules_lambda_58078e5e_operator_call(SerializedValue*, StringValue* apKeyword)
{
    size_t length = apKeyword->dispatch->length(apKeyword);
    const char* text = apKeyword->dispatch->text(apKeyword);

    const unsigned char stringTag = 9;
    *BGSInstanceNamingRulesUtils_pCurrentTarget = stringTag;
    ++BGSInstanceNamingRulesUtils_pCurrentTarget;

    if (!length)
    {
        length = strlen(text);
    }
    memcpy_s(BGSInstanceNamingRulesUtils_pCurrentTarget, length, text, length);
    BGSInstanceNamingRulesUtils_pCurrentTarget += length;
    return BSContainer::Continue;
}
}   // namespace ns_BGSInstanceNamingRules_lambda_58078e5e_operator_call

// @f4 0x1402d44b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSInstanceNamingRules_lambda_6ff90282_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSInstanceNamingRules_lambda_6ff90282_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSInstanceNamingRules_lambda_6ff90282_operator_call

// @f4 0x1402d4540  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSInstanceNamingRules_lambda_18902e5b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSInstanceNamingRules_lambda_18902e5b_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSInstanceNamingRules_lambda_18902e5b_operator_call

// @f4 0x1402d4560  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSInstanceNamingRules_lambda_18902e5b_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x1402d4590  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BGSInstanceNamingRules {
// `vftable' of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
extern "C" const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
// `vftable' of BSTArrayBase::IAllocatorFunctor  // src: PDB 1.10.155
extern "C" const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];

struct TESFile;  // src: PDB 1.10.155






// BGSInstanceNamingRules::RuleData  // src: PDB 1.10.155
struct RuleData
{
    BGSLocalizedString strText;             // 0x00
    BGSKeywordForm KeywordList;             // 0x08
    float fCompareVal;                      // 0x28
    uint8_t ucPropertyBridgeArrayIndex;     // 0x2c
    uint8_t ucOperator;                     // 0x2d
    uint16_t usIndex;                       // 0x2e
    bool bRevert;                           // 0x30
};

// BGSInstanceNamingRules::RuleSet : BSTArray<RuleData,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct RuleSet : BSTArrayHeapAllocator, BSTArrayBase
{
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct RuleSetFunctor
{
    const void* vftable;
    BSTArrayHeapAllocator* allocator;
};

// BGSLocalizedString::BGSLocalizedString  // src: PDB 1.10.155
void BGSLocalizedString_ctor(void* self);
// BGSKeywordForm::BGSKeywordForm  // src: PDB 1.10.155
void BGSKeywordForm_ctor(void* self);
// BGSLocalizedString::LoadChunk  // src: PDB 1.10.155
void BGSLocalizedString_LoadChunk(void* self, TESFile& file);

// BSTArray<BGSInstanceNamingRules::RuleData,BSTArrayHeapAllocator>::Add<TESFile &>  // src: PDB 1.10.155
uint32_t BSTArray_Add_BGSInstanceNamingRules(RuleSet* rules, TESFile& aP0)
{
    RuleSetFunctor functor;
    functor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = rules;

    uint32_t index = rules->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), rules->capacity,
        sizeof(RuleData));
    functor.vftable = BSTArrayBase_IAllocatorFunctor_vftable;

    if (index != 0xFFFFFFFFu)
    {
        RuleData* pData = static_cast<RuleData*>(rules->data) + index;
        if (pData != nullptr)
        {
            BGSLocalizedString_ctor(&pData->strText);
            BGSKeywordForm_ctor(&pData->KeywordList);
            pData->ucPropertyBridgeArrayIndex = 0xFF;
            pData->ucOperator = 0;
            pData->usIndex = 0x2710;
            pData->bRevert = false;
            pData->fCompareVal = 0.0f;
            BGSLocalizedString_LoadChunk(&pData->strText, aP0);
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BGSInstanceNamingRules

// @f4 0x1402d4900  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BGSInstanceNamingRules {

// A string handle that is copied through the string pool.  // src: PDB 1.10.155
class BSFixedStringCS
{
public:
    BSFixedStringCS& operator=(const BSFixedStringCS& arOther);   // 0x141b42850

    BSStringPool::Entry* pData;   // 0x00
};

// A localized string, as the rule text of a naming rule.  // src: PDB 1.10.155
struct BGSLocalizedString
{
    BSFixedStringCS StringData;   // 0x00
};

// The keyword list a naming rule tests.  // src: PDB 1.10.155
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    // A keyword form is copied through the component's own virtual copy.  // src: reasoned
    BGSKeywordForm& operator=(const BGSKeywordForm& arOther)
    {
        CopyComponent(&const_cast<BGSKeywordForm&>(arOther));
        return *this;
    }

    BGSKeyword** pKeywordsA;       // 0x10
    unsigned int uiNumKeywords;    // 0x18
};

// The naming rules of a form: per rule a text, its keywords and the value it compares.  // src: PDB 1.10.155
class BGSInstanceNamingRules
{
public:
    class RuleData
    {
    public:
        BGSLocalizedString strText;               // 0x00
        BGSKeywordForm KeywordList;               // 0x08
        float fCompareVal;                        // 0x28
        uint8_t ucPropertyBridgeArrayIndex;       // 0x2c
        uint8_t ucOperator;                       // 0x2d
        uint16_t usIndex;                         // 0x2e
        bool bRevert;                             // 0x30
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apEntry) : pEntry(apEntry) {}

        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arRhs) const { return pEntry != arRhs.pEntry; }

        const T* pEntry;
    };

    const_iterator begin() const
    {
        const T* first = 0;
        if (size)
            first = static_cast<const T*>(this->data);
        return const_iterator(first);
    }

    const_iterator end() const
    {
        const T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<const T*>(this->data) + size;
        return const_iterator(last);
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// Copies every rule into the destination array, growing it only when its buffer is too small.
// src: PC_PDB_2019 0x1402d4900
template <>
template <>
bool BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::CopyTo<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>(BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (const BGSInstanceNamingRules::RuleData& rItem : *this)
        {
            arDestArray[uiIndex++] = rItem;
        }
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size
            || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BGSInstanceNamingRules::RuleData)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (const BGSInstanceNamingRules::RuleData& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                {
                    arDestArray[uiIndex++] = rItem;
                }
                else
                {
                    arDestArray.Add(rItem);
                }
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_BGSInstanceNamingRules

// @f4 0x1402d4ab0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_586ec1f8 {
struct ClipEntry
{
    uint64_t clipHandle;
    void* controllerVtable;
    uint64_t controllerState;
    uint64_t controllerFlags;
    uint64_t controllerData;
    uint32_t clipFlags;
    bool looping;
    bool enabled;
    uint16_t priority;
    bool inserted;
};

struct ClipArray
{
    ClipEntry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

struct ClipCollector;
int BGSInstanceNamingRules_lambda_586ec1f8_operator_call(ClipCollector* collector, const ClipEntry& entry);

int BSTArray_ForEach_lambda_586ec1f8(const ClipArray& clips, ClipCollector* functor)
{
    ClipEntry* end = 0;
    ClipEntry* entry = end;
    if (clips.count)
    {
        entry = clips.entries;
        end = entry + clips.count;
    }

    int result = 1;
    for (; entry != end; ++entry)
    {
        const int visitResult = BGSInstanceNamingRules_lambda_586ec1f8_operator_call(functor, *entry);
        result = visitResult;
        if (visitResult != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_586ec1f8

// @f4 0x1402d4b20  bscore/BSTArray.h:700
struct Event;
struct EventHandle
{
    Event** event;
};

struct EventGroup
{
    virtual void DispatchSlot0();
    virtual void DispatchSlot1();
    virtual void DispatchSlot2();
    virtual void DispatchSlot3();
    virtual void Visit(Event* event);

    void* listeners;
    uint32_t listenerCount;
    uint32_t listenerCapacity;
    void* pendingAdds;
    void* pendingRemovals;
    uint32_t dispatchDepth;
};

struct EventGroupEntry
{
    uint64_t groupId;
    EventGroup group;
};

struct EventGroups
{
    EventGroupEntry* entries;
    void* allocator;
    uint32_t count;

    EventGroupEntry* GetIterator(uint32_t index, uint32_t length)
    {
        EventGroupEntry* iterator = 0;
        if (length)
        {
            iterator = entries + index;
        }
        return iterator;
    }

    uint32_t BSTArray_ForEach_lambda_76c3c6ee(const EventHandle& event);
};

uint32_t EventGroups::BSTArray_ForEach_lambda_76c3c6ee(const EventHandle& event)
{
    const uint32_t length = count;
    EventGroupEntry* begin = GetIterator(0, length);
    EventGroupEntry* end = GetIterator(length, length);
    for (; begin != end; ++begin)
    {
        begin->group.Visit(*event.event);
    }
    return 1;
}

// @f4 0x1402d4ba0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_95f940ff {
struct Element
{
    uint8_t unknown000[0x38];
};

class Visitor
{
public:
    uint32_t BGSInstanceNamingRules_lambda_95f940ff_operator_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_lambda_95f940ff(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_lambda_95f940ff(Visitor* functor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = functor->BGSInstanceNamingRules_lambda_95f940ff_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_95f940ff

// @f4 0x1402d4c10  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_aa119120 {
class BGSInstanceNamingRules_MergeWithTarget;

extern "C" void BGSInstanceNamingRules_MergeWith(void* object, void* element);

class ObjectArray
{
public:
    uint32_t BSTArray_ForEach_lambda_aa119120(ObjectArray* target);

    void** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ObjectArray::BSTArray_ForEach_lambda_aa119120(ObjectArray* functor)
{
    void** begin = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (void** element = begin; element != end; ++element)
    {
        void* item = *element;
        if (item)
            BGSInstanceNamingRules_MergeWith(*(void**)functor, item);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_aa119120

// @f4 0x1402d4c70  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_eec7ad35 {
struct Element
{
    uint8_t unknown000[0x38];
};

class Visitor
{
public:
    uint32_t BGSInstanceNamingRules_lambda_eec7ad35_operator_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_lambda_eec7ad35(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_lambda_eec7ad35(Visitor* functor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = functor->BGSInstanceNamingRules_lambda_eec7ad35_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_eec7ad35

// @f4 0x1402d4ce0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_24a47a5a {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int BGSInstanceNamingRules_lambda_24a47a5a_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && BGSInstanceNamingRules_lambda_24a47a5a_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_24a47a5a

// @f4 0x1402d4d50  shared/formcomponents/BGSKeywordForm.h:81
namespace ns_BGSKeywordForm_ForEachKeyword_lambda_58078e5e {
// The game's shared instance-name buffer cursor.  src: PC_PDB_2019 0x1402d4d50
extern char* BGSInstanceNamingRulesUtils_pCurrentTarget;

// A keyword's editor string, reached through the keyword's vftable.
// src: PC_PDB_2019 0x1402d4d50
class BGSKeyword
{
public:
    virtual void unused00() = 0;
    virtual void unused01() = 0;
    virtual void unused02() = 0;
    virtual void unused03() = 0;
    virtual void unused04() = 0;
    virtual void unused05() = 0;
    virtual void unused06() = 0;
    virtual void unused07() = 0;
    virtual void unused08() = 0;
    virtual void unused09() = 0;
    virtual void unused10() = 0;
    virtual void unused11() = 0;
    virtual void unused12() = 0;
    virtual void unused13() = 0;
    virtual void unused14() = 0;
    virtual void unused15() = 0;
    virtual void unused16() = 0;
    virtual void unused17() = 0;
    virtual void unused18() = 0;
    virtual void unused19() = 0;
    virtual void unused20() = 0;
    virtual void unused21() = 0;
    virtual void unused22() = 0;
    virtual void unused23() = 0;
    virtual void unused24() = 0;
    virtual void unused25() = 0;
    virtual void unused26() = 0;
    virtual void unused27() = 0;
    virtual void unused28() = 0;
    virtual void unused29() = 0;
    virtual void unused30() = 0;
    virtual void unused31() = 0;
    virtual void unused32() = 0;
    virtual void unused33() = 0;
    virtual void unused34() = 0;
    virtual void unused35() = 0;
    virtual void unused36() = 0;
    virtual void unused37() = 0;
    virtual void unused38() = 0;
    virtual void unused39() = 0;
    virtual void unused40() = 0;
    virtual void unused41() = 0;
    virtual void unused42() = 0;
    virtual void unused43() = 0;
    virtual void unused44() = 0;
    virtual void unused45() = 0;
    virtual void unused46() = 0;
    virtual void unused47() = 0;
    virtual void unused48() = 0;
    virtual void unused49() = 0;
    virtual void unused50() = 0;
    virtual void unused51() = 0;
    virtual void unused52() = 0;
    virtual void unused53() = 0;
    virtual void unused54() = 0;
    virtual void unused55() = 0;
    virtual void unused56() = 0;
    virtual uint32_t GetEditorIDLength() const = 0;
    virtual const char* GetEditorID() const = 0;
};

// The callback inlined into ForEachKeyword: append one keyword's editor ID,
// separated by a tab, to the shared name buffer.  src: PC_PDB_2019 0x1402d4d50
struct lambda_58078e5e59719004ea5cd80b37c8b5b2
{
    void operator()(BGSKeyword* keyword) const
    {
        size_t length = keyword->GetEditorIDLength();
        const char* text = keyword->GetEditorID();
        *BGSInstanceNamingRulesUtils_pCurrentTarget = 9;
        ++BGSInstanceNamingRulesUtils_pCurrentTarget;
        if (length == 0)
        {
            length = static_cast<size_t>(-1);
            while (text[++length])
                ;
        }
        memcpy_s(BGSInstanceNamingRulesUtils_pCurrentTarget, length, text, length);
        BGSInstanceNamingRulesUtils_pCurrentTarget += length;
    }
};

// A form that owns keywords.  src: PC_PDB_2019 0x1402d4d50
class BGSKeywordForm
{
public:
    virtual void unused00() = 0;
    virtual void unused01() = 0;
    virtual void unused02() = 0;
    virtual void unused03() = 0;
    virtual void unused04() = 0;
    virtual void unused05() = 0;
    virtual void unused06() = 0;
    virtual BGSKeyword* GetFallbackKeyword() const = 0;

    template <class T> void ForEachKeyword(const T& arFunc) const;

    void* reserved08;
    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};

// src: PC_PDB_2019 0x1402d4d50
template <> void BGSKeywordForm::ForEachKeyword<lambda_58078e5e59719004ea5cd80b37c8b5b2>(const lambda_58078e5e59719004ea5cd80b37c8b5b2& arFunc) const
{
    for (uint32_t i = 0; i < uiNumKeywords; ++i)
        arFunc(pKeywordsA[i]);
    BGSKeyword* fallback = GetFallbackKeyword();
    if (fallback)
        arFunc(fallback);
}
}   // namespace ns_BGSKeywordForm_ForEachKeyword_lambda_58078e5e

// @f4 0x1402d4e60  shared/formcomponents/BGSKeywordForm.h:81
struct Context {
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    uint64_t field08;
    void** elements;
    uint32_t count;
};

struct Matcher {
    virtual void unk00();
    virtual bool unk08(void* element, void* arg);
};

struct MatcherHolder {
    uint64_t unk00;
    Matcher iface;
};

struct CallbackState {
    bool* flag;
    MatcherHolder** matcher;
    void** arg;
};

void BGSKeywordForm_ForEachKeyword_lambda_ce548e73(Context* context, CallbackState* state)
{
    for (uint32_t i = 0; i < context->count; ++i)
    {
        void* element = context->elements[i];
        *state->flag = (*state->matcher)->iface.unk08(element, *state->arg);
        if (!*state->flag)
            i = context->count;
    }

    void* remaining = context->unk38();
    if (remaining != 0)
        *state->flag = (*state->matcher)->iface.unk08(remaining, *state->arg);
}

// @f4 0x1402d5090  shared/tesforms/gameplay/BGSInstanceNamingRules.h:133
namespace ns_BGSInstanceNamingRules_ForEachRuleSet_lambda_d40a7e52 {
struct InternedName
{
    const char* text;
};

struct KeywordComponent
{
    void* componentFunctions;
    void* keywordFunctions;
    void** keywords;
    uint32_t keywordCount;
};

struct KeywordEntry
{
    InternedName name;
    KeywordComponent keywords;
    uint64_t unknown28;
    uint64_t unknown30;
};

struct RuleSet
{
    KeywordEntry* pBuffer;
    uint32_t iAllocSize;
    uint32_t allocationFlags;
    uint32_t iSize;
};

class TESFileArray;
struct BGSInstanceNamingRules
{
    void* virtualFunctions;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint64_t unknown18;
    uint64_t unknown20;
    RuleSet groups[10];

    bool GetGroup(uint32_t index, RuleSet*& group)
    {
        if (index >= 10)
        {
            return false;
        }
        group = &groups[index];
        return true;
    }
    void ForEachRuleSet();
};

void BGSKeywordForm_dtor(KeywordComponent* keywords);
void BSFixedStringCS_dtor(InternedName* name);
void BSTArrayHeapAllocator_Deallocate(RuleSet* entries);

inline void ClearEntries(RuleSet& group)
{
    KeywordEntry* entry = group.pBuffer;
    if (entry)
    {
        uint32_t count = group.iSize;
        if (count)
        {
            size_t remaining = count;
            do
            {
                BGSKeywordForm_dtor(&entry->keywords);
                BSFixedStringCS_dtor(&entry->name);
                ++entry;
            } while (--remaining);
        }
        BSTArrayHeapAllocator_Deallocate(&group);
        group.iSize = 0;
    }
}

void BGSInstanceNamingRules::ForEachRuleSet()
{
    uint32_t index = 0;
    RuleSet* group;
    while (GetGroup(index, group))
    {
        ClearEntries(*group);
        ++index;
    }
}
}   // namespace ns_BGSInstanceNamingRules_ForEachRuleSet_lambda_d40a7e52

// @f4 0x1402d5140  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSInstanceNamingRules {
// src: RTTI
class BGSInstanceNamingRules : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSInstanceNamingRules; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSInstanceNamingRules(Reader* reader, BGSInstanceNamingRules** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSInstanceNamingRules*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSInstanceNamingRules

// @f4 0x1402d51b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSInstanceNamingRules_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSInstanceNamingRules_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSInstanceNamingRules_BSTArrayHeapAllocator_ctor

// @f4 0x1402d51d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_ctor

// @f4 0x1402d5250  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSInstanceNamingRules_147_ctor {
class BGSInstanceNamingRules;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSInstanceNamingRules, 147>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(147, this);
}
}   // namespace ns_ConcreteFormFactory_BGSInstanceNamingRules_147_ctor

// @f4 0x1402d52c0
namespace ns_BGSInstanceNamingRules_RuleSet_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct RuleSet { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
RuleSet* BGSInstanceNamingRules_RuleSet_ctor(RuleSet* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BGSInstanceNamingRules_RuleSet_ctor

// @f4 0x1402d52e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSInstanceNamingRules_BSTArrayHeapAllocator_dtor {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_BGSInstanceNamingRules_BSTArrayHeapAllocator_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_BGSInstanceNamingRules_BSTArrayHeapAllocator_dtor

// @f4 0x1402d5320  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_dtor {
void BGSKeywordForm_dtor(uint64_t);
void BSFixedStringCS_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_dtor(int64_t *self)

{
  int64_t value1;
  uint64_t value2;

  value1 = *self;
  if (value1 != 0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        BGSKeywordForm_dtor((uint64_t)(value1 + 8));
        BSFixedStringCS_dtor((uint64_t)(value1));
        value1 = value1 + 0x38;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    *(uint32_t *)(self + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_dtor

// @f4 0x1402d53d0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSInstanceNamingRules_147_dtor {
class BGSInstanceNamingRules;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSInstanceNamingRules, 147>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(147);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSInstanceNamingRules_147_dtor

// @f4 0x1402d5430
namespace ns_BGSInstanceNamingRules_dtor {
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();
void BGSKeywordForm_dtor(void* sub) throw();
void BSFixedStringCS_dtor(void* item) throw();

class TESForm_dtor_
{
public:
    ~TESForm_dtor_() throw();
    char pad[0x28];
};

struct Item
{
    char pad00[8];
    char sub[0x30];             // 0x08

    void Destroy() throw()
    {
        BGSKeywordForm_dtor(sub);
        BSFixedStringCS_dtor(this);
    }
};

struct ItemArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Destroy() throw()
    {
        if (allocator.data)
        {
            Item* e = (Item*)allocator.data;
            uint32_t n = entries.size;
            if (n != 0)
            {
                uint64_t i = n;
                do
                {
                    e->Destroy();
                    ++e;
                    --i;
                } while (i != 0);
            }
            allocator.Deallocate();
            entries.size = 0;
        }
        BSTArrayBase_dtor(&entries);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct RawArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Destroy() throw()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            entries.size = 0;
        }
        BSTArrayBase_dtor(&entries);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

class Container_BGSInstanceNamingRules_dtor : public TESForm_dtor_
{
public:
    ~Container_BGSInstanceNamingRules_dtor() throw();

    ItemArray lists[10];  // 0x28
    RawArray tail;        // 0x118
};

Container_BGSInstanceNamingRules_dtor::~Container_BGSInstanceNamingRules_dtor() throw()
{
    tail.Destroy();
    int i = 10;
    ItemArray* p = lists + i;
    while (--i >= 0)
    {
        --p;
        p->Destroy();
    }
}
}   // namespace ns_BGSInstanceNamingRules_dtor

// @f4 0x1402d5510
namespace ns_BGSInstanceNamingRules_RuleData_dtor {
// BSFixedString destructor.
void BSFixedStringCS_dtor(FixedString* string);
// Destructor of the member at +8.
void BGSKeywordForm_dtor(void* member);

// A named entry: the name, then its data.
struct RuleData {
    FixedString name;  // 00
    char data[8];               // 08

    void BGSInstanceNamingRules_RuleData_dtor();
};

// Destructor: destroy the data, then the name.
void RuleData::BGSInstanceNamingRules_RuleData_dtor()
{
    BGSKeywordForm_dtor(data);
    BSFixedStringCS_dtor(&name);
}
}   // namespace ns_BGSInstanceNamingRules_RuleData_dtor

// @f4 0x1402d55f0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSInstanceNamingRules_147_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSInstanceNamingRules;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSInstanceNamingRules, 147>* ConcreteFormFactory_BGSInstanceNamingRules_147_scalar_deleting_dtor(ConcreteFormFactory<BGSInstanceNamingRules, 147>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSInstanceNamingRules, 147>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSInstanceNamingRules_147_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402d5660
namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSInstanceNamingRules {
class BGSInstanceNamingRules;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(void* factory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

template<class Form, uint8_t FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};

class InstanceNamingRulesFactory : public ConcreteFormFactory<BGSInstanceNamingRules, 0x93>
{
public:
    InstanceNamingRulesFactory* ConcreteObjectFormFactory_scalar_deleting_dtor_BGSInstanceNamingRules(uint32_t deletionFlags);
};

InstanceNamingRulesFactory* InstanceNamingRulesFactory::ConcreteObjectFormFactory_scalar_deleting_dtor_BGSInstanceNamingRules(uint32_t deletionFlags)
{
    ConcreteFormFactory<BGSInstanceNamingRules, 0x93>::~ConcreteFormFactory();
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSInstanceNamingRules

// @f4 0x1402d56d0
namespace ns_BGSInstanceNamingRules_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

struct BGSInstanceNamingRules
{
    void BGSInstanceNamingRules_dtor();
    BGSInstanceNamingRules* BGSInstanceNamingRules_scalar_deleting_dtor(uint32_t destructionFlags);
};

BGSInstanceNamingRules* BGSInstanceNamingRules::BGSInstanceNamingRules_scalar_deleting_dtor(uint32_t destructionFlags)
{
    BGSInstanceNamingRules_dtor();
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSInstanceNamingRules_scalar_deleting_dtor

// @f4 0x1402d5730
namespace ns_BGSInstanceNamingRules_RuleData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BGSKeywordForm_dtor(void*, int);
void BSFixedStringCS_dtor(void*);

void* BGSInstanceNamingRules_RuleData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSKeywordForm_dtor((char*)apArg1 + 8, apArg2);
    BSFixedStringCS_dtor(apArg1);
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
}   // namespace ns_BGSInstanceNamingRules_RuleData_scalar_deleting_dtor

// @f4 0x1402d57a0  bscore/BSTArray.inl:602
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_BGSInstanceNamingRules_BSTArrayHeapAllocator_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}

// @f4 0x1402d58d0  bscore/BSTArray.inl:731
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_BGSInstanceNamingRules_BSTArrayHeapAllocator_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}

// @f4 0x1402d5910  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSInstanceNamingRules {
struct BGSInstanceNamingRules_RuleData;  // BGSInstanceNamingRules::RuleData

// BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>
struct BGSInstanceNamingRules_RuleDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSInstanceNamingRules_RuleDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(BGSInstanceNamingRules::RuleData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSInstanceNamingRules

// @f4 0x1402d5950  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSInstanceNamingRules_BSTArrayHeapAllocator_Clear {
struct BGSInstanceNamingRules;  // BGSInstanceNamingRules

// BSTArray<BGSInstanceNamingRules*, BSTArrayHeapAllocator>
struct BGSInstanceNamingRulesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSInstanceNamingRulesPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSInstanceNamingRules_BSTArrayHeapAllocator_Clear

// @f4 0x1402d5980  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_Clear {

// One 0x38-byte array element: a fixed-string name followed by a keyword form.
struct KeywordEntry {
    void* name;
    BGSKeywordForm keywordForm;
    uint64_t unk28;
    uint64_t unk30;
};

void BGSKeywordForm_dtor(BGSKeywordForm* form);
void BSFixedStringCS_dtor(KeywordEntry* entry);

struct KeywordEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
void KeywordEntryArray::BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    KeywordEntry* entries = static_cast<KeywordEntry*>(data);
    if (entries) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            BGSKeywordForm_dtor(&entries[i].keywordForm);
            BSFixedStringCS_dtor(&entries[i]);
        }
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_Clear

// @f4 0x1402d5a20  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BGSInstanceNamingRules {
class BGSLocalizedString;
class BGSKeywordForm;
extern void BGSLocalizedString_ctor(BGSLocalizedString*) throw();
extern void BGSKeywordForm_ctor(BGSKeywordForm*) throw();

class BGSLocalizedString {
    const char* text;
public:
    BGSLocalizedString() { BGSLocalizedString_ctor(this); }
};
class BGSKeywordForm {
    void* interfaces[2];
    void** keywords;
    unsigned numKeywords;
public:
    BGSKeywordForm() { BGSKeywordForm_ctor(this); }
};
class BGSInstanceNamingRules {
public:
    class RuleData {
        BGSLocalizedString text;
        BGSKeywordForm keywords;
        float compareVal;
        signed char propertyBridgeArrayIndex, operatorType;
        unsigned short index;
        bool revert;
    public:
        RuleData() : propertyBridgeArrayIndex(-1), operatorType(0), index(10000), revert(false)
        {
            compareVal = 0.0f;
        }
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

// src: PC_PDB_2019 0x1402d5a20
template <>
void BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    typedef BGSInstanceNamingRules::RuleData RuleData;
    RuleData* next = static_cast<RuleData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) RuleData;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BGSInstanceNamingRules

// @f4 0x1402d5a90  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSInstanceNamingRules_147_Create {
class MemoryManager;
class BGSInstanceNamingRules;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSInstanceNamingRules* BGSInstanceNamingRules_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSInstanceNamingRules, static_cast<ENUM_FORM_ID>(147)> {
public:
    virtual BGSInstanceNamingRules* Create();
};

// src: RTTI identifies the form factory specialization.
BGSInstanceNamingRules* ConcreteFormFactory<BGSInstanceNamingRules, static_cast<ENUM_FORM_ID>(147)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x130;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return BGSInstanceNamingRules_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSInstanceNamingRules_147_Create

// @f4 0x1402d5af0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BGSInstanceNamingRules {
void BGSKeywordForm_dtor(void* member);
void BSFixedStringCS_dtor(void* element);

struct Element
{
    uint8_t unk00[8];
    uint8_t member[0x30];
};

struct ElementOwner
{
    Element* elements;
};

void BSTArray_DestructItems_BGSInstanceNamingRules(ElementOwner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Element* element = &owner->elements[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        BGSKeywordForm_dtor(&element->member);
        BSFixedStringCS_dtor(element);
        ++element;
    }
}
}   // namespace ns_BSTArray_DestructItems_BGSInstanceNamingRules

// @f4 0x1402d5b50  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSInstanceNamingRules_147_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSInstanceNamingRules factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSInstanceNamingRulesFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x93);
}
}   // namespace ns_ConcreteFormFactory_BGSInstanceNamingRules_147_GetFormID

// @f4 0x1402d5b60  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSInstanceNamingRules_147_GetFormName {
struct Object
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t ConcreteFormFactory_BGSInstanceNamingRules_147_GetFormName(const Object* object)
{
    return object->value;
}
}   // namespace ns_ConcreteFormFactory_BGSInstanceNamingRules_147_GetFormName

// @f4 0x1402d5b70  bscore/BSTArray.inl:865
namespace ns_BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_GetIndex {
typedef uint8_t Entry[56];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count38ByteEntriesFrom0To0(const Entry* const* start, const Entry* const* aWhere) {
    return aWhere[0] - start[0];
}
}   // namespace ns_BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_GetIndex

// @f4 0x1402d5ba0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_GetObjectCategory_BGSInstanceNamingRules {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSInstanceNamingRules factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSInstanceNamingRulesFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace ns_ConcreteObjectFormFactory_GetObjectCategory_BGSInstanceNamingRules

// @f4 0x1402d5bb0  shared/formcomponents/TESForm.h:233
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSInstanceNamingRules_147_114_4_GetObjectName(UnkObject* self) {
    return self->unk08;
}

// @f4 0x1402d5bc0  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSInstanceNamingRules_147_114_4_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSInstanceNamingRules factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSInstanceNamingRulesFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x72);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSInstanceNamingRules_147_114_4_GetObjectType

// @f4 0x1402d5bd0  shared/tesforms/objects/TESObject.h:231
extern "C" {
    void* IFormFactory_GetFormFactory();
}

struct UnkStruct {
    void* vtable;
    uint8_t unk08[0x38];
};

typedef void (*VFn)(void* self);

extern "C" void TESBoundObject_GetPropertyBridge_uchar()
{
    UnkStruct* obj = (UnkStruct*)IFormFactory_GetFormFactory();

    if (obj != nullptr)
    {
        void** vtable = (void**)obj->vtable;
        VFn func = (VFn)vtable[0x38 / 8];
        func(obj);
    }
}

// @f4 0x1402d5c00  bscore/BSTArray.inl:779
namespace ns_BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_Insert {
struct Element {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint8_t unk2c;
    uint8_t unk2d;
    uint16_t unk2e;
    uint8_t unk30;
    uint8_t unk31;
    uint16_t unk32;
    uint32_t unk34;
};

struct ArrayBase {
    uint32_t size;
};

struct Container {
    Element* data;
    uint32_t capacity;
    uint32_t unk0c;
    ArrayBase array;
};

struct Functor {
    void* vtable;
    Container* allocator;
};

extern uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern "C" bool BSTArrayBase_InsertUninitialized(ArrayBase* array, Functor* functor, Element* data, uint32_t capacity, uint32_t count, uint32_t itemSize);
extern "C" void BGSLocalizedString_ctor(Element* element);
extern "C" void BGSKeywordForm_ctor(uint64_t* object);

bool BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_Insert(Container* container, uint32_t aiIndex)
{
    Functor functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = container;

    bool result = BSTArrayBase_InsertUninitialized(&container->array, &functor, container->data, container->capacity, aiIndex, 0x38);
    if (result)
    {
        Element* element = &container->data[aiIndex];
        if (element != 0)
        {
            BGSLocalizedString_ctor(element);
            BGSKeywordForm_ctor(&element->unk08);
            element->unk2e = 10000;
            element->unk2c = 0xff;
            element->unk2d = 0;
            element->unk30 = 0;
            element->unk28 = 0;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_Insert

// @f4 0x1402d5ca0  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_BGSInstanceNamingRules {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_BGSInstanceNamingRules(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_BGSInstanceNamingRules(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 56);
}
}   // namespace ns_BSTArray_InsertUninitialized_BGSInstanceNamingRules

// @f4 0x1402d5cf0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_MoveItems {
struct BGSInstanceNamingRules_RuleData;  // BGSInstanceNamingRules::RuleData

// BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>
struct BGSInstanceNamingRules_RuleDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSInstanceNamingRules_RuleDataArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 56  /* sizeof(BGSInstanceNamingRules::RuleData) */);
}
}   // namespace ns_BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_MoveItems

// @f4 0x1402d5d50  bscore/BSTArray.inl:1040
namespace ns_BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_Remove {
class Name_BSFixedStringCS_dtor
{
public:
    ~Name_BSFixedStringCS_dtor() throw();
    void* name;
};

class Sub_BGSKeywordForm_dtor
{
public:
    ~Sub_BGSKeywordForm_dtor() throw();
    char data[0x30];
};

struct Element
{
    Name_BSFixedStringCS_dtor name;        // 0x00
    Sub_BGSKeywordForm_dtor sub;          // 0x08
};

class ElementArray
{
public:
    Element* data;        // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    BSTArrayBase base;              // 0x10

    void BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t count);
};

void ElementArray::BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == base.size)
    {
        Element* it = data;
        if (it)
        {
            if (base.size)
            {
                uint64_t i = base.size;
                do
                {
                    it->~Element();
                    ++it;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
        return;
    }
    Element* it = data + aiIndex;
    if (aiHowMany)
    {
        uint64_t i = aiHowMany;
        do
        {
            it->~Element();
            ++it;
            --i;
        } while (i != 0);
    }
    base.MoveItems(data, aiIndex, aiIndex + aiHowMany, base.size - aiIndex - aiHowMany, 0x38);
    base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_Remove

// @f4 0x1402d5e30  bscore/BSTArray.inl:1076
namespace ns_BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_RemoveAt {
// An array element (opaque here).
struct Element
{
    unsigned char bytes[0x38];
};

// A compact array of elements.
struct Array
{
    Element* data;            // 0x00
    unsigned char pad08[8];
    uint32_t count;           // 0x10
};

extern "C" void BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_Remove(Array* self, uint32_t index, uint32_t count);

// Removes the element at the found position and returns the following slot.
extern "C" Element** BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_RemoveAt(Array* self, Element** out, Element** aWhere)
{
    uint32_t index = (uint32_t)(*aWhere - self->data);
    BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_Remove(self, index, 1);
    if (self->count == 0)
        *out = 0;
    else
        *out = self->data + index;
    return out;
}
}   // namespace ns_BSTArray_BGSInstanceNamingRules_RuleData_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1402d5ec0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BGSInstanceNamingRules_RuleData_BSTArrayIterator {
struct Elem
{
    char pad[0x38];
};

class Array : public BSTArrayHeapAllocator
{
public:
    Elem** BSTArray_RemoveFast_BGSInstanceNamingRules_RuleData_BSTArrayIterator(Elem** result, Elem** position);
    void BSTArray_RemoveFast_BGSInstanceNamingRules_RuleData_uint(uint32_t index, uint32_t count);

    BSTArrayBase base;  // 0x10
};

// Erases the element at the iterator and returns an iterator to the following one.
Elem** Array::BSTArray_RemoveFast_BGSInstanceNamingRules_RuleData_BSTArrayIterator(Elem** result, Elem** aWhere)
{
    uint32_t index = (uint32_t)(*aWhere - (Elem*)data);
    BSTArray_RemoveFast_BGSInstanceNamingRules_RuleData_uint(index, 1);
    if (base.size == 0)
        *result = 0;
    else
        *result = (Elem*)data + index;
    return result;
}
}   // namespace ns_BSTArray_RemoveFast_BGSInstanceNamingRules_RuleData_BSTArrayIterator

// @f4 0x1402d5f50  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BGSInstanceNamingRules_RuleData_uint {
class Name_BSFixedStringCS_dtor
{
public:
    ~Name_BSFixedStringCS_dtor() throw();
    void* name;
};

class Sub_BGSKeywordForm_dtor
{
public:
    ~Sub_BGSKeywordForm_dtor() throw();
    char data[0x30];
};

struct Element
{
    Name_BSFixedStringCS_dtor name;        // 0x00
    Sub_BGSKeywordForm_dtor sub;          // 0x08
};

class ElementArray
{
public:
    Element* data;        // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    BSTArrayBase base;              // 0x10

    void BSTArray_RemoveFast_BGSInstanceNamingRules_RuleData_uint(uint32_t index, uint32_t count);
};

void ElementArray::BSTArray_RemoveFast_BGSInstanceNamingRules_RuleData_uint(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t tail = base.size - aiIndex - aiHowMany;
    uint32_t moveCount = aiHowMany;
    if (tail < aiHowMany)
        moveCount = tail;
    Element* it = data + aiIndex;
    if (aiHowMany)
    {
        uint64_t i = aiHowMany;
        do
        {
            it->~Element();
            ++it;
            --i;
        } while (i != 0);
    }
    base.MoveItems(data, aiIndex, base.size - moveCount, moveCount, 0x38);
    base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BGSInstanceNamingRules_RuleData_uint

// @f4 0x1402d6030  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BGSInstanceNamingRules {
struct BGSInstanceNamingRules_RuleData;  // BGSInstanceNamingRules::RuleData
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>
struct BGSInstanceNamingRules_RuleDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BGSInstanceNamingRules_RuleDataArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 56  /* sizeof(BGSInstanceNamingRules::RuleData) */);
}
}   // namespace ns_BSTArray_SetAllocSize_BGSInstanceNamingRules

// @f4 0x1402d6070  bscore/BSTArray.inl:380
namespace ns_BSTArray_BGSInstanceNamingRules_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_BGSInstanceNamingRules_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        ok = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_BGSInstanceNamingRules_BSTArrayHeapAllocator_SetSize

// @f4 0x1429c0cd0  shared/tesforms/gameplay/BGSInstanceNamingRules.cpp:36
extern void* sInstNRFactory;
extern void* ConcreteObjectFormFactory_BGSInstanceNamingRules_147_114_4_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sInstNRFactory();
int atexit_atonexit(void (*apFunc)());

void init_sInstNRFactory()
{
	IFormFactory_RegisterFormFactory(0x93, &sInstNRFactory);
	sInstNRFactory = ConcreteObjectFormFactory_BGSInstanceNamingRules_147_114_4_vftable;
	atexit_atonexit(atexit_sInstNRFactory);
}
