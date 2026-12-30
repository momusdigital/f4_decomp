// src/f4staging/f4blk_140820000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdint.h>

// @f4 0x14082f0a0
namespace f4m_14082f0a0 {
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

int FUN_14082f0a0(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace f4m_14082f0a0

// @f4 0x14082f100
namespace f4m_14082f100 {
class AllTestItem;

// src: reasoned name. The test asked about each item (virtual slot 4).
class AllTestTesterS4 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Test(AllTestItem* item);  // 04 (reasoned name)
};

// src: reasoned name. A visitor that ANDs the tester's answer for every item into a result flag.
struct AllTestVisitorS4 {
    bool* result;           // 00
    AllTestTesterS4* tester;  // 08
};

// src: reasoned name (one instance of a visitor template). ANDs the tester's answer for a non-null item into the
// result and asks for the next item.
uint32_t FUN_14082f100(AllTestVisitorS4* visitor, void* unused, AllTestItem* item)
{
    if (item) {
        *visitor->result &= visitor->tester->Test(item);
    }
    return 1;
}
}   // namespace f4m_14082f100

// @f4 0x14082f140
namespace f4m_14082f140 {
// The thread-local allocation tag at .tls offset 0x9c0.  src: reasoned name
extern "C" __declspec(thread) int32_t DAT_146a8c9c0;

// The singleton registrar and the "initialised" pointer to it.  src: reasoned name
struct LooseAudioRegistrar {
    void* m_pVtable;   // +0x00
};

extern "C" LooseAudioRegistrar DAT_145a58f90;
extern "C" LooseAudioRegistrar* DAT_145a58f88;

// The registrar vtable.  src: RTTI (LooseAudioRegistrar)
extern "C" char DAT_142d064c8[];

// The four command names and their handlers.  src: reasoned name
extern "C" char DAT_14374c638[];
extern "C" char DAT_14374c650[];
extern "C" char DAT_14374c668[];
extern "C" char DAT_14374c680[];
extern "C" char DAT_140830730[];
extern "C" char DAT_140830780[];
extern "C" void FUN_1408307d0();
extern "C" void FUN_140830810();

// Saves the thread's allocation tag for the duration of the setup.
// src: reasoned name
struct TagScope {
    int32_t savedTag;
};

// Runs the registrar's one-time setup.  src: traced callee
extern "C" void FUN_141b7da30(LooseAudioRegistrar* pRegistrar);
// Registers one console command.  src: traced callee
extern "C" void FUN_141c91bd0(void* pName, void* pHandler);

// Initialises the loose-audio registrar and registers its commands.
// src: reasoned name
void FUN_14082f140()
{
    TagScope scope;
    scope.savedTag = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x2f;

    if (DAT_145a58f88 == NULL)
    {
        LooseAudioRegistrar* pRegistrar = &DAT_145a58f90;
        DAT_145a58f88 = pRegistrar;
        pRegistrar->m_pVtable = DAT_142d064c8;
        FUN_141b7da30(pRegistrar);
        DAT_145a58f88 = pRegistrar;
    }

    FUN_141c91bd0(DAT_14374c638, DAT_140830730);
    FUN_141c91bd0(DAT_14374c650, DAT_140830780);
    FUN_141c91bd0(DAT_14374c668, (void*)FUN_1408307d0);
    FUN_141c91bd0(DAT_14374c680, (void*)FUN_140830810);

    DAT_146a8c9c0 = scope.savedTag;
}
}   // namespace f4m_14082f140

// @f4 0x14082f210
namespace f4m_14082f210 {
struct Object;
struct Object2;

struct Object
{
    virtual void* vf0(int);
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x7];
    void* m10;
};

struct Table
{
    uint8_t pad0[0x14];
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    uint8_t pad20[0x10];
    Object2* m30;
};

extern Table DAT_14374c600;
extern Object* DAT_145a58f88;
void FUN_140129be0(Object2*, void*);

void FUN_14082f210()
{
    if (DAT_145a58f88 != 0)
    {
        DAT_145a58f88->vf0(0);
        DAT_145a58f88 = 0;
    }
    Object2* value7 = 0;
    if (DAT_14374c600.m30 != 0)
    {
        int value2 = DAT_14374c600.m14;
        Object2* cur = DAT_14374c600.m30;
        if (DAT_14374c600.m14 != 0)
        {
            do
            {
                --value2;
                if ((&cur->m10)[0] != 0)
                {
                    FUN_140129be0(cur, &cur->m8);
                    cur->m10 = 0;
                }
                cur = (Object2*)((uint8_t*)cur + 0x18);
            } while (value2 != 0);
            value7 = cur;
            DAT_14374c600.m18 = DAT_14374c600.m14;
            DAT_14374c600.m1c = DAT_14374c600.m14;
        }
        else
        {
            DAT_14374c600.m18 = value2;
            DAT_14374c600.m1c = value2;
            value7 = cur;
        }
    }
    else
    {
        DAT_14374c600.m14 = 0;
        DAT_14374c600.m18 = 0;
        DAT_14374c600.m1c = 0;
    }
}
}   // namespace f4m_14082f210

