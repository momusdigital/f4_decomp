// src/f4staging/f4blk_140c20000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"

// @f4 0x140c29010
namespace f4m_140c29010 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c29010(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c29010

// @f4 0x140c29030
namespace f4m_140c29030 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c29030(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c29030

// @f4 0x140c29080
namespace f4m_140c29080 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c29080 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c29080 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c29080* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140c29080* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c29080(void* context, Entry140c29080** item)
{
    EntryManager140c29080* manager = DAT_1438ccfd0;
    Entry140c29080* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c29080

// @f4 0x140c290d0
namespace f4m_140c290d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c290d0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c290d0

// @f4 0x140c29130
namespace f4m_140c29130 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c29130 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c29130 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c29130* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c29130* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c29130(void* context, Entry140c29130** item)
{
    EntryManager140c29130* manager = DAT_1458cd0a0;
    Entry140c29130* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c29130

// @f4 0x140c29180
namespace f4m_140c29180 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c29180(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c29180

// @f4 0x140c29240
namespace f4m_140c29240 {
extern "C" uint32_t FUN_140c28250(void* self, void* param);

struct FUN_1403836f0_Struct {
    void* unk00;
    uint32_t* unk08;
    void* unk10;
};

extern "C" uint32_t FUN_140c29240(FUN_1403836f0_Struct* self, void* src)
{
    uint64_t value = *reinterpret_cast<uint64_t*>(src);
    uint8_t* dst = reinterpret_cast<uint8_t*>(self->unk00);
    *reinterpret_cast<uint64_t*>(dst) = value;
    dst = reinterpret_cast<uint8_t*>(self->unk00);
    *reinterpret_cast<uint32_t*>(dst + 8) = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 8);
    uint32_t result = FUN_140c28250(self->unk10, self->unk00);
    *self->unk08 = result;
    return *self->unk08;
}
}   // namespace f4m_140c29240

// @f4 0x140c292a0
namespace f4m_140c292a0 {
// A reference to a form: its owner and its form ID.
struct FormEntry
{
	void* m_owner;
	uint32_t m_formID;
};

// The interface at +0x50 of the form that answers the test.
struct FormTest
{
	virtual void Vfunc00();
	virtual bool Test(void* a_subject, void* a_extra);
};

// A form as far as this code reads it.
struct Form
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint16_t m_unk18;
	uint8_t m_formType;
	uint8_t m_unk1B;
	uint32_t m_unk1C;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	FormTest m_test;
};

Form* FUN_140152c90(uint32_t a_formID);

extern void* DAT_1459dd780;

// What the test is asked about and where its answer goes.
struct TestContext
{
	void** m_subject;
	bool* m_passed;
};

// The visitor: where the visited entry is copied, where the result goes, and the test.
struct FormVisitor
{
	FormEntry* m_current;
	uint32_t* m_result;
	TestContext* m_context;

	uint32_t FUN_140c292a0(const FormEntry* a_entry);
};

// Copies the visited entry; when it belongs to the owner in DAT_1459dd780, looks its form up and, for a form of
// type 0x40, asks the form's test about the subject, noting a pass; such an entry ends the visit (0).
uint32_t FormVisitor::FUN_140c292a0(const FormEntry* a_entry)
{
	m_current->m_owner = a_entry->m_owner;
	m_current->m_formID = a_entry->m_formID;
	FormEntry* entry = m_current;
	TestContext* context = m_context;
	uint32_t result = 1;
	if (DAT_1459dd780 && entry->m_owner == DAT_1459dd780)
	{
		Form* form = FUN_140152c90(entry->m_formID);
		if (form && form->m_formType == 0x40)
		{
			if (form->m_test.Test(*context->m_subject, 0))
				*context->m_passed = true;
		}
		result = 0;
	}
	*m_result = result;
	return *m_result;
}
}   // namespace f4m_140c292a0

// @f4 0x140c29350
namespace f4m_140c29350 {
extern "C" uint32_t FUN_140c28560(void* self, void* param);

struct FUN_1403836f0_Struct {
    void* unk00;
    uint32_t* unk08;
    void* unk10;
};

extern "C" uint32_t FUN_140c29350(FUN_1403836f0_Struct* self, void* src)
{
    uint64_t value = *reinterpret_cast<uint64_t*>(src);
    uint8_t* dst = reinterpret_cast<uint8_t*>(self->unk00);
    *reinterpret_cast<uint64_t*>(dst) = value;
    dst = reinterpret_cast<uint8_t*>(self->unk00);
    *reinterpret_cast<uint32_t*>(dst + 8) = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 8);
    uint32_t result = FUN_140c28560(self->unk10, self->unk00);
    *self->unk08 = result;
    return *self->unk08;
}
}   // namespace f4m_140c29350

// @f4 0x140c29590
namespace f4m_140c29590 {
// src: PC_PDB_2019 0x140c29590
extern uint8_t DAT_142d2bb48[];
struct Obj { void** vtable; char pad[0x10]; void* self; };
void* ObjDtor(Obj* self)
{
    void** tail = &self->self;
    void* p = *tail;
    if (p) {
        void** vt = *(void***)p;
        bool ne = (p != self);
        ((void(__fastcall*)(void*, bool))vt[4])(p, ne);
        *tail = 0;
    }
    void* r = self;
    self->vtable = (void**)DAT_142d2bb48;
    *tail = r;
    return r;
}
}   // namespace f4m_140c29590

// @f4 0x140c295d0
namespace f4m_140c295d0 {
extern "C" void* DAT_142d2ba88;

struct Cls_140c295d0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* obj18;
};

extern "C" Cls_140c295d0* FUN_140c295d0(Cls_140c295d0* self)
{
    void* p = self->obj18;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vt[4]);
        fn(p, p != self);
        self->obj18 = nullptr;
    }
    self->vtable = &DAT_142d2ba88;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->obj18 = self;
    return self;
}
}   // namespace f4m_140c295d0

