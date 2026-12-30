// src/f4staging/f4blk_140090000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"

// @f4 0x1400960c0
namespace f4m_1400960c0 {
extern void* FUN_1400436a0(void*, uint8_t);

extern void FUN_141b41fe0(void*);

void FUN_1400960c0(void* self)
{
    void* p = FUN_1400436a0(self, 6);
    if (p)
        FUN_141b41fe0((char*)p + 0x18);
}
}   // namespace f4m_1400960c0

// @f4 0x1400960f0
namespace f4m_1400960f0 {
extern void* FUN_140085d70(void*, void*, void*);

struct Out { uint32_t a, b, c; };

Out* FUN_1400960f0(void* a, Out* out, void* b)
{
    void* p = FUN_140085d70(a, b, b);
    char* q = (char*)p + 0x24;
    out->a = *(uint32_t*)q;
    uint32_t second = *(uint32_t*)(q + 4);
    uint32_t third = *(uint32_t*)(q + 8);
    out->c = third;
    out->b = second;
    return out;
}
}   // namespace f4m_1400960f0

// @f4 0x140096130
namespace f4m_140096130 {
extern void* FUN_140085d70(void*, void*, void*);

struct Out { uint32_t a, b, c; };

Out* FUN_140096130(void* a, Out* out, void* b)
{
    void* p = FUN_140085d70(a, b, b);
    char* q = (char*)p + 0x18;
    out->a = *(uint32_t*)q;
    uint32_t second = *(uint32_t*)(q + 4);
    uint32_t third = *(uint32_t*)(q + 8);
    out->c = third;
    out->b = second;
    return out;
}
}   // namespace f4m_140096130

// @f4 0x140096170
namespace f4m_140096170 {
extern void* FUN_140085d70();

void* FUN_140096170()
{
    return (char*)FUN_140085d70() + 0x24;
}
}   // namespace f4m_140096170

// @f4 0x140096190
namespace f4m_140096190 {
extern void* FUN_140085d70();

void* FUN_140096190()
{
    return (char*)FUN_140085d70() + 0x18;
}
}   // namespace f4m_140096190

// @f4 0x140096250
namespace f4m_140096250 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern int DAT_1438cce00;
extern char DAT_1438cc980[];

class TESForm;
class ExtraStartingWorldOrCell;

extern bool FUN_140043ea0(void* list, uint8_t type) throw();
extern BSExtraData* FUN_1400436a0(void* list, uint8_t type) throw();
extern BSExtraData* FUN_140042fa0(void* list, BSExtraData* extra) throw();
extern void FUN_141b0f450(void* pool, int* initFlag) throw();
extern void* FUN_141b0efd0(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern ExtraStartingWorldOrCell* FUN_1400bcf50(ExtraStartingWorldOrCell* extra) throw();

struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class ExtraStartingWorldOrCell : public BSExtraData {
public:
    TESForm* worldOrCell;
};

class ExtraDataList {
public:
    void SetStartingWorldOrCell(TESForm* apWorldOrCell);
private:
    uint8_t pad08[0x20];
};

// src: PC_PDB_2019 0x140096250
void ExtraDataList::SetStartingWorldOrCell(TESForm* apWorldOrCell)
{
    ScopedMemoryContext context(0x5e);

    if (!apWorldOrCell) {
        FUN_140043ea0(this, 0x48);
        return;
    }

    ExtraStartingWorldOrCell* extra = (ExtraStartingWorldOrCell*)FUN_1400436a0(this, 0x48);
    if (!extra) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false);
        if (memory)
            extra = FUN_1400bcf50((ExtraStartingWorldOrCell*)memory);
        else
            extra = nullptr;
        FUN_140042fa0(this, extra);
    }
    extra->worldOrCell = apWorldOrCell;
}
}   // namespace f4m_140096250

// @f4 0x140096330
namespace f4m_140096330 {
extern "C" void FUN_140096250(void* receiver, void* object);

