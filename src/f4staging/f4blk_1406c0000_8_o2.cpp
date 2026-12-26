// src/f4staging/f4blk_1406c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1406c8010
namespace f4m_1406c8010 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1406c8010(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1406c8010

// @f4 0x1406c8020
namespace f4m_1406c8020 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t unk28;
    uint8_t unk2A;
    uint8_t unk2B;
};

unsigned int FUN_1406c8020(UnkObject* self) {
    return self->unk2B;
}
}   // namespace f4m_1406c8020

// @f4 0x1406c8030
namespace f4m_1406c8030 {
class BSFixedString;
extern BSFixedString DAT_145a030b0;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureActivateParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes> {
public:
    virtual const BSFixedString& FUN_1406c8030() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::FUN_1406c8030() const
{
    return DAT_145a030b0;
}
}   // namespace f4m_1406c8030

// @f4 0x1406c8040
namespace f4m_1406c8040 {
class BSFixedString;
extern BSFixedString DAT_145a030b8;

class BGSProcedureActivateExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureActivateExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_1406c8040() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureActivateExecState, IProcedureTreeExecState>::FUN_1406c8040() const
{
    return DAT_145a030b8;
}
}   // namespace f4m_1406c8040

// @f4 0x1406c8050
namespace f4m_1406c8050 {
// src: reasoned name

extern unsigned char DAT_145a030b0[];

void* FUN_1406c8050()
{
    return DAT_145a030b0;
}
}   // namespace f4m_1406c8050

// @f4 0x1406c8060
namespace f4m_1406c8060 {
// src: reasoned name - null-checked virtual predicate dispatch at vtable slot 0x98

struct CBlkPredicate;

struct CBlkPredicateVtbl
{
    char pad_0x00[0x98];
    bool (__fastcall *test)(CBlkPredicate *);
};

struct CBlkPredicate
{
    CBlkPredicateVtbl *vtable;
};

bool FUN_1406c8060(CBlkPredicate *obj)
{
    if (obj != nullptr && obj->vtable->test(obj))
        return true;
    return false;
}
}   // namespace f4m_1406c8060

// @f4 0x1406c8150
namespace f4m_1406c8150 {
// Reasoned: bit 4 of the flag byte at 0x83.
struct FUN_1406c8150_Object
{
    void FUN_1406c8150(bool on);

    uint8_t unk00[0x83];
    uint8_t flags; // 0x83
};

void FUN_1406c8150_Object::FUN_1406c8150(bool on)
{
    flags = (flags & ~0x10) | (on ? 0x10 : 0);
}
}   // namespace f4m_1406c8150

// @f4 0x1406c8170
namespace f4m_1406c8170 {
struct Object;

struct Object
{
    uint8_t pad0[0x48];
    unsigned char m48; // +0x48
};

void FUN_142503940(void*);

void FUN_1406c8170(Object* apArg1)
{
    FUN_142503940(&apArg1->m48);
}
}   // namespace f4m_1406c8170

// @f4 0x1406c8180
namespace f4m_1406c8180 {
struct Record_1406c8180
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned short unk38;
    unsigned char unk3a;
    unsigned char flags;
};
void FUN_1406c8180(Record_1406c8180* record, unsigned char value)
{
    record->flags &= 0xefu;
    record->flags |= value;
}
}   // namespace f4m_1406c8180

// @f4 0x1406c8190
namespace f4m_1406c8190 {
void FUN_140e22fe0();

void FUN_1406c8190(void)
{
    FUN_140e22fe0();
    return;
}
}   // namespace f4m_1406c8190

// @f4 0x1406c81a0
namespace f4m_1406c81a0 {
struct Record_1406c81a0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned short unk38;
    unsigned char unk3a;
    unsigned char flags;
};
void FUN_1406c81a0(Record_1406c81a0* record, unsigned char value)
{
    record->flags &= 0xf3u;
    record->flags |= value;
}
}   // namespace f4m_1406c81a0

// @f4 0x1406c81b0
namespace f4m_1406c81b0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1406c81b0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406c81b0

// @f4 0x1406c81d0
namespace f4m_1406c81d0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1406c81d0(void **item);
};

bool HolderStub::FUN_1406c81d0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406c81d0