// @f4 0x140c29610
namespace f4m_140c29610 {
extern "C" void* DAT_142d2ba48;

struct Cls_140c29610 {
    void* vtable;
    uint32_t unk08;
    uint8_t unk0c[0xc];
    void* unk18;
};

extern "C" Cls_140c29610* FUN_140c29610(Cls_140c29610* self, uint32_t* src)
{
    void* p = self->unk18;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        bool flag = (p != self);
        reinterpret_cast<void(*)(void*, bool)>(vt[4])(p, flag);
        self->unk18 = nullptr;
    }
    self->vtable = &DAT_142d2ba48;
    uint32_t v = *src;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk08 = v;
    self->unk18 = self;
    return self;
}
}   // namespace f4m_140c29610

// @f4 0x140c29660
namespace f4m_140c29660 {
extern "C" void* DAT_142d2bac8;

struct Cls_140c29660 {
    void* vtable;
    uint8_t unk08[0x10];
    void* unk18;
};

extern "C" Cls_140c29660* FUN_140c29660(Cls_140c29660* self)
{
    void* p = self->unk18;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        bool flag = (p != self);
        reinterpret_cast<void(*)(void*, bool)>(vtbl[4])(p, flag);
        self->unk18 = nullptr;
    }
    void* vtable = &DAT_142d2bac8;
    self->vtable = vtable;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk18 = self;
    return self;
}
}   // namespace f4m_140c29660

// @f4 0x140c296a0
namespace f4m_140c296a0 {
extern "C" void* DAT_142d2bb08;

struct Cls_140c296a0 {
    void** vtbl;
    uint8_t unk08[0x10];
    void* target;
};

extern "C" Cls_140c296a0* FUN_140c296a0(Cls_140c296a0* self)
{
    void* p = self->target;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        uint8_t dl = (p != self) ? 1 : 0;
        reinterpret_cast<void(*)(void*, uint8_t)>(vtbl[4])(p, dl);
        self->target = nullptr;
    }
    self->vtbl = &DAT_142d2bb08;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->target = self;
    return self;
}
}   // namespace f4m_140c296a0

