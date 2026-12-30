// Functions of shared/tesforms/gameplay/BGSAudioEffectChain in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <intrin.h>
#include <stdlib.h>
#include "shared/BSIAudioEffectChain.h"
#include "shared/FactoryCreator.h"
#include "shared/FactoryMapEntry.h"
#include "shared/IBSTCreator.h"
#include "shared/IFormFactory.h"
#include "shared/BSIAudioEffectParameters.h"
#include "BSTSingletonImplicit.h"

// @f4 0x1402c9b20  shared/tesforms/gameplay/BGSAudioEffectChain.cpp:27
namespace ns_BGSAudioEffectChain_ctor {
// The class's three vtables and the second base's vtable.  src: RTTI
// ??_7BGSAudioEffectChain@@6B@ / ??_7BGSAudioEffectChain@@6BBSIAudioEffectChain@@@
extern "C" char BGSAudioEffectChain_vftable_TESForm[];

// Finishes the base form setup.  src: traced callee
extern "C" void TESForm_ctor(void* object);
// Constructs the heap-allocator part of the array member.  src: traced callee
extern "C" void BSTArrayHeapAllocator_ctor(void* allocator);
// Constructs the count part of the array member.  src: traced callee
extern "C" void BSTArrayBase_ctor(void* base);
// Finishes the form setup.  src: traced callee
extern "C" void TESForm_InitializeData(void* object);


// The form base.  Its constructor is the out-of-line initialiser at 0x140151e30;
// novtable keeps that initialiser as the only writer of the base vtable (the
// function below is not the real base constructor).
// src: reasoned name
class __declspec(novtable) TESForm
{
public:
    TESForm() { TESForm_ctor(this); }
    virtual void Slot00();

    uint8_t m_auGap08[0x12]; // 0x08
    uint8_t m_byte1a;        // 0x1a
    uint8_t m_auGap1b[0x05]; // 0x1b
};

// The heap-allocated array member at +0x28.  src: reasoned name
struct EffectArray
{
    void* m_pData;        // 0x00
    uint32_t m_uCapacity; // 0x08
    uint32_t m_uPad0c;    // 0x0c
    uint32_t m_uSize;     // 0x10

    EffectArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&m_uSize);
    }
};

// The audio effect chain form.  src: RTTI
class BGSAudioEffectChain : public TESForm, public BSIAudioEffectChain
{
public:
    BGSAudioEffectChain();
    virtual void Slot00();
    EffectArray m_kArray;  // 0x28
};

// src: reasoned name — constructs the audio effect chain form.
BGSAudioEffectChain::BGSAudioEffectChain()
{
    m_byte1a = 0x95;
    TESForm_InitializeData(this);
}
}   // namespace ns_BGSAudioEffectChain_ctor

// @f4 0x1402c9c00  shared/tesforms/gameplay/BGSAudioEffectChain.cpp:40
namespace ns_BGSAudioEffectChain_QEffectCount {
// Stand-in for the pointed-to type until include/ defines it.
struct BGSAudioEffectChain {
    uint8_t unknown0[24];
    int value;
};

// Reads the value through argument 1.
int BGSAudioEffectChain_QEffectCount(const BGSAudioEffectChain* p) { return p->value; }
}   // namespace ns_BGSAudioEffectChain_QEffectCount

// @f4 0x1402c9c10  shared/tesforms/gameplay/BGSAudioEffectChain.cpp:127
struct VirtualTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
};

struct VirtualObject {
    VirtualTable* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
};

void BGSAudioEffectChain_GetDebugID(VirtualObject* self)
{
    VirtualObject* base = reinterpret_cast<VirtualObject*>(reinterpret_cast<char*>(self) - 0x20);
    typedef void (*VirtualMethod)(VirtualObject*);
    reinterpret_cast<VirtualMethod>(base->vtable->unk1D0)(base);
}

