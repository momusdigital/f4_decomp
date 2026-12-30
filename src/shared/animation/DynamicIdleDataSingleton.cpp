// Functions of shared/animation/DynamicIdleDataSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include <wchar.h>
#include <new>
#include <cstdint>
#include <intrin.h>
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/NodeQueue.h"
#include "shared/QueueNode.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTableCounts.h"
#include "shared/SearchValue.h"
#include "shared/FixedString.h"
#include "shared/HashEntry.h"
#include "shared/HashTable.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/DynamicIdleDataSingletonHelper.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x1400376e0  bsmain/BSModelDB.h:365
namespace ns_DynamicIdleDataSingleton_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* DynamicIdleDataSingleton_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}
}   // namespace ns_DynamicIdleDataSingleton_lambda_3763db3e_ctor

// @f4 0x140037700  bsmain/BSModelDB.h:365
namespace ns_DynamicIdleDataSingleton_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool DynamicIdleDataSingleton_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::DynamicIdleDataSingleton_lambda_3763db3e_operator_call(void **arEntry)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*arEntry == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = arEntry;

    return *this->slot == 0;
}
}   // namespace ns_DynamicIdleDataSingleton_lambda_3763db3e_operator_call

// @f4 0x140037740  shared/animation/DynamicIdleDataSingleton.cpp:47
namespace ns_IForEachDynamicIdleInDir_ctor {
struct IForEachDynamicIdleInDir {
    void* m_value;
};

extern "C" char IForEachDynamicIdleInDir_vftable;
IForEachDynamicIdleInDir* IForEachDynamicIdleInDir_ctor(IForEachDynamicIdleInDir* self) { self->m_value = &IForEachDynamicIdleInDir_vftable; return self; }
}   // namespace ns_IForEachDynamicIdleInDir_ctor

// @f4 0x140037760  shared/animation/DynamicIdleDataSingleton.cpp:364
namespace ns_DynamicIdleDataSingleton_InitSDM {
extern void* BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_DynamicIdleDataSingletonHelper;
extern void* DynamicIdleDataSingletonHelper_ctor(void*);

void DynamicIdleDataSingleton_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper)
        BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper = DynamicIdleDataSingletonHelper_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_DynamicIdleDataSingletonHelper);
}
}   // namespace ns_DynamicIdleDataSingleton_InitSDM

// @f4 0x140037790  shared/animation/DynamicIdleDataSingleton.cpp:369
namespace ns_DynamicIdleDataSingleton_KillSDM {
struct DynamicIdleDataSingletonHelper {
    virtual void vf0(uint32_t);
};
extern DynamicIdleDataSingletonHelper* BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper;

void DynamicIdleDataSingleton_KillSDM()
{
    DynamicIdleDataSingletonHelper* p = BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper;
    if (p) {
        p->vf0(0);
        BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper = nullptr;
    }
}
}   // namespace ns_DynamicIdleDataSingleton_KillSDM

// @f4 0x1400377f0  shared/animation/DynamicIdleDataSingleton.cpp:349
namespace ns_DynamicIdleDataSingleton_GetFilePath {
extern void* BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper;

void DynamicIdleDataSingletonHelper_GetFilePath(void*, void*, void*, void*);

void DynamicIdleDataSingleton_GetFilePath(void* apDirectory, void* arActor, void* arOutPath)
{
    DynamicIdleDataSingletonHelper_GetFilePath(BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper, apDirectory, arActor, arOutPath);
}
}   // namespace ns_DynamicIdleDataSingleton_GetFilePath

// @f4 0x140037810  shared/animation/DynamicIdleDataSingleton.cpp:359
namespace ns_DynamicIdleDataSingleton_GetWildcardFilePath {
extern void* BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper;
extern void DynamicIdleDataSingletonHelper_GetWildcardFilePath(void*, void*, void*, void*, void*);

void DynamicIdleDataSingleton_GetWildcardFilePath(void* arDirectory, void* arAnimPathListA, void* arWildCard, void* aWildcardCharacter)
{
    DynamicIdleDataSingletonHelper_GetWildcardFilePath(BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper, arDirectory, arAnimPathListA, arWildCard, aWildcardCharacter);
}
}   // namespace ns_DynamicIdleDataSingleton_GetWildcardFilePath

// @f4 0x140037840  shared/animation/DynamicIdleDataSingleton.cpp:307
namespace ns_DynamicIdleDataSingleton_GetRandomFileName {

// The TESObjectREFR slots past the TESForm ones, in table order.
// src: PDB 1.10.155, reasoned as a view type
class TESObjectREFRDynamicIdleView : public TESObjectREFR
{
public:
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void GetEditorLocation();
    virtual void GetEditorLocationByPoints();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC(unsigned int auiCRC);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int* auiCRCs, unsigned int auiCount);
};

extern const char str_empty[];
class FixedLengthMemoryManagementPol
{
public:
    char pMemberString[260];
};

template <class CharType, int N, class Pol>
class BSStringT : public Pol
{
public:
    bool Set(const CharType* apString, unsigned long long auiLength);
    operator const char*() const { return pString ? pString : str_empty; }
    BSStringT& operator=(const CharType* path) {
        Set(path, 0);
        return *this;
    }
    CharType* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol>
{
public:
    using BSStringT<char, N, FixedLengthMemoryManagementPol>::operator=;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }
};

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiMax);
}

namespace BSResource
{
    // src: PDB 1.10.155
    class FileID
    {
    public:
        FileID(const char* apPath);
        unsigned int uiFile;
        unsigned int uiExt;
    };
}

void BSTArray_ConditionalRemove_lambda_28326011(BSScrapArray<BSFixedString>* apArray, void* apFunctor, bool abRemove);


namespace DynamicIdleDataSingleton
{
    bool GetRandomFileName(TESObjectREFR& arActor, BSScrapArray<BSFixedString>& arRandomFilenameA, BSStaticStringT<260>& arOutPath);
}

// Holds the state shared with the removal predicate.  // src: reasoned
struct RemoveUsedFileFunctor
{
    BSScrapArray<BSFixedString>* arRandomFilenameA;
    const unsigned int* initialSize;
    unsigned int* uicrcA;
    unsigned int* ui;
};

// Picks a random idle file that the actor has not used recently.
// src: PC_PDB_2019 0x140037840
bool DynamicIdleDataSingleton::GetRandomFileName(TESObjectREFR& arActor, BSScrapArray<BSFixedString>& arRandomFilenameA, BSStaticStringT<260>& arOutPath)
{
    bool found = true; // Q14: use one result, clearing it only for an empty array.
    if (arRandomFilenameA.size > 0)
    {
        unsigned int uicrcA[3] = { 0 };
        static_cast<TESObjectREFRDynamicIdleView&>(arActor).GetPreviousDynamicIdleCRCS(uicrcA, 3);

        const unsigned int initialSize = arRandomFilenameA.size;

        for (unsigned int ui = 0; ui < 3; ++ui)
        {
            RemoveUsedFileFunctor aFunctor = { &arRandomFilenameA, &initialSize, uicrcA, &ui };
            BSTArray_ConditionalRemove_lambda_28326011(&arRandomFilenameA, &aFunctor, false);
        }

        const BSFixedString& selectedName = arRandomFilenameA[BSRandom::UnsignedInt(arRandomFilenameA.size)];
        arOutPath = selectedName.QString();

        BSResource::FileID selectedFileCRC(arOutPath);
        static_cast<TESObjectREFRDynamicIdleView&>(arActor).AddDynamicIdleCRC(selectedFileCRC.uiFile);
    }
    else
    {
        found = false;
    }
    return found;
}
}   // namespace ns_DynamicIdleDataSingleton_GetRandomFileName

// @f4 0x140037970  shared/animation/DynamicIdleDataSingleton.cpp:248
namespace ns_DynamicIdleDataSingleton_QReplaceSymbol {
// Returns the character code 0x24 ('$').
char DynamicIdleDataSingleton_QReplaceSymbol()
{
    return 0x24;
}
}   // namespace ns_DynamicIdleDataSingleton_QReplaceSymbol

// @f4 0x140037980  shared/animation/DynamicIdleDataSingleton.cpp:254
// Returns the character code 0x2a ('*').
char DynamicIdleDataSingleton_QWildcardSymbol()
{
    return 0x2a;
}

// @f4 0x140037990  shared/animation/DynamicIdleDataSingleton.cpp:259
namespace ns_DynamicIdleDataSingleton_QVersionString {
// Global object at 0x1458cedd8.
extern uint8_t VersionStringSC[];

// Returns the address of that global object.
void* DynamicIdleDataSingleton_QVersionString()
{
    return VersionStringSC;
}
}   // namespace ns_DynamicIdleDataSingleton_QVersionString

// @f4 0x1400379a0  shared/animation/DynamicIdleDataSingleton.cpp:263
namespace ns_DynamicIdleDataSingleton_QArchetypeString {
extern void* ArchetypeSymbolSC;

// Returns the address of the global slot ArchetypeSymbolSC.
void** DynamicIdleDataSingleton_QArchetypeString()
{
    return &ArchetypeSymbolSC;
}
}   // namespace ns_DynamicIdleDataSingleton_QArchetypeString

// @f4 0x1400379b0  shared/animation/DynamicIdleDataSingleton.cpp:267
namespace ns_DynamicIdleDataSingleton_QSubgraphString {
extern void* SubgraphSymbolSC;

// Returns the address of the global slot SubgraphSymbolSC.
void** DynamicIdleDataSingleton_QSubgraphString()
{
    return &SubgraphSymbolSC;
}
}   // namespace ns_DynamicIdleDataSingleton_QSubgraphString

// @f4 0x1400379c0  shared/animation/DynamicIdleDataSingleton.cpp:271
namespace ns_DynamicIdleDataSingleton_QFlavorString {
extern void* FlavorArchetypeSymbolSC;

// Returns the address of the global slot FlavorArchetypeSymbolSC.
void** DynamicIdleDataSingleton_QFlavorString()
{
    return &FlavorArchetypeSymbolSC;
}
}   // namespace ns_DynamicIdleDataSingleton_QFlavorString

// @f4 0x1400379d0  shared/animation/DynamicIdleDataSingleton.cpp:275
namespace ns_DynamicIdleDataSingleton_QDefaultArchetype {
extern void* DefaultArchetypeNameSC;

// Returns the address of the global slot DefaultArchetypeNameSC.
void** DynamicIdleDataSingleton_QDefaultArchetype()
{
    return &DefaultArchetypeNameSC;
}
}   // namespace ns_DynamicIdleDataSingleton_QDefaultArchetype