// @f4 0x140c29740
namespace f4m_140c29740 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140c29740: hash a 64-bit value with the supplied seed.
uint32_t FUN_140c29740(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140c29740

// @f4 0x140c29760
namespace f4m_140c29760 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_140c29760(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_140c29760

// @f4 0x140c297f0
namespace f4m_140c297f0 {
struct Arg2;
struct Result1;

struct Arg2
{
	unsigned char u0;
};

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned char u18;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d2b650[];
void FUN_141b0f450(void*, void*);
void FUN_140c47ac0(Result1*, unsigned __int64);
void FUN_140c31a60(unsigned __int64, unsigned __int64, Result1*);

Result1* FUN_140c297f0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x20, 0, false));
	Result1* v1;
	if (r1)
	{
	unsigned char v0 = apArg2->u0;
	FUN_140c47ac0(r1, auiArg0);
	r1->u18 = (unsigned char)v0;
	r1->pVtable = DAT_142d2b650;
	v1 = r1;
	}
	else
	{
	v1 = 0;
	}
	FUN_140c31a60(auiArg0, auiArg1, v1);
	return v1;
}
}   // namespace f4m_140c297f0

// @f4 0x140c29890
namespace f4m_140c29890 {
extern int DAT_1438cce00;struct Allocator{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Allocator DAT_1438cc980;struct Owner;struct Object{Object* FUN_140c2bfe0(void*,unsigned char,Owner*,void*);};struct Owner{void FUN_140c31a60(void*,Object*);Object* FUN_140c29890(void*,const unsigned char&,void*,void*);};Object* Owner::FUN_140c29890(void* key,const unsigned char& kind,void* arg,void* last){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);Object* memory=(Object*)DAT_1438cc980.FUN_141b0efd0(0x70,0,false);Object* result;if(memory)result=memory->FUN_140c2bfe0(arg,kind,this,last);else result=0;FUN_140c31a60(key,result);return result;}
}   // namespace f4m_140c29890

// @f4 0x140c299f0
namespace f4m_140c299f0 {
struct BSStringPool {
	struct Entry;
};

template <class T, int N>
class DynamicMemoryManagementPol {};

template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N> {
public:
	char* pString;
	unsigned short sLen;
	unsigned short sMaxLen;

	BSStringT(const BSStringT& other) : pString(0), sLen(0), sMaxLen(0)
	{
		Set(other.pString ? other.pString : "", 0);
	}
	bool Set(const char* str, unsigned long long len) throw();
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class PipboyValue {
public:
	char header[24]; // src: PC_PDB_2019 0x140c299f0
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
	T value;
	PipboyPrimitiveValue(T val, PipboyValue* parent) throw();
	static void* operator new(size_t size) throw();
};

template <class T>
class PipboyPrimitiveValue;

class MemoryManager {
	template <class T>
	friend class PipboyPrimitiveValue;

protected:
	static void UpdateInitState(char* buf, unsigned* fence);

public:
	void* Allocate(unsigned long long size, unsigned align, bool aligned);
};

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

template <class T>
void* PipboyPrimitiveValue<T>::operator new(size_t size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
	return ((MemoryManager*)DAT_1438cc980)->Allocate(size, 0, false);
}

class PipboyObject : public PipboyValue {
public:
	char MemberMap[48];
	char AddedMemberIds[48];
	char RemovedMemberIds[24];
	bool bNewlyCreated;
private:
	void AddMember(const BSFixedString& name, PipboyValue* value);
public:
	template <class T>
	PipboyPrimitiveValue<T>& CreateMember(const BSFixedString& arName, const T& aValue);
};

template <>
PipboyPrimitiveValue<BSString>& PipboyObject::CreateMember<BSString>(const BSFixedString& arName, const BSString& aValue)
{
	PipboyPrimitiveValue<BSString>* member = new PipboyPrimitiveValue<BSString>(aValue, this);
	AddMember(arName, member);
	return *member;
}
}   // namespace f4m_140c299f0

// @f4 0x140c29ac0
namespace f4m_140c29ac0 {
// Opaque forward declarations
struct PipboyValue; // src: PDB 1.10.155
struct PipboyObject; // src: PDB 1.10.155
struct BSFixedString; // src: PDB 1.10.155
struct BSFixedStringCS; // src: PDB 1.10.155
struct PipboyPrimitiveValue_BGSLocalizedString; // src: reasoned
struct BGSLocalizedString; // src: PDB 1.10.155

// MemoryManager globals (from disassembly)
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// Vtable
extern const unsigned char DAT_142d2b618[];

// Callees
extern void FUN_141b0f450(char* aBuffer, unsigned int* aInitFence);
extern void* FUN_141b0efd0(char* aBuffer, unsigned int aSize, unsigned int aAlign, char aFlag);
extern void FUN_141b42770(void* dst, const void* src);
extern void FUN_141b427e0(void* thisPtr);
extern void FUN_140c47ac0(void* thisPtr, void* pParent);
extern void FUN_140c31a60(PipboyObject* thisPtr, const BSFixedString* arName, PipboyValue* aValue);

PipboyPrimitiveValue_BGSLocalizedString* FUN_140c29ac0(
    PipboyObject* thisPtr,
    const BSFixedString* arName,
    const BGSLocalizedString* aValue)
{
    void* v6;
    __int64 aRhs[1];

    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450((char*)DAT_1438cc980, &DAT_1438cce00);
    }

