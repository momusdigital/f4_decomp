// src/f4staging/f4blk_1406e0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <new>
#include <intrin.h>

// @f4 0x1406e8020
namespace f4m_1406e8020 {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureKeepAnEyeOn, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureKeepAnEyeOn_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406e8020

// @f4 0x1406e8070
namespace f4m_1406e8070 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureKeepAnEyeOn, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureKeepAnEyeOn
{
public:
	virtual ~BGSProcedureKeepAnEyeOn() { FUN_140010cf0(this); }

	void* FUN_1406e8070(unsigned int flags);
};

void* BGSProcedureKeepAnEyeOn::FUN_1406e8070(unsigned int flags)
{
	this->BGSProcedureKeepAnEyeOn::~BGSProcedureKeepAnEyeOn();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406e8070

// @f4 0x1406e8170
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406e8170 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1406e8170(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406e8170
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e8190
namespace f4m_1406e8190 {
class BGSProcedureKeepAnEyeOn;

bool FUN_1406e8190(const BGSProcedureKeepAnEyeOn*)
{
    return true;
}
}   // namespace f4m_1406e8190

// @f4 0x1406e81a0
namespace f4m_1406e81a0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373f270[];

uint8_t FUN_1406e81a0(const void*, uint32_t index)
{
    return DAT_14373f270[index].type;
}
}   // namespace f4m_1406e81a0

// @f4 0x1406e81c0
namespace f4m_1406e81c0 {
struct Object_1406e81c0
{
    uint32_t FUN_1406e81c0() const;

    uint8_t unk00[0x50];
    uint32_t unkBits : 3; // 0x50
    uint32_t flag : 1;    // bit 3
};

// Returns flag bit 3.
uint32_t Object_1406e81c0::FUN_1406e81c0() const
{
    return flag;
}
}   // namespace f4m_1406e81c0

// @f4 0x1406e81d0
namespace f4m_1406e81d0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373f270[];

const char* FUN_1406e81d0(const void*, uint32_t index)
{
    return DAT_14373f270[index].name;
}
}   // namespace f4m_1406e81d0

// @f4 0x1406e81f0
namespace f4m_1406e81f0 {
extern "C" {
    extern void* DAT_14373f278[];
}

extern "C" void* FUN_1406e81f0(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373f278[index];
}
}   // namespace f4m_1406e81f0

// @f4 0x1406e8210
namespace f4m_1406e8210 {
// FUN_1406e8210: calls virtual function 1 of the object in entry a_index of the table DAT_14373f278.
// src: reasoned (name unknown)
class Inner_1406e8210 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406e8210 {
    Inner_1406e8210* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406e8210 DAT_14373f278[];

struct Object_1406e8210 {
    uint64_t unk00;  // 00