// @f4 0x14082f2d0
namespace f4m_14082f2d0 {
void* FUN_140152c90(void* object, void* source);
void* FUN_140831480(void* object, void* source);

void* FUN_14082f2d0(void* object, void* source)
{
    void* result = FUN_140152c90(object, source);
    return FUN_140831480(result, source);
}
}   // namespace f4m_14082f2d0

// @f4 0x14082f300
namespace f4m_14082f300 {
void FUN_140831480(void*, void*);
void* FUN_14082f830(void*, void*);

void FUN_14082f300(void* apArg1, void* apArg2)
{
    void* result = FUN_14082f830(apArg1, apArg2);
    FUN_140831480(result, apArg2);
}
}   // namespace f4m_14082f300

// @f4 0x14082f330
namespace f4m_14082f330 {
// The block of a BSTArray on the scrap heap: the heap, then the data.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : scrapHeap(0), data(0), capacity(0) {}

    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

struct ScrapKeyArray;

void FUN_141b10d00(BSTArrayBase* base) throw();  // BSTArrayBase constructor
void FUN_141b10fc0(BSTArrayBase* base) throw();  // BSTArrayBase destructor
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t itemSize) throw();  // reserve
void FUN_141b114b0(ScrapKeyArray* array) throw();  // frees the allocator's block