    v6 = FUN_141b0efd0((char*)DAT_1438cc980, 0x20, 0, false);

    if (v6 != nullptr)
    {
        FUN_141b42770(aRhs, (const void*)aValue);
        FUN_140c47ac0(v6, thisPtr);
        *(__int64*)v6 = (__int64)DAT_142d2b618;
        FUN_141b42770((void*)((char*)v6 + 0x18), aRhs);
        FUN_141b427e0(aRhs);
    }
    else
    {
        v6 = nullptr;
    }

    FUN_140c31a60(thisPtr, arName, (PipboyValue*)v6);
    return (PipboyPrimitiveValue_BGSLocalizedString*)v6;
}
}   // namespace f4m_140c29ac0

// @f4 0x140c29b80
namespace f4m_140c29b80 {
extern int DAT_1438cce00;struct Allocator{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Allocator DAT_1438cc980;struct Owner;struct Object{Object* FUN_140c2c1b0(void*,unsigned char,Owner*,void*);};struct Owner{void FUN_140c31a60(void*,Object*);Object* FUN_140c29b80(void*,const unsigned char&,void*,void*);};Object* Owner::FUN_140c29b80(void* key,const unsigned char& kind,void* arg,void* last){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);Object* memory=(Object*)DAT_1438cc980.FUN_141b0efd0(0x70,0,false);Object* result;if(memory)result=memory->FUN_140c2c1b0(arg,kind,this,last);else result=0;FUN_140c31a60(key,result);return result;}
}   // namespace f4m_140c29b80