 // src: reasoned name
void ForwardResolvedObject(void* receiver, void* source)
{
    typedef uint8_t* (*ResolveObject)(void*);
    ResolveObject* slots = *static_cast<ResolveObject**>(source);
    uint8_t* object = slots[0x5F0 / sizeof(ResolveObject)](source);
    if (object) {
        void* selected;
        if ((object[0x40] & 1) != 0 ||
            (selected = *reinterpret_cast<void**>(object + 0xC8)) == 0) {
            selected = object;
        }
        FUN_140096250(receiver, selected);
    }
}
}   // namespace f4m_140096330

// @f4 0x140096380
namespace f4m_140096380 {
extern "C" void* FUN_1400436a0(void*, uint8_t);

void* FUN_140096380(void* unused)
{
    void* p = FUN_1400436a0(unused, 0x48);
    return p ? *(void**)((char*)p + 0x18) : nullptr;
}
}   // namespace f4m_140096380

// @f4 0x1400963c0
namespace f4m_1400963c0 {
extern "C" void* FUN_1400436a0(void*, uint8_t);

int FUN_1400963c0(void* unused)
{
    void* p = FUN_1400436a0(unused, 0xd);
    return p ? *(uint8_t*)((char*)p + 0x18) : 1;
}
}   // namespace f4m_1400963c0

// @f4 0x1400963f0
namespace f4m_1400963f0 {
extern "C" void* FUN_1400436a0(void*, uint8_t);

bool FUN_1400963f0(void* unused, uint32_t mask)
{
    void* p = FUN_1400436a0(unused, 0xd);
    uint32_t v = p ? *(uint8_t*)((char*)p + 0x18) : 1;
    return (mask & v) != 0;
}
}   // namespace f4m_1400963f0

// @f4 0x140096750
namespace f4m_140096750 {
struct Object;
struct ExtraDataList;
struct Object3;

struct Object
{
    uint8_t pad0[0x12];
    unsigned char m12;
    uint8_t pad13[0x5];
    unsigned char m18;
    uint8_t pad19[0x7];
    void* m20;
};

struct ExtraDataList
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x17];
    unsigned char m20;
};

struct Object3
{
    virtual void* vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern "C" void* FUN_140042fa0(void*, void*);
extern "C" Object* FUN_1400436a0(void*, unsigned char);
extern "C" Object3* FUN_140080530(void*, int);
extern "C" void* FUN_1400b8350(void*, unsigned char);
extern "C" void* FUN_141b0efd0(void*, int, int, int);
extern "C" void* FUN_141b0f450(void*, void*);
extern "C" void* FUN_141b109b0(void*);
extern "C" void FUN_141b10c00(void*);

void FUN_140096750(ExtraDataList* apThis, int aeType)
{
    Object* result;
    void* result2;
    Object3* result3;
    void* result4;
    int value6;
    void* result5;
    void* result6;
    void* result7;
    void* result8;
    void* result9;
    void* result10;
    void* result11;
    result = (Object*)(FUN_1400436a0(apThis, 0xd));
    if (result != 0)
    {
        int value2;
        if ((aeType & result->m18) != 0)
        {
            value2 = ~aeType & result->m18;
        }
        else
        {
            value2 = aeType | result->m18;
        }
        if (value2 == 1 && result->m20 == 0)
        {
            result2 = FUN_141b109b0(&apThis->m20);
            result3 = (Object3*)(FUN_140080530(&apThis->m8, result->m12));
            if (result3 != 0)
            {
                result4 = result3->vf0(1);
            }
            if (&apThis->m20 == 0)
            {
                return;
            }
            FUN_141b10c00(&apThis->m20);
            return;
        }
        value6 = result->m18;
        result->m18 = (unsigned char)value2;
        return;
    }
    void* value15;
    if (aeType == 1)
    {
        if (DAT_1438cce00 != 2)
        {
            result5 = FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        result6 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x28, 0, 0);
        if (result6 == 0)
        {
            goto L_12d;
        }
        result7 = FUN_1400b8350(result6, 0);
        value15 = result7;
    }
    else
    {
        if (DAT_1438cce00 != 2)
        {
            result8 = FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        result9 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x28, 0, 0);
        void* value14;
        if (result9 != 0)
        {
            unsigned char value13 = (unsigned char)aeType;
            value13 = (unsigned char)(value13 | 1);
            result10 = FUN_1400b8350(result9, value13);
            value14 = result10;
        }
        else
        {
            L_12d: ;
            value14 = 0;
        }
        value15 = value14;
    }
    result11 = FUN_140042fa0(apThis, value15);
}
}   // namespace f4m_140096750