// A BSTArray of pointers on the scrap heap.
struct ScrapKeyArray {
    ScrapKeyArray(uint32_t reserve)
    {
        FUN_141b10d00(&base);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        FUN_141b10d50(&base, functor, reserve, sizeof(void*));
    }
    ~ScrapKeyArray()
    {
        if (allocator.data) {
            FUN_141b114b0(this);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct KeyedEntrySource {
    char pad00[0x18];
    uint32_t count;
};

struct KeyedEntryCache;
extern KeyedEntryCache DAT_145a58a20;

void FUN_140830c80(KeyedEntrySource* source, ScrapKeyArray& keys) throw();  // collects the keys
void FUN_14082ffa0(ScrapKeyArray& keys) throw();                             // sorts the keys
void* FUN_140831d80(KeyedEntryCache* cache, ScrapKeyArray& keys) throw();    // finds the entry for the keys

// src: reasoned name (collects and sorts the source's keys, then looks up the matching cached entry)
bool FindCachedEntry(KeyedEntrySource* source, void** result)
{
    ScrapKeyArray keys(source->count);
    FUN_140830c80(source, keys);
    FUN_14082ffa0(keys);
    *result = FUN_140831d80(&DAT_145a58a20, keys);
    return *result != 0;
}
}   // namespace f4m_14082f330

// @f4 0x14082f400
namespace f4m_14082f400 {
extern char DAT_142c4bb83[];

struct NameSource_14082f400 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual const char* unk1d0();
};

int FUN_14082f400(NameSource_14082f400* source)
{
    const char* name = source->unk1d0();
    const char* cursor = name ? name : DAT_142c4bb83;

    while (!isdigit((unsigned char)*cursor) && *cursor != '\0')
        ++cursor;

    int value = atoi(cursor);
    if (value < 0)
        value = -value;
    return value;
}
}   // namespace f4m_14082f400

// @f4 0x14082f470
namespace f4m_14082f470 {
struct KeywordStringSearchNode;

struct KeywordStringSearchTree
{
    BSTArrayHeapAllocator nodes;
    BSTArrayBase nodeCount;
    uint8_t pad18[0x8];
    void* field20;
    uint8_t pad28[0x18];
    void* field40;
};

struct TESForm
{
    uint8_t pad00[0x10];
    uint32_t flags10;
};

struct TESDataHandler
{
    uint8_t pad000[0xe48];
    BSTArrayHeapAllocator formsAllocator;
    BSTArrayBase formsCount;
};

extern KeywordStringSearchTree DAT_145a58a20;
extern TESDataHandler* DAT_1458cf080;

extern "C" void FUN_140831260(KeywordStringSearchTree* tree, void* functor);
extern "C" void FUN_140831ef0(KeywordStringSearchTree* tree, TESForm* form);
extern "C" void FUN_141b111f0(BSTArrayHeapAllocator* allocator);

namespace BGSAudio
{
// src: PC_PDB_2019 0x14082f470
void RegisterAllKeywordMappings()
{
    uint8_t functor[1];
    FUN_140831260(&DAT_145a58a20, functor);

    if (DAT_145a58a20.nodes.data != nullptr) {
        FUN_141b111f0(&DAT_145a58a20.nodes);
        DAT_145a58a20.nodeCount.size = 0;
    }
    DAT_145a58a20.field20 = nullptr;

    TESDataHandler* handler = DAT_1458cf080;
    TESForm** begin = handler->formsCount.size == 0 ? nullptr : static_cast<TESForm**>(handler->formsAllocator.data);
    TESForm** end = handler->formsCount.size == 0 ? nullptr : static_cast<TESForm**>(handler->formsAllocator.data) + handler->formsCount.size;

    for (TESForm** it = begin; it != end; ++it) {
        TESForm* form = *it;
        if (form == nullptr)
            continue;
        uint32_t flags = form->flags10;
        uint32_t bit = flags >> 5;
        if (static_cast<uint8_t>(bit) & 1U)
            continue;
        FUN_140831ef0(&DAT_145a58a20, form);
    }
}
}
}   // namespace f4m_14082f470

// @f4 0x14082f530
namespace f4m_14082f530 {
void FUN_141ac8040(void*);
uint8_t FUN_141ac8680(void*, void*);
void FUN_141ac8720(void*, void*);
void* FUN_141ac9a70();
void* FUN_141aca5d0(void*, void*, void*, float, int, __int64);
float FUN_141accf10(void*, void*);

void FUN_14082f530(void* apSound, uint32_t aiOtherFlags, void* apPosition, void* apToFollow)
{
    if (apSound == 0) return;

    float distance;
    if (apPosition != 0)
    {
        void* mgr = FUN_141ac9a70();
        distance = FUN_141accf10(mgr, apPosition);
    }
    else
    {
        distance = 0.0f;
    }

    struct { uint32_t a; uint8_t b; uint8_t c; } soundHand;
    soundHand.a = 0xffffffff;
    soundHand.b = 0;
    soundHand.c = 0;

    aiOtherFlags |= 0x10;

    FUN_141aca5d0((FUN_141ac9a70()), &soundHand, (uint8_t*)apSound + 0x20, distance, aiOtherFlags, 0);

    if (apToFollow != 0)
    {
        FUN_141ac8720(&soundHand, apToFollow);
    }
    else if (apPosition != 0)
    {
        FUN_141ac8680(&soundHand, apPosition);
    }

    FUN_141ac8040(&soundHand);
}
}   // namespace f4m_14082f530

// @f4 0x14082f610
namespace f4m_14082f610 {
// BSResource::PrepareName: joins the prefix and the name into the buffer. // src: PDB 1.10.155
extern "C" const char* FUN_141b7cd40(char* apBuffer, int aBufferSize, const char* apName, const char* apPrefix);

// BSResource::ID: file, extension and directory hashes of a path. // src: PDB 1.10.155
struct BSResourceID
{
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
};

// BSResource::ID::ID(ID* apID, const char* apName): fills the ID, returns `apID`. // src: PDB 1.10.155
extern "C" BSResourceID* FUN_141b6f0e0(BSResourceID* apID, const char* apName);

// BSAudioManager::QInstance: returns the audio manager singleton. // src: PDB 1.10.155
extern "C" void* FUN_141ac9a70();

// BSAudioManager::GetSoundHandleByFile: resolves a sound handle by resource ID. // src: PDB 1.10.155
extern "C" void FUN_141aca3d0(void* apManager, BSSoundHandle* apSound, BSResourceID* apID, int aOtherFlags, unsigned char aUnk, const char* apFilename);

// BSSoundHandle::Play: starts playback of the handle. // src: PDB 1.10.155
extern "C" void FUN_141ac8040(BSSoundHandle* apSound);

extern const char DAT_142c5fa3c[];  // "sound\\"

// BGSAudio::PlayOneShot // src: PDB 1.10.155
void FUN_14082f610(const char* apFilename, unsigned int aiOtherFlags)
{
    BSSoundHandle soundHand;
    soundHand.iSoundID = 0xFFFFFFFF;
    soundHand.bAssumeSuccess = false;
    soundHand.eState = 0;

    // Buffer and the resolved name homed together. // src: PDB 1.10.155
    struct SoundNameContext
    {
        char cBuff[260];
        const char* pName;
    };
    SoundNameContext nameCtx;
    const char* prepared = FUN_141b7cd40(nameCtx.cBuff, 260, apFilename, DAT_142c5fa3c);
    nameCtx.pName = prepared;

    BSResourceID tmpID;
    FUN_141b6f0e0(&tmpID, prepared);

    FUN_141aca3d0(FUN_141ac9a70(), &soundHand, &tmpID, aiOtherFlags | 0x10, 0x80, apFilename);
    FUN_141ac8040(&soundHand);
}
}   // namespace f4m_14082f610

// @f4 0x14082f6b0
namespace f4m_14082f6b0 {
// src: reasoned name. A form as seen here: its flags at +0x10, its type byte at +0x1a and, for a reference, its base
// object at +0x68.
struct ResolvedForm {
    char unk00[0x10];
    uint32_t flags;    // 10
    char unk14[6];
    uint8_t formType;  // 1A
    char unk1B[0x4d];
    void* baseObject;  // 68
};

ResolvedForm* FUN_140152c90();                    // the form asked about
void FUN_140152bc0(ResolvedForm* reference);  // loads the reference's data

// Whether flag bit 3 (data loaded) is set.
inline bool IsLoaded(ResolvedForm* form)
{
    return (form->flags >> 3) & 1;
}

// src: reasoned name (one instance of a template). The object behind the form: a reference's base object (loading the
// reference first when needed), the form itself when it is of type 0x84, otherwise null.
void* FUN_14082f6b0()
{
    ResolvedForm* form = FUN_140152c90();
    void* result = 0;
    if (form) {
        if (form->formType == 0x12) {
            if (!IsLoaded(form)) {
                FUN_140152bc0(form);
            }
            return form->baseObject;
        }
        if (form->formType == 0x84) {
            result = form;
        }
    }
    return result;
}
}   // namespace f4m_14082f6b0

// @f4 0x14082f700
namespace f4m_14082f700 {
// src: reasoned name. A form as seen here: its flags at +0x10, its type byte at +0x1a and, for a reference, its base
// object at +0x68.
struct ResolvedForm {
    char unk00[0x10];
    uint32_t flags;    // 10
    char unk14[6];
    uint8_t formType;  // 1A
    char unk1B[0x4d];
    void* baseObject;  // 68
};

ResolvedForm* FUN_14082f830();                    // the form asked about
void FUN_140152bc0(ResolvedForm* reference);  // loads the reference's data

// Whether flag bit 3 (data loaded) is set.
inline bool IsLoaded(ResolvedForm* form)
{
    return (form->flags >> 3) & 1;
}

// src: reasoned name (one instance of a template). The object behind the form: a reference's base object (loading the
// reference first when needed), the form itself when it is of type 0x84, otherwise null.
void* FUN_14082f700()
{
    ResolvedForm* form = FUN_14082f830();
    void* result = 0;
    if (form) {
        if (form->formType == 0x12) {
            if (!IsLoaded(form)) {
                FUN_140152bc0(form);
            }
            return form->baseObject;
        }
        if (form->formType == 0x84) {
            result = form;
        }
    }
    return result;
}
}   // namespace f4m_14082f700

// @f4 0x14082f750
namespace f4m_14082f750 {
class TESForm;

namespace BSCRC32 {
enum ForceCaseMode { kNone = 0, kLower = 1 };
unsigned int GenerateCRC(unsigned int& arCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
void GenerateCRC(unsigned int& arCRC, unsigned int auiValue, unsigned int auiSeed);
}

namespace BGSAudio {
void RegisterSoundForm(const char* apName, TESForm* pSound);
}

struct BSTScatterTableDefaultKVStorage;

template <class Key>
struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int Shift>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
struct BSTScatterTableKernel {
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;