    void FUN_1406e8210(uint32_t a_index);
};

void Object_1406e8210::FUN_1406e8210(uint32_t a_index)
{
    DAT_14373f278[a_index].object->Unk01();
}
}   // namespace f4m_1406e8210

// @f4 0x1406e8230
namespace f4m_1406e8230 {
class BSFixedString;
extern BSFixedString DAT_145a03188;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureKeepAnEyeOnParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes> {
public:
    virtual const BSFixedString& FUN_1406e8230() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>::FUN_1406e8230() const
{
    return DAT_145a03188;
}
}   // namespace f4m_1406e8230

// @f4 0x1406e8240
namespace f4m_1406e8240 {
// Returns the address of the static data object bound at this address.
extern "C" const char DAT_145a03188;

const char* FUN_1406e8240()
{
    return &DAT_145a03188;
}
}   // namespace f4m_1406e8240

// @f4 0x1406e8250
namespace f4m_1406e8250 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1406e8250(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406e8250

// @f4 0x1406e8270
namespace f4m_1406e8270 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1406e8270(void **item);
};

bool HolderStub::FUN_1406e8270(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406e8270

// @f4 0x1406e82b0
namespace f4m_1406e82b0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1406e82b0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406e82b0

// @f4 0x1406e82c0
namespace f4m_1406e82c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406e82c0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e82c0

// @f4 0x1406e8310
namespace f4m_1406e8310 {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

// Receiver at 0x100 inside the dispatcher.
struct DispatchSink {
    uint32_t unk00;
};

// Global dispatcher; only the sink at 0x100 is used here.
struct Dispatcher {
    uint64_t unk00;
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool FUN_1406e8310(void* unused, Record** recordSlot)
{
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406e8310

// @f4 0x1406e8360
namespace f4m_1406e8360 {
// src: RTTI .?AVBGSProcedureLock@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureLock {
public:
    virtual uint32_t FUN_1406e8360();  // vtable slot 17
    virtual bool FUN_1406e9f60();  // vtable slot 32
};

// Returns the constant 2 for this class.
uint32_t BGSProcedureLock::FUN_1406e8360()
{
    return 2;
}
}   // namespace f4m_1406e8360

// @f4 0x1406e8370
namespace f4m_1406e8370 {
// src: RTTI - BGSProcedureLock, virtual function slot 10 (vtable offset 0x48)

struct Object;

struct ObjectVtbl
{
    char unknown[0x98];
    bool (*is_usable)(Object *self);
};

struct Object
{
    ObjectVtbl *vtbl;
};

struct LockVtbl
{
    char unknown[0x48];
    void (*run)(void *self, void *argument);
};

struct Lock
{
    LockVtbl *vtbl;
};

struct Holder
{
    char unknown[0x08];
    Object *object;
};

struct LockArgument
{
    char unknown[0x08];
    Holder *holder;
};

struct LockResult
{
    char unknown[0x1c];
    bool finished;
};

void FUN_140716ee0(LockResult *result, Object *object);

void FUN_1406e8370(Lock *self, LockArgument *argument, LockResult *result)
{
    Holder *holder = argument->holder;
    if (holder->object == 0 || !holder->object->vtbl->is_usable(holder->object))
    {
        self->vtbl->run(self, argument);
    }

    if (holder->object != 0 && holder->object->vtbl->is_usable(holder->object))
    {
        FUN_140716ee0(result, holder->object);
        result->finished = true;
    }
}
}   // namespace f4m_1406e8370

// @f4 0x1406e8400
namespace f4m_1406e8400 {
uint64_t FUN_1406c0780(uint64_t, uint64_t, uint32_t, uint64_t);
uint64_t FUN_1406c09e0(uint64_t, uint32_t, uint64_t);

void FUN_1406e8400(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    FUN_1406c0780(arg1, arg2, 0, value1 + 0x8);
    *reinterpret_cast<uint8_t*>(value1 + 0x10) = 1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0x10);
    const uint64_t callResult2 = FUN_1406c09e0(arg1 + 0x8, 1, value5);
    if (!(callResult2 == 0)) {
        const uint8_t value7 = *reinterpret_cast<const uint8_t*>(callResult2 + 0x8);
        *reinterpret_cast<uint8_t*>(value1 + 0x12) = ((static_cast<uint8_t>(static_cast<uint32_t>(value7)) >> 1) & 1);
        return;
    }
    *reinterpret_cast<uint8_t*>(value1 + 0x12) = 1;
    return;
}
}   // namespace f4m_1406e8400

// @f4 0x1406e8480
namespace f4m_1406e8480 {
extern "C" void FUN_1406e8a40(void* self, void* arg);

struct VTable_1406e8480 {
    uint64_t unk_field_1[9];
    void (*func48)(void* self, void* arg);
    uint64_t unk_field_2[9];
    bool (*func98)(void* self);
};

struct Obj_1406e8480 {
    VTable_1406e8480* vtable;
};

struct Inner_1406e8480 {
    uint64_t unk_field_3;
    Obj_1406e8480* obj;
};

struct Arg_1406e8480 {
    uint64_t unk_field_4;
    Inner_1406e8480* inner;
};

extern "C" void FUN_1406e8480(Obj_1406e8480* self, Arg_1406e8480* arg)
{
    Inner_1406e8480* inner = arg->inner;
    Obj_1406e8480* obj = inner->obj;
    if (obj == nullptr || !obj->vtable->func98(obj)) {
        self->vtable->func48(self, arg);
        obj = inner->obj;
        if (obj == nullptr || !obj->vtable->func98(obj)) {
            return;
        }
    }
    FUN_1406e8a40(inner, arg);
}
}   // namespace f4m_1406e8480

// @f4 0x1406e8500
namespace f4m_1406e8500 {
// addr: 0x1406e8500
// src: public symbol name, PC_PDB_2019 0x1406e8500
// BGSProcedureLock::CreateExecState

class BGSLoadGameBuffer_1406e8500;
class IProcedureTreeExecState_1406e8500;

// BSFixedString::BSFixedString
void FUN_141b41ca0(void* apString) throw();
// BSFixedString::~BSFixedString
void FUN_141b41e60(void* apString) throw();
// BGSLoadGameBuffer::LoadDataEndian
void FUN_140d06e20(BGSLoadGameBuffer_1406e8500* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElementSize) throw();
// Reads a string from the save buffer.
void FUN_140d06d40(BGSLoadGameBuffer_1406e8500* apBuffer, void* apString) throw();
// BSCRC32::GenerateCRC
void FUN_141b10830(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();

class BSFixedString_1406e8500
{
public:
    BSFixedString_1406e8500() { FUN_141b41ca0(this); }
    ~BSFixedString_1406e8500() { FUN_141b41e60(this); }

    const char* m_pData;
};

class IProcedureTreeExecState_1406e8500
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void LoadGame(BGSLoadGameBuffer_1406e8500* apLoadGameBuffer, void* apCustomData) throw();
};

struct IBSTCreator_1406e8500
{
    virtual void Unk00();
    virtual IProcedureTreeExecState_1406e8500* Create() const throw();
};

struct FactoryEntry_1406e8500
{
    BSFixedString_1406e8500 key;
    IBSTCreator_1406e8500* value;
    FactoryEntry_1406e8500* next;
};

class BSTFactoryManager_1406e8500
{
public:
    const FactoryEntry_1406e8500* FindEntry(const BSFixedString_1406e8500& arKey, unsigned int& uiHash) const
    {
        FUN_141b10830(uiHash, (unsigned __int64)arKey.m_pData, 0);
        const FactoryEntry_1406e8500* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[uiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->next)
                {
                    do
                    {
                        if (pEntry->key.m_pData == arKey.m_pData)
                            return pEntry;
                        pEntry = pEntry->next;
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

    void* m_pUnk00;                         // +0x00
    unsigned int m_uiUnk08;                 // +0x08
    unsigned int m_uiCapacity;              // +0x0c
    void* m_pUnk10;                         // +0x10
    FactoryEntry_1406e8500* m_pSentinel;    // +0x18
    char m_Entries[0x1800];                 // +0x20
    FactoryEntry_1406e8500* m_pTable;       // +0x1820
};

// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeExecState>,256,BSTSingletonImplicit>>::QInstance
BSTFactoryManager_1406e8500& FUN_1406bf130() throw();

extern BSFixedString_1406e8500 DAT_145a031a8;

struct BGSProcedureLock_1406e8500 { void* pad[7]; IProcedureTreeExecState_1406e8500* FUN_1406e8500(); };
IProcedureTreeExecState_1406e8500* BGSProcedureLock_1406e8500::FUN_1406e8500()
{
    unsigned int uiHash;
    IProcedureTreeExecState_1406e8500* pState = 0;
    const FactoryEntry_1406e8500* pEntry = FUN_1406bf130().FindEntry(DAT_145a031a8, uiHash);
    if (pEntry)
    {
        IBSTCreator_1406e8500* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace f4m_1406e8500

// @f4 0x1406e85a0
namespace f4m_1406e85a0 {
class BGSProcedureLock; // src: RTTI
class IProcedure;       // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* FUN_141b41d40( BSFixedString* outStr, const char* text );
extern "C" void           FUN_141b41fc0( BSFixedString* dst, const BSFixedString* src );
extern "C" void           FUN_141b41e60( BSFixedString* str );
extern "C" void           FUN_141b10830( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           FUN_140010200(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void FUN_140012400( ProcedureFactoryTable* table );
extern "C" int  FUN_142936bcc( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    FUN_141b41fc0( this, FUN_141b41d40( &temp, text ) );
    FUN_141b41e60( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureLock, IProcedure>         ProcedureLockCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a03198;
extern "C" uint64_t      DAT_145a05630;
extern "C" uint32_t      DAT_145a05638;
extern "C" void          DAT_142bbaff0();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureLockFactory() // src: RTTI
{
    DAT_145a03198.Assign( "LockDoors" );

    if ( ( DAT_145a05638 & 1 ) == 0 )
    {
        DAT_145a05638 |= 1;
        void* self = new ( &DAT_145a05630 )
            AutoRegisterFactory<ProcedureLockCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a03198.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a03198, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a05630 ) AutoRegisterCreator<BGSProcedureLock, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bbaff0 );
    }
}
}   // namespace f4m_1406e85a0

// @f4 0x1406e86d0
namespace f4m_1406e86d0 {
// src: RTTI .?AVBGSProcedureUnlock@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureUnlock {
public:
    virtual uint32_t FUN_1406e86d0();  // vtable slot 17
    virtual bool FUN_1406e9f70();  // vtable slot 32
};

// Returns the constant 1 for this class.
uint32_t BGSProcedureUnlock::FUN_1406e86d0()
{
    return 1;
}
}   // namespace f4m_1406e86d0

// @f4 0x1406e86e0
namespace f4m_1406e86e0 {
uint64_t FUN_1406c0780(uint64_t, uint64_t, uint32_t, uint64_t);

uint64_t FUN_1406e86e0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    const uint64_t callResult1 = FUN_1406c0780(arg1, arg2, 0, value1 + 0x8);
    *reinterpret_cast<uint8_t*>(value1 + 0x10) = 0;
    *reinterpret_cast<uint8_t*>(value1 + 0x12) = 0;
    return callResult1;
}
}   // namespace f4m_1406e86e0

// @f4 0x1406e8710
namespace f4m_1406e8710 {
extern "C" void FUN_1406e8a40(void* self, void* arg);

struct VTable_1406e8480 {
    uint64_t unk_field_1[9];
    void (*func48)(void* self, void* arg);
    uint64_t unk_field_2[9];
    bool (*func98)(void* self);
};

struct Obj_1406e8480 {
    VTable_1406e8480* vtable;
};

struct Inner_1406e8480 {
    uint64_t unk_field_3;
    Obj_1406e8480* obj;
};

struct Arg_1406e8480 {
    uint64_t unk_field_4;
    Inner_1406e8480* inner;
};

extern "C" void FUN_1406e8710(Obj_1406e8480* self, Arg_1406e8480* arg)
{
    Inner_1406e8480* inner = arg->inner;
    Obj_1406e8480* obj = inner->obj;
    if (obj == nullptr || !obj->vtable->func98(obj)) {
        self->vtable->func48(self, arg);
        obj = inner->obj;
        if (obj == nullptr || !obj->vtable->func98(obj)) {
            return;
        }
    }
    FUN_1406e8a40(inner, arg);
}
}   // namespace f4m_1406e8710

// @f4 0x1406e8790
namespace f4m_1406e8790 {
// addr: 0x1406e8500
// src: public symbol name, PC_PDB_2019 0x1406e8500
// BGSProcedureLock::CreateExecState

class BGSLoadGameBuffer_1406e8500;
class IProcedureTreeExecState_1406e8500;

// BSFixedString::BSFixedString
void FUN_141b41ca0(void* apString) throw();
// BSFixedString::~BSFixedString
void FUN_141b41e60(void* apString) throw();
// BGSLoadGameBuffer::LoadDataEndian
void FUN_140d06e20(BGSLoadGameBuffer_1406e8500* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElementSize) throw();
// Reads a string from the save buffer.
void FUN_140d06d40(BGSLoadGameBuffer_1406e8500* apBuffer, void* apString) throw();
// BSCRC32::GenerateCRC
void FUN_141b10830(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();

class BSFixedString_1406e8500
{
public:
    BSFixedString_1406e8500() { FUN_141b41ca0(this); }
    ~BSFixedString_1406e8500() { FUN_141b41e60(this); }

    const char* m_pData;
};

class IProcedureTreeExecState_1406e8500
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void LoadGame(BGSLoadGameBuffer_1406e8500* apLoadGameBuffer, void* apCustomData) throw();
};

struct IBSTCreator_1406e8500
{
    virtual void Unk00();
    virtual IProcedureTreeExecState_1406e8500* Create() const throw();
};

struct FactoryEntry_1406e8500
{
    BSFixedString_1406e8500 key;
    IBSTCreator_1406e8500* value;
    FactoryEntry_1406e8500* next;
};

class BSTFactoryManager_1406e8500
{
public:
    const FactoryEntry_1406e8500* FindEntry(const BSFixedString_1406e8500& arKey, unsigned int& uiHash) const
    {
        FUN_141b10830(uiHash, (unsigned __int64)arKey.m_pData, 0);
        const FactoryEntry_1406e8500* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[uiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->next)
                {
                    do
                    {
                        if (pEntry->key.m_pData == arKey.m_pData)
                            return pEntry;
                        pEntry = pEntry->next;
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

    void* m_pUnk00;                         // +0x00
    unsigned int m_uiUnk08;                 // +0x08
    unsigned int m_uiCapacity;              // +0x0c
    void* m_pUnk10;                         // +0x10
    FactoryEntry_1406e8500* m_pSentinel;    // +0x18
    char m_Entries[0x1800];                 // +0x20
    FactoryEntry_1406e8500* m_pTable;       // +0x1820
};

// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeExecState>,256,BSTSingletonImplicit>>::QInstance
BSTFactoryManager_1406e8500& FUN_1406bf130() throw();

extern BSFixedString_1406e8500 DAT_145a031a8;

struct BGSProcedureLock_1406e8500 { void* pad[7]; IProcedureTreeExecState_1406e8500* FUN_1406e8790(); };
IProcedureTreeExecState_1406e8500* BGSProcedureLock_1406e8500::FUN_1406e8790()
{
    unsigned int uiHash;
    IProcedureTreeExecState_1406e8500* pState = 0;
    const FactoryEntry_1406e8500* pEntry = FUN_1406bf130().FindEntry(DAT_145a031a8, uiHash);
    if (pEntry)
    {
        IBSTCreator_1406e8500* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace f4m_1406e8790

// @f4 0x1406e8830
namespace f4m_1406e8830 {
class BGSProcedureUnlock; // src: RTTI
class IProcedure;         // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* FUN_141b41d40( BSFixedString* outStr, const char* text );
extern "C" void           FUN_141b41fc0( BSFixedString* dst, const BSFixedString* src );
extern "C" void           FUN_141b41e60( BSFixedString* str );
extern "C" void           FUN_141b10830( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           FUN_140010200(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void FUN_140012400( ProcedureFactoryTable* table );
extern "C" int  FUN_142936bcc( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    FUN_141b41fc0( this, FUN_141b41d40( &temp, text ) );
    FUN_141b41e60( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureUnlock, IProcedure>       ProcedureUnlockCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a031a0;
extern "C" uint64_t      DAT_145a05640;
extern "C" uint32_t      DAT_145a05648;
extern "C" void          DAT_142bbb000();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureUnlockFactory() // src: RTTI
{
    DAT_145a031a0.Assign( "UnlockDoors" );

    if ( ( DAT_145a05648 & 1 ) == 0 )
    {
        DAT_145a05648 |= 1;
        void* self = new ( &DAT_145a05640 )
            AutoRegisterFactory<ProcedureUnlockCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a031a0.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a031a0, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a05640 ) AutoRegisterCreator<BGSProcedureUnlock, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bbb000 );
    }
}
}   // namespace f4m_1406e8830

// @f4 0x1406e8960
namespace f4m_1406e8960 {
class FUN_1406e8960_Base
{
public:
    FUN_1406e8960_Base() : data(NULL), a(1), b(0) {}
    virtual ~FUN_1406e8960_Base();

    void*   data; // 0x08
    uint8_t a;    // 0x10
    uint8_t b;    // 0x11
    uint8_t lock; // 0x12
};

// Reasoned: constructor of the lock/unlock procedure state.
class BGSProcedureLockUnlockExecState : public FUN_1406e8960_Base
{
public:
    BGSProcedureLockUnlockExecState();
    virtual ~BGSProcedureLockUnlockExecState();
};

BGSProcedureLockUnlockExecState::BGSProcedureLockUnlockExecState()
{
    lock = 1;
}
}   // namespace f4m_1406e8960

// @f4 0x1406e8990
namespace f4m_1406e8990 {
extern void* DAT_142cf6fb8[];
extern void* DAT_142c49808[];
void FUN_1406e89c0(void* apThis);

void FUN_1406e8990(void** apThis)
{
	*apThis = DAT_142cf6fb8;
	FUN_1406e89c0(apThis);
	*apThis = DAT_142c49808;
}
}   // namespace f4m_1406e8990

// @f4 0x1406e89c0
namespace f4m_1406e89c0 {
extern "C" void* FUN_140005480();
extern "C" void* FUN_140004370(void* a, void* b);

struct Obj_1406e5ff0 {
    uint64_t unk00;
    void* unk08;
};

extern "C" void FUN_1406e89c0(Obj_1406e5ff0* self)
{
    void* p = self->unk08;
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void* (*FnB8)(void*);
        void* r = reinterpret_cast<FnB8>(vtable[0x17])(p);
        void* a = FUN_140005480();
        void* b = FUN_140004370(a, r);
        if (b != nullptr) {
            void** vt = *reinterpret_cast<void***>(b);
            typedef void (*Fn10)(void*, void*);
            reinterpret_cast<Fn10>(vt[2])(b, p);
        }
        self->unk08 = nullptr;
    } else {
        self->unk08 = nullptr;
    }
}
}   // namespace f4m_1406e89c0

// @f4 0x1406e8c80
namespace f4m_1406e8c80 {
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    void SaveString(const char* apString, unsigned auiLength);
    void SaveDataEndian(const void* apData, unsigned auiLength, unsigned auiSize, unsigned auiVersion);
    void SaveData(const bool* apValues, unsigned auiLength, unsigned auiVersion)
    {
        if (auiLength == 1) {
            bool bValue = *apValues;
            unsigned uiEnd = uiPosition + 1;
            if (uiEnd > uiCapacity)
                ExpandBuffer(uiEnd);
            pBuffer[uiPosition] = bValue;
            uiPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, 1, auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned auiSize);
    unsigned char* pBuffer;
    unsigned uiCapacity;
    unsigned uiPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};
class CustomActorPackageData;

class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual BSFixedString* GetName() const;   // return type is a guess
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

class BGSProcedureLockUnlockExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*);

    const IAIWorldLocation* pLocation;
    bool bLock;
    bool bDone;
    bool bWarnBeforeLocking;
};

// src: PC_PDB_2019 0x1406e8c80
void BGSProcedureLockUnlockExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    bool bhasLocation = pLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, 1, 0);
    if (bhasLocation) {
        apSaveGameBuffer->SaveString(pLocation->GetName()->QString(), 0);
        pLocation->SaveGame(apSaveGameBuffer);
    }
    apSaveGameBuffer->SaveData(&bLock, 1, 0);
    apSaveGameBuffer->SaveData(&bDone, 1, 0);
}
}   // namespace f4m_1406e8c80

// @f4 0x1406e8d70
namespace f4m_1406e8d70 {
// src: symbol map (BSFixedString); constructor and destructor are out of line
class BSFixedString
{
public:
    void FUN_141b41ca0();       // constructor (empty string)
    void FUN_141b41e60();       // destructor

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    void FUN_140d06d40(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

class CustomActorPackageData;

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

// src: symbol map (IBSTCreator<IAIWorldLocation>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 16, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a type name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 1a0
};

// src: symbol map (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> AIWorldLocationFactory;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    void reset()
    {
        T* pointer = m_pointer;
        if (pointer) {
            m_pointer = 0;
            if (_InterlockedDecrement(&pointer->m_refCount) == 0)
                delete pointer;
        }
    }

    T* m_pointer;
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);   // slot 7
};

// src: PC_PDB_2019 (BGSProcedureLockUnlockExecState)
class BGSProcedureLockUnlockExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pLocation;      // 08
    bool bLock;                             // 10
    bool bDone;                             // 11
    bool bWarnBeforeLocking;                // 12
};

// src: PC_PDB_2019 0x1406e8d70
void BGSProcedureLockUnlockExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    bool bhasLocation;
    apLoadGameBuffer->LoadDataEndian(&bhasLocation, sizeof(bhasLocation), sizeof(bhasLocation));
    if (bhasLocation) {
        BSFixedString string;
        string.FUN_141b41ca0();
        apLoadGameBuffer->FUN_140d06d40(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pLocation = location;
        string.FUN_141b41e60();
    }
    apLoadGameBuffer->LoadDataEndian(&bLock, sizeof(bLock), sizeof(bLock));
    apLoadGameBuffer->LoadDataEndian(&bDone, sizeof(bDone), sizeof(bDone));
}
}   // namespace f4m_1406e8d70

// @f4 0x1406e8ea0
namespace f4m_1406e8ea0 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Handle(Arg* arg) = 0;  // vtable +0xd0
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_1406e8ea0(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::FUN_1406e8ea0(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_1406e8ea0

// @f4 0x1406e8ec0
namespace f4m_1406e8ec0 {
void* FUN_1406e8ec0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1406e8ec0

// @f4 0x1406e8ed0
namespace f4m_1406e8ed0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406e8ed0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1406e8ed0

// @f4 0x1406e8f00
namespace f4m_1406e8f00 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406e8f00(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406e8f00

// @f4 0x1406e8f20
namespace f4m_1406e8f20 {
struct BSFixedString_1406e8f20 {
    const char* data;
};

struct _Obj_1406e8f20 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406e8f20 {
    void** vtbl;
    _Obj_1406e8f20* GetObj() {
        typedef _Obj_1406e8f20* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406e8f20 {
    const char* key;
    _Val_1406e8f20* val;
    _Entry_1406e8f20* next;
};

extern "C" {
    extern BSFixedString_1406e8f20 DAT_145a03198;
    void FUN_141b10830(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406e8f20 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406e8f20* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406e8f20* entries;

    _Entry_1406e8f20* Find(uint32_t h, const BSFixedString_1406e8f20& key) {
        _Entry_1406e8f20* res = 0;
        if (entries) {
            _Entry_1406e8f20* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" _Table_1406e8f20* FUN_140012080();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406e8f20() {
    _Table_1406e8f20* tbl = FUN_140012080();
    const BSFixedString_1406e8f20& k = DAT_145a03198;
    uint32_t h;
    FUN_141b10830(&h, k.data, 0);
    _Entry_1406e8f20* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406e8f20* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406e8f20

// @f4 0x1406e8fe0
namespace f4m_1406e8fe0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406e8fe0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e8fe0