// @f4 0x1406c8210
namespace f4m_1406c8210 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1406c8210(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406c8210

// @f4 0x1406c8220
namespace f4m_1406c8220 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406c8220(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406c8220

// @f4 0x1406c8270
namespace f4m_1406c8270 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1406c8270(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406c8270

// @f4 0x1406c82c0
namespace f4m_1406c82c0 {
// src: RTTI .?AVBGSProcedureDialogue@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureDialogue {
public:
    virtual uint32_t FUN_1406c82c0();  // vtable slot 17
};

// Returns the constant 5 for this class.
uint32_t BGSProcedureDialogue::FUN_1406c82c0()
{
    return 5;
}
}   // namespace f4m_1406c82c0

// @f4 0x1406c82d0
namespace f4m_1406c82d0 {
struct BGSProcedureDialogue;

struct ProcedureKey {
    void* key;
};

struct ProcedureSlot {
    ProcedureKey* keyHolder;
    void* value;
};

int FUN_140db8920(void* key);
int FUN_1406c86c0(void* value, ProcedureSlot* slot);
int FUN_1406c8960(void* value, ProcedureSlot* slot);

int FUN_1406c82d0(BGSProcedureDialogue* dialogue, ProcedureSlot* slot)
{
    ProcedureKey* keyHolder = slot->keyHolder;
    void* value = slot->value;
    void* key = keyHolder->key;
    int kind = FUN_140db8920(key);
    int result = kind;
    if (kind >= 0) {
        if (kind > 1) {
            if (kind <= 3) {
                return FUN_1406c8960(value, slot);
            }
        } else {
            result = FUN_1406c86c0(value, slot);
        }
    }
    return result;
}
}   // namespace f4m_1406c82d0

// @f4 0x1406c8330
namespace f4m_1406c8330 {
class BGSProcedureDialogue; // src: RTTI
class IProcedure;           // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureDialogue, IProcedure>     ProcedureDialogueCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a030c0;
extern "C" uint64_t      DAT_145a050a0;
extern "C" uint32_t      DAT_145a050a8;
extern "C" void          DAT_142bb96b0();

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

void RegisterProcedureDialogueFactory() // src: RTTI
{
    DAT_145a030c0.Assign( "Dialogue" );

    if ( ( DAT_145a050a8 & 1 ) == 0 )
    {
        DAT_145a050a8 |= 1;
        void* self = new ( &DAT_145a050a0 )
            AutoRegisterFactory<ProcedureDialogueCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a030c0.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a030c0, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a050a0 ) AutoRegisterCreator<BGSProcedureDialogue, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bb96b0 );
    }
}
}   // namespace f4m_1406c8330

// @f4 0x1406c8460
namespace f4m_1406c8460 {
struct Member14
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0xc];
	Member14 k14;
};
extern void* DAT_142cf0158[];
void FUN_1405a0e60(void* apThis);
extern void* DAT_142c49808[];

void FUN_1406c8460(Object* apThis)
{
	apThis->pVtable = DAT_142cf0158;
	FUN_1405a0e60(&apThis->k14);
	apThis->pVtable = DAT_142c49808;
}
}   // namespace f4m_1406c8460

// @f4 0x1406c84a0
namespace f4m_1406c84a0 {
// src: RTTI .?AVBGSProcedureDialogueExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureDialogueExecState {
public:
    virtual void FUN_1406c84a0();  // vtable slot 2
    virtual void FUN_1406c86b0();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureDialogueExecState::FUN_1406c84a0()
{
}
}   // namespace f4m_1406c84a0

// @f4 0x1406c84b0
namespace f4m_1406c84b0 {
extern "C" int FUN_140db8920(void* self);
extern "C" void FUN_1406c8960(void* self, void* arg);
extern "C" void FUN_1406c86c0(void* self, void* arg);

extern "C" void FUN_1406c84b0(void* self, void* arg)
{
    void* vtable = *reinterpret_cast<void**>(arg);
    void* obj = *reinterpret_cast<void**>(vtable);
    int result = FUN_140db8920(obj);
    if (result < 0) {
        return;
    }
    if (result > 1) {
        if (result > 3) {
            return;
        }
        FUN_1406c8960(self, arg);
        return;
    }
    FUN_1406c86c0(self, arg);
}
}   // namespace f4m_1406c84b0

// @f4 0x1406c8510
namespace f4m_1406c8510 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (Actor)
class Actor : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool FUN_140023740(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    FUN_140023740(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = value;
                const uint32_t size = m_size + sizeof(T);
                if (size > m_capacity)
                    ExpandBuffer(size);
                *(T*)(m_buffer + m_size) = copy;
                m_size = size;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

class CustomActorPackageData;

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
    BSTSmartPointer(const BSTSmartPointer& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamWrite)
class BSPathingStreamWrite
{
public:
    virtual void vf00();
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
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void FUN_140f3fe10(BGSSaveGameBuffer* buffer);                // constructor
    void FUN_140f3fe30();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};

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
    // src: reasoned name (slot 23, the type name saved before the location)
    virtual const BSFixedString& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;       // slot 24
};

// src: PC_PDB_2019 (BGSTopicSubtypeUnion)
class BGSTopicSubtypeUnion
{
public:
    void SaveGame(BGSSaveFormBuffer* buffer);

    uint8_t pad00[0x8];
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
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);   // slot 6
};