// @f4 0x140096ac0
namespace f4m_140096ac0 {
extern "C" void* FUN_1400436a0(void*, uint8_t);

void* FUN_140096ac0(void* unused)
{
    void* p = FUN_1400436a0(unused, 0xd);
    return p ? *(void**)((char*)p + 0x20) : nullptr;
}
}   // namespace f4m_140096ac0

// @f4 0x140096af0
namespace f4m_140096af0 {
extern "C" void* FUN_1400436a0(void*, uint8_t);

extern "C" float DAT_142c4b1f0;
float FUN_140096af0(void* unused)
{
    void* p = FUN_1400436a0(unused, 0x55);
    return p ? *(float*)((char*)p + 0x18) : DAT_142c4b1f0;
}
}   // namespace f4m_140096af0

// @f4 0x140096b20
namespace f4m_140096b20 {
struct BSExtraDataVtbl;

struct ExtraObjectHealth
{
    BSExtraDataVtbl* __vftable; // 0x00
    void* pNext;               // 0x08
    unsigned __int16 usFlags;  // 0x10
    unsigned __int8 cEtype;    // 0x12
    char pad[5];               // 0x13
    float fHealth;             // 0x18
};

extern "C" {
extern const unsigned char DAT_142c524c8[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned DAT_1467347b4;

// Thread-local marker at .tls + 0x9c0: the extra-data type currently being authored.
extern __declspec(thread) int DAT_146a8c9c0;

// ExtraDataList::GetExtraData  // src: PDB 1.10.155
extern ExtraObjectHealth* FUN_1400436a0(void* aList, unsigned char aType);
// ExtraDataList::AddExtra  // src: PDB 1.10.155
extern void FUN_140042fa0(void* aList, ExtraObjectHealth* aExtra);
// MemoryManager::Allocate  // src: PDB 1.10.155
extern void* FUN_141b0efd0(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f450(void* aBuffer, void* aFence);
}

// Saves the thread-local marker on construction; the caller restores it when done.
struct Marker
{
    int saved;
    Marker() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x5e; }
};

// FUN_140096b20 - ExtraDataList::SetObjectHealth  // src: PC_PDB_2019 0x140096b20
void FUN_140096b20(void* aList, float afHealth)
{
    Marker marker;

    ExtraObjectHealth* extra = FUN_1400436a0(aList, 0x55);
    if (extra != nullptr)
    {
        extra->fHealth = afHealth;
    }
    else
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        ExtraObjectHealth* created = (ExtraObjectHealth*)FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false);
        if (created != nullptr)
        {
            extra = created;
            extra->pNext = nullptr;
            extra->usFlags = 0;
            extra->cEtype = 85;
            extra->fHealth = afHealth;
            extra->__vftable = (BSExtraDataVtbl*)DAT_142c524c8;
        }
        else
        {
            extra = nullptr;
        }
        FUN_140042fa0(aList, extra);
    }

    DAT_146a8c9c0 = marker.saved;
}
}   // namespace f4m_140096b20

// @f4 0x140096c00
namespace f4m_140096c00 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kObjectHealth type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveObjectHealthExtraData(ExtraDataList* list)
{
    const unsigned char objectHealthType = 0x55;
    return FUN_140043ea0(list, objectHealthType);
}
}   // namespace f4m_140096c00

// @f4 0x140096cc0
namespace f4m_140096cc0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

struct MemoryContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

void FUN_141b0f450(void* buffer, uint32_t* fence);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
};

struct FACTION_RANK
{
    void* faction;
    int8_t rank;
    uint8_t pad09[7];
};

class TESFaction;

class ExtraFactionChanges : public BSExtraData
{
public:
    bool bRemoveCrimeFaction;
    uint8_t pad19[7];
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionChangesA;
    TESFaction* pCrimeFaction;

    void AddFactionChanges(const BSTArray<FACTION_RANK, BSTArrayHeapAllocator>& changes);
};