// @f4 0x1400379e0  shared/animation/DynamicIdleDataSingleton.cpp:279
namespace ns_DynamicIdleDataSingleton_QArchetypePrefix {
extern unsigned char DefaultArchetypePrefixSC[];

unsigned char* DynamicIdleDataSingleton_QArchetypePrefix()
{
    return DefaultArchetypePrefixSC;
}
}   // namespace ns_DynamicIdleDataSingleton_QArchetypePrefix

// @f4 0x1400379f0  shared/animation/DynamicIdleDataSingleton.cpp:283
namespace ns_DynamicIdleDataSingleton_QFaceArchetypePrefix {
extern void* DefaultArchetypeFacePrefixSC;

// Returns the address of the global slot DefaultArchetypeFacePrefixSC.
void** DynamicIdleDataSingleton_QFaceArchetypePrefix()
{
    return &DefaultArchetypeFacePrefixSC;
}
}   // namespace ns_DynamicIdleDataSingleton_QFaceArchetypePrefix

// @f4 0x140037a00  shared/animation/DynamicIdleDataSingleton.cpp:287
namespace ns_DynamicIdleDataSingleton_QFlavorPrefix {
extern void* DefaultArchetypeFlavorPrefixSC;

// Returns the address of the global slot DefaultArchetypeFlavorPrefixSC.
void** DynamicIdleDataSingleton_QFlavorPrefix()
{
    return &DefaultArchetypeFlavorPrefixSC;
}
}   // namespace ns_DynamicIdleDataSingleton_QFlavorPrefix

// @f4 0x140037a10  shared/animation/DynamicIdleDataSingleton.cpp:291
namespace ns_DynamicIdleDataSingleton_QDefaultFlavorArchetypeName {
extern unsigned char DefaultFlavorArchetypeNameSC[];

void* DynamicIdleDataSingleton_QDefaultFlavorArchetypeName()
{
    return DefaultFlavorArchetypeNameSC;
}
}   // namespace ns_DynamicIdleDataSingleton_QDefaultFlavorArchetypeName

// @f4 0x140037a20  shared/animation/DynamicIdleDataSingleton.cpp:296
namespace ns_DynamicIdleDataSingleton_GetDefaultFlavor {
extern char FlavorArchetypeSymbolSC;
extern char DefaultArchetypePathDefaultSC;
extern char DefaultFlavorArchetypeNameSC;
extern uint32_t BSFixedString_QLength(void*);

char* DynamicIdleDataSingleton_GetDefaultFlavor(const char* apSymbolReplace)
{
    size_t len = strlen(apSymbolReplace);
    uint32_t idx = BSFixedString_QLength(&FlavorArchetypeSymbolSC);
    if (idx < len) {
        size_t pos = BSFixedString_QLength(&FlavorArchetypeSymbolSC);
        if (apSymbolReplace[pos] == '\\')
            return &DefaultArchetypePathDefaultSC;
        return &DefaultFlavorArchetypeNameSC;
    }
    return &DefaultArchetypePathDefaultSC;
}
}   // namespace ns_DynamicIdleDataSingleton_GetDefaultFlavor

// @f4 0x140037a80  shared/animation/DynamicIdleDataSingleton.cpp:53
namespace ns_LoadDataFromFile {
extern "C" int (__cdecl *imp_atoi)(const char*);

extern unsigned char VersionStringSC[];

void BSResourceNiBinaryStream_ctor_BSTSmartPointer(void*, void*, uint8_t, uint8_t);
int BSResourceNiBinaryStream_GetLine(void*, char*, unsigned int, int);
char* BSStringUtilities_Rstrip(char*);
unsigned int BSFixedString_QLength(void*);
void BSFixedString_ctor_char(void*, const char*);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);
void BSFixedString_ctor_2(void*, void*);
void BSFixedString_dtor(void*);
void BSResourceNiBinaryStream_dtor(void*);

struct Arena
{
    uint64_t field0;
    void* pHead;
    void* ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};

void LoadDataFromFile(const void* aspDynamicIdleDataStream, Arena& arFileA)
{
    struct { __int64 q[40]; } dataFileToRead;
    char* streamObj = (char*)&dataFileToRead;
    char* readData = (char*)&dataFileToRead + 0x30;
    bool flag = true;
    BSResourceNiBinaryStream_ctor_BSTSmartPointer(streamObj, (void*)aspDynamicIdleDataStream, flag, flag);
    BSResourceNiBinaryStream_GetLine(streamObj, readData, 260, 10);
    BSStringUtilities_Rstrip(readData);
    imp_atoi(readData + BSFixedString_QLength(VersionStringSC));
    while (BSResourceNiBinaryStream_GetLine(streamObj, readData, 260, 10) != 0)
    {
        char temp[8];
        BSFixedString_ctor_char(temp, BSStringUtilities_Rstrip(readData));
        void* newPage;
        if (arFileA.pCurr == nullptr || arFileA.pCurrAddPos == (char*)arFileA.pCurr + 0x100)
        {
            if (arFileA.pAvail != nullptr)
            {
                newPage = arFileA.pAvail;
                arFileA.pAvail = *(void**)((char*)arFileA.pAvail + 0x100);
            }
            else
            {
                newPage = BSTObjectArenaScrapAlloc_Allocate(&arFileA, 0x108);
            }
            if (newPage != nullptr)
            {
                *(void**)((char*)newPage + 0x100) = nullptr;
                *(void**)arFileA.ppTail = newPage;
                arFileA.ppTail = (char*)newPage + 0x100;
            }
            else
            {
                newPage = nullptr;
            }
            arFileA.pCurr = newPage;
            arFileA.pCurrAddPos = (char*)newPage;
            if (arFileA.pCurrHeadPos == nullptr)
                arFileA.pCurrHeadPos = (char*)newPage;
        }
        char* slot = arFileA.pCurrAddPos;
        arFileA.Size++;
        arFileA.pCurrAddPos = slot + 8;
        if (slot != nullptr)
            BSFixedString_ctor_2(slot, temp);
        BSFixedString_dtor(temp);
    }
    BSResourceNiBinaryStream_dtor(streamObj);
}
}   // namespace ns_LoadDataFromFile

// @f4 0x140037c30  shared/animation/DynamicIdleDataSingleton.cpp:91
namespace ns_DynamicIdleDataSingleton_lambda_b2734f83_operator_call {
struct DynamicIdleFileID { uint32_t low; uint32_t high; };

struct BSTObjectArenaScrapAllocBase { uint64_t data[1]; };
struct LocalBSFixedString { uint64_t data[2]; };

struct BSTObjectArena {
    BSTObjectArenaScrapAllocBase allocator;
    LocalBSFixedString* begin;
    LocalBSFixedString* end;
    LocalBSFixedString* capacity;
    __m128i pad38;
    uint64_t f50;
    uint32_t count;
};

extern "C" void BSTObjectArenaScrapAllocBase_ctor(BSTObjectArenaScrapAllocBase* allocator);
extern "C" void LoadDataFromFile(void* stream, BSTObjectArena* fileA);
extern "C" void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(BSTObjectArena* arena);
extern "C" void DynamicIdleDataSingletonHelper_AddFilesToLookup(void* lookup, const BSTObjectArena* fileA);

struct DynamicIdleDataSingletonLambda_b2734f835c468cebb533b29b4437f3ef {
    const DynamicIdleFileID* currentFileID;
    void* lookup;

    // src: PC_PDB_2019 0x140037c30
    int operator()(const DynamicIdleFileID& arFileID, void* arspStream);
};

// src: PC_PDB_2019 0x140037c30
int DynamicIdleDataSingletonLambda_b2734f835c468cebb533b29b4437f3ef::operator()(const DynamicIdleFileID& arFileID, void* arspStream)
{
    uint64_t requestedID = static_cast<uint64_t>(arFileID.high) << 32 | arFileID.low;
    const DynamicIdleFileID* current = currentFileID;
    uint64_t currentID = static_cast<uint64_t>(current->high) << 32 | current->low;
    if (requestedID != currentID) {
        BSTObjectArena fileA;
        BSTObjectArenaScrapAllocBase_ctor(&fileA.allocator);
        fileA.begin = nullptr;
        fileA.end = reinterpret_cast<LocalBSFixedString*>(&fileA.begin);
        fileA.capacity = nullptr;
        fileA.pad38 = _mm_castps_si128(_mm_setzero_ps());
        fileA.f50 = 0;
        fileA.count = 0;
        LoadDataFromFile(arspStream, &fileA);
        DynamicIdleDataSingletonHelper_AddFilesToLookup(lookup, &fileA);
        BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(&fileA);
    }
    return 1;
}
}   // namespace ns_DynamicIdleDataSingleton_lambda_b2734f83_operator_call

// @f4 0x140037ce0  shared/animation/DynamicIdleDataSingleton.cpp:124
void BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(void* apObject);

int DynamicIdleDataSingleton_lambda_d19a0fdd_operator_call(void** appObject)
{
	BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(*appObject);
	return 1;
}

// @f4 0x140037d30  shared/animation/DynamicIdleDataSingleton.cpp:319
namespace ns_DynamicIdleDataSingleton_lambda_28326011_operator_call {
struct IndexedValueSource {
    uint8_t reserved[0x18];
    uint32_t count;
};

struct IndexedValueComparison {
    const IndexedValueSource* source;
    const uint32_t* inputCount;
    const uint32_t* values;
    const uint32_t* index;
};

extern "C" {
void* BSFixedString_QString(void* input);
void BSResource_FileID_ctor_char(uint32_t* value, void* input);
}

// src: indexed value comparison in the supplied disassembly
int CompareIndexedValue(const IndexedValueComparison* self, void* arEntry, bool* abRemove)
{
    const uint32_t minimum = static_cast<uint32_t>(*self->inputCount > 2u) + 1u;
    if (self->source->count <= minimum)
        return BSContainer::Stop;

    uint32_t value;
    BSResource_FileID_ctor_char(&value, BSFixedString_QString(arEntry));
    *abRemove = value == self->values[*self->index];
    return BSContainer::Continue;
}
}   // namespace ns_DynamicIdleDataSingleton_lambda_28326011_operator_call

// @f4 0x140037dc0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DynamicIdleDataSingleton_lambda_658c3d81_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool DynamicIdleDataSingleton_lambda_658c3d81_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_DynamicIdleDataSingleton_lambda_658c3d81_operator_call

// @f4 0x140037e40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DynamicIdleDataSingleton_lambda_66f6e440_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool DynamicIdleDataSingleton_lambda_66f6e440_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_DynamicIdleDataSingleton_lambda_66f6e440_operator_call

// @f4 0x140037ed0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DynamicIdleDataSingleton_lambda_a9638997_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DynamicIdleDataSingleton_lambda_a9638997_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_DynamicIdleDataSingleton_lambda_a9638997_operator_call

