// src/f4staging/f4blk_1406d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1406d2260
namespace f4m_1406d2260 {
class BGSProcedureFind; // src: RTTI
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
typedef BSTDerivedCreator<BGSProcedureFind, IProcedure>         ProcedureFindCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a03100;
extern "C" uint64_t      DAT_145a05280;
extern "C" uint32_t      DAT_145a05288;
extern "C" void          DAT_142bb9da0();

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

void RegisterProcedureFindFactory() // src: RTTI
{
    DAT_145a03100.Assign( "Find" );

    if ( ( DAT_145a05288 & 1 ) == 0 )
    {
        DAT_145a05288 |= 1;
        void* self = new ( &DAT_145a05280 )
            AutoRegisterFactory<ProcedureFindCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a03100.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a03100, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a05280 ) AutoRegisterCreator<BGSProcedureFind, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bb9da0 );
    }
}
}   // namespace f4m_1406d2260

// @f4 0x1406d2820
namespace f4m_1406d2820 {
// The execution state of a procedure tree node.  src: RTTI
struct ProcedureExecState {
    void* vtbl;  // 0x00
};

extern "C" void* DAT_142cf0298;  // ??_7BGSProcedureFindExecState@@6B@
extern "C" void* DAT_142c49808;  // ??_7IProcedureTreeExecState@@6B@
extern "C" void FUN_1406d2850(void* state);

// Releases the derived state and restores the base vtable.  src: RTTI
void FUN_1406d2820(ProcedureExecState* state)
{
    state->vtbl = &DAT_142cf0298;
    FUN_1406d2850(state);
    state->vtbl = &DAT_142c49808;
}
}   // namespace f4m_1406d2820

// @f4 0x1406d2850
namespace f4m_1406d2850 {
extern "C" {
void* FUN_140005480();
void* FUN_140004370(void* a, void* b);
}

struct State {
    void* unk00;
    void* held;
};

// src: RTTI
void BGSProcedureFindExecState_Unk2(State* self)
{
    void* obj = self->held;
    if (obj) {
        void** vt = *(void***)obj;
        void* result = ((void*(__fastcall*)(void*))vt[23])(obj);
        void* a = FUN_140005480();
        void* b = FUN_140004370(a, result);
        if (b) {
            void** vt2 = *(void***)b;
            ((void(__fastcall*)(void*, void*))vt2[2])(b, obj);
        }
        self->held = nullptr;
    } else {
        self->held = nullptr;
    }
}
}   // namespace f4m_1406d2850

// @f4 0x1406d28d0
namespace f4m_1406d28d0 {
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    void SaveString(const char* string, unsigned int length = 0);

    void SaveData(const unsigned char* source, unsigned int count, unsigned int elementCount = 1) {
        if (count != 1) {
            SaveDataEndian(source, count, 1, elementCount);
            return;
        }
        const unsigned char value = *source;
        const unsigned int end = position + 1;
        if (end > capacity)
            ExpandBuffer(end);
        buffer[position] = value;
        position = end;
    }

    template <class T>
    void SaveData(const T* source) {
        const T value = *source;
        const unsigned int end = position + sizeof(T);
        if (end > capacity)
            ExpandBuffer(end);
        *reinterpret_cast<T*>(buffer + position) = value;
        position = end;
    }

    void SaveDataEndian(const void* source, unsigned int size, unsigned int elementSize, unsigned int elementCount);

protected:
    void ExpandBuffer(unsigned int size);

private:
    unsigned char* buffer;
    unsigned int capacity;
    unsigned int position;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};
class BGSLoadFormBuffer;
class CustomActorPackageData;
class NiPoint3;
class TESObjectREFR;
class TESObjectCELL;
class TESWorldSpace;

class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone() const;
    virtual void RecycleChildren() const;
    virtual bool IsRefInSameCellOrWorld(TESObjectREFR*) const;
    virtual float GetRefDistanceSqFrom(TESObjectREFR*) const;
    virtual bool IsRefAt(TESObjectREFR*) const;
    virtual float GetHeading() const;
    virtual const NiPoint3& GetPosition() const;
    virtual TESObjectCELL* GetCell() const;
    virtual TESWorldSpace* GetWorldSpace() const;
    virtual float GetOuterBoundRadius() const;
    virtual float GetRadius() const;
    virtual bool IsMobile() const;
    virtual bool GetPathingShouldOrientAtEnd() const;
    virtual void LocationSlot14();
    virtual void LocationSlot15();
    virtual void LocationSlot16();
    virtual void LocationSlot17();
    virtual void LocationSlot18();
    virtual void LocationSlot19();
    virtual void LocationSlot20();
    virtual void LocationSlot21();
    virtual void LocationSlot22();
    virtual const BSFixedString& QType() const;
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;
};

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

