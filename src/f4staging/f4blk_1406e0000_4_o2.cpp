// src/f4staging/f4blk_1406e0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x1406e4040
namespace f4m_1406e4040 {
class BGSProcedureHoldPosition; // src: RTTI
class IProcedure;               // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure> ProcedureHoldPositionCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a03168;
extern "C" uint64_t      DAT_145a05510;
extern "C" uint32_t      DAT_145a05518;
extern "C" void          DAT_142bbab10();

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

void RegisterProcedureHoldPositionFactory() // src: RTTI
{
    DAT_145a03168.Assign( "HoldPosition" );

    if ( ( DAT_145a05518 & 1 ) == 0 )
    {
        DAT_145a05518 |= 1;
        void* self = new ( &DAT_145a05510 )
            AutoRegisterFactory<ProcedureHoldPositionCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a03168.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a03168, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a05510 )
            AutoRegisterCreator<BGSProcedureHoldPosition, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bbab10 );
    }
}
}   // namespace f4m_1406e4040

// @f4 0x1406e4170
namespace f4m_1406e4170 {
extern void* DAT_142cf0338[];
extern void* DAT_142c49808[];
void FUN_1406e41d0(void* apThis);

void FUN_1406e4170(void** apThis)
{
	*apThis = DAT_142cf0338;
	FUN_1406e41d0(apThis);
	*apThis = DAT_142c49808;
}
}   // namespace f4m_1406e4170

// @f4 0x1406e41a0
namespace f4m_1406e41a0 {
// name: vtable BGSProcedureHoldPositionExecState slot 1

void FUN_1408a0d40(void* target, void* arg);

// src: reasoned name (resolves a form's 0x328 field and forwards it with a nested pointer)
void BGSProcedureHoldPositionExecState_ApplyHoldTarget(void* unused, void* param)
{
    void* obj = *static_cast<void**>(param);
    void* field = *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x328);
    if (field) {
        void* outer = *reinterpret_cast<void**>(static_cast<char*>(param) + 8);
        void* inner = *reinterpret_cast<void**>(static_cast<char*>(outer) + 8);
        FUN_1408a0d40(field, inner);
    }
}
}   // namespace f4m_1406e41a0

// @f4 0x1406e41d0
namespace f4m_1406e41d0 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t);
typedef void (*StoredCallback4)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback5)(uint64_t);
typedef void (*StoredCallback6)(uint64_t, uint64_t);
uint64_t FUN_140005480();
uint64_t FUN_140004370(uint64_t, uint64_t);

void FUN_1406e41d0(int64_t argument1)



{

  int64_t *value1;

  uint64_t value2;

  uint64_t value3;

  int64_t *value4;

  

  value1 = *(int64_t **)(argument1 + 8);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0xb8)))((uint64_t)(value1));

    value3 = FUN_140005480();

    value4 = (int64_t *)FUN_140004370((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback2*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  value1 = *(int64_t **)(argument1 + 0x10);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0xb8)))((uint64_t)(value1));

    value3 = FUN_140005480();

    value4 = (int64_t *)FUN_140004370((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback4*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  value1 = *(int64_t **)(argument1 + 0x18);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback5*>((*value1 + 0xb8)))((uint64_t)(value1));

    value3 = FUN_140005480();

    value4 = (int64_t *)FUN_140004370((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback6*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  *(uint64_t *)(argument1 + 8) = 0;

  *(uint64_t *)(argument1 + 0x10) = 0;

  *(uint64_t *)(argument1 + 0x18) = 0;

  return;

}
}   // namespace f4m_1406e41d0

// @f4 0x1406e42c0
namespace f4m_1406e42c0 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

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

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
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

// src: PC_PDB_2019 (BGSProcedureHoldPositionExecState)
class BGSProcedureHoldPositionExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pHoldLocation;                      // 08
    const IAIWorldLocation* pHoldPreferredLocation;             // 10
    const IAIWorldLocation* pHoldUntilEngagedLocation;          // 18
};