// @f4 0x1402c9c30  shared/tesforms/gameplay/BGSAudioEffectChain.cpp:52
namespace ns_BGSAudioEffectChain_ClearData {
// addr: 0x1402c9c30
// src: public symbol name, PC_PDB_2019 0x1402c9c30

struct BSIAudioEffectParameters;

void BSCRC32_GenerateCRC_2(unsigned int& arHash, unsigned int auiKey, unsigned int auiSeed);

struct IBSTCreator {
    virtual void Unk00();
    virtual void Create();
    virtual void Destroy(const BSIAudioEffectParameters* apEffect) const = 0;
};

struct BSIAudioEffectParameters {
    virtual void Unk00();
    virtual unsigned int GetKey() const = 0;
};

struct FactoryEntry {
    unsigned int Key;
    unsigned int pad;
    const IBSTCreator* Value;
    FactoryEntry* Next;
};

class BSTFactoryManager {
public:
    __forceinline const FactoryEntry* FindEntry(unsigned int auiKey, unsigned int& auiHash) const
    {
        BSCRC32_GenerateCRC_2(auiHash, auiKey, 0);
        const FactoryEntry* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[auiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->Next)
                {
                    do
                    {
                        if (pEntry->Key == auiKey)
                            return pEntry;
                        pEntry = pEntry->Next;
                    }
                    while (pEntry && pEntry != m_pSentinel);
                    pEntry = 0;
                }
                else
                {
                    pEntry = 0;
                }
            }
        }
        return pEntry;
    }

    void* m_pUnk00;
    unsigned int m_uiUnk08;
    unsigned int m_uiCapacity;
    void* m_pUnk10;
    FactoryEntry* m_pSentinel;
    char m_Entries[0xc0];
    FactoryEntry* m_pTable;
};

BSTFactoryManager& BSTSingletonImplicit_QInstance_BSIAudioEffectParameters();
void BSTArrayHeapAllocator_Deallocate(void* apArray);

struct EffectArray {
    __forceinline const BSIAudioEffectParameters** Items() { return (const BSIAudioEffectParameters**)m_pData; }
    void* m_pData;
    unsigned int m_uiCapacity;
    unsigned int m_uiPad;
    unsigned int m_uiSize;
};

struct EffectIter {
    const BSIAudioEffectParameters** p;
    __forceinline const BSIAudioEffectParameters* operator*() const { return *p; }
    __forceinline void operator++() { ++p; }
    __forceinline bool operator!=(const EffectIter& a) const { return p != a.p; }
};

struct BGSAudioEffectChain {
    void BGSAudioEffectChain_ClearData();
    void* m_pVftable;
    char m_Pad[0x20];
    EffectArray m_Effects;
};

void BGSAudioEffectChain::BGSAudioEffectChain_ClearData()
{
    EffectArray* pEffectA = &m_Effects;
    unsigned int uiSize = pEffectA->m_uiSize;

    const BSIAudioEffectParameters** pBuffer = (uiSize == 0) ? nullptr : pEffectA->Items();

    const BSIAudioEffectParameters** pEnd;
    if (uiSize == 0)
    {
        pEnd = nullptr;
    }
    else
    {
        pEnd = (const BSIAudioEffectParameters**)((char*)pEffectA->m_pData + uiSize * sizeof(void*));
    }

    EffectIter it = { pBuffer };
    EffectIter itEnd = { pEnd };
    for (; it != itEnd; ++it)
    {
        const BSIAudioEffectParameters* pEffect = *it;
        unsigned int uiKey = pEffect->GetKey();
        unsigned int uiHash;
        const FactoryEntry* pEntry = BSTSingletonImplicit_QInstance_BSIAudioEffectParameters().FindEntry(uiKey, uiHash);
        if (pEntry)
        {
            const IBSTCreator* pCreator = pEntry->Value;
            if (pCreator)
                pCreator->Destroy(pEffect);
        }
    }

    if (pEffectA->m_pData)
    {
        BSTArrayHeapAllocator_Deallocate(pEffectA);
        pEffectA->m_uiSize = 0;
    }
}
}   // namespace ns_BGSAudioEffectChain_ClearData

// @f4 0x1402ca1a0  shared/tesforms/gameplay/BGSAudioEffectChain.cpp:46
namespace ns_BGSAudioEffectChain_ForEachEffectImpl {
struct BGSAudioEffectChain;

struct BGSAudioEffectChain
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTArray_ForEach_BSIAudioEffectVisitorBase(void*);

void BGSAudioEffectChain_ForEachEffectImpl(BGSAudioEffectChain* apArg1)
{
    BSTArray_ForEach_BSIAudioEffectVisitorBase(&apArg1->m8);
}
}   // namespace ns_BGSAudioEffectChain_ForEachEffectImpl