class ExtraDataList;
BSExtraData* FUN_140042fa0(ExtraDataList* list, BSExtraData* extra);
ExtraFactionChanges* FUN_1400bd430(void* memory, const ExtraFactionChanges& other);

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type);
    void AddFactionChangesExtra(const ExtraFactionChanges& arCopyFrom);
};

// src: PC_PDB_2019 0x140096cc0
void ExtraDataList::AddFactionChangesExtra(const ExtraFactionChanges& arCopyFrom)
{
    MemoryContext context;
    context.Enter(0x5e);

    ExtraFactionChanges* existing = static_cast<ExtraFactionChanges*>(GetByType(0x5b));
    if (!existing)
    {
        void* memory = AllocateExtra(sizeof(ExtraFactionChanges));
        FUN_140042fa0(this, memory ? FUN_1400bd430(memory, arCopyFrom) : nullptr);
    }
    else
    {
        existing->AddFactionChanges(arCopyFrom.FactionChangesA);
        existing->pCrimeFaction = arCopyFrom.pCrimeFaction;
    }

    context.Leave();
}
}   // namespace f4m_140096cc0

// @f4 0x140096db0
namespace f4m_140096db0 {
class ExtraDataList;

BSExtraData* FUN_1400436a0(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kFactionChanges and the locked ExtraDataList lookup.
BSExtraData* GetFactionChangesExtraData(const ExtraDataList* list)
{
    const unsigned char factionChangesType = 0x5b;
    return FUN_1400436a0(list, factionChangesType);
}
}   // namespace f4m_140096db0

// @f4 0x140096dc0
namespace f4m_140096dc0 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kFactionChanges type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveFactionChangesExtraData(ExtraDataList* list)
{
    const unsigned char factionChangesType = 0x5b;
    return FUN_140043ea0(list, factionChangesType);
}
}   // namespace f4m_140096dc0

// @f4 0x140096eb0
namespace f4m_140096eb0 {
struct TagEntry_140090600;
// src: symbol map (MemoryManager::Allocate)
struct TaggedRecord;

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);

struct Object_140096eb0 {
	void* vtable;       
	uint64_t unk08;     
	uint16_t unk10;     
	uint8_t unk12;      
	uint8_t unk13;      
	uint8_t unk14;      
	uint8_t unk15;      
	uint8_t unk16;      
	uint8_t unk17;      
	float minDist;      
	float maxDist;      
};

extern void* DAT_142c52928;
TaggedRecord* FUN_1400436a0(void*, char);
void FUN_140042fa0(void*, TagEntry_140090600*);

void FUN_140096eb0(void* owner, float minDist, float maxDist)
{
	Object_140096eb0* extra =
		static_cast<Object_140096eb0*>(reinterpret_cast<void*>(FUN_1400436a0(owner, 0x26)));

	if (extra == 0) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
		extra = static_cast<Object_140096eb0*>(memory);
		if (memory != 0) {
			extra->unk08 = 0;
			extra->unk10 = 0;
			extra->unk12 = 0x26;
			extra->vtable = &DAT_142c52928;
		} else {
			extra = static_cast<Object_140096eb0*>(memory);
		}
		FUN_140042fa0(owner, reinterpret_cast<TagEntry_140090600*>(extra));
	}

	extra->maxDist = maxDist;
	extra->minDist = minDist;
}
}   // namespace f4m_140096eb0

// @f4 0x140096fa0
namespace f4m_140096fa0 {
extern "C" void* FUN_1400436a0(void*, uint8_t);

float FUN_140096fa0(void* unused)
{
    void* p = FUN_1400436a0(unused, 0x26);
    return p ? *(float*)((char*)p + 0x1c) : 0.0f;
}
}   // namespace f4m_140096fa0

// @f4 0x140096fd0
namespace f4m_140096fd0 {
extern "C" void* FUN_1400436a0(void*, uint8_t);

float FUN_140096fd0(void* unused)
{
    void* p = FUN_1400436a0(unused, 0x26);
    return p ? *(float*)((char*)p + 0x18) : 0.0f;
}
}   // namespace f4m_140096fd0