// src: PC_PDB_2019 0x1406e42c0
void BGSProcedureHoldPositionExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    bool bhasHoldLocation = pHoldLocation != 0;
    apSaveGameBuffer->Write(bhasHoldLocation);
    if (bhasHoldLocation) {
        apSaveGameBuffer->SaveString(pHoldLocation->GetSaveTypeName().QString(), 0);
        pHoldLocation->SaveGame(apSaveGameBuffer);
    }
    bool bhasHoldPreferredLocation = pHoldPreferredLocation != 0;
    apSaveGameBuffer->Write(bhasHoldPreferredLocation);
    if (bhasHoldPreferredLocation) {
        apSaveGameBuffer->SaveString(pHoldPreferredLocation->GetSaveTypeName().QString(), 0);
        pHoldPreferredLocation->SaveGame(apSaveGameBuffer);
    }
    bool bhasHoldUntilEngagedLocation = pHoldUntilEngagedLocation != 0;
    apSaveGameBuffer->Write(bhasHoldUntilEngagedLocation);
    if (bhasHoldUntilEngagedLocation) {
        apSaveGameBuffer->SaveString(pHoldUntilEngagedLocation->GetSaveTypeName().QString(), 0);
        pHoldUntilEngagedLocation->SaveGame(apSaveGameBuffer);
    }
}
}   // namespace f4m_1406e42c0

// @f4 0x1406e4430
namespace f4m_1406e4430 {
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

// src: PC_PDB_2019 (BGSProcedureHoldPositionExecState)
class BGSProcedureHoldPositionExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pHoldLocation;                      // 08
    const IAIWorldLocation* pHoldPreferredLocation;             // 10
    const IAIWorldLocation* pHoldUntilEngagedLocation;          // 18
};