// @f4 0x1402ca1b0  shared/tesforms/gameplay/BGSAudioEffectChain.cpp:54
namespace ns_BGSAudioEffectChain_lambda_9ca40b5c_operator_call {
// Effect parameter interface: every effect is identified by a hash key. // src: PDB 1.10.155
struct BSIAudioEffectParameters {
    virtual void dtr();
    virtual unsigned int GetKey() const;
    virtual const void* GetName() const;
};

// Factory creator of one parameter type. // src: PDB 1.10.155
struct IBSTCreator {
    virtual void dtr();
    virtual BSIAudioEffectParameters* Create();
    virtual void Destroy(const BSIAudioEffectParameters* apParams) const;
};

// One chained hash slot: key, its creator and the continuation of the chain. // src: PDB 1.10.155
struct BSTScatterTableEntry {
    unsigned int Key;
    const IBSTCreator* Value;
    BSTScatterTableEntry* pNext;
};

// Static scatter table over the creators, sized for three entries.
// src: PDB 1.10.155 BSTFactoryManager<unsigned int, IBSTCreator<BSIAudioEffectParameters>, 3, BSTSingletonImplicit>
struct BSTFactoryManager {
    unsigned char gap0[0xc]; // empty traits and hash policy bases, size field alignment
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry* pTerminator;
    unsigned char gap20[0xc0]; // static entry buffer of the allocator
    BSTScatterTableEntry* pTable;
};

// Factory manager singleton. // src: PDB 1.10.155 BSTSingletonImplicit::QInstance
BSTFactoryManager* __fastcall BSTSingletonImplicit_QInstance_BSIAudioEffectParameters();

// 32-bit CRC of the key into a slot index hash. // src: PDB 1.10.155 BSCRC32::GenerateCRC
void __fastcall BSCRC32_GenerateCRC_2(unsigned int* puiHash, unsigned int uiKey, unsigned int uiCRC);

// Clears one effect: the creator registered under the effect's key is dropped.
// src: PDB 1.10.155 BGSAudioEffectChain::ClearData
struct BGSAudioEffectChainClearDataLambda {
    __int64 __fastcall operator()(const BSIAudioEffectParameters* a2);
};

__int64 __fastcall BGSAudioEffectChainClearDataLambda::operator()(const BSIAudioEffectParameters* a2)
{
    const unsigned int uiKey = a2->GetKey();
    BSTFactoryManager* pManager = BSTSingletonImplicit_QInstance_BSIAudioEffectParameters();
    unsigned int uiHash;
    BSCRC32_GenerateCRC_2(&uiHash, uiKey, 0);

    BSTScatterTableEntry* pFound = NULL;
    BSTScatterTableEntry* pTable = pManager->pTable;
    if (pTable != NULL)
    {
        BSTScatterTableEntry* pEntry = &pTable[uiHash & (pManager->uiSize - 1)];
        if (pEntry != NULL && pEntry->pNext != NULL)
        {
            while (pFound == NULL)
            {
                if (pEntry->Key == uiKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (pEntry == NULL || pEntry == pManager->pTerminator)
                    break;
            }
        }
    }

    if (pFound != NULL)
    {
        const IBSTCreator* pCreator = pFound->Value;
        if (pCreator != NULL)
            pCreator->Destroy(a2);
    }
    return 1;
}
}   // namespace ns_BGSAudioEffectChain_lambda_9ca40b5c_operator_call

// @f4 0x1402ca2b0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_9ca40b5c {
struct Item;
struct Context;

uint32_t BGSAudioEffectChain_lambda_9ca40b5c_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_lambda_9ca40b5c(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BGSAudioEffectChain_lambda_9ca40b5c_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_9ca40b5c

// @f4 0x1402ca320  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_BSIAudioEffectVisitorBase {
class Item;

class BSIAudioEffectVisitorBase
{
public:
    virtual uint32_t unknown000(Item* item);
};

class ItemArray
{
public:
    uint32_t BSTArray_ForEach_BSIAudioEffectVisitorBase(BSIAudioEffectVisitorBase* visitor);

    Item** data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_BSIAudioEffectVisitorBase(BSIAudioEffectVisitorBase* functor)
{
    uint32_t result = 1;
    Item** begin = count == 0 ? 0 : data;
    Item** end = count == 0 ? 0 : data + count;
    for (Item** element = begin; element != end; ++element)
    {
        result = functor->unknown000(*element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_BSIAudioEffectVisitorBase

// @f4 0x1402ca390  bscore/BSTScatterTable.h:342
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BGSAudioEffectChain(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}

// @f4 0x1402ca400  bscore/BSTScatterTable.h:962
typedef void (*VisitFn)(void* key, void* val);

void BSTScatterTableBase_KillTable_BSIAudioEffectParameters(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0xd8);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0xd8) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}

// @f4 0x1402ca490  bssystem/BSMemStorage.h:73
namespace ns_BSMemStorageAllocated_BSMemStorageScrapAllocator_ctor {
extern uint8_t BSMemStorageAllocated_BSMemStorageScrapAllocator_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_GetThreadScrapHeap(uint64_t);
uint64_t ScrapHeap_Allocate(uint64_t, uint64_t, uint64_t);

uint64_t * BSMemStorageAllocated_BSMemStorageScrapAllocator_ctor(uint64_t *self,uint64_t auiBufferSize)

{
  uint64_t value1;

  *(uint32_t *)(self + 1) = 0;
  self[2] = 0;
  *(uint8_t *)(self + 3) = 0;
  self[5] = 0;
  self[6] = 0;
  *self = (uint64_t)BSMemStorageAllocated_BSMemStorageScrapAllocator_vftable;
  self[4] = auiBufferSize;
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  value1 = MemoryManager_GetThreadScrapHeap((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)));
  value1 = ScrapHeap_Allocate((uint64_t)(value1),(uint64_t)(auiBufferSize),(uint64_t)(8));
  self[6] = value1;
  return self;
}
}   // namespace ns_BSMemStorageAllocated_BSMemStorageScrapAllocator_ctor

// @f4 0x1402ca510  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSIAudioEffectParameters_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSIAudioEffectParameters_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSIAudioEffectParameters_BSTArrayHeapAllocator_ctor

// @f4 0x1402ca640  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSAudioEffectChain_149_ctor {
class BGSAudioEffectChain;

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
ConcreteFormFactory<BGSAudioEffectChain, 149>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(149, this);
}
}   // namespace ns_ConcreteFormFactory_BGSAudioEffectChain_149_ctor

// @f4 0x1402ca6e0  bssystem/BSMemStorage.h:79
namespace ns_BSMemStorageAllocated_BSMemStorageScrapAllocator_dtor {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state) throw();
void ScrapHeap_Deallocate(ScrapHeap* heap, void* memory) throw();

class BSMemStorageScrapAllocator
{
};

class Base_BSMemStorage_dtor
{
public:
    ~Base_BSMemStorage_dtor() throw();
    virtual void Dummy0();