// @f4 0x140037f20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DynamicIdleDataSingleton_lambda_a9638997_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DynamicIdleDataSingleton_lambda_a9638997_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_DynamicIdleDataSingleton_lambda_a9638997_helper_func_cdecl

// @f4 0x140037fa0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DynamicIdleDataSingleton_lambda_1ce9707e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool DynamicIdleDataSingleton_lambda_1ce9707e_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_DynamicIdleDataSingleton_lambda_1ce9707e_operator_call

// @f4 0x140037fc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DynamicIdleDataSingleton_lambda_1ce9707e_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool DynamicIdleDataSingleton_lambda_1ce9707e_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_DynamicIdleDataSingleton_lambda_1ce9707e_helper_func_cdecl

// @f4 0x140037ff0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_DynamicIdleDataSingletonHelper_FileInfo_BSTArrayHeapAllocator {
// Keyed slot: the key and its value.
struct KeyedSlot
{
    void* key;
    void* value;  // 0x08
};

// Array of keyed slots.
struct KeyedSlotArray
{
    KeyedSlot* data;
    uint64_t capacity;  // 0x08
    uint32_t size;      // 0x10

    int Find(void* const& key) const
    {
        int index = -1;
        for (uint32_t i = 0; i < size && index == -1; ++i)
        {
            if (data[i].key == key)
                index = i;
        }
        return index;
    }

    int AddUnique_DynamicIdleDataSingletonHelper_FileInfo_BSTArrayHeapAllocator(void* const& key);
};

int BSTArray_Add_DynamicIdleDataSingletonHelper(KeyedSlotArray* slots, void* const& key);

// Index of the slot with the key, adding one when there is none.
int KeyedSlotArray::AddUnique_DynamicIdleDataSingletonHelper_FileInfo_BSTArrayHeapAllocator(void* const& arValue)
{
    int index = Find(arValue);
    if (index == -1)
        index = BSTArray_Add_DynamicIdleDataSingletonHelper(this, arValue);
    return index;
}
}   // namespace ns_AddUnique_DynamicIdleDataSingletonHelper_FileInfo_BSTArrayHeapAllocator

// @f4 0x140038090  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_28326011 {
struct FixedString {
  const void *entry;
  const char *BSFixedString_QString() const;
  void BSFixedString_dtor();
};
struct FileID {
  unsigned file;
  unsigned extension;
  void BSResource_FileID_ctor_char(const char *);
  bool operator==(unsigned other) const { return file == other; }
};
struct StringList;
struct StringIterator {
  FixedString *slot;
  StringIterator(FixedString *p) : slot(p) {}
  StringIterator(const StringList &a, unsigned index);
  ~StringIterator() {}
  bool operator!=(const StringIterator &it) const { return slot != it.slot; }
  StringIterator &operator++() {
    ++slot;
    return *this;
  }
};
struct StringList {
  void *header;
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  FixedString *data() const { return static_cast<FixedString *>(storage.data); }
  void clear() {
    if (data()) {
      FixedString *first = data();
      for (size_t i = count.size; i; --i, ++first)
        first->BSFixedString_dtor();
      count.size = 0;
    }
  }
};