// src: RTTI (BGSProcedureDialogueExecState); the layout is reasoned from this function
class BGSProcedureDialogueExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveFormBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefHandle();
    }

    float fTimer;                           // 08
    ActorHandle hSpeaker;                   // 0c
    ActorHandle hTarget;                    // 10
    BGSTopicSubtypeUnion TopicSelection;    // 14
    bool bStarted;                          // 1c
};

// src: PC_PDB_2019 0x1406c8510
void BGSProcedureDialogueExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    apSaveGameBuffer->Write(fTimer);
    SaveActor(apSaveGameBuffer, hSpeaker);
    SaveActor(apSaveGameBuffer, hTarget);
    TopicSelection.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(bStarted);
}
}   // namespace f4m_1406c8510

// @f4 0x1406c8640
namespace f4m_1406c8640 {
struct Object;

struct Member8_Object
{
	char data[0x4];
};

struct Memberc_Object
{
	char data[0x4];
};

struct Member10_Object
{
	char data[0x4];
};

struct Member14_Object
{
	char data[0x8];
};

struct Member1c_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Memberc_Object kc;
	Member10_Object k10;
	Member14_Object k14;
	Member1c_Object k1c;
};

void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);
void FUN_14001de60(unsigned __int64, void*);
void FUN_1405a11f0(void*, unsigned __int64);

void FUN_1406c8640(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140d06e20(auiArg1, &apThis->k8, 4, 4);
	FUN_14001de60(auiArg1, &apThis->kc);
	FUN_14001de60(auiArg1, &apThis->k10);
	FUN_1405a11f0(&apThis->k14, auiArg1);
	FUN_140d06e20(auiArg1, &apThis->k1c, 1, 1);
}
}   // namespace f4m_1406c8640

// @f4 0x1406c86b0
namespace f4m_1406c86b0 {
// src: RTTI .?AVBGSProcedureDialogueExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureDialogueExecState {
public:
    virtual void FUN_1406c84a0();  // vtable slot 2
    virtual void FUN_1406c86b0();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureDialogueExecState::FUN_1406c86b0()
{
}
}   // namespace f4m_1406c86b0