    struct NoOpPreviousValueFunctor {};

    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& aKey, const mapped_type& aValue, Functor& arFunctor);

    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    entry_type* sentinel;
    uint64_t pad18;
    entry_type* entries;
};

template <class Traits>
struct BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    static unsigned int CalcHash(const typename Traits::key_type& aKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        return uiHash;
    }

    void Insert(const typename Traits::key_type& aKey, const typename Traits::mapped_type& aValue) {
        const unsigned int uiHash = CalcHash(aKey);
        NoOpPreviousValueFunctor functor;
        while (!this->SetAt(this->entries, uiHash, aKey, aValue, functor)) {
            Rehash();
        }
    }

private:
    friend void BGSAudio::RegisterSoundForm(const char* apName, TESForm* pSound);

    void Rehash();
};

typedef BSTScatterTableTraits<unsigned int, TESForm*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm*, BSTScatterTableDefaultKVStorage> >, 8>
    SoundFormTraits;

extern BSTScatterTableBase<SoundFormTraits> DAT_14374c610; // sound forms by name CRC

namespace BGSAudio {

// src: PC_PDB_2019 0x14082f750
void RegisterSoundForm(const char* apName, TESForm* pSound) {
    if (apName) {
        unsigned int uiKey = 0;
        if (pSound) {
            BSCRC32::GenerateCRC(uiKey, apName, BSCRC32::kLower, 0);
            DAT_14374c610.Insert(uiKey, pSound);
        }
    }
}

}
}   // namespace f4m_14082f750