// src: PC_PDB_2019 0x1406e4430
void BGSProcedureHoldPositionExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    bool bhasHoldLocation = false;
    apLoadGameBuffer->LoadDataEndian(&bhasHoldLocation, sizeof(bhasHoldLocation), sizeof(bhasHoldLocation));
    if (bhasHoldLocation) {
        BSFixedString string;
        string.FUN_141b41ca0();
        apLoadGameBuffer->FUN_140d06d40(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pHoldLocation = location;
        string.FUN_141b41e60();
    }
    bool bhasHoldPreferredLocation = false;
    apLoadGameBuffer->LoadDataEndian(&bhasHoldPreferredLocation, sizeof(bhasHoldPreferredLocation), sizeof(bhasHoldPreferredLocation));
    if (bhasHoldPreferredLocation) {
        BSFixedString string;
        string.FUN_141b41ca0();
        apLoadGameBuffer->FUN_140d06d40(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pHoldPreferredLocation = location;
        string.FUN_141b41e60();
    }
    bool bhasHoldUntilEngagedLocation = false;
    apLoadGameBuffer->LoadDataEndian(&bhasHoldUntilEngagedLocation, sizeof(bhasHoldUntilEngagedLocation), sizeof(bhasHoldUntilEngagedLocation));
    if (bhasHoldUntilEngagedLocation) {
        BSFixedString string;
        string.FUN_141b41ca0();
        apLoadGameBuffer->FUN_140d06d40(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pHoldUntilEngagedLocation = location;
        string.FUN_141b41e60();
    }
}
}   // namespace f4m_1406e4430

// @f4 0x1406e46e0
namespace f4m_1406e46e0 {
// A reference-like object with the virtual slot called here.  src: reasoned name
struct Ref {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void SetValue(void* value);   // +0xd0
};

// The state whose three references receive the value.  src: reasoned name
struct State {
    char pad00[8];
    Ref* field8;    // +0x08
    Ref* field10;   // +0x10
    Ref* field18;   // +0x18
};

// Forwards the value to each reference that is present.  src: reasoned name
void FUN_1406e46e0(State* self, void* value)
{
    if (self->field8 != NULL)
        self->field8->SetValue(value);
    if (self->field10 != NULL)
        self->field10->SetValue(value);
    if (self->field18 != NULL)
        self->field18->SetValue(value);
}
}   // namespace f4m_1406e46e0

// @f4 0x1406e4750
namespace f4m_1406e4750 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406e4750(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1406e4750

// @f4 0x1406e4780
namespace f4m_1406e4780 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406e4780(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406e4780

// @f4 0x1406e47a0
namespace f4m_1406e47a0 {
struct BSFixedString_1406e47a0 {
    const char* data;
};

struct _Obj_1406e47a0 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406e47a0 {
    void** vtbl;
    _Obj_1406e47a0* GetObj() {
        typedef _Obj_1406e47a0* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406e47a0 {
    const char* key;
    _Val_1406e47a0* val;
    _Entry_1406e47a0* next;
};

extern "C" {
    extern BSFixedString_1406e47a0 DAT_145a03168;
    void FUN_141b10830(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406e47a0 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406e47a0* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406e47a0* entries;

    _Entry_1406e47a0* Find(uint32_t h, const BSFixedString_1406e47a0& key) {
        _Entry_1406e47a0* res = 0;
        if (entries) {
            _Entry_1406e47a0* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_1406e47a0* FUN_140012080();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406e47a0() {
    _Table_1406e47a0* tbl = FUN_140012080();
    const BSFixedString_1406e47a0& k = DAT_145a03168;
    uint32_t h;
    FUN_141b10830(&h, k.data, 0);
    _Entry_1406e47a0* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406e47a0* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406e47a0

// @f4 0x1406e4860
namespace f4m_1406e4860 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406e4860(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e4860

// @f4 0x1406e48e0
namespace f4m_1406e48e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406e48e0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e48e0

// @f4 0x1406e4990
namespace f4m_1406e4990 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406e4990(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406e4990

// @f4 0x1406e49b0
namespace f4m_1406e49b0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406e49b0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406e49b0

// @f4 0x1406e4a00
namespace f4m_1406e4a00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406e4a00(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1406e4a00

// @f4 0x1406e4a50
namespace f4m_1406e4a50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406e4a50(ManagedObject* const& object)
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
}   // namespace f4m_1406e4a50

// @f4 0x1406e4ad0
namespace f4m_1406e4ad0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1406e4ad0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406e4ad0

// @f4 0x1406e4b10
namespace f4m_1406e4b10 {
void FUN_1400115b0(void* apArg1);

int FUN_1406e4b10(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1406e4b10

// @f4 0x1406e4b50
namespace f4m_1406e4b50 {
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
int FUN_1406e4b50(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406e4b50

// @f4 0x1406e4b80
namespace f4m_1406e4b80 {
class BGSProcedureHoldPosition;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IProcedure;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140012820(BSFixedString& key, IBSTCreator<IProcedure>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140012080();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IProcedure>* creator = this;
        FUN_140012080()->creators.FUN_140012820(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGSProcedureHoldPosition, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureHoldPosition, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1406e4b80

// @f4 0x1406e4bd0
namespace f4m_1406e4bd0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf60a8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_140012080(AutoRegisterFactory* object);
void FUN_140012820(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406e4bd0(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf60a8;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_140012080(object);
    FUN_140012820(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406e4bd0

// @f4 0x1406e4c20
namespace f4m_1406e4c20 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureHoldPositionParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406e4c20 {
    ParamArray_1406e4c20()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_1406e4c20();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406e4c20 {
    ParamList_1406e4c20() { flag = false; }

    ParamArray_1406e4c20 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406e4c20  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406e4c20

// @f4 0x1406e4c80
namespace f4m_1406e4c80 {
struct ConditionList
{
    void* entries;
    uint32_t capacity;
};

struct SpinLock
{
    uint32_t owner;
    uint32_t depth;
};

ConditionList* FUN_141b10fd0(ConditionList* conditions);
SpinLock* FUN_141b10d00(SpinLock* lock);

struct ProcedureConditions
{
    ConditionList list;
    SpinLock lock;
    bool active;

    ProcedureConditions()
    {
        FUN_141b10fd0(&list);
        FUN_141b10d00(&lock);
        active = false;
    }
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : elapsed(0), target(0) {}
    virtual void Execute();

private:
    ProcedureConditions conditions;
    uint32_t elapsed;
    void* target;
};

class BGSProcedureHoldPosition : public BGSProcedureBase
{
public:
    BGSProcedureHoldPosition() {}
    BGSProcedureHoldPosition* FUN_1406e4c80();
    virtual void Execute();
};

BGSProcedureHoldPosition* BGSProcedureHoldPosition::FUN_1406e4c80()
{
    this->BGSProcedureHoldPosition::BGSProcedureHoldPosition();
    return this;
}
}   // namespace f4m_1406e4c80

// @f4 0x1406e4d20
namespace f4m_1406e4d20 {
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
//   AutoRegisterCreator<BGSProcedureHoldPosition, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureHoldPosition_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406e4d20

// @f4 0x1406e4d70
namespace f4m_1406e4d70 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406e4d70(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406e4d70

// @f4 0x1406e4dc0
namespace f4m_1406e4dc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406e4dc0(void* apArg1, int apArg2)
{
    FUN_140010cf0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406e4dc0

// @f4 0x1406e4e20
namespace f4m_1406e4e20 {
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
//   BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureHoldPosition_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406e4e20

// @f4 0x1406e4e70
namespace f4m_1406e4e70 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureHoldPosition, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureHoldPosition
{
public:
	virtual ~BGSProcedureHoldPosition() { FUN_140010cf0(this); }

	void* FUN_1406e4e70(unsigned int flags);
};

void* BGSProcedureHoldPosition::FUN_1406e4e70(unsigned int flags)
{
	this->BGSProcedureHoldPosition::~BGSProcedureHoldPosition();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406e4e70

// @f4 0x1406e4f70
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406e4f70 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1406e4f70(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406e4f70
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e4f90
namespace f4m_1406e4f90 {
// src: RTTI .?AVBGSProcedureHoldPosition@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureHoldPosition {
public:
    virtual uint32_t FUN_1406e3ee0();  // vtable slot 17
    virtual bool FUN_1406e4f90();  // vtable slot 25
    virtual bool FUN_1406e4fa0();  // vtable slot 32
};

// Always answers true for this class.
bool BGSProcedureHoldPosition::FUN_1406e4f90()
{
    return true;
}
}   // namespace f4m_1406e4f90

// @f4 0x1406e4fa0
namespace f4m_1406e4fa0 {
// src: RTTI .?AVBGSProcedureHoldPosition@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureHoldPosition {
public:
    virtual uint32_t FUN_1406e3ee0();  // vtable slot 17
    virtual bool FUN_1406e4f90();  // vtable slot 25
    virtual bool FUN_1406e4fa0();  // vtable slot 32
};

// Always answers true for this class.
bool BGSProcedureHoldPosition::FUN_1406e4fa0()
{
    return true;
}
}   // namespace f4m_1406e4fa0

// @f4 0x1406e4fb0
namespace f4m_1406e4fb0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373ec60[];

uint8_t FUN_1406e4fb0(const void*, uint32_t index)
{
    return DAT_14373ec60[index].type;
}
}   // namespace f4m_1406e4fb0

// @f4 0x1406e4fd0
namespace f4m_1406e4fd0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1406e4fd0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1406e4fd0

// @f4 0x1406e4fe0
namespace f4m_1406e4fe0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373ec60[];

const char* FUN_1406e4fe0(const void*, uint32_t index)
{
    return DAT_14373ec60[index].name;
}
}   // namespace f4m_1406e4fe0