inline StringIterator::StringIterator(const StringList &a, unsigned index) {
  if (a.count.size == 0)
    slot = 0;
  else
    slot = a.data() + index;
}
struct NameFilter {
  const StringList *names;
  const unsigned *initialCount;
  const unsigned *hashes;
  const unsigned *index;
};
void BSTArray_ConditionalRemove_lambda_28326011(StringList *list, const NameFilter &aFunctor, bool abRemoveFast) {
  StringIterator it(!list->count.size ? 0 : list->data());
  unsigned status = 1;
  for (; it != StringIterator(*list, list->count.size) && status == 1;) {
    bool remove = false;
    if (aFunctor.names->count.size <= (*aFunctor.initialCount > 2 ? 2u : 1u)) {
      status = 0;
    } else {
      FileID hash;
      hash.BSResource_FileID_ctor_char(it.slot->BSFixedString_QString());

      remove = hash.file == aFunctor.hashes[*aFunctor.index];
      status = 1;
    }
    if (remove) {
      if (abRemoveFast) {
        unsigned index = unsigned(it.slot - list->data());
        unsigned tail = list->count.size - index - 1;
        unsigned moved = tail < 1 ? tail : 1;
        list->data()[index].BSFixedString_dtor();
        list->count.MoveItems(list->data(), index, list->count.size - moved,
                              moved, sizeof(FixedString));
        --list->count.size;
        it = StringIterator(!list->count.size ? 0 : list->data() + index);
      } else {
        unsigned index = unsigned(it.slot - list->data());
        if (list->count.size == 1) {
          list->clear();
        } else {
          list->data()[index].BSFixedString_dtor();
          list->count.MoveItems(list->data(), index, index + 1,
                                list->count.size - index - 1,
                                sizeof(FixedString));
          --list->count.size;
        }
        it = StringIterator(!list->count.size ? 0 : list->data() + index);
      }
    } else {
      ++it;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_28326011

// @f4 0x140038470  bscore/bstarrayalg.h:197
namespace ns_Find_DynamicIdleDataSingletonHelper_FileInfo_ArrayEqualFunctor {
struct SearchEntry
{
    void* value;
    uint8_t unknown008[0x8];
};

struct SearchArray
{
    SearchEntry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int Find_DynamicIdleDataSingletonHelper_FileInfo_ArrayEqualFunctor(SearchArray* arArray, SearchValue* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    int result = -1;
    for (; aiStartIndex < count; ++aiStartIndex)
    {
        if (result != -1)
            break;
        if (arArray->entries[aiStartIndex].value == arValue->value)
            result = (int)aiStartIndex;
    }
    return result;
}
}   // namespace ns_Find_DynamicIdleDataSingletonHelper_FileInfo_ArrayEqualFunctor

// @f4 0x1400384c0  bscore/bstarrayalg.h:220
struct PointerEntry
{
    void* key;
    void* value;
};

struct PointerArray
{
    PointerEntry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    int32_t Find_DynamicIdleDataSingletonHelper_FileInfo_BSTArray(void* const& key) const;
};

int32_t PointerArray::Find_DynamicIdleDataSingletonHelper_FileInfo_BSTArray(void* const& key) const
{
    int32_t result = -1;
    uint32_t index = 0;
    while (index < count && result == -1)
    {
        if (entries[index].key == key)
            result = static_cast<int32_t>(index);
        ++index;
    }
    return result;
}

// @f4 0x140038510  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_DynamicIdleDataSingletonHelper {
struct Record
{
    uint64_t key;
    uint64_t value;
};

struct RecordArray
{
    Record* records;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};

struct ArrayStorage
{
    void* heap;
    Record** records;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* const BSTArrayBase_IAllocatorFunctor_vftable[];

struct AllocationFunctor
{
    const void* const* dispatch;
    ArrayStorage* storage;
};

uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, AllocationFunctor* allocator,
                      uint32_t capacity, uint32_t elementSize);
void BSFixedString_ctor_2(Record** destination, const Record* record);

struct AppendVisitor
{
    ArrayStorage* destination;

    void Append(Record* source) const
    {
        ArrayStorage* storage = destination;
        uint32_t capacity = storage->capacity;
        uint32_t* count = &storage->count;
        AllocationFunctor allocator = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, storage };
        uint32_t slot = BSTArrayBase_AddUninitialized(count, &allocator, capacity, sizeof(Record*));
        allocator.dispatch = BSTArrayBase_IAllocatorFunctor_vftable;
        if (slot != uint32_t(-1))
        {
            if (Record** entry = storage->records + slot)
                BSFixedString_ctor_2(entry, source);
        }
    }
};

uint32_t BSTArray_ForEach_DynamicIdleDataSingletonHelper(const RecordArray* source, const AppendVisitor* functor)
{
    Record* first = 0;
    if (source->count)
        first = source->records;
    Record* end = 0;
    if (source->count)
        end = source->records + source->count;
    for (; first != end; ++first)
        functor->Append(first);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_DynamicIdleDataSingletonHelper

// @f4 0x1400385d0  bscore/BSTScatterTable.h:342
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
bool BSTScatterTableKernel_GetAt_DynamicIdleDataSingleton(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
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

// @f4 0x140038640  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_uint_BSTArray_DynamicIdleDataSingletonHelper_FileInfo {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_uint_BSTArray_DynamicIdleDataSingletonHelper_FileInfo(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                aFunctor(entry, entry + 8);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_BSTArray_DynamicIdleDataSingletonHelper_FileInfo
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140038700  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSTArray_DynamicIdleDataSingletonHelper_FileInfo_BSContainer {
struct Entry {
    void* field_00;
    void* data;
    void* flag;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

extern void BSTArray_dtor_DynamicIdleDataSingletonHelper(void* object);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void BSTScatterTableBase_KillTable_BSTArray_DynamicIdleDataSingletonHelper_FileInfo_BSContainer(Container* container, int aFunctor, bool abFreeMemory)
{
    Entry* entries = container->entries;
    if (entries) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                --remaining;
                if (entry->flag) {
                    void* data = entry->data;
                    if (data) {
                        BSTArray_dtor_DynamicIdleDataSingletonHelper(data);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
                    }
                    entry->flag = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* storage = container->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTArray_DynamicIdleDataSingletonHelper_FileInfo_BSContainer

// @f4 0x140038800  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_DynamicIdleDataSingleton {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_DynamicIdleDataSingletonHelper(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_DynamicIdleDataSingleton(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_DynamicIdleDataSingletonHelper(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_DynamicIdleDataSingleton

// @f4 0x140038970  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTArray_DynamicIdleDataSingleton {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_DynamicIdleDataSingleton(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_DynamicIdleDataSingletonHelper(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTArray_DynamicIdleDataSingleton(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_DynamicIdleDataSingleton(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_DynamicIdleDataSingletonHelper(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTArray_DynamicIdleDataSingleton

// @f4 0x140038a00  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_BSFixedString_ctor_DynamicIdleDataSingleton {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_BSFixedString_ctor_DynamicIdleDataSingleton(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_BSFixedString_ctor_DynamicIdleDataSingleton
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140038a70  bscore/bsstring.h:957
namespace ns_BSStaticStringT_260_ctor_char {
extern "C" void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(void* self, void* arg2, int zero);

void* BSStaticStringT_260_ctor_char(void* self, void* apString)
{
    void* a2 = apString;
    *(uint64_t*)((char*)self + 0x108) = 0;
    *(uint32_t*)((char*)self + 0x110) = 0;
    BSStringT_char_260_FixedLengthMemoryManagementPol_Set(self, a2, 0);
    return self;
}
}   // namespace ns_BSStaticStringT_260_ctor_char

// @f4 0x140038ac0  bscore/bsstring.h:649
namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_ctor_DynamicIdleDataSingleton {
extern "C" void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(void* self, void* arg2, int zero);

void* BSStringT_char_260_FixedLengthMemoryManagementPol_ctor_DynamicIdleDataSingleton(void* self, void* apString)
{
    void* a2 = apString;
    *(uint64_t*)((char*)self + 0x108) = 0;
    *(uint32_t*)((char*)self + 0x110) = 0;
    BSStringT_char_260_FixedLengthMemoryManagementPol_Set(self, a2, 0);
    return self;
}
}   // namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_ctor_DynamicIdleDataSingleton

// @f4 0x140038b10  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_DynamicIdleDataSingletonHelper {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_DynamicIdleDataSingletonHelper(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_DynamicIdleDataSingletonHelper

// @f4 0x140038b30  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ctor_DynamicIdleDataSingleton {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_BSFixedString_BSScrapArrayAllocator_ctor_DynamicIdleDataSingleton(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ctor_DynamicIdleDataSingleton
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140038c50  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x140038e90
namespace ns_DynamicIdleDataSingletonHelper_FileInfo_ctor {
struct FileInfo
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

void BSFixedString_ctor_2(void* object, void* source);

FileInfo* DynamicIdleDataSingletonHelper_FileInfo_ctor(FileInfo* object, FileInfo* source)
{
    BSFixedString_ctor_2(object, source);
    BSFixedString_ctor_2(&object->unknown008, &source->unknown008);
    return object;
}
}   // namespace ns_DynamicIdleDataSingletonHelper_FileInfo_ctor

// @f4 0x140038ec0  shared/animation/DynamicIdleDataSingleton.cpp:176
namespace ns_DynamicIdleDataSingletonHelper_FileInfo_ctor_BSFixedString {
extern "C" void BSFixedString_ctor_2(void* a, void* b, void* c);
extern "C" void BSFixedString_ctor_char(void* a, void* b);
void* DynamicIdleDataSingletonHelper_FileInfo_ctor_BSFixedString(void* a, void* arFilePath, void* apFilename)
{
    BSFixedString_ctor_2(a, arFilePath, apFilename);
    BSFixedString_ctor_char((char*)a + 8, apFilename);
    return a;
}
}   // namespace ns_DynamicIdleDataSingletonHelper_FileInfo_ctor_BSFixedString

// @f4 0x140038ef0
namespace ns_BSScrapArray_BSFixedString_dtor {
struct Object
{
    uint8_t unknown000[8];
    void** elements;
    uint8_t unknown010[8];
    uint32_t count;
};

void BSFixedString_dtor(void** element);
void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* field);

void BSScrapArray_BSFixedString_dtor(Object* object)
{
    void** element = object->elements;
    if (element != NULL)
    {
        uint32_t count = object->count;
        for (uint32_t i = 0; i < count; ++i)
        {
            BSFixedString_dtor(element);
            ++element;
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace ns_BSScrapArray_BSFixedString_dtor

// @f4 0x140038f50
namespace ns_BSStaticStringT_260_dtor {
struct ObjectState
{
    char pad00[0x108];
    uint64_t unk108;
};

void BSStaticStringT_260_dtor(ObjectState* state)
{
    if (state->unk108 != 0)
        state->unk108 = 0;
}
}   // namespace ns_BSStaticStringT_260_dtor

// @f4 0x140038f70  bscore/bsstring.h:670
namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_dtor {
struct ObjectState
{
    char pad00[0x108];
    uint64_t unk108;
};

void BSStringT_char_260_FixedLengthMemoryManagementPol_dtor(ObjectState* state)
{
    if (state->unk108 != 0)
        state->unk108 = 0;
}
}   // namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_dtor

// @f4 0x140038f90  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_DynamicIdleDataSingletonHelper {
typedef void* ArrayEntry[2];

struct ArrayStorage : BSTArrayHeapAllocator, BSTArrayBase {};

extern "C" {
void BSFixedString_dtor(void** entry);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
}

// src: BSTArray allocator and base layout
void DestroyArrayStorage(ArrayStorage* self)
{
    ArrayEntry* entries = static_cast<ArrayEntry*>(self->data);
    if (entries) {
        uint32_t count = self->size;
        if (count) {
            size_t remaining = count;
            do {
                BSFixedString_dtor(&(*entries)[1]);
                BSFixedString_dtor(&(*entries)[0]);
                ++entries;
            } while (--remaining);
        }
        self->Deallocate();
        self->size = 0;
    }
    BSTArrayBase_dtor(self);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_dtor_DynamicIdleDataSingletonHelper

// @f4 0x140039000  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_dtor {
struct ArrayOwner {
    void* prefix;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

extern "C" {
void BSFixedString_dtor(uint64_t* item);
void BSScrapArrayAllocator_Deallocate(ArrayOwner* owner);
void BSTArrayBase_dtor(BSTArrayBase* array);
}

void BSTArray_BSFixedString_BSScrapArrayAllocator_dtor(ArrayOwner* owner)
{
    uint64_t* item = static_cast<uint64_t*>(owner->allocator.data);
    if (item) {
        uint32_t size = owner->array.size;
        if (size) {
            size_t remaining = size;
            do {
                BSFixedString_dtor(item);
                ++item;
            } while (--remaining);
        }
        BSScrapArrayAllocator_Deallocate(owner);
        owner->array.size = 0;
    }
    BSTArrayBase_dtor(&owner->array);
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_dtor

// @f4 0x1400390c0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor {

struct StringPage
{
    FixedString entries[32];
    StringPage* next;
};

struct StringQueue;

void BSFixedString_dtor(FixedString* string);
void BSTObjectArenaScrapAlloc_Deallocate(StringQueue* queue, StringPage* page);
void BSTObjectArenaScrapAllocBase_dtor(StringQueue* queue);

struct StringQueue
{
    void* allocator;
    StringPage* firstPage;
    StringPage** tailLink;
    StringPage* lastPage;
    StringPage* freePages;
    FixedString* end;
    FixedString* begin;
    uint32_t size;

    void ResetPointers(StringPage** head)
    {
        end = 0;
        begin = 0;
        tailLink = head;
        lastPage = 0;
    }

    void ReleasePage(StringPage* page, StringPage* next, StringPage** head)
    {
        if (page == lastPage)
            ResetPointers(head);
        else
            begin = next->entries;
        BSTObjectArenaScrapAlloc_Deallocate(this, page);
        *head = next;
    }
};

void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(StringQueue* queue)
{
    if (queue->size)
    {
        StringPage** head = &queue->firstPage;
        do
        {
            BSFixedString_dtor(queue->begin);
            StringPage* page = *head;
            if (++queue->begin >= page->entries + 32)
                queue->ReleasePage(page, page->next, head);
        } while (--queue->size);
    }

    StringPage** head = &queue->firstPage;
    while (*head)
    {
        StringPage& page = *queue->firstPage;
        StringPage* releasedPage = *head;
        StringPage* next = page.next;
        if (&page == queue->lastPage)
            queue->ResetPointers(head);
        else
            queue->begin = next->entries;
        BSTObjectArenaScrapAlloc_Deallocate(queue, releasedPage);
        *head = next;
    }

    queue->lastPage = 0;
    queue->end = 0;
    queue->begin = 0;
    queue->tailLink = head;
    while (queue->freePages)
    {
        StringPage* next = queue->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freePages);
        queue->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(queue);
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x1400391f0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_DynamicIdleDataSingletonHelper {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_DynamicIdleDataSingletonHelper(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_DynamicIdleDataSingletonHelper(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_DynamicIdleDataSingletonHelper(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_DynamicIdleDataSingletonHelper

// @f4 0x140039450
namespace ns_DynamicIdleDataSingletonHelper_FileInfo_dtor {
extern "C" {
    void BSFixedString_dtor(void* p);
}

void DynamicIdleDataSingletonHelper_FileInfo_dtor(void* self)
{
    BSFixedString_dtor((char*)self + 8);
    BSFixedString_dtor(self);
}
}   // namespace ns_DynamicIdleDataSingletonHelper_FileInfo_dtor

// @f4 0x140039470  bscore/bsstring.h:968
namespace ns_BSStaticStringT_260_operator_assign_char {
extern "C" {
    void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(void* a, void* b, int c);
}

void* BSStaticStringT_260_operator_assign_char(void* self, void* apString)
{
    BSStringT_char_260_FixedLengthMemoryManagementPol_Set(self, apString, 0);
    return self;
}
}   // namespace ns_BSStaticStringT_260_operator_assign_char

// @f4 0x140039550  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_DynamicIdleDataSingletonHelper {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTArray_dtor_DynamicIdleDataSingletonHelper(void*, void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_HashMapDeleter_operator_call_DynamicIdleDataSingletonHelper(void* apArg1, void* apArg2, void* apItem)
{
    if (apItem != 0)
    {
        BSTArray_dtor_DynamicIdleDataSingletonHelper(apItem, apArg2, apItem);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apItem, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_DynamicIdleDataSingletonHelper

// @f4 0x1400395a0  bscore/bsstring.h:978
extern "C" {
    void BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(void* self);
}

void* BSStaticStringT_260_operator_add_assign_char(void* self)
{
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(self);
    return self;
}

// @f4 0x1400395c0  bscore/bsstring.h:869
namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign {
extern "C" {
bool __fastcall BSStringT_char_260_FixedLengthMemoryManagementPol_Set(void* self, const char* str, size_t minSize);
}

struct LocalBSStringT {
    uint8_t kBuf[0x108];
    char* pData;
    uint16_t usLen;
    uint16_t usMax;

    uint32_t Length() const {
        if (usLen == 0xffff) {
            return static_cast<uint32_t>(strlen(pData));
        }
        return usLen;
    }

    LocalBSStringT& Append(const char* apStr);
};

// Appends a null-terminated string to a BSStringT buffer, resizing if necessary.
// src: PC_PDB_2019 0x1400395c0
LocalBSStringT& LocalBSStringT::Append(const char* apString) {
    if (apString) {
        size_t addLen = strlen(apString);
        size_t newLen = static_cast<size_t>(Length()) + addLen;
        size_t maxLen = usMax;
        if (newLen >= maxLen) {
            BSStringT_char_260_FixedLengthMemoryManagementPol_Set(this, pData, newLen);
            maxLen = usMax;
            size_t cap = maxLen - 1;
            newLen = (newLen < cap) ? newLen : cap;
            addLen = newLen - Length();
        }
        if (pData) {
            uint32_t curLen = Length();
            size_t remain = maxLen - curLen;
            char* dst = pData + curLen;
            size_t dstSize = (remain < addLen) ? remain : addLen;
            if (apString + addLen > dst && pData + dstSize > apString) {
                memmove_s(dst, dstSize, apString, addLen);
            } else {
                memcpy_s(dst, dstSize, apString, addLen);
            }
            pData[newLen] = 0;
            usLen = static_cast<uint16_t>(newLen <= 0xffff ? newLen : 0xffff);
        } else {
            BSStringT_char_260_FixedLengthMemoryManagementPol_Set(this, apString, 0);
        }
    }
    return *this;
}
}   // namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign

// @f4 0x140039750
namespace ns_BSTArray_scalar_deleting_dtor_DynamicIdleDataSingletonHelper {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSTArray_dtor_DynamicIdleDataSingletonHelper(void* object);

void* BSTArray_scalar_deleting_dtor_DynamicIdleDataSingletonHelper(void* object, unsigned int flags)
{
    BSTArray_dtor_DynamicIdleDataSingletonHelper(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTArray_scalar_deleting_dtor_DynamicIdleDataSingletonHelper

// @f4 0x1400397b0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_DynamicIdleDataSingletonHelper {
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

// BSTScatterTableEntry<uint, BSTArray<DynamicIdleDataSingletonHelper::FileInfo,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry* BSTScatterTableEntry_scalar_deleting_dtor_DynamicIdleDataSingletonHelper(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry* UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry::BSTScatterTableEntry_scalar_deleting_dtor_DynamicIdleDataSingletonHelper(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_DynamicIdleDataSingletonHelper

// @f4 0x140039800
namespace ns_DynamicIdleDataSingletonHelper_scalar_deleting_dtor {
class DynamicIdleDataSingletonHelper {
public:
    void* DynamicIdleDataSingletonHelper_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void DynamicIdleDataSingletonHelper_dtor(void* object);

void* DynamicIdleDataSingletonHelper::DynamicIdleDataSingletonHelper_scalar_deleting_dtor(unsigned int flags)
{
    DynamicIdleDataSingletonHelper_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_DynamicIdleDataSingletonHelper_scalar_deleting_dtor

// @f4 0x140039860
extern "C" {
    void BSFixedString_dtor(void* p);
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

void* DynamicIdleDataSingletonHelper_FileInfo_scalar_deleting_dtor(void* self, uint32_t b)
{
    BSFixedString_dtor((char*)self + 8);
    BSFixedString_dtor(self);
    if (b & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}

// @f4 0x1400398d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_DynamicIdleDataSingletonHelper {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A pair of strings.
struct Unknown_Item {
    BSFixedString unk00;
    BSFixedString unk08;
};

static const uint32_t kUnknown_ItemSize = 16;

// A BSTArray of string pairs on the heap allocator.
class Unknown_Array {
public:
    Unknown_Item* Data() const { return static_cast<Unknown_Item*>(allocator.data); }

    uint32_t Push(const Unknown_Item& item);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a copy of the item and returns its index, or -1 when the array could not grow.
uint32_t Unknown_Array::Push(const Unknown_Item& aValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, kUnknown_ItemSize);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (&Data()[index]) Unknown_Item(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_DynamicIdleDataSingletonHelper

// @f4 0x140039980  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_Add_DynamicIdleDataSingleton {
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
extern const void* BSTArrayBase_IAllocatorFunctor_vftable;

extern uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void BSFixedString_ctor_3(void* a1, const void* a2);

struct Functor {
    const void* vftable;
    void* allocator;
};

uint32_t BSTArray_BSFixedString_BSScrapArrayAllocator_Add_DynamicIdleDataSingleton(void* self, const void* amValue) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = self;
    uint32_t idx = BSTArrayBase_AddUninitialized(static_cast<char*>(self) + 0x18, &functor, *reinterpret_cast<uint32_t*>(static_cast<char*>(self) + 0x10), 8);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    char* elem = *reinterpret_cast<char**>(static_cast<char*>(self) + 8) + static_cast<uint64_t>(idx) * 8;
    if (elem) {
        BSFixedString_ctor_3(elem, amValue);
    }
    return idx;
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_Add_DynamicIdleDataSingleton

// @f4 0x140039cd0  shared/animation/DynamicIdleDataSingleton.cpp:162
namespace ns_DynamicIdleDataSingletonHelper_AddFilesToLookup {
void BSReadWriteLock_LockForWrite(void* lock);
void BSReadWriteLock_UnlockWrite(void* lock);

struct DynamicIdleDataSingletonHelper;
void DynamicIdleDataSingletonHelper_AddFileToLookup(DynamicIdleDataSingletonHelper* owner, void* entry);

// One entry of the chunked array.
struct Entry
{
    void* value;
};

// A chunk holds 32 entries followed by the link to the next chunk.
struct Chunk
{
    Entry entries[32];
    Chunk* next;
};

// Position inside the chunked array: an entry plus the chunk holding it.
struct Iterator
{
    Entry* entry;
    Chunk* chunk;

    Iterator(Entry* position, Chunk* holder) : entry(position), chunk(holder) {}


};

// Read-only position used while walking the array.
struct Cursor
{
    Entry* entry;
    Chunk* chunk;

    Cursor(const Iterator& other) : entry(other.entry), chunk(other.chunk) {}

    bool operator!=(const Cursor& other) const { return entry != other.entry; }

    Cursor& operator++()
    {
        ++entry;
        if (entry >= chunk->entries + 32)
        {
            chunk = chunk->next;
            if (chunk != 0)
                entry = chunk->entries;
        }
        return *this;
    }
};

// A chunked array (deque-like) of entries.
struct ChunkedArray
{
    void* unk00;
    Chunk* firstChunk;
    void* unk10;
    Chunk* lastChunk;
    void* unk20;
    Entry* lastEntry;
    Entry* firstEntry;

    Iterator Begin()
    {
        return firstEntry == lastEntry ? Iterator(End().entry, 0) : Iterator(firstChunk != 0 ? firstEntry : 0, firstChunk);
    }

    Iterator End()
    {
        Entry* position = lastEntry;
        if (lastChunk != 0 && position >= lastChunk->entries + 32)
        {
            Chunk* following = lastChunk->next;
            if (following != 0)
                position = following->entries;
        }
        return Iterator(position, lastChunk);
    }
};

struct DynamicIdleDataSingletonHelper
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* DirectoryToFileLookup_pTerminator;
    void* unk38;
    void* DirectoryToFileLookup_pTable;
    void* DataLock;
    void AddFilesToLookup(ChunkedArray* array);
};


// Holds a lock for the duration of a scope.
struct LockScope
{
    void* lock;

    void Enter(void* target)
    {
        lock = target;
        BSReadWriteLock_LockForWrite(lock);
    }
    void Leave()
    {
        if (lock != 0)
            BSReadWriteLock_UnlockWrite(lock);
    }
};

// Passes every entry of the array to the owner while the owner's lock is held.
void DynamicIdleDataSingletonHelper::AddFilesToLookup(ChunkedArray* arFileA)
{
    LockScope scope;
    scope.Enter(&DataLock);
    for (Cursor it = arFileA->Begin(), end = arFileA->End(); it != end; ++it)
    {
        DynamicIdleDataSingletonHelper_AddFileToLookup(this, it.entry);
    }
    scope.Leave();
}
}   // namespace ns_DynamicIdleDataSingletonHelper_AddFilesToLookup

// @f4 0x140039dd0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_DynamicIdleDataSingletonHelper {
struct Outer {
    uint64_t f0;
    uint32_t count;
    uint32_t f12;
    BSTArrayBase array;
};

uint32_t BSTArray_AddUninitialized_DynamicIdleDataSingletonHelper(Outer* self)
{
    uint32_t count = self->count;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f((BSTArrayHeapAllocator*)self);
    return self->array.AddUninitialized(f, count, 0x10);
}
}   // namespace ns_BSTArray_AddUninitialized_DynamicIdleDataSingletonHelper

// @f4 0x140039e10  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_DynamicIdleDataSingletonHelper {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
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

// BSTScatterTableEntry<uint, BSTArray<DynamicIdleDataSingletonHelper::FileInfo,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BSTArray<DynamicIdleDataSingletonHelper::FileInfo,BSTArrayHeapAllocator>*>>
struct UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_DynamicIdleDataSingletonHelper(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntryAllocator::BSTScatterTableHeapAllocator_Allocate_DynamicIdleDataSingletonHelper(uint32_t auiCount)
{
    return GetMemoryManager().Allocate(auiCount * sizeof(UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_DynamicIdleDataSingletonHelper

// @f4 0x140039eb0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_DynamicIdleDataSingletonHelper {
extern "C" void BSFixedString_dtor(void* member);

void BSTArray_Clear_DynamicIdleDataSingletonHelper(BSTArrayHeapAllocator* array, bool abFreeMemory)
{
    uint64_t* item = static_cast<uint64_t*>(array->data);
    if (item) {
        BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(array + 1);
        uint32_t count = base->size;
        if (count) {
            size_t remaining = count;
            do {
                BSFixedString_dtor(item + 1);
                BSFixedString_dtor(item);
                item += 2;
            } while (--remaining);
        }

        if (abFreeMemory)
            array->Deallocate();

        base->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_DynamicIdleDataSingletonHelper

// @f4 0x140039f30  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_Clear {
struct PointerArrayOwner {
    uint64_t prefix;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

extern "C" {
void BSFixedString_dtor(void** item);
void BSScrapArrayAllocator_Deallocate(PointerArrayOwner* self);
}

// src: Clears the pointer array and optionally releases its storage.
void ClearPointerArray(PointerArrayOwner* self, bool abFreeMemory)
{
    void** item = static_cast<void**>(self->allocator.data);
    if (item) {
        uint32_t count = self->array.size;
        if (count) {
            size_t remaining = count;
            do {
                BSFixedString_dtor(item);
                ++item;
            } while (--remaining);
        }

        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(self);
        }
        self->array.size = 0;
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_Clear

// @f4 0x140039fa0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Clear {
// The page allocator of an object arena: pages from the scrap heap.  src: PC_PDB_2019 (class name)

// The engine's ref-counted string handle.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // BSFixedString::~BSFixedString  // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();
    void* data;
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x140039fa0
template <>
void BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Clear(bool abFreeMemory)
{
    while (size) {
        front->~BSFixedString();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<BSFixedString*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (abFreeMemory) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (abFreeMemory) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (abFreeMemory) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x14003a0f0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_ClearFront {
extern "C" {
    void BSFixedString_dtor(void* p);
    void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(void* self, uint32_t b);
}

struct S {
    uint64_t f0;
    uint64_t base;
    char pad[0x20];
    uint64_t cur;
    uint32_t count;
};

void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_ClearFront(S* self, uint8_t abFreeMemory)
{
    BSFixedString_dtor((void*)self->cur);
    uint64_t limit = self->base + 0x100;
    self->cur += 8;
    if (self->cur >= limit) BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(self, abFreeMemory);
    self->count--;
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x14003a1c0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_DynamicIdleDataSingletonHelper {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

// src: uses the global memory manager's deallocator with the aligned flag clear.
void FreeAllocatorEntry(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_DynamicIdleDataSingletonHelper

// @f4 0x14003a280  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_DestructItems {
// BSFixedString (8 bytes)
struct BSFixedString {
    // BSFixedString::~BSFixedString  // src: modding community (Buffout 4 PDB)
    void BSFixedString_dtor();

    uint8_t bytes[8];
};
class ScrapHeap;

// BSTArray<BSFixedString, BSScrapArrayAllocator>
struct BSFixedStringArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSFixedStringArrayScrap::DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSFixedString* item = &static_cast<BSFixedString*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        item->BSFixedString_dtor();
        ++item;
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_DestructItems

// @f4 0x14003a2d0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_DynamicIdleDataSingleton_2 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_DynamicIdleDataSingleton_2(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_DynamicIdleDataSingleton_2(Entry* apTable, uint32_t aHashValue, const uint32_t& aKey)
{
    Entry* result = NULL;
    if (apTable != NULL)
    {
        Entry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_DynamicIdleDataSingleton_2

// @f4 0x14003a330  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_DynamicIdleDataSingletonHelper {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t m_next;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_DynamicIdleDataSingletonHelper(HashTable* table, const uint32_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *aKey)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *aValue = found->value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_DynamicIdleDataSingletonHelper

// @f4 0x14003a580  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_DynamicIdleDataSingletonHelper {
// BSTScatterTableEntry<uint, BSTArray<DynamicIdleDataSingletonHelper::FileInfo,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTArray<DynamicIdleDataSingletonHelper::FileInfo,BSTArrayHeapAllocator>*: the counts of a hash table.
struct UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry* BSTScatterTableKernel_GetNewEntry_DynamicIdleDataSingletonHelper(UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry* UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntryKernel::BSTScatterTableKernel_GetNewEntry_DynamicIdleDataSingletonHelper(UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry* apTable)
{
    UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_DynamicIdleDataSingletonHelper

// @f4 0x14003a5e0  shared/animation/DynamicIdleDataSingleton.cpp:141
namespace ns_DynamicIdleDataSingletonHelper_GetWildcardFilePath {
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self);
extern void BSCRC32_GenerateCRC_2(unsigned &aiCRC, unsigned auiData,
                          unsigned aInitialValue);
class BSAutoReadLock {
public:
  BSReadWriteLock *pLock;
  explicit BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) {
    BSReadWriteLock_LockForRead(pLock);
  }
  ~BSAutoReadLock() {
    if (pLock)
      BSReadWriteLock_UnlockRead(pLock);
  }
};

namespace BSResource {
struct ID {
  unsigned uiFile;
  unsigned uiExt;
  unsigned uiDir;
  ID(const char *apPath);
};
} // namespace BSResource

template <class T> struct Slot {
  unsigned key;
  T value;
  Slot *next;
};
template <class T> struct Table {
  unsigned allocatorState, capacity, freeCount, freeOffset;
  Slot<T> *sentinel;
  void *allocator;
  Slot<T> *entries;
  __forceinline Slot<T> *find(unsigned key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    Slot<T> *match = 0;
    if (entries) {
      Slot<T> *iter = entries + ((capacity - 1) & hash);
      if (iter && iter->next) {
        do {
          if (iter->key == key) {
            match = iter;
            break;
          }
          iter = iter->next;
        } while (iter && iter != sentinel);
      }
    }
    return match;
  }
  __forceinline bool get(unsigned key, T &out) const {
    Slot<T> *entry = find(key);
    bool found = entry != 0;
    if (found)
      out = entry->value;
    return found;
  }
};

extern const char str_empty[], str_hkx[];
extern const char *BSFixedString_QString(const BSFixedString *) throw();
extern unsigned BSFixedString_QLength(const BSFixedString *) throw();
extern BSFixedString *BSFixedString_ctor_char(BSFixedString *, const char *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();

template <class C, unsigned N, class Allocator> class BSStringT {
public:
  C buffer[N];
  C *pString;
  unsigned short usLen, usMax;
  BSStringT() : pString(0), usLen(0), usMax(0) {}
  explicit BSStringT(const C *src) : pString(0), usLen(0), usMax(0) {
    Set(src, 0);
  }
  ~BSStringT() { pString = 0; }
  unsigned Length() const {
    return usLen == 0xffff ? static_cast<unsigned>(strlen(pString)) : usLen;
  }
  const C *c_str() const { return pString ? pString : str_empty; }
  bool Set(const C *, size_t);
  BSStringT &operator+=(const C *);
};
template <unsigned N>
class BSStaticStringT
    : public BSStringT<char, N, FixedLengthMemoryManagementPol> {
public:
  BSStaticStringT() {}
  explicit BSStaticStringT(const char *src)
      : BSStringT<char, N, FixedLengthMemoryManagementPol>(src) {}
};
namespace FilePathUtilities {
bool SplitExt(const char *, BSStaticStringT<260> &, BSStaticStringT<260> &);
}
namespace WildCard {
bool Match(const char *, const char *, unsigned);
}

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  unsigned Add(T &&) throw();
  bool empty() const { return size == 0; }
  const T *begin() const {
    return empty() ? 0 : static_cast<const T *>(this->data);
  }
  const T *end() const {
    return empty() ? 0 : static_cast<const T *>(this->data) + size;
  }
};
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};
class DynamicIdleDataSingletonHelper {
public:
  struct FileInfo {
    BSFixedString FilePath, Filename;
  };
  typedef BSTArray<FileInfo, BSTArrayHeapAllocator> FileArray;
  void *sinks[3];
  void *mapHeader;
  Table<FileArray *> DirectoryToFileLookup;
  mutable BSReadWriteLock DataLock;
  bool GetWildcardFilePath(const BSFixedString &, BSScrapArray<BSFixedString> &,
                           const BSStaticStringT<260> &, size_t) const throw();
};
// src: PC_PDB_2019 0x14003a5e0
bool DynamicIdleDataSingletonHelper::GetWildcardFilePath(
    const BSFixedString &arDirectory,
    BSScrapArray<BSFixedString> &arAnimPathListA,
    const BSStaticStringT<260> &arWildCard, size_t aWildcardCharacter) const
    throw() {
  BSAutoReadLock lock(&DataLock);
  BSResource::ID sdir(BSFixedString_QString(&arDirectory));
  BSStaticStringT<260> wildcardNoExt, unusedExt;
  FileArray *files = 0;
  if (DirectoryToFileLookup.get(sdir.uiDir, files) && files &&
      FilePathUtilities::SplitExt(arWildCard.c_str(), wildcardNoExt,
                                  unusedExt)) {
    for (const FileInfo &file : *files) {
      if (BSFixedString_QLength(&file.Filename) > aWildcardCharacter &&
          !_strnicmp(BSFixedString_QString(&file.Filename), wildcardNoExt.c_str(),
                     aWildcardCharacter) &&
          (wildcardNoExt.Length() == aWildcardCharacter + 1 ||
           WildCard::Match(BSFixedString_QString(&file.Filename), wildcardNoExt.c_str(),
                           0))) {
        BSStaticStringT<260> rpathWithExt(BSFixedString_QString(&file.FilePath));
        rpathWithExt += str_hkx;
        BSFixedString path;
        BSFixedString *added = BSFixedString_ctor_char(&path, rpathWithExt.c_str());
        arAnimPathListA.Add(static_cast<BSFixedString &&>(*added));
        BSFixedString_dtor(&path);
      }
    }
  }
  return arAnimPathListA.size > 0;
}
}   // namespace ns_DynamicIdleDataSingletonHelper_GetWildcardFilePath

// @f4 0x14003a910  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_DynamicIdleDataSingletonHelper {
extern void* BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_DynamicIdleDataSingletonHelper;
void* DynamicIdleDataSingletonHelper_ctor(void*);

void BSTSingletonSDM_InitSDM_DynamicIdleDataSingletonHelper()
{
    if (BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper == nullptr)
        BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper = DynamicIdleDataSingletonHelper_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_DynamicIdleDataSingletonHelper);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_DynamicIdleDataSingletonHelper

// @f4 0x14003a940  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_DynamicIdleDataSingletonHelper {
extern void* BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_DynamicIdleDataSingletonHelper;
void* DynamicIdleDataSingletonHelper_ctor(void*);

void BSTSingletonSDMBase_InitSDM_DynamicIdleDataSingletonHelper()
{
    if (BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper == nullptr)
        BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper = DynamicIdleDataSingletonHelper_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_DynamicIdleDataSingletonHelper);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_DynamicIdleDataSingletonHelper

// @f4 0x14003a970  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_InitialReserve {

void BSTArrayBase_InitialReserve(void*, void*, uint32_t, uint32_t);

void BSTArray_BSFixedString_BSScrapArrayAllocator_InitialReserve(void* self, uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)self);
    BSTArrayBase_InitialReserve((char*)self + 0x18, &functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_InitialReserve

// @f4 0x14003a9d0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_DynamicIdleDataSingletonHelper {
struct DynamicIdleDataSingletonHelper {
    virtual ~DynamicIdleDataSingletonHelper() {}
};

extern DynamicIdleDataSingletonHelper* BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper;

void BSTSingletonSDM_KillSDM_DynamicIdleDataSingletonHelper()
{
    DynamicIdleDataSingletonHelper* p = BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper;
    if (p) {
        p->~DynamicIdleDataSingletonHelper();
        BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_DynamicIdleDataSingletonHelper

// @f4 0x14003aa00  bscore/bstsingleton.h:128

extern DynamicIdleDataSingletonHelper* BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<DynamicIdleDataSingletonHelper,BSTSingletonSDMOpStaticBuffer<DynamicIdleDataSingletonHelper>>>
struct DynamicIdleDataSingletonHelperSingleton {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void DynamicIdleDataSingletonHelperSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper_global) {
        BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper_global->~DynamicIdleDataSingletonHelper();
        BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper_global = nullptr;
    }
}

// @f4 0x14003aa30  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_MoveItems {
struct Arr {
    char pad8[8];
    void* data;
    char pad10[8];
    BSTArrayBase base;
};

void BSTArray_BSFixedString_BSScrapArrayAllocator_MoveItems(Arr* self, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    self->base.MoveItems(self->data, aiDestIndex, aiSrcIndex, aiCount, 8);
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_MoveItems

// @f4 0x14003aa60  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_DynamicIdleDataSingletonHelper {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_DynamicIdleDataSingletonHelper()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_DynamicIdleDataSingletonHelper

// @f4 0x14003aa70  shared/animation/DynamicIdleDataSingleton.cpp:105
namespace ns_DynamicIdleDataSingletonHelper_ProcessEvent_AnimationDataCleanupEvent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTArray_dtor_DynamicIdleDataSingletonHelper(void* object);
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void MemoryManager_Deallocate(void* manager, void* object, uint32_t flags);
}

struct EntryCleanupSlot {
    uint64_t metadata;
    void* object;
    void* occupied;
};

struct EntryCleanupState {
    uint8_t reservedPrefix[0x1c];
    uint32_t count;
    uint32_t firstIndex;
    uint32_t secondIndex;
    uint8_t reservedBeforeEntries[0x10];
    EntryCleanupSlot* entries;
};

// src: supplied executable disassembly
int ClearOccupiedEntries(EntryCleanupState* self)
{
    EntryCleanupSlot* entry = self->entries;
    if (entry) {
        uint32_t remaining = self->count;
        if (remaining) {
            do {
                --remaining;
                if (entry->occupied) {
                    void* object = entry->object;
                    if (object) {
                        BSTArray_dtor_DynamicIdleDataSingletonHelper(object);
                        if (MemoryManager_Instance_uiinitFence != 2) {
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
                    }
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining);
        }
    } else {
        self->count = 0;
    }

    const uint32_t count = self->count;
    self->firstIndex = count;
    self->secondIndex = count;
    return Continue;
}
}   // namespace ns_DynamicIdleDataSingletonHelper_ProcessEvent_AnimationDataCleanupEvent

// @f4 0x14003ab30  shared/animation/DynamicIdleDataSingleton.cpp:88
namespace ns_DynamicIdleDataSingletonHelper_ProcessEvent_AnimationDataSetupEvent {
struct Localm28;
struct Result1;
struct Type;

struct Localm28
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
};

struct Result1
{
	char pad00[0x8];
	unsigned int u8;
};

struct Member100_Type
{
	char data[0x8];
};

struct Type
{
	char pad00[0x100];
	Member100_Type k100;
};

extern Type* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
extern char ClipGeneratorDataRelativePathSC[];
unsigned __int64 AnimationSystemUtils_GetDirectoryFileID();
Result1* BSResource_ID_ctor_char_BSResourceID(void*, void*);
void BSResource_EntryDBBase_DirectoryForEachStream_lambda_b2734f83(void*, unsigned int, void*);

unsigned int DynamicIdleDataSingletonHelper_ProcessEvent(unsigned __int64 auiArg0)
{
	Localm28 kLocalm28;
	unsigned __int64 directoryFileID = AnimationSystemUtils_GetDirectoryFileID();
	kLocalm28.u18 = auiArg0;
	kLocalm28.u10 = directoryFileID;
	Result1* bSResourceID = BSResource_ID_ctor_char_BSResourceID(&kLocalm28, ClipGeneratorDataRelativePathSC);
	BSResource_EntryDBBase_DirectoryForEachStream_lambda_b2734f83(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->k100, bSResourceID->u8, &kLocalm28.u10);
	return Continue;
}
}   // namespace ns_DynamicIdleDataSingletonHelper_ProcessEvent_AnimationDataSetupEvent

// @f4 0x14003ac90  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_DynamicIdleDataSingletonHelper {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_DynamicIdleDataSingleton_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_DynamicIdleDataSingletonHelper(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_DynamicIdleDataSingleton_2(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_DynamicIdleDataSingletonHelper
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14003ada0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_Remove {
extern "C" void BSFixedString_dtor(void* item);

struct ArrayOwner {
    void* vtable;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

// src: Fallout 4 1.10.163 disassembly
void RemoveArrayItems(ArrayOwner* self, uint32_t aiIndex, uint32_t aiHowMany)
{
    const uint32_t size = self->array.size;
    if (aiHowMany == size) {
        uint64_t* item = static_cast<uint64_t*>(self->allocator.data);
        if (item) {
            if (size) {
                size_t remaining = size;
                do {
                    BSFixedString_dtor(item);
                    ++item;
                } while (--remaining);
            }
            self->array.size = 0;
        }
    } else {
        uint64_t* item = static_cast<uint64_t*>(self->allocator.data) + aiIndex;
        if (aiHowMany) {
            size_t remaining = aiHowMany;
            do {
                BSFixedString_dtor(item);
                ++item;
            } while (--remaining);
        }
        self->array.MoveItems(self->allocator.data, aiIndex, aiIndex + aiHowMany,
                              self->array.size - aiIndex - aiHowMany, 8);
        self->array.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_Remove

// @f4 0x14003ae60  bscore/BSTArray.inl:1076
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_RemoveAt {
struct ArrayOwner;
void RemoveArrayItems(ArrayOwner *, unsigned int, unsigned int);
uint8_t * BSTArray_BSFixedString_BSScrapArrayAllocator_RemoveAt(uint8_t *self, uint8_t *a1,int64_t *a3);

uint8_t * BSTArray_BSFixedString_BSScrapArrayAllocator_RemoveAt(uint8_t *self, uint8_t *a1,int64_t *aWhere)
{
    struct { uint64_t v; } w_v1;

    w_v1.v = (*aWhere - *(int64_t *)(self + 8)) >> 3;
    RemoveArrayItems((ArrayOwner *)(self), (uint32_t)w_v1.v, 1);
    if (*(int *)(self + 0x18) == 0) {
        *(int64_t *)a1 = 0;
        return a1;
    }
    *(uint64_t *)a1 = *(int64_t *)(self + 8) + (w_v1.v & 0xffffffff) * 8;
    return a1;
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_RemoveAt

// @f4 0x14003aed0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_RemoveFast_BSTArrayIterator {
class ScrapHeap;
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<BSFixedString, BSScrapArrayAllocator> StringArray;
typedef BSTArrayIterator<BSFixedString> StringIterator;

template<>
// src: PC_PDB_2019 0x14003aed0
StringIterator StringArray::RemoveFast(StringIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    GetData()[index].~BSFixedString();
    MoveItems(GetData(), index, size - moved, moved, sizeof(BSFixedString));
    --size;
    return StringIterator(*this, index);
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_RemoveFast_BSTArrayIterator

// @f4 0x14003af80  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_RemoveFast_uint {
extern "C" void BSFixedString_dtor(uint64_t* item);

void BSTArray_BSFixedString_BSScrapArrayAllocator_RemoveFast(void* self, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint8_t* object = static_cast<uint8_t*>(self);
    BSTArrayBase* array = reinterpret_cast<BSTArrayBase*>(object + 0x18);
    BSTArrayHeapAllocator* allocator =
        reinterpret_cast<BSTArrayHeapAllocator*>(object + 0x08);

    uint32_t remaining = array->size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    uint64_t* item = static_cast<uint64_t*>(allocator->data) + aiIndex;

    if (aiHowMany) {
        uint64_t pending = aiHowMany;
        do {
            BSFixedString_dtor(item);
            ++item;
        } while (--pending);
    }

    array->MoveItems(allocator->data, aiIndex, array->size - moveCount,
                     moveCount, sizeof(uint64_t));
    array->size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_RemoveFast_uint

// @f4 0x14003b020  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_RemoveHeadPage {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_RemoveHeadPage

// @f4 0x14003b0a0  bscore/bsstring.h:717
namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_Set {
// src: PC_PDB_2019 0x14003b0a0
// Shared/Animation/DynamicIdleDataSingleton.cpp

class FixedLengthMemoryManagementPol
{
public:
    char Buffer[260];  // 0x000
};

template <class T, unsigned int N, class MemoryPolicy>
class BSStringT : public MemoryPolicy
{
public:
    bool Set(const char* apString, unsigned __int64 auiMaxLen);

    char* pString;           // 0x108
    unsigned short sLen;     // 0x110
    unsigned short sMaxLen;  // 0x112
};

template <class T, unsigned int N, class MemoryPolicy>
bool BSStringT<T, N, MemoryPolicy>::Set(const char* apString, unsigned __int64 auiMaxLen)
{
    unsigned __int64 uiLen;
    if (apString)
        uiLen = strlen(apString);
    else
        uiLen = 0;

    if (auiMaxLen == 0)
        auiMaxLen = uiLen + 1;
    else
        ++auiMaxLen;

    if (auiMaxLen > sMaxLen)
    {
        sMaxLen = N;
        pString = Buffer;
        if (auiMaxLen > N)
            auiMaxLen = N;
    }

    if (auiMaxLen <= uiLen)
        uiLen = auiMaxLen - 1;

    if (pString)
    {
        if (apString)
        {
            if (sMaxLen >= 1)
            {
                unsigned __int64 uiCopy = uiLen;
                if ((unsigned __int64)sMaxLen < uiCopy)
                    uiCopy = sMaxLen;

                if (apString + uiLen > pString && pString + uiCopy > apString)
                    memmove_s(pString, uiCopy, apString, uiLen);
                else
                    memcpy_s(pString, uiCopy, apString, uiLen);

                pString[uiLen] = 0;
                sLen = (unsigned short)(uiLen <= 0xffff ? uiLen : 0xffff);
            }
            else
            {
                sLen = 0;
            }
        }
        else
        {
            if (auiMaxLen)
            {
                *pString = 0;
                sLen = 0;
            }
            else
            {
                pString = 0;
                sLen = 0;
                sMaxLen = 0;
            }
        }
    }

    return uiLen != 0;
}

template bool BSStringT<char, 260, FixedLengthMemoryManagementPol>::Set(const char*, unsigned __int64);
}   // namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_Set

// @f4 0x14003b1d0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_DynamicIdleDataSingleton_2 {


extern HashEntry* BSTScatterTableKernel_GetNewEntry_DynamicIdleDataSingletonHelper(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_DynamicIdleDataSingleton_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_DynamicIdleDataSingletonHelper(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_DynamicIdleDataSingleton_2

// @f4 0x14003b320  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTArray_DynamicIdleDataSingleton_2 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_DynamicIdleDataSingleton(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_DynamicIdleDataSingletonHelper(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTArray_DynamicIdleDataSingleton_2(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_DynamicIdleDataSingleton(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_DynamicIdleDataSingletonHelper(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTArray_DynamicIdleDataSingleton_2

// @f4 0x1429a2320  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DynamicIdleDataSingleton {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DynamicIdleDataSingleton();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DynamicIdleDataSingleton()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DynamicIdleDataSingleton);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DynamicIdleDataSingleton

// @f4 0x1429a2330  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DynamicIdleDataSingleton {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DynamicIdleDataSingleton();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DynamicIdleDataSingleton()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DynamicIdleDataSingleton);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DynamicIdleDataSingleton

// @f4 0x1429a2340  shared/animation/DynamicIdleDataSingleton.cpp:34
namespace ns_init_ArchetypeSymbolSC {
struct BSFixedString;
extern BSFixedString ArchetypeSymbolSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_ArchetypeSymbolSC();
int atexit_atonexit(void (*function)());

// Builds the global "(Archetype)" string and schedules its release.  src: STRING "(Archetype)"
int init_ArchetypeSymbolSC()
{
    BSFixedString_ctor_char(&ArchetypeSymbolSC, "(Archetype)");
    return atexit_atonexit(atexit_ArchetypeSymbolSC);
}
}   // namespace ns_init_ArchetypeSymbolSC

// @f4 0x1429a2370  shared/animation/DynamicIdleDataSingleton.cpp:38
namespace ns_init_DefaultArchetypeFacePrefixSC {
struct BSFixedString;
extern BSFixedString DefaultArchetypeFacePrefixSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_DefaultArchetypeFacePrefixSC();
int atexit_atonexit(void (*function)());

// Builds the global "AnimFaceArchetype" string and schedules its release.  src: STRING "AnimFaceArchetype"
int init_DefaultArchetypeFacePrefixSC()
{
    BSFixedString_ctor_char(&DefaultArchetypeFacePrefixSC, "AnimFaceArchetype");
    return atexit_atonexit(atexit_DefaultArchetypeFacePrefixSC);
}
}   // namespace ns_init_DefaultArchetypeFacePrefixSC

// @f4 0x1429a23a0  shared/animation/DynamicIdleDataSingleton.cpp:39
struct BSFixedString;
extern BSFixedString DefaultArchetypeFlavorPrefixSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_DefaultArchetypeFlavorPrefixSC();
int atexit_atonexit(void (*function)());

// Builds the global "AnimFlavor" string and schedules its release.  src: STRING "AnimFlavor"
int init_DefaultArchetypeFlavorPrefixSC()
{
    BSFixedString_ctor_char(&DefaultArchetypeFlavorPrefixSC, "AnimFlavor");
    return atexit_atonexit(atexit_DefaultArchetypeFlavorPrefixSC);
}

// @f4 0x1429a23d0  shared/animation/DynamicIdleDataSingleton.cpp:40
namespace ns_init_DefaultArchetypeNameSC {
struct BSFixedString;
extern BSFixedString DefaultArchetypeNameSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_DefaultArchetypeNameSC();
int atexit_atonexit(void (*function)());

// Builds the global "Neutral" string and schedules its release.  src: STRING "Neutral"
int init_DefaultArchetypeNameSC()
{
    BSFixedString_ctor_char(&DefaultArchetypeNameSC, "Neutral");
    return atexit_atonexit(atexit_DefaultArchetypeNameSC);
}
}   // namespace ns_init_DefaultArchetypeNameSC

// @f4 0x1429a2400  shared/animation/DynamicIdleDataSingleton.cpp:41
namespace ns_init_DefaultArchetypePathDefaultSC {
struct BSFixedString;
extern BSFixedString DefaultArchetypePathDefaultSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_DefaultArchetypePathDefaultSC();
int atexit_atonexit(void (*function)());

// Builds the global "." string and schedules its release.  src: STRING "."
int init_DefaultArchetypePathDefaultSC()
{
    BSFixedString_ctor_char(&DefaultArchetypePathDefaultSC, ".");
    return atexit_atonexit(atexit_DefaultArchetypePathDefaultSC);
}
}   // namespace ns_init_DefaultArchetypePathDefaultSC

// @f4 0x1429a2430  shared/animation/DynamicIdleDataSingleton.cpp:37
namespace ns_init_DefaultArchetypePrefixSC {
struct BSFixedString;
extern BSFixedString DefaultArchetypePrefixSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_DefaultArchetypePrefixSC();
int atexit_atonexit(void (*function)());

// Builds the global "AnimArchetype" string and schedules its release.  src: STRING "AnimArchetype"
int init_DefaultArchetypePrefixSC()
{
    BSFixedString_ctor_char(&DefaultArchetypePrefixSC, "AnimArchetype");
    return atexit_atonexit(atexit_DefaultArchetypePrefixSC);
}
}   // namespace ns_init_DefaultArchetypePrefixSC

// @f4 0x1429a2460  shared/animation/DynamicIdleDataSingleton.cpp:42
namespace ns_init_DefaultFlavorArchetypeNameSC {
struct BSFixedString;
extern BSFixedString DefaultFlavorArchetypeNameSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_DefaultFlavorArchetypeNameSC();
int atexit_atonexit(void (*function)());

// Builds the global "Normal" string and schedules its release.  src: STRING "Normal"
int init_DefaultFlavorArchetypeNameSC()
{
    BSFixedString_ctor_char(&DefaultFlavorArchetypeNameSC, "Normal");
    return atexit_atonexit(atexit_DefaultFlavorArchetypeNameSC);
}
}   // namespace ns_init_DefaultFlavorArchetypeNameSC

// @f4 0x1429a2490  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_DynamicIdleDataSingleton[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_DynamicIdleDataSingleton()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_DynamicIdleDataSingleton, 0);
}

// @f4 0x1429a24a0  shared/animation/DynamicIdleDataSingleton.cpp:35
namespace ns_init_FlavorArchetypeSymbolSC {
struct BSFixedString;
extern BSFixedString FlavorArchetypeSymbolSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FlavorArchetypeSymbolSC();
int atexit_atonexit(void (*function)());

// Builds the global "(Flavor)" string and schedules its release.  src: STRING "(Flavor)"
int init_FlavorArchetypeSymbolSC()
{
    BSFixedString_ctor_char(&FlavorArchetypeSymbolSC, "(Flavor)");
    return atexit_atonexit(atexit_FlavorArchetypeSymbolSC);
}
}   // namespace ns_init_FlavorArchetypeSymbolSC

// @f4 0x1429a24d0  shared/animation/DynamicIdleDataSingleton.cpp:36
namespace ns_init_SubgraphSymbolSC {
struct BSFixedString;
extern BSFixedString SubgraphSymbolSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_SubgraphSymbolSC();
int atexit_atonexit(void (*function)());

// Builds the global "(Subgraph)" string and schedules its release.  src: STRING "(Subgraph)"
int init_SubgraphSymbolSC()
{
    BSFixedString_ctor_char(&SubgraphSymbolSC, "(Subgraph)");
    return atexit_atonexit(atexit_SubgraphSymbolSC);
}
}   // namespace ns_init_SubgraphSymbolSC

// @f4 0x1429a2500  shared/animation/DynamicIdleDataSingleton.cpp:43
namespace ns_init_VersionStringSC {
struct BSFixedString;
extern BSFixedString VersionStringSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_VersionStringSC();
int atexit_atonexit(void (*function)());

// Builds the global "Version" string and schedules its release.  src: STRING "Version"
int init_VersionStringSC()
{
    BSFixedString_ctor_char(&VersionStringSC, "Version");
    return atexit_atonexit(atexit_VersionStringSC);
}
}   // namespace ns_init_VersionStringSC

// @f4 0x142b525a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DynamicIdleDataSingleton {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DynamicIdleDataSingleton()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DynamicIdleDataSingleton

// @f4 0x142b525b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DynamicIdleDataSingleton {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DynamicIdleDataSingleton()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DynamicIdleDataSingleton

// @f4 0x142b525c0
namespace ns_atexit_ArchetypeSymbolSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ArchetypeSymbolSC;
void BSFixedString_dtor(void *object);

void atexit_ArchetypeSymbolSC() { BSFixedString_dtor(&ArchetypeSymbolSC); }
}   // namespace ns_atexit_ArchetypeSymbolSC

// @f4 0x142b525d0
namespace ns_atexit_DefaultArchetypeFacePrefixSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultArchetypeFacePrefixSC;
void BSFixedString_dtor(void *object);

void atexit_DefaultArchetypeFacePrefixSC() { BSFixedString_dtor(&DefaultArchetypeFacePrefixSC); }
}   // namespace ns_atexit_DefaultArchetypeFacePrefixSC

// @f4 0x142b525e0
namespace ns_atexit_DefaultArchetypeFlavorPrefixSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultArchetypeFlavorPrefixSC;
void BSFixedString_dtor(void *object);

void atexit_DefaultArchetypeFlavorPrefixSC() { BSFixedString_dtor(&DefaultArchetypeFlavorPrefixSC); }
}   // namespace ns_atexit_DefaultArchetypeFlavorPrefixSC

// @f4 0x142b525f0
namespace ns_atexit_DefaultArchetypeNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultArchetypeNameSC;
void BSFixedString_dtor(void *object);

void atexit_DefaultArchetypeNameSC() { BSFixedString_dtor(&DefaultArchetypeNameSC); }
}   // namespace ns_atexit_DefaultArchetypeNameSC

// @f4 0x142b52600
namespace ns_atexit_DefaultArchetypePathDefaultSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultArchetypePathDefaultSC;
void BSFixedString_dtor(void *object);

void atexit_DefaultArchetypePathDefaultSC() { BSFixedString_dtor(&DefaultArchetypePathDefaultSC); }
}   // namespace ns_atexit_DefaultArchetypePathDefaultSC

// @f4 0x142b52610
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultArchetypePrefixSC;
void BSFixedString_dtor(void *object);

void atexit_DefaultArchetypePrefixSC() { BSFixedString_dtor(&DefaultArchetypePrefixSC); }

// @f4 0x142b52620
namespace ns_atexit_DefaultFlavorArchetypeNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultFlavorArchetypeNameSC;
void BSFixedString_dtor(void *object);

void atexit_DefaultFlavorArchetypeNameSC() { BSFixedString_dtor(&DefaultFlavorArchetypeNameSC); }
}   // namespace ns_atexit_DefaultFlavorArchetypeNameSC

// @f4 0x142b52630
namespace ns_atexit_FlavorArchetypeSymbolSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FlavorArchetypeSymbolSC;
void BSFixedString_dtor(void *object);

void atexit_FlavorArchetypeSymbolSC() { BSFixedString_dtor(&FlavorArchetypeSymbolSC); }
}   // namespace ns_atexit_FlavorArchetypeSymbolSC

// @f4 0x142b52640
namespace ns_atexit_SubgraphSymbolSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SubgraphSymbolSC;
void BSFixedString_dtor(void *object);

void atexit_SubgraphSymbolSC() { BSFixedString_dtor(&SubgraphSymbolSC); }
}   // namespace ns_atexit_SubgraphSymbolSC

// @f4 0x142b52650
namespace ns_atexit_VersionStringSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VersionStringSC;
void BSFixedString_dtor(void *object);

void atexit_VersionStringSC() { BSFixedString_dtor(&VersionStringSC); }
}   // namespace ns_atexit_VersionStringSC