// @f4 0x14082f830
namespace f4m_14082f830 {
namespace BSCRC32
{
    enum ForceCaseMode { FCM_NONE = 0, FCM_LOWER = 1 };
    unsigned int GenerateCRC(unsigned int& aruiCRC, const char* __restrict apString, ForceCaseMode aeCaseMode, unsigned int auiSeed);
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiValue, unsigned int auiSeed);
}

class TESForm;

template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> entry_type;

    __forceinline const entry_type* Find(const K& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        if (!pTable) {
            return 0;
        }
        const entry_type* pFound = 0;
        {
            const entry_type* pEntry = &pTable[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAt(const K& akKey, V& arValue) const
    {
        const entry_type* pEntry = Find(akKey);
        bool bFound = pEntry != 0;
        if (bFound) {
            arValue = pEntry->value;
        }
        return bFound;
    }

    char pad00[0x0c];
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    char pad20[0x08];
    entry_type* pTable;
};

extern "C" BSTHashMap<unsigned int, TESForm*> DAT_14374c608;

namespace BGSAudio
{
// src: PC_PDB_2019 0x14082f830
TESForm* FindSoundForm(const char* apName)
{
    unsigned int uiNameCRC = 0;
    TESForm* pResult = 0;
    if (apName) {
        BSCRC32::GenerateCRC(uiNameCRC, apName, BSCRC32::FCM_LOWER, 0);
        TESForm* pForm;
        if (DAT_14374c608.GetAt(uiNameCRC, pForm))
            pResult = pForm;
    }
    return pResult;
}
}
}   // namespace f4m_14082f830

// @f4 0x14082f8e0
namespace f4m_14082f8e0 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

// The input range of the sidechain level.
extern float DAT_14374c5f0;   // lowest
extern float DAT_14374c5f4;   // highest
// How fast the compression rises and falls, per millisecond.
extern float DAT_145a58a08;
extern float DAT_145a58a0c;
// The current compression (0 to 1) and when it was last updated.
extern float DAT_145a58a10;
extern unsigned __int64 DAT_145a58a18;

// Applies the current compression to the audio.
void FUN_1408308c0();

template <class T>
inline T Min(T a, T b) { return a >= b ? b : a; }
template <class T>
inline T Max(T a, T b) { return a > b ? a : b; }

namespace BGSAudio {
void UpdateSidechainCompression(float level);
}

// src: the shared symbol map (name and signature)
void BGSAudio::UpdateSidechainCompression(float level)
{
    const unsigned __int64 now = GetTickCount64();
    const unsigned __int64 elapsed = now - DAT_145a58a18;
    const float target = Min(Max((level - DAT_14374c5f0) / (DAT_14374c5f4 - DAT_14374c5f0), 0.0f), 1.0f);
    const float current = DAT_145a58a10;
    if (target > current) {
        const float value = (float)elapsed * DAT_145a58a08 + current;
        DAT_145a58a10 = !(value >= target) ? value : target;
        FUN_1408308c0();
    } else if (!(target >= current)) {
        const float value = current - (float)elapsed * DAT_145a58a0c;
        DAT_145a58a10 = value > 0.0f ? value : 0.0f;
        FUN_1408308c0();
    }
    DAT_145a58a18 = now;
}
}   // namespace f4m_14082f8e0

// @f4 0x14082fa30
namespace f4m_14082fa30 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58c98;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* FUN_14082fa30()
{
    return DAT_145a58a14 ? DAT_145a58c98 : 0;
}
}   // namespace f4m_14082fa30

// @f4 0x14082fa50
namespace f4m_14082fa50 {
// mov byte ptr [rip -> DAT_145a58a14], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_145a58a14; }

void FUN_14082fa50(char v)
{
    DAT_145a58a14 = v;
}
}   // namespace f4m_14082fa50