    char pad08[0x30 - 0x8];
    void* storage;                  // 0x30
};

inline void FreeScrap(void* memory) throw()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScrapHeap* heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    ScrapHeap_Deallocate(heap, memory);
}

template <class Allocator>
class BSMemStorageAllocated : public Base_BSMemStorage_dtor
{
public:
    virtual ~BSMemStorageAllocated() throw()
    {
        FreeScrap(storage);
    }

    void BSMemStorageAllocated_BSMemStorageScrapAllocator_dtor();
};

template <class Allocator>
void BSMemStorageAllocated<Allocator>::BSMemStorageAllocated_BSMemStorageScrapAllocator_dtor()
{
    this->BSMemStorageAllocated<Allocator>::~BSMemStorageAllocated();
}

template class BSMemStorageAllocated<BSMemStorageScrapAllocator>;
}   // namespace ns_BSMemStorageAllocated_BSMemStorageScrapAllocator_dtor

// @f4 0x1402ca740  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSIAudioEffectParameters_BSTArrayHeapAllocator_dtor {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_BSIAudioEffectParameters_BSTArrayHeapAllocator_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_BSIAudioEffectParameters_BSTArrayHeapAllocator_dtor

// @f4 0x1402ca7e0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSIAudioEffectParameters {
// BSTScatterTableEntry layout: 24 bytes (0x18)  // src: reasoned
struct BSTScatterTableEntry {
    uint32_t Key;       // offset 0x00
    char     pad[4];    // offset 0x04
    void* Value;        // offset 0x08
    void* pNext;        // offset 0x10
};