// @f4 0x1406c86c0
namespace f4m_1406c86c0 {
extern const unsigned DAT_1438cce04;
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() throw() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class AIProcess {
public:
  void SetTalkingtoPC(bool);
};
class BGSScene;
class BSFadeNode {
public:
  bool IsFullyVisible() const;
};
class NiAVObject {
public:
  struct Methods {
    void *objectMethods[6];
    BSFadeNode *(*AsFadeNode)(NiAVObject *);
  } *methods;
  char objectState[0x108 - 8];
  unsigned long long m_uFlags;
  bool TestFlag(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
  BSFadeNode *GetFadeNode() {
    return TestFlag(14) ? methods->AsFadeNode(this) : 0;
  }
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0x30];
  AIProcess *pCurrentProcess;
  struct Methods {
    void *referenceMethods[92];
    BGSScene *(*GetCurrentScene)(const Actor *);
    void *dialogueMethods[4];
    void (*StopCurrentDialogue)(Actor *, bool);
    void *visualMethods[42];
    NiAVObject *(*Get3D)(const Actor *);
    void *actorMethods[105];
    void (*EndDialogue)(Actor *);
  };
  const Methods *methods() const {
    return *reinterpret_cast<const Methods *const *>(this);
  }
  bool IsKnockedOut() const;
  bool GetGhost() const;
};
class PlayerCharacter : public Actor {
public:
  char playerData[0xdfd - 0x308];
  unsigned char : 4;
  unsigned char bGreetingPlayer : 1;
  char controlState[2];
  unsigned char : 6;
  unsigned char bSayingHello : 1;
  bool IsImportantConversationRunning();
  bool GetCanForceGreet();
};
class MenuTopicManager {
public:
  char topicState[0x4c];
  bool bMenuOpen;
};
class TESTopicInfo;
class BGSTopicSubtypeUnion {
public:
  unsigned eMode, eGeneralTopicSubtype;
  bool IsForceGreet() const {
    return eMode == 1 && eGeneralTopicSubtype == 0x58;
  }
  TESTopicInfo *GetTopicInfo(TESObjectREFR *, TESObjectREFR *, bool &) const;
};
class TaskQueueInterface {
public:
  void QueueActorGreetPlayer(Actor &, TESTopicInfo *);
};
extern TaskQueueInterface *DAT_145ac64f0;
extern MenuTopicManager *DAT_1458ceb30;
extern PlayerCharacter *DAT_145aa4388;
extern unsigned DAT_145aa4390;
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(DAT_1438cce04) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandles;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class BGSProcessContext {
public:
  struct Data {
    Actor *pActor;
    char packageData[0x28 - 8];
    float fDeltaTime;
  } *pData;
  void FUN_1407170e0();
};
class BGSProcedureDialogueExecState {
public:
  void *methods;
  float fEventWaitTimer;
  ActorHandle hInitiatingActor, hTargetActor;
  BGSTopicSubtypeUnion TopicSelection;
  bool bCompleted;

protected:
  void ProcessHigh(BGSProcessContext &arContext) throw();
};
// src: PC_PDB_2019 0x1406c86c0
void BGSProcedureDialogueExecState::ProcessHigh(
    BGSProcessContext &arContext) throw() {
  Actor *actor = arContext.pData->pActor;
  if (!actor->pCurrentProcess)
    return;
  if (bCompleted) {
    arContext.FUN_1407170e0();
    return;
  }
  if (hInitiatingActor.iBits != DAT_145aa4390 &&
      hTargetActor.iBits != DAT_145aa4390) {
    bool finish = false;
    if (fEventWaitTimer < 0)
      finish = true;
    else {
      NiPointer<Actor> spactor;
      ActorHandles::GetSmartPointer(hInitiatingActor, spactor);
      NiPointer<Actor> sptarget;
      ActorHandles::GetSmartPointer(hTargetActor, sptarget);
      if (!spactor || !sptarget)
        finish = true;
      else if (!actor->methods()->GetCurrentScene(actor))
        fEventWaitTimer -= arContext.pData->fDeltaTime;
    }
    if (finish) {
      bCompleted = true;
      actor->methods()->EndDialogue(actor);
      arContext.FUN_1407170e0();
    }
  } else {
    bool bdispositionFailure = false;
    actor->pCurrentProcess->SetTalkingtoPC(true);
    TESTopicInfo *info = 0;
    if (!TopicSelection.IsForceGreet())
      info = TopicSelection.GetTopicInfo(actor, DAT_145aa4388,
                                         bdispositionFailure);
    actor->pCurrentProcess->SetTalkingtoPC(false);
    if (!DAT_1458ceb30->bMenuOpen && !DAT_145aa4388->bSayingHello &&
        !DAT_145aa4388->IsImportantConversationRunning() &&
        !DAT_145aa4388->bGreetingPlayer) {
      actor->methods()->EndDialogue(actor);
      BSFadeNode *fade = actor->methods()->Get3D(actor)
                             ? actor->methods()->Get3D(actor)->GetFadeNode()
                             : 0;
      if ((!actor->IsKnockedOut() && DAT_145aa4388->GetCanForceGreet() &&
           fade && fade->IsFullyVisible()) ||
          actor->GetGhost()) {
        bCompleted = true;
        arContext.FUN_1407170e0();
        actor->methods()->StopCurrentDialogue(actor, false);
        DAT_145ac64f0->QueueActorGreetPlayer(*actor, info);
      }
    }
  }
}
}   // namespace f4m_1406c86c0