// @f4 0x14082fa60
namespace f4m_14082fa60 {
extern float DAT_14374c6a0;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float FUN_14082fa60()
{
    return DAT_14374c6a0;
}
}   // namespace f4m_14082fa60

// @f4 0x14082fa70
namespace f4m_14082fa70 {
extern float DAT_14374c6b8;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float FUN_14082fa70()
{
    return DAT_14374c6b8;
}
}   // namespace f4m_14082fa70

// @f4 0x14082fa80
namespace f4m_14082fa80 {
extern uint16_t DAT_14374c6d0;

uint32_t FUN_14082fa80()
{
    return DAT_14374c6d0;
}
}   // namespace f4m_14082fa80

// @f4 0x14082fa90
namespace f4m_14082fa90 {
extern float DAT_14374c6e8;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float FUN_14082fa90()
{
    return DAT_14374c6e8;
}
}   // namespace f4m_14082fa90

// @f4 0x14082faa0
namespace f4m_14082faa0 {
extern float DAT_14374c700;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float FUN_14082faa0()
{
    return DAT_14374c700;
}
}   // namespace f4m_14082faa0

// @f4 0x14082fab0
namespace f4m_14082fab0 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58a68;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* FUN_14082fab0()
{
    return DAT_145a58a14 ? DAT_145a58a68 : 0;
}
}   // namespace f4m_14082fab0

// @f4 0x14082fad0
namespace f4m_14082fad0 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58aa0;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* FUN_14082fad0()
{
    return DAT_145a58a14 ? DAT_145a58aa0 : 0;
}
}   // namespace f4m_14082fad0

// @f4 0x14082faf0
namespace f4m_14082faf0 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58ad8;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* FUN_14082faf0()
{
    return DAT_145a58a14 ? DAT_145a58ad8 : 0;
}
}   // namespace f4m_14082faf0

// @f4 0x14082fb10
namespace f4m_14082fb10 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58b10;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* FUN_14082fb10()
{
    return DAT_145a58a14 ? DAT_145a58b10 : 0;
}
}   // namespace f4m_14082fb10

// @f4 0x14082fb30
namespace f4m_14082fb30 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58b48;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* FUN_14082fb30()
{
    return DAT_145a58a14 ? DAT_145a58b48 : 0;
}
}   // namespace f4m_14082fb30

// @f4 0x14082fb50
namespace f4m_14082fb50 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58b80;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* FUN_14082fb50()
{
    return DAT_145a58a14 ? DAT_145a58b80 : 0;
}
}   // namespace f4m_14082fb50

// @f4 0x14082fb70
namespace f4m_14082fb70 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58bb8;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* FUN_14082fb70()
{
    return DAT_145a58a14 ? DAT_145a58bb8 : 0;
}
}   // namespace f4m_14082fb70

// @f4 0x14082fb90
namespace f4m_14082fb90 {
// src: reasoned name. The object the getter reads; its pointer at +0x5d0 is returned.
struct HeldState {
    char unk000[0x5d0];
    void* value;  // 5d0
};

extern bool DAT_145a58a14;  // whether the state is available

HeldState* FUN_14006b2a0();  // the state object

// src: reasoned name. Returns the state's value at +0x5d0 while the state is available, else null.
void* FUN_14082fb90()
{
    if (DAT_145a58a14) {
        return FUN_14006b2a0()->value;
    }
    return 0;
}
}   // namespace f4m_14082fb90

// @f4 0x14082fbc0
namespace f4m_14082fbc0 {
// src: reasoned name. The state object the getter reads; its pointer at +0x5d8 is returned.
struct HeldState5D8 {
    char unk000[0x5d8];
    void* value;  // 5d8
};

extern bool DAT_145a58a14;  // whether the state is available

HeldState5D8* FUN_14006b2a0();  // the state object

// src: reasoned name. Returns the state's value at +0x5d8 while the state is available, else null.
void* FUN_14082fbc0()
{
    if (DAT_145a58a14) {
        return FUN_14006b2a0()->value;
    }
    return 0;
}
}   // namespace f4m_14082fbc0

// @f4 0x14082fbf0
namespace f4m_14082fbf0 {
// src: reasoned name. The state object the getter reads; its pointer at +0x5e0 is returned.
struct HeldState5E0 {
    char unk000[0x5e0];
    void* value;  // 5e0
};

extern bool DAT_145a58a14;  // whether the state is available

HeldState5E0* FUN_14006b2a0();  // the state object

// src: reasoned name. Returns the state's value at +0x5e0 while the state is available, else null.
void* FUN_14082fbf0()
{
    if (DAT_145a58a14) {
        return FUN_14006b2a0()->value;
    }
    return 0;
}
}   // namespace f4m_14082fbf0