// BSTScatterTableBase layout (template specialization fields)  // src: PDB 1.10.155
struct BSTScatterTableBase {
    char     pad[4];            // offset 0x00
    uint32_t uiSize;            // offset 0x04  // src: PDB 1.10.155
    uint32_t uiFree;            // offset 0x08  // src: PDB 1.10.155
    int32_t  uiLastFree;        // offset 0x0C  // src: PDB 1.10.155
    char     pad2[0xC8];        // offset 0x10 - 0xD7
    BSTScatterTableEntry* pTable; // offset 0xD8  // src: PDB 1.10.155
};

// NoOpFunctor: called to notify removal of an entry  // src: PDB 1.10.155
void __fastcall BSTScatterTableKernel_NoOpFunctor_BSIAudioEffectParameters(uint32_t* key, void** value);

// BSTScatterTableBase destructor  // src: PDB 1.10.155
void __fastcall BSTScatterTableBase_dtor_BSIAudioEffectParameters(BSTScatterTableBase* pScatterTable) {
    BSTScatterTableEntry* pTable = pScatterTable->pTable;
    if (pTable != nullptr) {
        uint32_t i = pScatterTable->uiSize;
        for (; i != 0; ++pTable) {
            --i;
            if (pTable->pNext != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_BSIAudioEffectParameters(&pTable->Key, &pTable->Value);
                pTable->pNext = nullptr;
            }
        }
        pScatterTable->uiSize = 0u;
        pScatterTable->uiFree = 0u;
        pScatterTable->pTable = nullptr;
        pScatterTable->uiLastFree = 0;
    }
    else {
        pScatterTable->uiSize = 0u;
        pScatterTable->uiFree = 0u;
        pScatterTable->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSIAudioEffectParameters

// @f4 0x1402ca8b0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSAudioEffectChain_149_dtor {
class BGSAudioEffectChain;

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
ConcreteFormFactory<BGSAudioEffectChain, 149>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(149);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSAudioEffectChain_149_dtor

// @f4 0x1402ca968
namespace ns_BGSAudioEffectChain_vector_deleting_dtor {
// src: RTTI BGSAudioEffectChain
class BGSAudioEffectChain : public TESForm, public BSIAudioEffectChain
{
public:
    virtual ~BGSAudioEffectChain();
};

// src: PC_PDB_2019 0x1402ca968 (secondary destructor thunk, owner from RTTI)
BGSAudioEffectChain::~BGSAudioEffectChain()
{
}
}   // namespace ns_BGSAudioEffectChain_vector_deleting_dtor

// @f4 0x1402ca980
namespace ns_BSMemStorageAllocated_BSMemStorageScrapAllocator_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSMemStorageAllocated_BSMemStorageScrapAllocator_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* ScrapHeap_Deallocate(void*, void*);
void* BSMemStorage_dtor(Object*);

Object* BSMemStorageAllocated_BSMemStorageScrapAllocator_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    void* value = apArg1->m30;
    apArg1->m0 = BSMemStorageAllocated_BSMemStorageScrapAllocator_vftable;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result2 = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(result2, value);
    BSMemStorage_dtor(apArg1);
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
}   // namespace ns_BSMemStorageAllocated_BSMemStorageScrapAllocator_scalar_deleting_dtor

// @f4 0x1402caa30
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSIAudioEffectParameters {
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

// BSTScatterTableEntry<uint, IBSTCreator<BSIAudioEffectParameters>*>: one slot of the hash table.
struct UintIBSTCreatorBSIAudioEffectParametersEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorBSIAudioEffectParametersEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorBSIAudioEffectParametersEntry* BSTScatterTableEntry_scalar_deleting_dtor_BSIAudioEffectParameters(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintIBSTCreatorBSIAudioEffectParametersEntry* UintIBSTCreatorBSIAudioEffectParametersEntry::BSTScatterTableEntry_scalar_deleting_dtor_BSIAudioEffectParameters(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSIAudioEffectParameters

// @f4 0x1402caa80
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSAudioEffectChain_149_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSAudioEffectChain;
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

ConcreteFormFactory<BGSAudioEffectChain, 149>* ConcreteFormFactory_BGSAudioEffectChain_149_scalar_deleting_dtor(ConcreteFormFactory<BGSAudioEffectChain, 149>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAudioEffectChain, 149>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSAudioEffectChain_149_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402caaf0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSAudioEffectChain {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSAudioEffectChain;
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

ConcreteFormFactory<BGSAudioEffectChain, 149>* ConcreteObjectFormFactory_scalar_deleting_dtor_BGSAudioEffectChain(ConcreteFormFactory<BGSAudioEffectChain, 149>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAudioEffectChain, 149>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSAudioEffectChain
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402cab60
namespace ns_BGSAudioEffectChain_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSAudioEffectChain_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSAudioEffectChain_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSAudioEffectChain_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSAudioEffectChain_scalar_deleting_dtor

// @f4 0x1402cabc0
namespace ns_BSIAudioEffectChain_scalar_deleting_dtor {
struct BSIAudioEffectChain;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSIAudioEffectChain_dtor(BSIAudioEffectChain* chain);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BSIAudioEffectChain* BSIAudioEffectChain_scalar_deleting_dtor(BSIAudioEffectChain* chain, uint32_t deletionFlags)
{
    BSIAudioEffectChain_dtor(chain);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, chain, false);
    }
    return chain;
}
}   // namespace ns_BSIAudioEffectChain_scalar_deleting_dtor

// @f4 0x1402cac20  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSIAudioEffectParameters_BSTArrayHeapAllocator_Add {
struct BSIAudioEffectParameters;  // BSIAudioEffectParameters

// BSTArray<BSIAudioEffectParameters*, BSTArrayHeapAllocator>
struct BSIAudioEffectParametersPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSIAudioEffectParameters_BSTArrayHeapAllocator_Add(BSIAudioEffectParameters* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSIAudioEffectParametersPtrArray::BSTArray_BSIAudioEffectParameters_BSTArrayHeapAllocator_Add(BSIAudioEffectParameters* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSIAudioEffectParameters*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSIAudioEffectParameters**>(data)[index]) BSIAudioEffectParameters*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSIAudioEffectParameters_BSTArrayHeapAllocator_Add

// @f4 0x1402cac80  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSIAudioEffectParameters_BSTArrayHeapAllocator_AddUninitialized {
struct BSIAudioEffectParameters;  // BSIAudioEffectParameters

// BSTArray<BSIAudioEffectParameters*, BSTArrayHeapAllocator>
struct BSIAudioEffectParametersPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSIAudioEffectParametersPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSIAudioEffectParameters*));
}
}   // namespace ns_BSTArray_BSIAudioEffectParameters_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1402cacc0  bssystem/BSMemStorage.h:97
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSMemStorageScrapAllocator_Allocate(size_t bytes)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}

// @f4 0x1402cad10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSIAudioEffectParameters_BSTArrayHeapAllocator_Clear {
struct BSIAudioEffectParameters;  // BSIAudioEffectParameters

// BSTArray<BSIAudioEffectParameters*, BSTArrayHeapAllocator>
struct BSIAudioEffectParametersPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSIAudioEffectParametersPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSIAudioEffectParameters_BSTArrayHeapAllocator_Clear

// @f4 0x1402cad40  bssystem/bstcreatefactory.h:79
namespace ns_BSTCreateFactoryManager_unsigned_int_BSIAudioEffectParameters_3_Create {
class BSFixedString;
class FactoryManager;

FactoryManager* BSTSingletonImplicit_QInstance_BSIAudioEffectParameters();
FactoryCreator* BSTFactoryManager_GetFactory_BSIAudioEffectParameters(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& arIdentifier)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_BSIAudioEffectParameters(BSTSingletonImplicit_QInstance_BSIAudioEffectParameters(), arIdentifier);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace ns_BSTCreateFactoryManager_unsigned_int_BSIAudioEffectParameters_3_Create

// @f4 0x1402cae30  bssystem/bstcreatefactory.h:92
namespace ns_BSTCreateFactoryManager_unsigned_int_BSIAudioEffectParameters_3_Destroy {
// src: RTTI (class key)

// Makes and destroys objects of type T.  src: modding community (Buffout 4 PDB)
template <class T>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    // src: reasoned (creator slot 1)
    virtual T* CreateImpl() const = 0;
    // src: reasoned (creator slot 2)
    virtual void DestroyImpl(T* object) const = 0;
};

// src: modding community (Buffout 4 PDB)

// The creators registered for each key.  src: modding community (Buffout 4 PDB)
template <class Key, class Factory, uint32_t Size, template <class> class Singleton>
class BSTFactoryManager;

typedef BSTFactoryManager<uint32_t, IBSTCreator<BSIAudioEffectParameters>, 3, BSTSingletonImplicit> BSIAudioEffectParametersFactoryManager;

template <>
class BSTFactoryManager<uint32_t, IBSTCreator<BSIAudioEffectParameters>, 3, BSTSingletonImplicit> {
public:
    // BSTFactoryManager::GetFactory  // src: modding community (Buffout 4 PDB)
    IBSTCreator<BSIAudioEffectParameters>* BSTFactoryManager_GetFactory_BSIAudioEffectParameters(uint32_t& key);
};

template <>
class BSTSingletonImplicit<BSIAudioEffectParametersFactoryManager> {
public:
    // BSTSingletonImplicit::QInstance  // src: modding community (Buffout 4 PDB)
    static BSIAudioEffectParametersFactoryManager* BSTSingletonImplicit_QInstance_BSIAudioEffectParameters();
};

// Creates and destroys objects through the creator registered for a key.  src: modding community (Buffout 4 PDB)
template <class Key, class T, uint32_t Size>
class BSTCreateFactoryManager {
public:
    static T* Create(Key& key);
    static void Destroy(Key& key, T* object);
};

// Destroys a BSIAudioEffectParameters with the creator registered for key.  src: modding community (Buffout 4 PDB)
template <>
void BSTCreateFactoryManager<uint32_t, BSIAudioEffectParameters, 3>::Destroy(uint32_t& arIdentifier, BSIAudioEffectParameters* apCreatedObject)
{
    IBSTCreator<BSIAudioEffectParameters>* factory = BSTSingletonImplicit<BSIAudioEffectParametersFactoryManager>::BSTSingletonImplicit_QInstance_BSIAudioEffectParameters()->BSTFactoryManager_GetFactory_BSIAudioEffectParameters(arIdentifier);
    if (factory) {
        factory->DestroyImpl(apCreatedObject);
    }
}
}   // namespace ns_BSTCreateFactoryManager_unsigned_int_BSIAudioEffectParameters_3_Destroy

// @f4 0x1402cae70  bssystem/BSMemStorage.h:102
namespace ns_BSMemStorageScrapAllocator_Destroy {
class MemoryManager;
class ScrapHeap;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initializationState);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* allocation);