// @f4 0x1406c8a60
namespace f4m_1406c8a60 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406c8a60(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1406c8a60

// @f4 0x1406c8a90
namespace f4m_1406c8a90 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406c8a90(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406c8a90

// @f4 0x1406c8ab0
namespace f4m_1406c8ab0 {
struct BSFixedString_1406c8ab0 {
    const char* data;
};

struct _Obj_1406c8ab0 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406c8ab0 {
    void** vtbl;
    _Obj_1406c8ab0* GetObj() {
        typedef _Obj_1406c8ab0* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406c8ab0 {
    const char* key;
    _Val_1406c8ab0* val;
    _Entry_1406c8ab0* next;
};

extern "C" {
    extern BSFixedString_1406c8ab0 DAT_145a030c0;
    void FUN_141b10830(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406c8ab0 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406c8ab0* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406c8ab0* entries;

    _Entry_1406c8ab0* Find(uint32_t h, const BSFixedString_1406c8ab0& key) {
        _Entry_1406c8ab0* res = 0;
        if (entries) {
            _Entry_1406c8ab0* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_1406c8ab0* FUN_140012080();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406c8ab0() {
    _Table_1406c8ab0* tbl = FUN_140012080();
    const BSFixedString_1406c8ab0& k = DAT_145a030c0;
    uint32_t h;
    FUN_141b10830(&h, k.data, 0);
    _Entry_1406c8ab0* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406c8ab0* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406c8ab0

// @f4 0x1406c8b70
namespace f4m_1406c8b70 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406c8b70(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406c8b70

// @f4 0x1406c8bf0
namespace f4m_1406c8bf0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406c8bf0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406c8bf0

// @f4 0x1406c8ca0
namespace f4m_1406c8ca0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406c8ca0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406c8ca0

// @f4 0x1406c8cc0
namespace f4m_1406c8cc0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406c8cc0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406c8cc0

// @f4 0x1406c8d10
namespace f4m_1406c8d10 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1406c8d10(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406c8d10

// @f4 0x1406c8d60
namespace f4m_1406c8d60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406c8d60(ManagedObject* const& object)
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
}   // namespace f4m_1406c8d60

// @f4 0x1406c8de0
namespace f4m_1406c8de0 {
class TESForm;
class FormEntryArray;

struct FormEntry1406c8de0 {
    TESForm* form;
};

struct FormTypeCollector1406c8de0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry1406c8de0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1406c8de0(FormTypeCollector1406c8de0* collector, const FormEntry1406c8de0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1406c8de0

// @f4 0x1406c8e20
namespace f4m_1406c8e20 {
void FUN_1400115b0(void* apArg1);

int FUN_1406c8e20(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1406c8e20

// @f4 0x1406c8e60
namespace f4m_1406c8e60 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1406c8e60(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406c8e60

// @f4 0x1406c8e90
namespace f4m_1406c8e90 {
// Constructor of the auto-registering creator for the dialogue AI procedure: registers the creator with the procedure
// factory manager under its name.  src: RTTI (class and vtable names)

class IProcedure;            // src: RTTI
class BGSProcedureDialogue;  // src: RTTI
class BSFixedString;         // src: RTTI

template <class Base>
class __declspec(novtable) IBSTCreator  // src: RTTI
{
public:
	virtual Base* Create();
};

template <class Derived, class Base>
struct BSTDerivedCreator;  // src: RTTI

template <class Key, class Base, int SIZE>
class BSTCreateFactoryManager  // src: RTTI
{
public:
	struct CreatorMap
	{
		void FUN_140012820(const Key& a_key, IBSTCreator<Base>* const& a_creator);  // insert
	};

	static BSTCreateFactoryManager* FUN_140012080();  // the singleton

	uint64_t unk00;       // 00
	CreatorMap creators;  // 08
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 0x100> ProcedureFactoryManager;

template <class Creator, class Manager>
class AutoRegisterFactory : public IBSTCreator<IProcedure>  // src: RTTI
{
public:
	AutoRegisterFactory(const BSFixedString& a_name)
	{
		IBSTCreator<IProcedure>* creator = this;
		Manager::FUN_140012080()->creators.FUN_140012820(a_name, creator);
	}

	virtual IProcedure* Create();
};

template <class T, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<T, IProcedure>, Manager>  // src: RTTI
{
public:
	AutoRegisterCreator(const BSFixedString& a_name);

	virtual IProcedure* Create();
};

template <>
AutoRegisterCreator<BGSProcedureDialogue, ProcedureFactoryManager>::AutoRegisterCreator(const BSFixedString& a_name) :
	AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogue, IProcedure>, ProcedureFactoryManager>(a_name)
{
}
}   // namespace f4m_1406c8e90

// @f4 0x1406c8ee0
namespace f4m_1406c8ee0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf2980;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_140012080(AutoRegisterFactory* object);
void FUN_140012820(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406c8ee0(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf2980;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_140012080(object);
    FUN_140012820(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406c8ee0

// @f4 0x1406c8f40
namespace f4m_1406c8f40 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureDialogueParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406c8f40 {
    ParamArray_1406c8f40()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_1406c8f40();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406c8f40 {
    ParamList_1406c8f40() { flag = false; }

    ParamArray_1406c8f40 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406c8f40  params;  // 08
    uint32_t             unk28;   // 28
    uint64_t             unk30;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406c8f40

// @f4 0x1406c8fa0
namespace f4m_1406c8fa0 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureDialogue)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};


void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

struct BGSProcedureBaseArray
{
    BGSProcedureBaseArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : unknown20(false)
    {
    }
    virtual ~BGSProcedureBase();

    BGSProcedureBaseArray unknown08;
    bool unknown20;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureDialogue : public BGSProcedureBase
{
public:
    BGSProcedureDialogue();
};

BGSProcedureDialogue::BGSProcedureDialogue()
{
}
}   // namespace f4m_1406c8fa0