// @f4 0x14082fc20
namespace f4m_14082fc20 {
// src: reasoned name. The state object the getter reads; its pointer at +0x618 is returned.
struct HeldState618 {
    char unk000[0x618];
    void* value;  // 618
};

extern bool DAT_145a58a14;  // whether the state is available

HeldState618* FUN_14006b2a0();  // the state object

// src: reasoned name. Returns the state's value at +0x618 while the state is available, else null.
void* FUN_14082fc20()
{
    if (DAT_145a58a14) {
        return FUN_14006b2a0()->value;
    }
    return 0;
}
}   // namespace f4m_14082fc20

// @f4 0x14082fc50
namespace f4m_14082fc50 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58bf0;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* FUN_14082fc50()
{
    return DAT_145a58a14 ? DAT_145a58bf0 : 0;
}
}   // namespace f4m_14082fc50

// @f4 0x14082fc70
namespace f4m_14082fc70 {
// src: reasoned name. The state object the getter reads; its pointer at +0x5f8 is returned.
struct HeldState5F8 {
    char unk000[0x5f8];
    void* value;  // 5f8
};

extern bool DAT_145a58a14;  // whether the state is available

HeldState5F8* FUN_14006b2a0();  // the state object

// src: reasoned name. Returns the state's value at +0x5f8 while the state is available, else null.
void* FUN_14082fc70()
{
    if (DAT_145a58a14) {
        return FUN_14006b2a0()->value;
    }
    return 0;
}
}   // namespace f4m_14082fc70

// @f4 0x14082fca0
namespace f4m_14082fca0 {
// src: reasoned name. The state object the getter reads; its pointer at +0x600 is returned.
struct HeldState600 {
    char unk000[0x600];
    void* value;  // 600
};

extern bool DAT_145a58a14;  // whether the state is available

HeldState600* FUN_14006b2a0();  // the state object

// src: reasoned name. Returns the state's value at +0x600 while the state is available, else null.
void* FUN_14082fca0()
{
    if (DAT_145a58a14) {
        return FUN_14006b2a0()->value;
    }
    return 0;
}
}   // namespace f4m_14082fca0

// @f4 0x14082fcd0
namespace f4m_14082fcd0 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58c28;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* FUN_14082fcd0()
{
    return DAT_145a58a14 ? DAT_145a58c28 : 0;
}
}   // namespace f4m_14082fcd0

// @f4 0x14082fcf0
namespace f4m_14082fcf0 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58c60;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* FUN_14082fcf0()
{
    return DAT_145a58a14 ? DAT_145a58c60 : 0;
}
}   // namespace f4m_14082fcf0

// @f4 0x14082fd10
namespace f4m_14082fd10 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58cd0;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* FUN_14082fd10()
{
    return DAT_145a58a14 ? DAT_145a58cd0 : 0;
}
}   // namespace f4m_14082fd10

// @f4 0x14082fd30
namespace f4m_14082fd30 {
// src: reasoned name. The state object the getter reads; its pointer at +0x70 is returned.
struct HeldState70 {
    char unk000[0x70];
    void* value;  // 70
};

extern bool DAT_145a58a14;  // whether the state is available

HeldState70* FUN_14006b2a0();  // the state object

// src: reasoned name. Returns the state's value at +0x70 while the state is available, else null.
void* FUN_14082fd30()
{
    if (DAT_145a58a14) {
        return FUN_14006b2a0()->value;
    }
    return 0;
}
}   // namespace f4m_14082fd30

// @f4 0x14082fd60
namespace f4m_14082fd60 {
// src: reasoned name. The state object the getter reads; its pointer at +0x60 is returned.
struct HeldState60 {
    char unk000[0x60];
    void* value;  // 60
};

extern bool DAT_145a58a14;  // whether the state is available

HeldState60* FUN_14006b2a0();  // the state object

// src: reasoned name. Returns the state's value at +0x60 while the state is available, else null.
void* FUN_14082fd60()
{
    if (DAT_145a58a14) {
        return FUN_14006b2a0()->value;
    }
    return 0;
}
}   // namespace f4m_14082fd60