// @f4 0x140c29c30
namespace f4m_140c29c30 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140c29c30(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c29c30

// @f4 0x140c29c80
namespace f4m_140c29c80 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140c29c80(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c29c80

// @f4 0x140c29cd0
namespace f4m_140c29cd0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140c29cd0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c29cd0

// @f4 0x140c29d20
namespace f4m_140c29d20 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140c29d20(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c29d20

// @f4 0x140c29d70
namespace f4m_140c29d70 {
extern "C" int FUN_140c47b10(void* self);

struct Cls_140c29d70 {
    uint8_t unk00[0x18];
    void** data;
    uint8_t unk20[8];
    uint32_t count;
};

extern "C" int FUN_140c29d70(Cls_140c29d70* self, void* key)
{
    uint32_t i = 0;
    if (i < self->count) {
        do {
            void** data = self->data;
            if (FUN_140c47b10(data[i]) == FUN_140c47b10(key)) {
                return static_cast<int>(i);
            }
            ++i;
        } while (i < self->count);
    }
    return -1;
}
}   // namespace f4m_140c29d70

// @f4 0x140c29dd0
namespace f4m_140c29dd0 {
struct Entry {
    uint64_t first;
    uint32_t second;
};

struct EntryArray {
    Entry* entries;
    uint32_t pad8;
    uint32_t padc;
    uint32_t count;
};

struct Out {
    Entry* cur;
    int* result;
    void* target;
};

extern "C" int FUN_140c28250(void* target, Entry* e);

int FUN_140c29dd0(EntryArray* arr, Out* holder)
{
    Entry* end = nullptr;
    Entry* it = nullptr;
    if (arr->count != 0) {
        it = arr->entries;
        end = it + arr->count;
    }
    int r = 1;
    while (it != end) {
        holder->cur->first = it->first;
        holder->cur->second = it->second;
        *holder->result = FUN_140c28250(holder->target, holder->cur);
        r = *holder->result;
        if (r != 1)
            break;
        ++it;
    }
    return r;
}
}   // namespace f4m_140c29dd0

// @f4 0x140c29e60
namespace f4m_140c29e60 {
// Looks up a form by id.  src: reasoned name
extern "C" void* FUN_140152c90(uint32_t formID);

// Special form id.  src: reasoned name
extern "C" void* DAT_1459dd780;

// One 0x10-byte array element.  src: reasoned name
struct Elem {
    void* p0;           // +0
    uint32_t f8;        // +8
    char pad00c[4];
};

// Copied element.  src: reasoned name
struct A {
    void* p0;           // +0
    uint32_t f8;        // +8
    char pad00c[4];
};

// Extra result/output pointers.  src: reasoned name
struct C {
    void** p0;          // +0
    uint8_t* p8;        // +8
};

// Output block.  src: reasoned name
struct Out {
    A* a;               // +0
    uint32_t* b;        // +8
    C* c;               // +0x10
};

// Form with a type byte at +0x1a and a sub-object at +0x50.  src: reasoned name
struct Form {
    char pad000[0x1a];
    uint8_t type;       // +0x1a
    char pad01b[0x35];
};

// Array with data at +0 and count at +0x10.  src: reasoned name
struct Arr {
    Elem* data;         // +0
    char pad008[8];
    uint32_t count;     // +0x10

    Elem* begin() const { return count == 0 ? 0 : data; }
    Elem* end() const { return count == 0 ? 0 : data + count; }
};

// Scans the array for the special form.  src: reasoned name
int FUN_140c29e60(Arr* self, Out* out)
{
    Elem* first = self->begin();
    Elem* last = self->end();

    if (first != last) {
    int result = 1;
    for (Elem* it = first; it != last; ++it) {
        uint32_t b = 1;
        void* elemP0 = it->p0;
        out->a->p0 = elemP0;
        out->a->f8 = it->f8;

        void* special = DAT_1459dd780;
        A* pa = out->a;
        C* c = out->c;
        if (special && pa->p0 == special) {
            Form* form = (Form*)FUN_140152c90(pa->f8);
            if (form && form->type == 0x40) {
                void* sub = (char*)form + 0x50;
                void** vtbl = *(void***)sub;
                if (((bool (*)(void*, void*, int))vtbl[1])(sub, *c->p0, 0))
                    *c->p8 = 1;
            }
            b = 0;
        }

        *out->b = b;
        result = (int)*out->b;
        if (result != 1)
            break;
    }
    return result;
    }
    return 1;
}
}   // namespace f4m_140c29e60

// @f4 0x140c29f60
namespace f4m_140c29f60 {
struct Item;
struct Context;

uint32_t FUN_140c287e0(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_140c29f60(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_140c287e0(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140c29f60

// @f4 0x140c29fd0
namespace f4m_140c29fd0 {
struct Entry {
    uint64_t first;
    uint32_t second;
};

struct EntryArray {
    Entry* entries;
    uint32_t pad8;
    uint32_t padc;
    uint32_t count;
};

struct Out {
    Entry* cur;
    int* result;
    void* target;
};

extern "C" int FUN_140c28560(void* target, Entry* e);

int FUN_140c29fd0(EntryArray* arr, Out* holder)
{
    Entry* end = nullptr;
    Entry* it = nullptr;
    if (arr->count != 0) {
        it = arr->entries;
        end = it + arr->count;
    }
    int r = 1;
    while (it != end) {
        holder->cur->first = it->first;
        holder->cur->second = it->second;
        *holder->result = FUN_140c28560(holder->target, holder->cur);
        r = *holder->result;
        if (r != 1)
            break;
        ++it;
    }
    return r;
}
}   // namespace f4m_140c29fd0