template <class T, class Base>
class BGSTypedItem : public Base {};

class BGSProcedureFindExecState : public BGSTypedItem<BGSProcedureFindExecState, IProcedureTreeExecState> {
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*);

private:
    const IAIWorldLocation* pLocation;
    float fRepeatSearchDelay;
    bool bInitializing;
};

// src: PC_PDB_2019 0x1406d28d0
void BGSProcedureFindExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*) {
    bool bhasLocation = pLocation != 0;
    apSaveGameBuffer->SaveData(reinterpret_cast<const unsigned char*>(&bhasLocation), sizeof(bhasLocation));
    if (bhasLocation) {
        apSaveGameBuffer->SaveString(pLocation->QType().QString());
        pLocation->SaveGame(apSaveGameBuffer);
    }
    apSaveGameBuffer->SaveData(&fRepeatSearchDelay);
}
}   // namespace f4m_1406d28d0

// @f4 0x1406d29b0
namespace f4m_1406d29b0 {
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

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class TESObjectREFR;

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>::SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t size);

    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    // src: reasoned name (slot 1, the save version being loaded)
    virtual uint8_t GetVersion() const;

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
    bool LoadFormID(uint32_t& formID);
    void FUN_140d06d40(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// stand-in: the base of IPackageDataAIWorldLocationHandle ahead of its IPackageData part
class IPackageDataAIWorldLocationHandleBase
{
public:
    virtual ~IPackageDataAIWorldLocationHandleBase();
};

// src: RTTI (IPackageDataAIWorldLocationHandle)
class IPackageDataAIWorldLocationHandle : public IPackageDataAIWorldLocationHandleBase, public IPackageData
{
};

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    IPackageData* GetByUID(uint8_t uid) const;

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CustomActorPackageData)
class CustomActorPackageData
{
public:
    void* m_vtable;                     // 00 (ActorPackageData)
    BGSPackageDataList PackageData;     // 08
    void* pProcedureExecState;          // 20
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

// src: PC_PDB_2019 (BGSProcedureFindExecState)
class BGSProcedureFindExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*);

    const IAIWorldLocation* pLocation;      // 08
    float fRepeatSearchDelay;               // 10
    bool bInitializing;                     // 14
};

// src: PC_PDB_2019 0x1406d29b0
void BGSProcedureFindExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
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
    apLoadGameBuffer->LoadDataEndian(&fRepeatSearchDelay, sizeof(fRepeatSearchDelay), sizeof(fRepeatSearchDelay));
}
}   // namespace f4m_1406d29b0

// @f4 0x1406d2ad0
namespace f4m_1406d2ad0 {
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

    void FUN_1406d2ad0(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::FUN_1406d2ad0(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_1406d2ad0

// @f4 0x1406d2af0
namespace f4m_1406d2af0 {
void* FUN_1406d2af0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1406d2af0

// @f4 0x1406d2b00
namespace f4m_1406d2b00 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406d2b00(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1406d2b00

// @f4 0x1406d2b30
namespace f4m_1406d2b30 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406d2b30(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406d2b30

// @f4 0x1406d2b50
namespace f4m_1406d2b50 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1406d2b50(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1406d2b50

// @f4 0x1406d2b80
namespace f4m_1406d2b80 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1406d2b80(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1406d2b80

// @f4 0x1406d2df0
namespace f4m_1406d2df0 {
struct BSFixedString_1406d2df0 {
    const char* data;
};

struct _Obj_1406d2df0 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406d2df0 {
    void** vtbl;
    _Obj_1406d2df0* GetObj() {
        typedef _Obj_1406d2df0* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406d2df0 {
    const char* key;
    _Val_1406d2df0* val;
    _Entry_1406d2df0* next;
};

extern "C" {
    extern BSFixedString_1406d2df0 DAT_145a03100;
    void FUN_141b10830(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406d2df0 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406d2df0* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406d2df0* entries;

    _Entry_1406d2df0* Find(uint32_t h, const BSFixedString_1406d2df0& key) {
        _Entry_1406d2df0* res = 0;
        if (entries) {
            _Entry_1406d2df0* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_1406d2df0* FUN_140012080();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406d2df0() {
    _Table_1406d2df0* tbl = FUN_140012080();
    const BSFixedString_1406d2df0& k = DAT_145a03100;
    uint32_t h;
    FUN_141b10830(&h, k.data, 0);
    _Entry_1406d2df0* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406d2df0* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406d2df0

// @f4 0x1406d2eb0
namespace f4m_1406d2eb0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406d2eb0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406d2eb0

// @f4 0x1406d2f30
namespace f4m_1406d2f30 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406d2f30(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406d2f30

// @f4 0x1406d2fe0
namespace f4m_1406d2fe0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406d2fe0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406d2fe0