// @f4 0x14082fd90
namespace f4m_14082fd90 {
// src: reasoned name. The state object the getter reads; its pointer at +0x68 is returned.
struct HeldState68 {
    char unk00[0x68];
    void* value;  // 68
};

extern bool DAT_145a58a14;  // whether the state is available

HeldState68* FUN_14006b2a0();  // the state object

// src: reasoned name. Returns the state's value at +0x68 while the state is available, else null.
void* FUN_14082fd90()
{
    if (DAT_145a58a14) {
        return FUN_14006b2a0()->value;
    }
    return 0;
}
}   // namespace f4m_14082fd90

// @f4 0x14082fdc0
namespace f4m_14082fdc0 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58d08;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* FUN_14082fdc0()
{
    return DAT_145a58a14 ? DAT_145a58d08 : 0;
}
}   // namespace f4m_14082fdc0

// @f4 0x14082fde0
namespace f4m_14082fde0 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58d40;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* FUN_14082fde0()
{
    return DAT_145a58a14 ? DAT_145a58d40 : 0;
}
}   // namespace f4m_14082fde0

// @f4 0x14082fe00
namespace f4m_14082fe00 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58d78;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* FUN_14082fe00()
{
    return DAT_145a58a14 ? DAT_145a58d78 : 0;
}
}   // namespace f4m_14082fe00

// @f4 0x14082fe20
namespace f4m_14082fe20 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58db0;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* FUN_14082fe20()
{
    return DAT_145a58a14 ? DAT_145a58db0 : 0;
}
}   // namespace f4m_14082fe20

// @f4 0x14082fe40
namespace f4m_14082fe40 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58de8;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* FUN_14082fe40()
{
    return DAT_145a58a14 ? DAT_145a58de8 : 0;
}
}   // namespace f4m_14082fe40

// @f4 0x14082fe60
namespace f4m_14082fe60 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58e20;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* FUN_14082fe60()
{
    return DAT_145a58a14 ? DAT_145a58e20 : 0;
}
}   // namespace f4m_14082fe60

// @f4 0x14082fe80
namespace f4m_14082fe80 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58e58;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* FUN_14082fe80()
{
    return DAT_145a58a14 ? DAT_145a58e58 : 0;
}
}   // namespace f4m_14082fe80

// @f4 0x14082fea0
namespace f4m_14082fea0 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58e90;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* FUN_14082fea0()
{
    return DAT_145a58a14 ? DAT_145a58e90 : 0;
}
}   // namespace f4m_14082fea0

// @f4 0x14082fec0
namespace f4m_14082fec0 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58f00;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* FUN_14082fec0()
{
    return DAT_145a58a14 ? DAT_145a58f00 : 0;
}
}   // namespace f4m_14082fec0

// @f4 0x14082fee0
namespace f4m_14082fee0 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58ec8;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* FUN_14082fee0()
{
    return DAT_145a58a14 ? DAT_145a58ec8 : 0;
}
}   // namespace f4m_14082fee0

// @f4 0x14082ff00
namespace f4m_14082ff00 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58f38;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* FUN_14082ff00()
{
    return DAT_145a58a14 ? DAT_145a58f38 : 0;
}
}   // namespace f4m_14082ff00

// @f4 0x14082ff20
namespace f4m_14082ff20 {
// src: reasoned name. The state object the getter reads; its pointer at +0x640 is returned.
struct HeldState640 {
    char unk000[0x640];
    void* value;  // 640
};

extern bool DAT_145a58a14;  // whether the state is available

HeldState640* FUN_14006b2a0();  // the state object

// src: reasoned name. Returns the state's value at +0x640 while the state is available, else null.
void* FUN_14082ff20()
{
    if (DAT_145a58a14) {
        return FUN_14006b2a0()->value;
    }
    return 0;
}
}   // namespace f4m_14082ff20

// @f4 0x14082ff50
namespace f4m_14082ff50 {
// src: reasoned name. The state object the getter reads; its pointer at +0x648 is returned.
struct HeldState648 {
    char unk000[0x648];
    void* value;  // 648
};

extern bool DAT_145a58a14;  // whether the state is available

HeldState648* FUN_14006b2a0();  // the state object

// src: reasoned name. Returns the state's value at +0x648 while the state is available, else null.
void* FUN_14082ff50()
{
    if (DAT_145a58a14) {
        return FUN_14006b2a0()->value;
    }
    return 0;
}
}   // namespace f4m_14082ff50

// @f4 0x14082ff80
namespace f4m_14082ff80 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58f70;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* FUN_14082ff80()
{
    return DAT_145a58a14 ? DAT_145a58f70 : 0;
}
}   // namespace f4m_14082ff80