// src: thread scrap heap lookup followed by deallocation through the returned heap.
void FreeThreadScrapAllocation(void* apBuffer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apBuffer);
}
}   // namespace ns_BSMemStorageScrapAllocator_Destroy

// @f4 0x1402caef0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSAudioEffectChain_2 {
struct Entry
{
    uint32_t key;
    void* value;
    Entry* next;
};

struct EntryTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;

    Entry* BSTScatterTableKernel_GetAt_BGSAudioEffectChain_2(Entry* storage, uint32_t hash, const uint32_t& key) const;
};

Entry* EntryTable::BSTScatterTableKernel_GetAt_BGSAudioEffectChain_2(Entry* apTable, uint32_t aHashValue, const uint32_t& aKey) const
{
    Entry* found = 0;
    if (apTable)
    {
        const size_t bucket = static_cast<size_t>(capacity - 1) & static_cast<size_t>(aHashValue);
        Entry* entry = apTable + bucket;
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSAudioEffectChain_2

// @f4 0x1402caf50  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSIAudioEffectParameters {
struct HashEntry
{
    uint32_t key;                     // 0x00
    char pad04[4];
    void* value;                      // 0x08
    HashEntry* next;        // 0x10: null when the slot is empty
};

struct Map
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04: power of two
    char pad08[0x8];
    HashEntry* sentinel;    // 0x10
    char pad18[0xd8 - 0x18];
    HashEntry* entries;     // 0xd8

    bool BSTScatterTableBase_GetAtImpl_BSIAudioEffectParameters(const uint32_t* key, void** out);
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

static inline HashEntry* Find(Map* table, HashEntry* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry* result = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

bool Map::BSTScatterTableBase_GetAtImpl_BSIAudioEffectParameters(const uint32_t* aKey, void** aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* entry = Find(this, entries, hash, aKey);
    bool found = entry ? true : false;
    if (found)
        *aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSIAudioEffectParameters

// @f4 0x1402caff0  bssystem/bstfactory.h:124
namespace ns_BSTFactoryManager_GetFactory_BSIAudioEffectParameters {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry { uint32_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0xc0];
    Entry* entries;

    __forceinline Entry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    Table table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, const uint32_t& arName)
{
    void* value = 0;
    Entry* e = table->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_BSIAudioEffectParameters

// @f4 0x1402cb080  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSAudioEffectChain_149_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSAudioEffectChain factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSAudioEffectChainFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x95);
}
}   // namespace ns_ConcreteFormFactory_BGSAudioEffectChain_149_GetFormID

// @f4 0x1402cb090  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSAudioEffectChain_149_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSAudioEffectChain_149_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSAudioEffectChain_149_GetFormName

// @f4 0x1402cb0a0  shared/formcomponents/TESForm.h:235
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSAudioEffectChain factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSAudioEffectChainFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}

// @f4 0x1402cb0b0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSAudioEffectChain_149_117_8_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSAudioEffectChain_149_117_8_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSAudioEffectChain_149_117_8_GetObjectName

// @f4 0x1402cb0c0  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSAudioEffectChain_149_117_8_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSAudioEffectChain factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSAudioEffectChainFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x75);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSAudioEffectChain_149_117_8_GetObjectType

// @f4 0x1402cb0d0  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSIAudioEffectParameters(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x1402cb0f0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSIAudioEffectParameters(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x1402cb100  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSIAudioEffectParameters()
{
}

// @f4 0x1402cb110  bssystem/BSMemStorage.h:40
struct BSMemStorage
{
    uint8_t unk00[0x30];
    uint64_t pBuffer; // 0x30
    uint64_t QBuffer() const;
};

// Returns the 64-bit field at offset 0x30.
uint64_t BSMemStorage::QBuffer() const
{
    return pBuffer;
}

// @f4 0x1402cb120  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_BSIAudioEffectParameters {
// src: PC_PDB_2019 0x1402cb120
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSIAudioEffectParameters>,64,BSTSingletonImplicit> >::QInstance

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);


// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_BSIAudioEffectParameters;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_BSIAudioEffectParameters), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSIAudioEffectParameters>, 3, BSTSingletonImplicit> FactoryInstance;

extern unsigned int BSTSingletonImplicit_initBarrier_BSIAudioEffectParameters;
extern uint32_t BSTSingletonImplicit_local_static_guard_BSIAudioEffectParameters;
extern FactoryInstance BSTSingletonImplicit_instance_BSIAudioEffectParameters;
void atexit_BSTSingletonImplicit_instance_BSIAudioEffectParameters();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = BSTSingletonImplicit_initBarrier_BSIAudioEffectParameters;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_BSIAudioEffectParameters, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = BSTSingletonImplicit_initBarrier_BSIAudioEffectParameters;
            } while (uiBarrier == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_BSIAudioEffectParameters & 1))
    {
        BSTSingletonImplicit_local_static_guard_BSIAudioEffectParameters |= 1;
        new (&BSTSingletonImplicit_instance_BSIAudioEffectParameters) FactoryInstance;
        atexit(atexit_BSTSingletonImplicit_instance_BSIAudioEffectParameters);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_BSIAudioEffectParameters = 2;
    }
    return BSTSingletonImplicit_instance_BSIAudioEffectParameters;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_BSIAudioEffectParameters

// @f4 0x1429c07d0  shared/tesforms/gameplay/BGSAudioEffectChain.cpp:20
extern void* sAudioEffectChainFactory;
extern void* ConcreteObjectFormFactory_BGSAudioEffectChain_149_117_8_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sAudioEffectChainFactory();
int atexit_atonexit(void (*apFunc)());

void init_sAudioEffectChainFactory()
{
	IFormFactory_RegisterFormFactory(0x95, &sAudioEffectChainFactory);
	sAudioEffectChainFactory = ConcreteObjectFormFactory_BGSAudioEffectChain_149_117_8_vftable;
	atexit_atonexit(atexit_sAudioEffectChainFactory);
}

// @f4 0x142b623f0
namespace ns_atexit_BSTSingletonImplicit_instance_BSIAudioEffectParameters {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_BGSAudioEffectChain;
void BSTScatterTableBase_dtor_BSIAudioEffectParameters(void *object);

void atexit_BSTSingletonImplicit_instance_BSIAudioEffectParameters() { BSTScatterTableBase_dtor_BSIAudioEffectParameters(&instance_at_8_BGSAudioEffectChain); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BSIAudioEffectParameters
