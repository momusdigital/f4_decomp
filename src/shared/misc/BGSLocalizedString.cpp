// Functions of shared/misc/BGSLocalizedString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include "BSFixedString.h"
#include <new>
#include <string.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "shared/BucketNode.h"
#include "shared/ChainTarget.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashMapCtl.h"
#include "shared/HashTable.h"
#include "shared/Member8_Object.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/TableEntry.h"
#include "shared/ScatterEntry.h"
#include "Setting.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/BSFixedStringCS.h"
#include "enums/BSContainer.h"

// @f4 0x1401b2cf0  shared/misc/BGSLocalizedString.cpp:2334
namespace ns_BGSLocalizedString_ctor {
class BGSLocalizedString;
extern int BSFixedStringCS_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedStringCS_QEmptyString_empty[];
void BSFixedStringCS_ctor_char(void*, void*);
void BSFixedStringCS_ctor_2(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSFixedStringCS_QEmptyString_empty();

void* BGSLocalizedString_ctor(BGSLocalizedString* apArg1)
{
    if ((BSFixedStringCS_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedStringCS_QEmptyString_local_static_guard = BSFixedStringCS_QEmptyString_local_static_guard | 1;
        BSFixedStringCS_ctor_char(BSFixedStringCS_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedStringCS_QEmptyString_empty);
    }
    BSFixedStringCS_ctor_2(apArg1, BSFixedStringCS_QEmptyString_empty);
    return apArg1;
}
}   // namespace ns_BGSLocalizedString_ctor

// @f4 0x1401b2d50  shared/misc/BGSLocalizedString.cpp:2338
namespace ns_BGSLocalizedString_ctor_char {
class BSFixedStringCS
{
public:
    void* pData;
    BSFixedStringCS() throw();
    BSFixedStringCS(const char* apString) throw();
    BSFixedStringCS& operator=(const BSFixedStringCS& arhs) throw();
    BSFixedStringCS& operator<<(const char* apString) throw();
};

extern "C" {
void atexit_atonexit(void* arg) throw();
extern const char str_empty[];
extern uint8_t atexit_BSFixedStringCS_QEmptyString_empty_address;
extern BSFixedStringCS BSFixedStringCS_QEmptyString_empty;
extern uint32_t BSFixedStringCS_QEmptyString_local_static_guard;
extern __declspec(thread) unsigned int etMemContextS;
}

class BGSLocalizedString
{
public:
    BSFixedStringCS StringData;
    BGSLocalizedString(const char* apString) throw();
};

struct ScopedFlag
{
    unsigned int savedFlag;
    ScopedFlag() : savedFlag(etMemContextS) { etMemContextS = 0x61; }
    ~ScopedFlag() { etMemContextS = savedFlag; }
};

// src: PC_PDB_2019 0x1401b2d50
BGSLocalizedString::BGSLocalizedString(const char* apString) : StringData()
{
    ScopedFlag guard;

    if (apString && *apString) {
        StringData << apString;
    } else {
        uint32_t flags = BSFixedStringCS_QEmptyString_local_static_guard;
        if (!(flags & 1)) {
            BSFixedStringCS_QEmptyString_local_static_guard = flags | 1;
            new (&BSFixedStringCS_QEmptyString_empty) BSFixedStringCS(str_empty);
            atexit_atonexit(&atexit_BSFixedStringCS_QEmptyString_empty_address);
        }
        StringData = BSFixedStringCS_QEmptyString_empty;
    }
}
}   // namespace ns_BGSLocalizedString_ctor_char

// @f4 0x1401b2e10  shared/misc/BGSLocalizedString.cpp:2353
namespace ns_BGSLocalizedString_QString {
namespace detail {
    template <class CharT, bool CaseSensitive> class BSFixedString;
}
typedef detail::BSFixedString<char, true> BSFixedStringCS;
const char* BSFixedStringCS_QString(const BSFixedStringCS& text);

// src: strips the 13-character localization ID when the string starts with "<ID=".
const char* GetTextAfterLocalizationId(const BSFixedStringCS& text)
{
    const char* data = BSFixedStringCS_QString(text);
    bool hasID = false;
    if (data)
        hasID = strncmp(data, "<ID=", 4) == 0;
    if (hasID)
        data += 13;
    return data;
}
}   // namespace ns_BGSLocalizedString_QString

// @f4 0x1401b2e60  shared/misc/BGSLocalizedString.cpp:2365
namespace ns_BGSLocalizedString_SetString {
class BGSLocalizedString;
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void UpdateTaggedString(void* a, void* b);

void BGSLocalizedString_SetString(BGSLocalizedString* a, void* apData)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x61;
    UpdateTaggedString(a, apData);
    etMemContextS = saved;
}
}   // namespace ns_BGSLocalizedString_SetString

// @f4 0x1401b2eb0  shared/misc/BGSLocalizedString.cpp:2372
namespace ns_BGSLocalizedString_QLength {
namespace detail {
    template <class CharT, bool CaseSensitive> class BSFixedString;
}
typedef detail::BSFixedString<char, true> BSFixedStringCS;
uint32_t BSFixedStringCS_QLength(const BSFixedStringCS& text);
const char* BSFixedStringCS_QString(const BSFixedStringCS& text);

// src: full-name length callers and the localized string's 13-character ID prefix.
uint32_t GetLocalizedFullNameLength(const BSFixedStringCS& text)
{
    uint32_t length = BSFixedStringCS_QLength(text);
    const char* data = BSFixedStringCS_QString(text);
    bool hasID = false;
    if (data)
        hasID = strncmp(data, "<ID=", 4) == 0;
    if (hasID)
        length -= 13;
    return length;
}
}   // namespace ns_BGSLocalizedString_QLength

// @f4 0x1401b2f10  shared/misc/BGSLocalizedString.cpp:2381
// src: PC_PDB_2019 0x1401b2f10

// Prefix of a localized-string token: "<ID=".
extern const char pTagPrefixC[];


class BGSLocalizedString
{
public:
    bool QEmpty() const;

    BSFixedStringCS StringData;     // 0x00
};

bool BGSLocalizedString::QEmpty() const
{
    unsigned int length = StringData.QLength();
    const char *pString = StringData.QString();

    // A token of the form "<ID=xxxxxxxx>" (13 characters) carries no text.
    bool isTagged = false;
    if (pString)
        isTagged = strncmp(pString, pTagPrefixC, 4) == 0;
    if (isTagged)
        length -= 13;
    return length == 0;
}

// @f4 0x1401b2f70  shared/misc/BGSLocalizedString.cpp:2387
namespace ns_BGSLocalizedString_GetEquals {
// Pooled string handle: equal handles mean equal strings.
struct BGSLocalizedString
{
    const void* StringData;

    const char* BSFixedStringCS_QString() const;

    bool operator==(const BGSLocalizedString& rhs) const { return StringData == rhs.StringData; }
};

// Localized strings start with a 13-character "<ID=xxxxxxxx>" prefix.
inline const char* SkipLocalizationId(const BGSLocalizedString& string)
{
    const char* text = string.BSFixedStringCS_QString();
    bool hasId = false;
    if (text)
        hasId = strncmp(text, "<ID=", 4) == 0;
    if (hasId)
        text += 13;
    return text;
}

// Compares two strings, ignoring any localization id prefix.
bool BGSLocalizedString_GetEquals(const BGSLocalizedString& lhs, const BGSLocalizedString& arOtherString)
{
    bool equal = lhs == arOtherString;
    if (!equal)
        equal = strcmp(SkipLocalizationId(lhs), SkipLocalizationId(arOtherString)) == 0;
    return equal;
}
}   // namespace ns_BGSLocalizedString_GetEquals

// @f4 0x1401b3030  shared/misc/BGSLocalizedString.cpp:2397
namespace ns_BGSLocalizedString_GetEquals_char {
class BGSLocalizedString {
public:
    BSFixedStringCS StringData;
    bool GetEquals(const char* apOtherString) const;
};
bool BGSLocalizedString::GetEquals(const char* apOtherString) const
{
    bool bEqual = false;
    if (apOtherString) {
        const char* pcThis = StringData.QString();
        bool bHasID = false;
        if (pcThis) bHasID = strncmp(pcThis, "<ID=", 4) == 0;
        if (bHasID) pcThis += 13;
        bEqual = strcmp(pcThis, apOtherString) == 0;
    }
    return bEqual;
}
}   // namespace ns_BGSLocalizedString_GetEquals_char

// @f4 0x1401b30b0  shared/misc/BGSLocalizedString.cpp:2406
namespace ns_BGSLocalizedString_LoadChunk {
class TESFile {
public:
  char fileState[0x70], filename[260];
  char recordState[0x2b8 - 0x174];
  unsigned actualChunkSize;
  bool GetChunkData(void *, unsigned) throw();
  bool GetChunkData(char *) throw();
};
extern void BSFixedString_ctor_char(BSFixedString *, const char *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
extern const char *BSFixedString_QString(const BSFixedString *) throw();
extern __declspec(thread) unsigned etMemContextS;
class ScopedMemoryContext {
public:
  ScopedMemoryContext(unsigned context) : previous(etMemContextS) {
    etMemContextS = context;
  }
  void Restore() { etMemContextS = previous; }

private:
  unsigned previous;
};
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned) throw();
static inline unsigned Hash(const BSFixedString &key) {
  unsigned hash;
  BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
  return hash;
}
struct PersistentStringInfo;
template <class T> struct Entry {
  BSStringPool::Entry *key;
  T *value;
  Entry *next;
};
extern bool BSTScatterTableKernel_SetAt_BSFixedString_PersistentStringInfo_NoOpPreviousValueFunctor(void *, void *, unsigned, const BSFixedString &,
                          PersistentStringInfo *const &,
                          NoOpPreviousValueFunctor &) throw();
extern void BSTScatterTableBase_Rehash_PersistentStringInfo(void *) throw();
template <class T> struct Table {
  unsigned flags, capacity, freeCount, lastFree;
  Entry<T> *sentinel;
  void *allocator;
  Entry<T> *entries;
  __forceinline Entry<T> *Find(const BSFixedString &key, unsigned hash) const {
    Entry<T> *found = 0;
    if (entries) {
      Entry<T> *entry = entries + (hash & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key.pData) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }
  __forceinline void SetAt(const BSFixedString &key, T *const &value);
};
template <>
__forceinline void
Table<PersistentStringInfo>::SetAt(const BSFixedString &key,
                                   PersistentStringInfo *const &value) {
  NoOpPreviousValueFunctor prev;
  unsigned hash = Hash(key);
  while (!BSTScatterTableKernel_SetAt_BSFixedString_PersistentStringInfo_NoOpPreviousValueFunctor(this, entries, hash, key, value, prev))
    BSTScatterTableBase_Rehash_PersistentStringInfo(this);
}
extern Table<PersistentStringInfo> PLInfoMap_at_8;
extern void *pStringsFileExtC;
extern PersistentStringInfo *PersistentStringInfo_ctor(void *, const char *,
                                           void *) throw();
class BSFixedStringCS {
public:
  BSStringPool::Entry *pData;
  static const BSFixedStringCS &QEmptyString() throw();
  BSFixedStringCS &operator=(const BSFixedStringCS &) throw();
  BSFixedStringCS &operator<<(const char *) throw();
};
extern void PersistentStringInfo_ResolveID(PersistentStringInfo *, unsigned,
                          BSFixedStringCS &) throw();
extern bool TESFile_QDelocalized(const TESFile *) throw();
class BGSLocalizedString {
public:
  BSFixedStringCS StringData;
  void LoadChunk(TESFile &arFile);
};

// src: PC_PDB_2019 0x1401b30b0
void BGSLocalizedString::LoadChunk(TESFile &arFile) {
  ScopedMemoryContext context(97);
  if (TESFile_QDelocalized(&arFile)) {
    unsigned uiid;
    arFile.GetChunkData(&uiid, sizeof(uiid));
    if (uiid == 0) {
      StringData = BSFixedStringCS::QEmptyString();
    } else {
      BSFixedString filename;
      BSFixedString_ctor_char(&filename, arFile.filename);
      PersistentStringInfo *info;
      Entry<PersistentStringInfo> *entry;
      {
        unsigned hash;
        BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(filename.pData),
                      0);
        entry = PLInfoMap_at_8.Find(filename, hash);
      }
      bool valid = entry != 0;
      if (valid)
        info = entry->value;
      if (!valid || !info) {
        void *storage = MemoryManager::Instance().Allocate(0x38, 0, false);
        PersistentStringInfo *created;
        if (storage) {
          info =
              PersistentStringInfo_ctor(storage, BSFixedString_QString(&filename), pStringsFileExtC);
          created = info;
        } else {
          info = 0;
          created = info;
        }
        PLInfoMap_at_8.SetAt(filename, created);
      }
      PersistentStringInfo_ResolveID(info, uiid, StringData);
      BSFixedString_dtor(&filename);
    }
  } else if (arFile.actualChunkSize) {
    char tmp[2048];
    if (arFile.actualChunkSize > sizeof(tmp)) {
      MemoryManager::AutoScrapBuffer buf(arFile.actualChunkSize, 8);
      char *text = static_cast<char *>(buf.pPtr);
      arFile.GetChunkData(text);
      StringData << text;
    } else {
      arFile.GetChunkData(tmp);
      StringData << tmp;
    }
  }
  context.Restore();
}
}   // namespace ns_BGSLocalizedString_LoadChunk

// @f4 0x1401b3370  shared/misc/BGSLocalizedString.cpp:2770
struct Integer {
    int value;
};

Integer* BGSLocalizedStringDL_ctor(Integer* integer)
{
    integer->value = 0;
    return integer;
}

// @f4 0x1401b3380  shared/misc/BGSLocalizedString.cpp:2778
namespace ns_BGSLocalizedStringDL_LoadChunk {
class BGSLocalizedStringDL;
extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct Stream;

bool TESFile_QDelocalized(Stream* stream);
void TESFile_GetChunkData_uint(Stream* stream, void* value, uint32_t size);

void BGSLocalizedStringDL_LoadChunk(BGSLocalizedStringDL* value, Stream* arFile)
{
    ContextSave context(0x61);
    if (TESFile_QDelocalized(arFile))
        TESFile_GetChunkData_uint(arFile, value, 4);
    context.Restore();
}
}   // namespace ns_BGSLocalizedStringDL_LoadChunk

// @f4 0x1401b3880  shared/misc/BGSLocalizedString.cpp:2991
namespace ns_BGSLocalizedStringIL_QString {
namespace detail {
    template <class CharT, bool CaseSensitive> class BSFixedString;
}
typedef detail::BSFixedString<char, true> BSFixedStringCS;
const char* BSFixedStringCS_QString(const BSFixedStringCS& text);

// src: strips the 13-character localization ID when the string starts with "<ID=".
const char* GetTextAfterLocalizationId(const BSFixedStringCS& text)
{
    const char* data = BSFixedStringCS_QString(text);
    bool hasID = false;
    if (data)
        hasID = strncmp(data, "<ID=", 4) == 0;
    if (hasID)
        data += 13;
    return data;
}
}   // namespace ns_BGSLocalizedStringIL_QString

// @f4 0x1401b38d0  shared/misc/BGSLocalizedString.cpp:3000
namespace ns_BGSLocalizedStringIL_QLength {
namespace detail {
    template <class CharT, bool CaseSensitive> class BSFixedString;
}
typedef detail::BSFixedString<char, true> BSFixedStringCS;
uint32_t BSFixedStringCS_QLength(const BSFixedStringCS& text);
const char* BSFixedStringCS_QString(const BSFixedStringCS& text);

// src: stored text length and the localized string's 13-character ID prefix.
uint32_t GetLocalizedTextLength(const BSFixedStringCS& text)
{
    uint32_t length = BSFixedStringCS_QLength(text);
    const char* data = BSFixedStringCS_QString(text);
    bool hasID = false;
    if (data)
        hasID = strncmp(data, "<ID=", 4) == 0;
    if (hasID)
        length -= 13;
    return length;
}
}   // namespace ns_BGSLocalizedStringIL_QLength

// @f4 0x1401b3ba0  shared/misc/BGSLocalizedString.cpp:2512
extern unsigned char bDelocalizedSave;

void BGSLocalizedStrings_InitSDM()
{
    bDelocalizedSave = 0;
}

// @f4 0x1401b3bb0  shared/misc/BGSLocalizedString.cpp:2521
namespace ns_BGSLocalizedStrings_KillSDM {
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager* self, void* apMem, bool abAlignmentRequired) throw();

static __forceinline void Free(void* p) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), p, false);
}

class BSFixedString {
    const char* data;
public:
    ~BSFixedString() throw();
};

template<class K> struct BSTScatterTableDefaultHashPolicy {};
template<class K, class V, class S> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template<class K, class V, class S, class H, class A, unsigned N> struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<K, V, S> Entry;
};
template<class Traits> class BSTScatterTableBase {
public:
    typedef typename Traits::Entry Entry;
    unsigned traits, capacity, freeCount, lastFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
protected:
    ~BSTScatterTableBase() throw();
};
template<class K, class V> struct HashTraits {
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<Entry>, 8> Type;
};
template<class K, class V> class BSTHashMap {
public:
    void* hashPolicy;
    class Table : public BSTScatterTableBase<typename HashTraits<K, V>::Type> {} table;
};

struct LocalizedStringFile {
    static void operator delete(void* p) throw() { Free(p); }
    BSTHashMap<unsigned, BSFixedStringCS> strings;
    BSFixedString fileName;
};
class StringFileTable;
extern void StringFileInfo_dtor(StringFileTable* self) throw();  // StringFileTable::~StringFileTable

template<class V> struct StringMap {
    typedef BSTScatterTableEntry<BSFixedString, V*, BSTScatterTableDefaultKVStorage> Entry;
    unsigned traits, capacity, freeCount, lastFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
};
static __forceinline void DeleteValue(LocalizedStringFile* p) throw() { delete p; }
static __forceinline void DeleteValue(StringFileTable* p) throw() {
    if (p) {
        StringFileInfo_dtor(p);
        Free(p);
    }
}
template<class V> static __forceinline void Clear(StringMap<V>& map) throw() {
    if (map.entries) {
        typename StringMap<V>::Entry* entry = map.entries;
        for (unsigned remaining = map.capacity; remaining--; ++entry) {
            if (entry->next) {
                DeleteValue(entry->value);
                entry->next = 0;
                entry->key.~BSFixedString();
            }
        }
    } else {
        map.capacity = 0;
    }
    map.freeCount = map.capacity;
    map.lastFree = map.capacity;
}

extern StringMap<LocalizedStringFile> PLInfoMap_at_8;
extern StringMap<StringFileTable> DLInfoMap_at_8;
extern StringMap<StringFileTable> ILInfoMap_at_8;

namespace BGSLocalizedStrings {
// src: PC_PDB_2019 0x1401b3bb0
void KillSDM() {
    Clear(PLInfoMap_at_8);
    Clear(DLInfoMap_at_8);
    Clear(ILInfoMap_at_8);
}
}
}   // namespace ns_BGSLocalizedStrings_KillSDM

// @f4 0x1401b3db0  shared/misc/BGSLocalizedString.cpp:2531
namespace ns_BGSLocalizedStrings_Precache {
class TESFile {
public:
    char fileState[0x70], filename[260];
};
class BSFixedString {
public:
    explicit BSFixedString(const char*) throw();
    ~BSFixedString() throw();
    const char* QString() const throw();
    const char* data;
};
extern __declspec(thread) unsigned etMemContextS;
class ScopedMemoryContext {
public:
    ScopedMemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = previous; }
private:
    unsigned previous;
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char*, unsigned*) throw();
extern void* MemoryManager_Allocate(MemoryManager*, unsigned __int64, unsigned, bool) throw();
static inline void* AllocateStringInfo() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 56, 0, false);
}
extern void BSCRC32_GenerateCRC_uint64(unsigned&, unsigned __int64, unsigned) throw();
static inline unsigned Hash(const BSFixedString& key) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(key.data), 0);
    return hash;
}
struct PersistentStringInfo;
struct StringFileInfo;
template<class T> struct Entry {
    const char* key;
    T* value;
    Entry* next;
};
extern bool BSTScatterTableKernel_SetAt_BSFixedString_PersistentStringInfo_NoOpPreviousValueFunctor(void*, void*, unsigned, const BSFixedString&, PersistentStringInfo* const&, NoOpPreviousValueFunctor&) throw();
extern bool BSTScatterTableKernel_SetAt_BSFixedString_StringFileInfo_NoOpPreviousValueFunctor(void*, void*, unsigned, const BSFixedString&, StringFileInfo* const&, NoOpPreviousValueFunctor&) throw();
extern void BSTScatterTableBase_Rehash_PersistentStringInfo(void*) throw();
extern void BSTScatterTableBase_Rehash_StringFileInfo(void*) throw();
template<class T> struct Table {
    unsigned flags, capacity, freeCount, lastFree;
    Entry<T>* sentinel;
    void* allocator;
    Entry<T>* entries;
    __forceinline Entry<T>* Find(const BSFixedString& key) const {
        unsigned hash = Hash(key);
        Entry<T>* found = 0;
        if (entries) {
            Entry<T>* entry = entries + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key.data) { found = entry; break; }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }
    __forceinline bool GetAt(const BSFixedString& key, T*& value) const {
        Entry<T>* entry = Find(key);
        bool valid = entry != 0;
        if (valid) value = entry->value;
        return valid;
    }
    __forceinline void SetAt(const BSFixedString& key, T* const& value);
};
template<> __forceinline void Table<PersistentStringInfo>::SetAt(const BSFixedString& key, PersistentStringInfo* const& value) {
    NoOpPreviousValueFunctor prev;
    unsigned hash = Hash(key);
    while (!BSTScatterTableKernel_SetAt_BSFixedString_PersistentStringInfo_NoOpPreviousValueFunctor(this, entries, hash, key, value, prev))
        BSTScatterTableBase_Rehash_PersistentStringInfo(this);
}
template<> __forceinline void Table<StringFileInfo>::SetAt(const BSFixedString& key, StringFileInfo* const& value) {
    NoOpPreviousValueFunctor prev;
    unsigned hash = Hash(key);
    while (!BSTScatterTableKernel_SetAt_BSFixedString_StringFileInfo_NoOpPreviousValueFunctor(this, entries, hash, key, value, prev))
        BSTScatterTableBase_Rehash_StringFileInfo(this);
}
extern Table<PersistentStringInfo> PLInfoMap_at_8;
extern Table<StringFileInfo> DLInfoMap_at_8, ILInfoMap_at_8;
extern void *pStringsFileExtC, *pDLStringsFileExtC, *pILStringsFileExtC;
extern bool bKeepDLStringBlocksLoaded_uValue_str, bKeepILStringBlocksLoaded_uValue_str;
extern PersistentStringInfo* PersistentStringInfo_ctor(void*, const char*, void*) throw();
extern StringFileInfo* StringFileInfo_ctor(void*, const char*, void*, bool) throw();

namespace BGSLocalizedStrings {
// src: PC_PDB_2019 0x1401b3db0
void Precache(const TESFile& arFile) {
    ScopedMemoryContext context(97);
    BSFixedString filename(arFile.filename);
    PersistentStringInfo* ppsi;
    if (!PLInfoMap_at_8.GetAt(filename, ppsi) || !ppsi) {
        void* mem = AllocateStringInfo();
        PLInfoMap_at_8.SetAt(filename, mem ? PersistentStringInfo_ctor(mem, filename.QString(), pStringsFileExtC) : 0);
    }
    StringFileInfo* psfi;
    if (!DLInfoMap_at_8.GetAt(filename, psfi) || !psfi) {
        void* mem = AllocateStringInfo();
        StringFileInfo* info;
        if (mem) {
            bool localized = bKeepDLStringBlocksLoaded_uValue_str;
            info = StringFileInfo_ctor(mem, filename.QString(), pDLStringsFileExtC, localized);
        } else {
            info = 0;
        }
        DLInfoMap_at_8.SetAt(filename, info);
    }
    if (!ILInfoMap_at_8.GetAt(filename, psfi) || !psfi) {
        void* mem = AllocateStringInfo();
        StringFileInfo* info;
        if (mem) {
            bool localized = bKeepILStringBlocksLoaded_uValue_str;
            info = StringFileInfo_ctor(mem, filename.QString(), pILStringsFileExtC, localized);
        } else {
            info = 0;
        }
        ILInfoMap_at_8.SetAt(filename, info);
    }
}
}
}   // namespace ns_BGSLocalizedStrings_Precache

// @f4 0x1401b4270  shared/misc/BGSLocalizedString.cpp:1291
namespace ns_ErrorScrapString {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern char ErrorStringC[];
unsigned int BSFixedStringCS_QLength(void*);
unsigned __int64 BSFixedStringCS_QString(void*);
void MemoryManager_AutoScrapBuffer_ctor_uint64(Object*, unsigned __int64, unsigned int);
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char*, size_t, const char*);

Object* ErrorScrapString(Object* apThis)
{
	unsigned int length = BSFixedStringCS_QLength(ErrorStringC);
	unsigned int v0 = (unsigned int)length + 1;
	unsigned __int64 string = BSFixedStringCS_QString(ErrorStringC);
	MemoryManager_AutoScrapBuffer_ctor_uint64(apThis, v0, 8);
	unsigned __int64 v1 = apThis->u0;
	apThis->u8 = 0;
	strcpy_s((char*)v1, v0, (const char*)string);
	return apThis;
}
}   // namespace ns_ErrorScrapString

// @f4 0x1401b42e0  shared/misc/BGSLocalizedString.cpp:1298
namespace ns_EmptyScrapString {
extern "C" void MemoryManager_AutoScrapBuffer_ctor_uint64(void* self, int a, int b);
extern "C" __declspec(dllimport) int __stdcall strcpy_s(char* dest, size_t size, const char* src);
extern "C" char str_empty;

struct Cls_1401b42e0 {
    char* str;
    uint64_t unk08;
};

extern "C" Cls_1401b42e0* EmptyScrapString(Cls_1401b42e0* self)
{
    MemoryManager_AutoScrapBuffer_ctor_uint64(self, 1, 8);
    self->unk08 = 0;
    strcpy_s(self->str, 1, &str_empty);
    return self;
}
}   // namespace ns_EmptyScrapString

// @f4 0x1401b45e0  shared/misc/BGSLocalizedString.cpp:1404
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);

extern const char* sLanguage_uValue_str;
extern const char* pStringsFileDirPathC;

// Writes "<root>/<name without extension>_<middle><last>" into the buffer, optionally under Data/.
void GetStringsFilePath(char* buffer, uint32_t size, const char* fileName, const char* last, const char* middle, bool underData)
{
    char baseName[0x104];
    if (!middle)
        middle = sLanguage_uValue_str;
    const char* dot = strrchr(fileName, '.');
    const char* name = fileName;
    if (dot)
    {
        size_t length = dot - fileName;
        strncpy_s(baseName, length + 1, fileName, length);
        baseName[length] = 0;
        name = baseName;
    }
    if (underData)
        BSsprintf_char_uint64(buffer, size, "Data/%s/%s_%s%s", pStringsFileDirPathC, name, middle, last);
    else
        BSsprintf_char_uint64(buffer, size, "%s/%s_%s%s", pStringsFileDirPathC, name, middle, last);
}

// @f4 0x1401b47c0  bscore/BSTScatterTable.h:342
bool BSTScatterTableKernel_GetAt_BGSLocalizedString(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}

// @f4 0x1401b4830  bscore/BSTScatterTable.h:342
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BGSLocalizedString_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BGSLocalizedString_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}

// @f4 0x1401b48a0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSLocalizedString_3 {
struct HashEntry
{
    uint32_t key;
    uint8_t unknown004[0x4];
    uint8_t unknown008[0x8];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint8_t unknown008[0x8];
    HashEntry* endEntry;
};

void BSFixedStringCS_operator_assign(void* context, void* value);

bool BSTScatterTableKernel_GetAt_BGSLocalizedString_3(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void* aValue)
{
    HashEntry* found = NULL;
    if (apTable != NULL)
    {
        uint32_t index = (table->capacity - 1) & auiHashValue;
        HashEntry* entry = &apTable[index];
        if (entry != NULL && entry->next != NULL)
        {
            uint32_t wanted = *aKey;
            HashEntry* current = entry;
            do
            {
                if (current->key == wanted)
                {
                    found = current;
                    break;
                }
                current = current->next;
            } while (current != NULL && current != table->endEntry);
        }
    }

    bool result = (found != NULL);
    if (result)
        BSFixedStringCS_operator_assign(aValue, &found->unknown008);
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSLocalizedString_3

// @f4 0x1401b4910  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint_BSFixedStringCS {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);


void BSFixedStringCS_dtor(BSFixedStringCS* value);

struct HashMapEntry_1401b4910 {
    uint64_t key;
    BSFixedStringCS value;
    HashMapEntry_1401b4910* next;
};

struct HashMap_1401b4910 {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint64_t unk10;
    HashMapEntry_1401b4910* sentinel;
    HashMapEntry_1401b4910* entries;
};

typedef void (*HashMapEntryVisitor)(HashMapEntry_1401b4910* entry, BSFixedStringCS* value);

void BSTScatterTableBase_KillTable_uint_BSFixedStringCS(HashMap_1401b4910* map, HashMapEntryVisitor aFunctor, bool abFreeMemory)
{
    HashMapEntry_1401b4910* entries = map->entries;
    if (entries) {
        uint32_t count = map->capacity;
        while (count != 0) {
            --count;
            if (entries->next) {
                aFunctor(entries, &entries->value);
                entries->next = 0;
                BSFixedStringCS_dtor(&entries->value);
            }
            ++entries;
        }
        if (abFreeMemory) {
            HashMapEntry_1401b4910* block = map->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(block, false);
            map->capacity = 0;
            map->entries = 0;
        }
    } else {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->freeOffset = map->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_BSFixedStringCS

// @f4 0x1401b49f0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_PersistentStringInfo {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BSFixedString_PersistentStringInfo(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_PersistentStringInfo

// @f4 0x1401b4ab0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_StringFileInfo {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BSFixedString_StringFileInfo(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_StringFileInfo

// @f4 0x1401b4b70  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_PersistentStringInfo_BSContainer {
struct RefSlot;
struct HouseRefEntry;
struct PersistentStringInfo;

void BSTScatterTableBase_dtor_uint_BSFixedStringCS(void*);
void MemoryManager_Deallocate(uint64_t*, void*, int);
void MemoryManager_UpdateInitState(uint64_t*, int*);
void BSFixedString_dtor(RefSlot*);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct HouseRefTable {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    HouseRefEntry* entries;
};

struct HouseRefEntry {
    void* slot;
    PersistentStringInfo* object;
    int64_t unk10;
};

struct PersistentStringInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t IDStringMap_pTerminator;
    uint64_t unk20;
    uint64_t IDStringMap_pTable;
    void* FilePath;
};

int BSTScatterTableBase_KillTable_PersistentStringInfo_BSContainer(HouseRefTable* self, void* aFunctor, bool abFreeMemory)
{
    HouseRefEntry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                PersistentStringInfo* object = entry->object;
                if (object != nullptr)
                {
                    BSFixedString_dtor((RefSlot*)&object->FilePath);
                    BSTScatterTableBase_dtor_uint_BSFixedStringCS(&object->unk08);
                    if (MemoryManager_Instance_uiinitFence != 2)
                    {
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
                }
                entry->unk10 = 0;
                BSFixedString_dtor((RefSlot*)&entry->slot);
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            HouseRefEntry* released = self->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_PersistentStringInfo_BSContainer

// @f4 0x1401b4c80  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_StringFileInfo_BSContainer {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

class BSFixedString
{
public:
    ~BSFixedString();

    void* data;
};

struct EntryData;
void StringFileInfo_dtor(EntryData* a_data);

inline void HeapFree(void* a_ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(a_ptr, false);
}

// A named slot; the slot is in use while unk10 is set.
struct Entry
{
    BSFixedString name;
    EntryData* data;
    uint64_t unk10;
};

struct EntryTable
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    Entry* entries;
};

void BSTScatterTableBase_KillTable_StringFileInfo_BSContainer(EntryTable* a_this, void* aFunctor, bool abFreeMemory)
{
    Entry* entry = a_this->entries;
    if (entry) {
        for (uint32_t remaining = a_this->count; remaining; ) {
            --remaining;
            if (entry->unk10) {
                EntryData* data = entry->data;
                if (data) {
                    StringFileInfo_dtor(data);
                    HeapFree(data);
                }
                entry->unk10 = 0;
                entry->name.~BSFixedString();
            }
            ++entry;
        }
        if (abFreeMemory) {
            HeapFree(a_this->entries);
            a_this->count = 0;
            a_this->entries = 0;
        }
    } else {
        a_this->count = 0;
    }
    a_this->unk08 = a_this->count;
    a_this->unk0C = a_this->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_StringFileInfo_BSContainer

// @f4 0x1401b4d80  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSLocalizedString {
extern "C" {
void BSFixedStringCS_ctor_2(BSFixedStringCS* dst, const BSFixedStringCS* src);
void BSFixedStringCS_operator_assign(BSFixedStringCS* dst, const BSFixedStringCS* src);
}

struct ScatterEntry_1401b4d80;
extern "C" void BSTScatterTableKernel_ConstructEntry_uint_BSFixedStringCS(ScatterEntry_1401b4d80* dst, ScatterEntry_1401b4d80* next, const uint32_t* key, const BSFixedStringCS* value);

struct ScatterEntry_1401b4d80 {
    uint32_t key;
    BSFixedStringCS value;
    ScatterEntry_1401b4d80* next;
    __forceinline ScatterEntry_1401b4d80(ScatterEntry_1401b4d80* nextEntry, const uint32_t& newKey, const BSFixedStringCS& newValue) {
        key = newKey;
        BSFixedStringCS_ctor_2(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable_1401b4d80;
extern ScatterEntry_1401b4d80* BSTScatterTableKernel_GetNewEntry_uint_BSFixedStringCS(ScatterTable_1401b4d80* table, ScatterEntry_1401b4d80* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1401b4d80 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1401b4d80* sentinel;
    bool SetAt(ScatterEntry_1401b4d80* entries, uint32_t hash, const uint32_t* key, const BSFixedStringCS* value);
};

// src: PC_PDB_2019 0x1401b4d80
bool ScatterTable_1401b4d80::SetAt(ScatterEntry_1401b4d80* entries, uint32_t auiHashValue, const uint32_t* aKey, const BSFixedStringCS* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry_1401b4d80* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1401b4d80(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1401b4d80* cur = entry;
            do {
                if (cur->key == *aKey) {
                    BSFixedStringCS_operator_assign(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1401b4d80* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_BSFixedStringCS(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_1401b4d80* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_uint_BSFixedStringCS(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1401b4d80), entry, sizeof(ScatterEntry_1401b4d80));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_uint_BSFixedStringCS(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSLocalizedString

// @f4 0x1401b4ef0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_PersistentStringInfo_NoOpPreviousValueFunctor {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1401b4ef0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1401b4ef0* m_next;     // 10

	ScatterEntry_1401b4ef0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1401b4ef0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_PersistentStringInfo(ScatterEntry_1401b4ef0* a_entry, ScatterEntry_1401b4ef0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1401b4ef0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1401b4ef0* m_eolPtr;   // 10

	ScatterEntry_1401b4ef0* BSTScatterTableKernel_GetNewEntry_PersistentStringInfo(ScatterEntry_1401b4ef0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1401b4ef0* Find(ScatterEntry_1401b4ef0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1401b4ef0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSFixedString_PersistentStringInfo_NoOpPreviousValueFunctor(ScatterEntry_1401b4ef0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1401b4ef0::BSTScatterTableKernel_SetAt_BSFixedString_PersistentStringInfo_NoOpPreviousValueFunctor(ScatterEntry_1401b4ef0* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1401b4ef0* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1401b4ef0(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1401b4ef0* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry_1401b4ef0* freeEntry = BSTScatterTableKernel_GetNewEntry_PersistentStringInfo(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1401b4ef0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_PersistentStringInfo(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1401b4ef0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1401b4ef0), entry, sizeof(ScatterEntry_1401b4ef0));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_PersistentStringInfo(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_PersistentStringInfo_NoOpPreviousValueFunctor

// @f4 0x1401b5060  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_StringFileInfo_NoOpPreviousValueFunctor {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_StringFileInfo(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_StringFileInfo(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSFixedString_StringFileInfo_NoOpPreviousValueFunctor(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSFixedString_StringFileInfo_NoOpPreviousValueFunctor(ScatterEntry* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_StringFileInfo(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_StringFileInfo(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_StringFileInfo(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_StringFileInfo_NoOpPreviousValueFunctor

// @f4 0x1401b51d0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSFixedStringCS_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSLocalizedString(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_BSFixedStringCS(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BSFixedStringCS_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSLocalizedString(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_uint_BSFixedStringCS(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSFixedStringCS_BSTScatterTableKernel

// @f4 0x1401b5260  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_PersistentStringInfo_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_PersistentStringInfo(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedString_PersistentStringInfo_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_PersistentStringInfo_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_PersistentStringInfo_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_PersistentStringInfo(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_PersistentStringInfo_BSTScatterTableKernel

// @f4 0x1401b52f0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_StringFileInfo_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_StringFileInfo(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedString_StringFileInfo_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_StringFileInfo_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_StringFileInfo_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_StringFileInfo(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_StringFileInfo_BSTScatterTableKernel

// @f4 0x1401b5570  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BSFixedStringCS_ctor {
// The head of a record: a 32-bit value followed by an embedded container
// starting at offset 8.
struct RecordHead
{
    int value;
    int unk04;
};

void BSFixedStringCS_ctor_2(void* container, void* other);

// src: reasoned name (stores the incoming value, initialises the embedded
// container and returns the record).
RecordHead* BSTScatterTableDefaultKVStorage_unsigned_int_BSFixedStringCS_ctor(RecordHead* self, const int* aKey, void* aValue)
{
    self->value = *aKey;
    BSFixedStringCS_ctor_2((unsigned char*)self + 8, aValue);
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BSFixedStringCS_ctor

// @f4 0x1401b55a0  bscore/BSTScatterTable.h:1611
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_BSFixedString_PersistentStringInfo_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_2(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}

// @f4 0x1401b55d0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_StringFileInfo_ctor {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_BSFixedString_StringFileInfo_ctor(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_StringFileInfo_ctor

// @f4 0x1401b5600  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_uint_BSFixedStringCS {
struct Arg2;
struct Object;

struct Arg2
{
	unsigned int u0;
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
	unsigned __int64 u10;
};

void BSFixedStringCS_ctor_2(void*, unsigned __int64);

Object* BSTScatterTableEntry_ctor_uint_BSFixedStringCS(Object* apThis, unsigned __int64 apNext, Arg2* aKey, unsigned __int64 aValue)
{
	apThis->u0 = aKey->u0;
	BSFixedStringCS_ctor_2(&apThis->k8, aValue);
	apThis->u10 = apNext;
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_ctor_uint_BSFixedStringCS

// @f4 0x1401b5640  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_PersistentStringInfo {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_PersistentStringInfo(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_PersistentStringInfo(uint64_t apNext, const void* aKey, const uint64_t& aValue) {
    BSFixedString_ctor_2(&name, aKey);
    val = aValue;
    unk10 = apNext;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_PersistentStringInfo

// @f4 0x1401b5680  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_StringFileInfo {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_StringFileInfo(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_StringFileInfo(uint64_t apNext, const void* aKey, const uint64_t& aValue) {
    BSFixedString_ctor_2(&name, aKey);
    val = aValue;
    unk10 = apNext;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_StringFileInfo

// @f4 0x1401b5cf0  shared/misc/BGSLocalizedString.h:207
namespace ns_BGSLocalizedStrings_ScrapStringBuffer_ctor {
void MemoryManager_AutoScrapBuffer_ctor(void*);

void* BGSLocalizedStrings_ScrapStringBuffer_ctor(void* apArg1)
{
    MemoryManager_AutoScrapBuffer_ctor(apArg1);
    *reinterpret_cast<uintptr_t*>(reinterpret_cast<uint8_t*>(apArg1) + 8) = 0;
    return apArg1;
}
}   // namespace ns_BGSLocalizedStrings_ScrapStringBuffer_ctor

// @f4 0x1401b5d10  shared/misc/BGSLocalizedString.h:214
namespace ns_BGSLocalizedStrings_ScrapStringBuffer_ctor_uint64 {
struct ScrapStringBuffer;

struct ScrapStringBuffer
{
	char pad00[0x8];
	unsigned __int64 Offset;
};

void MemoryManager_AutoScrapBuffer_ctor_uint64(ScrapStringBuffer*, unsigned __int64, unsigned int);

ScrapStringBuffer* BGSLocalizedStrings_ScrapStringBuffer_ctor_uint64(ScrapStringBuffer* apThis, unsigned __int64 aByteSize)
{
	MemoryManager_AutoScrapBuffer_ctor_uint64(apThis, aByteSize, 8);
	apThis->Offset = 0;
	return apThis;
}
}   // namespace ns_BGSLocalizedStrings_ScrapStringBuffer_ctor_uint64

// @f4 0x1401b5d40  shared/misc/BGSLocalizedString.h:222
namespace ns_BGSLocalizedStrings_ScrapStringBuffer_ctor_char {
// The object holds a heap string buffer and a second word used as a length cache.
struct StringBuffer {
    char* data;
    uint64_t cachedLength;
};

// Reserves storage for a copy of the source text and installs it in the buffer.
// src: reasoned name (string assignment helper with a sentinel empty representation)
void MemoryManager_AutoScrapBuffer_ctor_uint64(StringBuffer* self, size_t size, size_t elementSize);

StringBuffer* AssignStringBuffer(StringBuffer* self, size_t aByteSize, const char* apText)
{
    MemoryManager_AutoScrapBuffer_ctor_uint64(self, aByteSize, 8);
    self->cachedLength = 0;
    strcpy_s(self->data, aByteSize, apText);
    return self;
}
}   // namespace ns_BGSLocalizedStrings_ScrapStringBuffer_ctor_char

// @f4 0x1401b6270  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint_BSFixedStringCS {
struct PoolEntry2;
struct PoolTable2;

void BSTScatterTableKernel_NoOpFunctor_uint_BSFixedStringCS(void*, void*);
void BSFixedStringCS_dtor(void*);
void MemoryManager_Deallocate(uint64_t*, void*, int);
void MemoryManager_UpdateInitState(uint64_t*, int*);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct PoolTable2
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PoolEntry2* entries;
};

struct PoolEntry2
{
    uint64_t unk00;
    uint64_t unk08;
    int64_t unk10;
};

void BSTScatterTableBase_dtor_uint_BSFixedStringCS(void* tablePtr)
{
    PoolTable2* table = (PoolTable2*)tablePtr;
    PoolEntry2* entry = table->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = table->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->unk10 != 0)
                {
                    BSTScatterTableKernel_NoOpFunctor_uint_BSFixedStringCS(entry, &entry->unk08);
                    entry->unk10 = 0;
                    BSFixedStringCS_dtor(&entry->unk08);
                }
                ++entry;
            } while (remaining != 0);
        }
        PoolEntry2* released = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, released, 0);
        table->count = 0;
        table->unk08 = 0;
        table->entries = nullptr;
        table->unk0c = 0;
    }
    else
    {
        table->count = 0;
        table->unk08 = 0;
        table->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_uint_BSFixedStringCS

// @f4 0x1401b6350  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_PersistentStringInfo {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_PersistentStringInfo(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_PersistentStringInfo(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_PersistentStringInfo(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_PersistentStringInfo

// @f4 0x1401b6420  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_StringFileInfo {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_StringFileInfo(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_StringFileInfo(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_StringFileInfo(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_StringFileInfo

// @f4 0x1401b65c0
namespace ns_PersistentStringInfo_dtor {
// src: reasoned name
struct First {
    char unknown000[1];
};


// An object with members at +0x8 and +0x30.  src: reasoned name
struct PersistentStringInfo {
    char unknown000[0x8];
    First first;
    char unknown009[0x27];
    BSFixedString FilePath;

    void PersistentStringInfo_dtor();
};

void BSFixedString_dtor(BSFixedString* second);
void BSTScatterTableBase_dtor_uint_BSFixedStringCS(First* first);

// Tears the members down, last first.
void PersistentStringInfo::PersistentStringInfo_dtor()
{
    BSFixedString_dtor(&FilePath);
    BSTScatterTableBase_dtor_uint_BSFixedStringCS(&first);
}
}   // namespace ns_PersistentStringInfo_dtor

// @f4 0x1401b65e0  shared/misc/BGSLocalizedString.cpp:1542
namespace ns_StringFileInfo_dtor {
extern uint8_t MemoryManager_Instance_cbuffer[];   // the block allocator
extern int32_t MemoryManager_Instance_uiinitFence;     // its init state, 2 once ready

void MemoryManager_UpdateInitState(void* allocator, int32_t* state);
void MemoryManager_Deallocate(void* allocator, void* block, int flags);
void BSFixedString_dtor(void* str); // releases a fixed string

// src: reasoned (a shared resource: the reference count lives in the upper 20 bits of the flags)
class Stream
{
public:
    virtual void DeleteThis(uint32_t free); // slot 0 (a deleting destructor)
    virtual void DoOpen();
    virtual void OnDetach();            // slot 2

    uint32_t      uiTotalSize;
    volatile long flags; // 0x0C
};

// Frees a block back to the shared allocator.
inline void FreeBlock(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, 0);
}

// src: reasoned
struct StringFileInfo
{
    void StringFileInfo_dtor();

    void*                     pEntryArray;  // 0x00
    uint64_t                  unk08;
    void*                     pStringBlock;  // 0x10
    uint64_t                  unk18;
    Stream* spStream; // 0x20
    uint64_t                  StreamLock;
    uint8_t                   name[8];  // 0x30
};

// Detaches the resource, frees both blocks and the name, then drops the resource reference.
void StringFileInfo::StringFileInfo_dtor()
{
    Stream* detached = spStream;
    if (detached)
    {
        long old;
        do
        {
            old = detached->flags;
        } while (_InterlockedCompareExchange(&detached->flags, old & ~0xE, old) != old);
        detached->OnDetach();
    }
    FreeBlock(pEntryArray);
    FreeBlock(pStringBlock);
    BSFixedString_dtor(name);
    Stream* r = spStream;
    if (r)
    {
        long current = r->flags;
        long expected;
        long count;
        do
        {
            expected = current;
            count = expected - 0x1000;
            current = _InterlockedCompareExchange(&r->flags, count, expected);
        } while (current != expected);
        if ((count & 0xFFFFF000) == 0)
        {
            r->DeleteThis(1);
        }
    }
}
}   // namespace ns_StringFileInfo_dtor

// @f4 0x1401b66d0  bssystem/BSTSmartPointer.h:175
struct RefCounted
{
    virtual void unknown000(int value);
    uint8_t unknown008[4];
    long refCount;
};

struct Holder
{
    RefCounted* refCounted;
};

Holder* BSTSmartPointer_operator_assign_BGSLocalizedString(Holder* holder, RefCounted* refCounted)
{
    RefCounted* previous = holder->refCounted;
    if (refCounted != previous)
    {
        if (refCounted != NULL)
        {
            long value = refCounted->refCount;
            long comparand;
            long newRef;
            long result;
            do
            {
                comparand = value;
                newRef = comparand + 0x1000;
                result = _InterlockedCompareExchange(&refCounted->refCount, newRef, comparand);
                value = result;
            } while (result != comparand);
        }
        holder->refCounted = refCounted;
        if (previous != NULL)
        {
            long value = previous->refCount;
            long comparand;
            long newRef;
            long result;
            do
            {
                comparand = value;
                newRef = comparand - 0x1000;
                result = _InterlockedCompareExchange(&previous->refCount, newRef, comparand);
                value = result;
            } while (result != comparand);
            if ((newRef & 0xfffff000) == 0)
                previous->unknown000(1);
        }
    }
    return holder;
}

// @f4 0x1401b67a0  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_PersistentStringInfo {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTScatterTableBase_dtor_uint_BSFixedStringCS(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" uint32_t BSContainer_HashMapDeleter_operator_call_PersistentStringInfo(void* a, void* b, uint8_t* apItem)
{
    if (apItem != nullptr) {
        BSFixedString_dtor(apItem + 0x30);
        BSTScatterTableBase_dtor_uint_BSFixedStringCS(apItem + 8);
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apItem, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_PersistentStringInfo

// @f4 0x1401b6800  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_BSFixedString_StringFileInfo_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void StringFileInfo_dtor(void*, void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_HashMapDeleter_BSFixedString_StringFileInfo_operator_call(void* apArg1, void* apArg2, void* apItem)
{
    if (apItem != 0)
    {
        StringFileInfo_dtor(apItem, apArg2, apItem);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apItem, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_BSFixedString_StringFileInfo_operator_call

// @f4 0x1401b6850
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSLocalizedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSLocalizedString(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedStringCS_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSLocalizedString

// @f4 0x1401b68c0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PersistentStringInfo {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_PersistentStringInfo(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PersistentStringInfo

// @f4 0x1401b6920
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_StringFileInfo {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_StringFileInfo(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_StringFileInfo

// @f4 0x1401b6980
namespace ns_PersistentStringInfo_scalar_deleting_dtor {
// The object being destroyed.
struct PersistentStringInfo
{
    unsigned char pad[0x30];
    unsigned char name[8];    // 0x30
};

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
extern "C" void BSFixedString_dtor(void* string);
extern "C" void BSTScatterTableBase_dtor_uint_BSFixedStringCS(void* field);

// Destroys the members and, when deleting is set, frees the object.
extern "C" void* PersistentStringInfo_scalar_deleting_dtor(PersistentStringInfo* self, uint32_t deleting)
{
    BSFixedString_dtor((char*)self + 0x30);
    BSTScatterTableBase_dtor_uint_BSFixedStringCS((char*)self + 8);

    if ((deleting & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(self, false);
    }
    return self;
}
}   // namespace ns_PersistentStringInfo_scalar_deleting_dtor

// @f4 0x1401b69f0
namespace ns_StringFileInfo_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void StringFileInfo_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* StringFileInfo_scalar_deleting_dtor(void* object, uint32_t flags)
{
    StringFileInfo_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_StringFileInfo_scalar_deleting_dtor

// @f4 0x1401b6a50  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSLocalizedString {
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

// BSTScatterTableEntry<uint, BSFixedStringCS>: one slot of the hash table.
struct UintBSFixedStringCSEntry {
    uint32_t key;
    void* value;
    UintBSFixedStringCSEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BSFixedStringCS>>
struct UintBSFixedStringCSEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BGSLocalizedString(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBSFixedStringCSEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSLocalizedString(uint32_t auiCount)
{
    return GetMemoryManager().Allocate(auiCount * sizeof(UintBSFixedStringCSEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSLocalizedString

// @f4 0x1401b6aa0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_PersistentStringInfo {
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

// BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::PersistentStringInfo*>: one slot of the hash table.
struct BSFixedStringAnonymous_namespace_PersistentStringInfoEntry {
    void* key;
    void* value;
    BSFixedStringAnonymous_namespace_PersistentStringInfoEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::PersistentStringInfo*>>
struct BSFixedStringAnonymous_namespace_PersistentStringInfoEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_PersistentStringInfo(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringAnonymous_namespace_PersistentStringInfoEntryAllocator::BSTScatterTableHeapAllocator_Allocate_PersistentStringInfo(uint32_t auiCount)
{
    return GetMemoryManager().Allocate(auiCount * sizeof(BSFixedStringAnonymous_namespace_PersistentStringInfoEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_PersistentStringInfo

// @f4 0x1401b6af0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_StringFileInfo {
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

// BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::StringFileInfo*>: one slot of the hash table.
struct BSFixedStringAnonymous_namespace_StringFileInfoEntry {
    void* key;
    void* value;
    BSFixedStringAnonymous_namespace_StringFileInfoEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::StringFileInfo*>>
struct BSFixedStringAnonymous_namespace_StringFileInfoEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_StringFileInfo(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringAnonymous_namespace_StringFileInfoEntryAllocator::BSTScatterTableHeapAllocator_Allocate_StringFileInfo(uint32_t auiCount)
{
    return GetMemoryManager().Allocate(auiCount * sizeof(BSFixedStringAnonymous_namespace_StringFileInfoEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_StringFileInfo

// @f4 0x1401b6b50  bscore/BSTScatterTable.h:209
extern "C" void BSFixedStringCS_ctor_2(void* self, void* src);

extern "C" void BSTScatterTableKernel_ConstructEntry_uint_BSFixedStringCS(void* self, void* apNext, uint32_t* aKey, void* aValue)
{
    if (self == nullptr) {
        return;
    }
    uint32_t value = *aKey;
    *(uint32_t*)self = value;
    BSFixedStringCS_ctor_2(reinterpret_cast<uint8_t*>(self) + 8, aValue);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10) = apNext;
}

// @f4 0x1401b6b90  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_PersistentStringInfo {
struct BSFixedString
{
    const char* pData;

    BSFixedString* BSFixedString_ctor_2(const BSFixedString& source);
};

struct Entry
{
    BSFixedString key;
    void* value;
    Entry* next;
};

void BSTScatterTableKernel_ConstructEntry_PersistentStringInfo(Entry* apEntry, Entry* apNext, const BSFixedString& aKey, void* const& aValue)
{
    if (apEntry)
    {
        apEntry->key.BSFixedString_ctor_2(aKey);
        apEntry->value = aValue;
        apEntry->next = apNext;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_PersistentStringInfo

// @f4 0x1401b6be0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_StringFileInfo {
void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_StringFileInfo(ChainTarget* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == 0)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unk08 = *aValue;
    apEntry->unk10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_StringFileInfo

// @f4 0x1401b6c30  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_BSFixedStringCS {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_uint_BSFixedStringCS(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_BSFixedStringCS

// @f4 0x1401b6c70  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_PersistentStringInfo {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_PersistentStringInfo(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_PersistentStringInfo

// @f4 0x1401b6cb0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_StringFileInfo {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_StringFileInfo(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_StringFileInfo

// @f4 0x1401b6d30  shared/misc/BGSLocalizedString.cpp:1346
namespace ns_ExtractID {
extern "C" __declspec(dllimport) int __stdcall strncmp(const char* str1, const char* str2, size_t count);
extern "C" __declspec(dllimport) unsigned long long __stdcall _strtoui64(const char* nptr, char** endptr, int base);

unsigned int ExtractID(const char* apString)
{
    unsigned int result = (unsigned int)-1;
    bool same = false;
    if (apString != nullptr)
    {
        same = strncmp(apString, "<ID=", 4) == 0;
    }
    if (same)
    {
        char* pstop = nullptr;
        unsigned long long value = _strtoui64(apString + 4, &pstop, 16);
        if (*pstop != '>')
        {
            result = (unsigned int)-1;
        }
        else
        {
            result = (unsigned int)value;
        }
    }
    return result;
}
}   // namespace ns_ExtractID

// @f4 0x1401b6de0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSLocalizedString_4 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSLocalizedString_4(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSLocalizedString_4(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSLocalizedString_4

// @f4 0x1401b6e40  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSLocalizedString_5 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSLocalizedString_5(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSLocalizedString_5(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSLocalizedString_5

// @f4 0x1401b6ea0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSLocalizedString_6 {

struct Entry
{
    BSFixedString key;
    void* value;
    Entry* next;
};

struct EntryTable
{
    uint32_t count;
    uint32_t capacity;
    Entry* entries;
    Entry* end;

    Entry* BSTScatterTableKernel_GetAt_BGSLocalizedString_6(Entry* buckets, uint32_t hash, const BSFixedString& key) const;
};

Entry* EntryTable::BSTScatterTableKernel_GetAt_BGSLocalizedString_6(Entry* apTable, uint32_t aHashValue, const BSFixedString& aKey) const
{
    Entry* found = 0;
    if (apTable)
    {
        Entry* entry = apTable + (size_t(capacity - 1) & size_t(aHashValue));
        if (entry && entry->next)
        {
            do
            {
                if (entry->key.pData == aKey.pData)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != end);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSLocalizedString_6

// @f4 0x1401b6f00  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uint_BSFixedStringCS {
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
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSFixedStringCS_operator_assign(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_uint_BSFixedStringCS(HashTable* table, const uint32_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSFixedStringCS_operator_assign(aValue, &found->value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_BSFixedStringCS

// @f4 0x1401b6fa0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_PersistentStringInfo {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_PersistentStringInfo(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_PersistentStringInfo

// @f4 0x1401b7040  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_StringFileInfo {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_StringFileInfo(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_StringFileInfo

// @f4 0x1401b70e0  shared/misc/BGSLocalizedString.cpp:1723
struct SortedEntry {
    uint32_t key;
    uint32_t value;
};

struct SortedArray {
    uint32_t StringFileInfo_GetIndexForID(uint32_t key);

    SortedEntry* data;
    uint32_t size;
};

// Binary search; index of key or -1.
uint32_t SortedArray::StringFileInfo_GetIndexForID(uint32_t key) {
    uint32_t found = 0xffffffff;
    if (size) {
        uint32_t low = 0;
        uint32_t high = size;
        do {
            uint32_t mid = (high + low) >> 1;
            uint32_t current = data[mid].key;
            if (key < current) {
                high = mid;
            } else if (key > current) {
                low = mid + 1;
            } else {
                found = mid;
            }
        } while (low < high && found == 0xffffffff);
    }
    return found;
}

// @f4 0x1401b7140  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BSFixedStringCS {
// BSTScatterTableEntry<uint, BSFixedStringCS>: one slot of the hash table.
struct UintBSFixedStringCSEntry {
    uint32_t key;
    void* value;
    UintBSFixedStringCSEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSFixedStringCS: the counts of a hash table.
struct UintBSFixedStringCSEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSFixedStringCSEntry* BSTScatterTableKernel_GetNewEntry_uint_BSFixedStringCS(UintBSFixedStringCSEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSFixedStringCSEntry* UintBSFixedStringCSEntryKernel::BSTScatterTableKernel_GetNewEntry_uint_BSFixedStringCS(UintBSFixedStringCSEntry* apTable)
{
    UintBSFixedStringCSEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BSFixedStringCS

// @f4 0x1401b71a0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_PersistentStringInfo {
// BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::PersistentStringInfo*>: one slot of the hash table.
struct BSFixedStringAnonymous_namespace_PersistentStringInfoEntry {
    void* key;
    void* value;
    BSFixedStringAnonymous_namespace_PersistentStringInfoEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values `anonymous_namespace'::PersistentStringInfo*: the counts of a hash table.
struct BSFixedStringAnonymous_namespace_PersistentStringInfoEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringAnonymous_namespace_PersistentStringInfoEntry* BSTScatterTableKernel_GetNewEntry_PersistentStringInfo(BSFixedStringAnonymous_namespace_PersistentStringInfoEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringAnonymous_namespace_PersistentStringInfoEntry* BSFixedStringAnonymous_namespace_PersistentStringInfoEntryKernel::BSTScatterTableKernel_GetNewEntry_PersistentStringInfo(BSFixedStringAnonymous_namespace_PersistentStringInfoEntry* apTable)
{
    BSFixedStringAnonymous_namespace_PersistentStringInfoEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_PersistentStringInfo

// @f4 0x1401b7200  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_StringFileInfo {
// BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::StringFileInfo*>: one slot of the hash table.
struct BSFixedStringAnonymous_namespace_StringFileInfoEntry {
    void* key;
    void* value;
    BSFixedStringAnonymous_namespace_StringFileInfoEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values `anonymous_namespace'::StringFileInfo*: the counts of a hash table.
struct BSFixedStringAnonymous_namespace_StringFileInfoEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringAnonymous_namespace_StringFileInfoEntry* BSTScatterTableKernel_GetNewEntry_StringFileInfo(BSFixedStringAnonymous_namespace_StringFileInfoEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringAnonymous_namespace_StringFileInfoEntry* BSFixedStringAnonymous_namespace_StringFileInfoEntryKernel::BSTScatterTableKernel_GetNewEntry_StringFileInfo(BSFixedStringAnonymous_namespace_StringFileInfoEntry* apTable)
{
    BSFixedStringAnonymous_namespace_StringFileInfoEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_StringFileInfo

// @f4 0x1401b73b0  shared/misc/BGSLocalizedString.cpp:1310
// src: localization IDs begin with the four characters "<ID=".
bool HasLocalizationIdPrefix(const char* text)
{
    if (text)
        return strncmp(text, "<ID=", 4) == 0;
    return false;
}

// @f4 0x1401b73e0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BSFixedStringCS {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint_BSFixedStringCS()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BSFixedStringCS

// @f4 0x1401b73f0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_PersistentStringInfo()
{
}

// @f4 0x1401b7400  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_StringFileInfo {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_StringFileInfo()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_StringFileInfo

// @f4 0x1401b7410  shared/misc/BGSLocalizedString.cpp:1304
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Writes a form ID tag in front of a text.  src: STRING "<ID="
int PrintTaggedString(char* buffer, unsigned int bufferSize, unsigned int formID, const char* text)
{
    return FormatTextBuffer(buffer, bufferSize, "%s%08X%c%s", "<ID=", formID, '>', text);
}

// @f4 0x1401b7540  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_uint_BSFixedStringCS {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BGSLocalizedString_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_uint_BSFixedStringCS(unsigned char* table)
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
                BSTScatterTableKernel_SetAt_BGSLocalizedString_2(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_BSFixedStringCS
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1401b7650  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_PersistentStringInfo {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSFixedString_PersistentStringInfo_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_PersistentStringInfo(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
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
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSFixedString_PersistentStringInfo_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_PersistentStringInfo
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1401b7760  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_StringFileInfo {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSFixedString_StringFileInfo_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_StringFileInfo(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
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
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSFixedString_StringFileInfo_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_StringFileInfo
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1401b7880  bscore/BSTScatterTable.h:1030
namespace ns_BSTScatterTableBase_ReserveImpl_BSFixedStringCS {
struct Slot {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t link;
};

struct SlotTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Slot* slots;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Allocates the slot array of an empty table, sized to a power of two of at least the requested count.
void BSTScatterTableBase_ReserveImpl_BSFixedStringCS(SlotTable* table, uint32_t auiSize)
{
    if (auiSize == 0)
        return;
    if (table->slots != 0 || table->capacity != 0)
        return;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < auiSize) {
        if (steps-- == 0)
            break;
        size += size;
    }
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Slot* slots = static_cast<Slot*>(MemoryManager_Instance_cbuffer.Allocate(size * sizeof(Slot), 0, false));
    table->slots = slots;
    if (!slots)
        return;
    table->capacity = size;
    table->field_08 = size;
    table->field_0c = size;
    for (; size != 0; --size) {
        slots->link = 0;
        ++slots;
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_BSFixedStringCS

// @f4 0x1401b7940  shared/misc/BGSLocalizedString.cpp:1834
namespace ns_PersistentStringInfo_ResolveID {
extern unsigned char atexit_BSFixedStringCS_QEmptyString_empty[];
extern unsigned char str_empty[];
extern unsigned char BSFixedStringCS_QEmptyString_empty[];
extern unsigned char BSFixedStringCS_QEmptyString_local_static_guard[];
extern unsigned char ErrorStringC[];
__declspec(noalias) unsigned char BSTScatterTableBase_GetAtImpl_uint_BSFixedStringCS(__int64, void* __restrict);
void BSFixedStringCS_ctor_char(__int64, __int64);
void BSFixedStringCS_operator_assign(__int64, __int64);
void atexit_atonexit(__int64);

void PersistentStringInfo_ResolveID(__int64 self, unsigned int auiID, __int64 arString)
{
    __int64 v1002;
    unsigned int v1003;
    unsigned int v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1020;
    __int64 v1034;
    __int64 v1035;
    __int64 v1037;
    __int64 v1038;
    unsigned char bSFixedStringCS;
    __int64 v1052;
    __int64 v1053;
    unsigned char t2;
    v1002 = (__int64)((__int64)(arString));
    if ((unsigned int)(auiID) == (unsigned int)0) {
        v1003 = (unsigned int)((int)(*(int*)BSFixedStringCS_QEmptyString_local_static_guard));
        t2 = (unsigned char)((unsigned char)(v1003) & (unsigned char)1);
        if (t2 == (unsigned char)0) {
            v1004 = (unsigned int)(v1003 | (unsigned int)1);
            v1005 = (__int64)((__int64)str_empty);
            v1006 = (__int64)((__int64)BSFixedStringCS_QEmptyString_empty);
            *(int*)BSFixedStringCS_QEmptyString_local_static_guard = (int)(v1004);
            BSFixedStringCS_ctor_char((__int64)(v1006), (__int64)(v1005));
            v1020 = (__int64)((__int64)atexit_BSFixedStringCS_QEmptyString_empty);
            atexit_atonexit((__int64)(v1020));
        }
        v1034 = (__int64)((__int64)BSFixedStringCS_QEmptyString_empty);
        v1035 = (__int64)(v1002);
        BSFixedStringCS_operator_assign((__int64)(v1035), (__int64)(v1034));
        return;
    }
    v1037 = (__int64)((__int64)&auiID);
    v1038 = (__int64)((__int64)(self) + (__int64)8);
    bSFixedStringCS = (unsigned char)BSTScatterTableBase_GetAtImpl_uint_BSFixedStringCS((__int64)(v1038), (void*)((__int64)(v1037)));
    if (bSFixedStringCS == (unsigned char)0) {
        v1052 = (__int64)((__int64)ErrorStringC);
        v1053 = (__int64)(v1002);
        BSFixedStringCS_operator_assign((__int64)(v1053), (__int64)(v1052));
        return;
    }
    return;
}
}   // namespace ns_PersistentStringInfo_ResolveID

// @f4 0x1401b81a0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSLocalizedString_2 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint_BSFixedStringCS(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSLocalizedString_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_BSFixedStringCS(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSLocalizedString_2

// @f4 0x1401b82f0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_PersistentStringInfo_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_PersistentStringInfo(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSFixedString_PersistentStringInfo_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PersistentStringInfo(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_PersistentStringInfo_BSTScatterTableHeapAllocator

// @f4 0x1401b8440  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_StringFileInfo_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_StringFileInfo(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSFixedString_StringFileInfo_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_StringFileInfo(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_StringFileInfo_BSTScatterTableHeapAllocator

// @f4 0x1401b8590  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSFixedStringCS_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSLocalizedString(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_uint_BSFixedStringCS(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BSFixedStringCS_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSLocalizedString(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_uint_BSFixedStringCS(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSFixedStringCS_BSTScatterTableHeapAllocator

// @f4 0x1401b8620  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_PersistentStringInfo_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_PersistentStringInfo_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_PersistentStringInfo(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_PersistentStringInfo_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_PersistentStringInfo_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_PersistentStringInfo(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_PersistentStringInfo_BSTScatterTableHeapAllocator

// @f4 0x1401b86b0  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_StringFileInfo_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_StringFileInfo(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_StringFileInfo_BSTScatterTableHeapAllocator(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_StringFileInfo_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_StringFileInfo(map);
}

// @f4 0x1429af2a0  shared/misc/BGSLocalizedString.cpp:58
namespace ns_init_DLInfoMap {
extern uint8_t atexit_DLInfoMap;
void* atexit_atonexit(void*);

void* init_DLInfoMap(void) {
    return atexit_atonexit(&atexit_DLInfoMap);
}
}   // namespace ns_init_DLInfoMap

// @f4 0x1429af2b0  shared/misc/BGSLocalizedString.cpp:48
namespace ns_init_ErrorStringC {
struct BSFixedString;
extern BSFixedString ErrorStringC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_ErrorStringC();
int atexit_atonexit(void (*function)());

// Builds the global "LOOKUP FAILED!" string and schedules its release.  src: STRING "LOOKUP FAILED!"
int init_ErrorStringC()
{
    BSFixedStringCS_ctor_char(&ErrorStringC, "LOOKUP FAILED!");
    return atexit_atonexit(atexit_ErrorStringC);
}
}   // namespace ns_init_ErrorStringC

// @f4 0x1429af2e0  shared/misc/BGSLocalizedString.cpp:59
namespace ns_init_ILInfoMap {
extern uint8_t atexit_ILInfoMap;
void* atexit_atonexit(void*);

void* init_ILInfoMap(void) {
    return atexit_atonexit(&atexit_ILInfoMap);
}
}   // namespace ns_init_ILInfoMap

// @f4 0x1429af2f0  shared/misc/BGSLocalizedString.cpp:57
namespace ns_init_PLInfoMap {
extern uint8_t atexit_PLInfoMap;
void* atexit_atonexit(void*);

void* init_PLInfoMap(void) {
    return atexit_atonexit(&atexit_PLInfoMap);
}
}   // namespace ns_init_PLInfoMap

// @f4 0x1429af300  shared/misc/BGSLocalizedString.cpp:63
namespace ns_init_bKeepDLStringBlocksLoaded {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bKeepDLStringBlocksLoaded;   // INISetting "bKeepDLStringBlocksLoaded:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bKeepDLStringBlocksLoaded();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bKeepDLStringBlocksLoaded:General": registers it with the INISettingCollection.
// src: STRING "bKeepDLStringBlocksLoaded:General" (the key of the setting at bKeepDLStringBlocksLoaded)
void InitINISetting_bKeepDLStringBlocksLoaded_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bKeepDLStringBlocksLoaded);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bKeepDLStringBlocksLoaded);
}
}   // namespace ns_init_bKeepDLStringBlocksLoaded

// @f4 0x1429af360  shared/misc/BGSLocalizedString.cpp:64
namespace ns_init_bKeepILStringBlocksLoaded {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bKeepILStringBlocksLoaded;   // INISetting "bKeepILStringBlocksLoaded:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bKeepILStringBlocksLoaded();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bKeepILStringBlocksLoaded:General": registers it with the INISettingCollection.
// src: STRING "bKeepILStringBlocksLoaded:General" (the key of the setting at bKeepILStringBlocksLoaded)
void InitINISetting_bKeepILStringBlocksLoaded_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bKeepILStringBlocksLoaded);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bKeepILStringBlocksLoaded);
}
}   // namespace ns_init_bKeepILStringBlocksLoaded

// @f4 0x1429af3c0  shared/misc/BGSLocalizedString.cpp:67
namespace ns_init_bReconstructIDTags {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bReconstructIDTags;   // INISetting "bReconstructIDTags:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bReconstructIDTags();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bReconstructIDTags:General": registers it with the INISettingCollection.
// src: STRING "bReconstructIDTags:General" (the key of the setting at bReconstructIDTags)
void InitINISetting_bReconstructIDTags_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bReconstructIDTags);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bReconstructIDTags);
}
}   // namespace ns_init_bReconstructIDTags

// @f4 0x142b59830
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DLInfoMap_at_8;
void BSTScatterTableBase_dtor_StringFileInfo(void *object);

void atexit_DLInfoMap() { BSTScatterTableBase_dtor_StringFileInfo(&DLInfoMap_at_8); }

// @f4 0x142b59840
namespace ns_atexit_ErrorStringC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ErrorStringC;
void BSFixedStringCS_dtor(void *object);

void atexit_ErrorStringC() { BSFixedStringCS_dtor(&ErrorStringC); }
}   // namespace ns_atexit_ErrorStringC

// @f4 0x142b59850
namespace ns_atexit_ILInfoMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ILInfoMap_at_8;
void BSTScatterTableBase_dtor_StringFileInfo(void *object);

void atexit_ILInfoMap() { BSTScatterTableBase_dtor_StringFileInfo(&ILInfoMap_at_8); }
}   // namespace ns_atexit_ILInfoMap

// @f4 0x142b59860
namespace ns_atexit_PLInfoMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PLInfoMap_at_8;
void BSTScatterTableBase_dtor_PersistentStringInfo(void *object);

void atexit_PLInfoMap() { BSTScatterTableBase_dtor_PersistentStringInfo(&PLInfoMap_at_8); }
}   // namespace ns_atexit_PLInfoMap

// @f4 0x142b59870
namespace ns_atexit_bKeepDLStringBlocksLoaded {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bKeepDLStringBlocksLoaded:General".
extern SettingT<INISettingCollection> bKeepDLStringBlocksLoaded;

// Exit-time destructor of the INI setting "bKeepDLStringBlocksLoaded:General".  src: STRING "bKeepDLStringBlocksLoaded:General" (the setting's key)
void DestroyINISetting_bKeepDLStringBlocksLoaded_General()
{
    bKeepDLStringBlocksLoaded.~SettingT();
}
}   // namespace ns_atexit_bKeepDLStringBlocksLoaded

// @f4 0x142b598b0
namespace ns_atexit_bKeepILStringBlocksLoaded {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bKeepILStringBlocksLoaded:General".
extern SettingT<INISettingCollection> bKeepILStringBlocksLoaded;

// Exit-time destructor of the INI setting "bKeepILStringBlocksLoaded:General".  src: STRING "bKeepILStringBlocksLoaded:General" (the setting's key)
void DestroyINISetting_bKeepILStringBlocksLoaded_General()
{
    bKeepILStringBlocksLoaded.~SettingT();
}
}   // namespace ns_atexit_bKeepILStringBlocksLoaded

// @f4 0x142b598f0
namespace ns_atexit_bReconstructIDTags {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bReconstructIDTags:General".
extern SettingT<INISettingCollection> bReconstructIDTags;

// Exit-time destructor of the INI setting "bReconstructIDTags:General".  src: STRING "bReconstructIDTags:General" (the setting's key)
void DestroyINISetting_bReconstructIDTags_General()
{
    bReconstructIDTags.~SettingT();
}
}   // namespace ns_atexit_bReconstructIDTags

// @f4 0x1401b46b0  shared/misc/BGSLocalizedString.cpp:2277
namespace ns_LoadTextFromTESFile {
struct ScrapStringBuffer
{
    char* Buffer;
    uint64_t Offset;
};

struct ScrapAllocation
{
    char* pPtr;
    uint64_t Size;
};

struct TESFile
{
    uint8_t pad[0x2b8];
    uint32_t m_actualChunkSize;
};

extern "C" void MemoryManager_AutoScrapBuffer_ctor(char** buffer);
extern "C" void MemoryManager_AutoScrapBuffer_ctor_uint64(ScrapAllocation* buffer, uint64_t count, uint64_t alignment);
extern "C" void MemoryManager_AutoScrapBuffer_dtor(ScrapAllocation* buffer);
extern "C" bool TESFile_GetChunkData_char(TESFile* file, char* data);
extern "C" const char str_empty[];
extern "C" errno_t(__cdecl* imp_strcpy_s)(char*, size_t, const char*);

// src: PC_PDB_2019 0x1401b46b0
ScrapStringBuffer LoadTextFromTESFile(TESFile& arFile)
{
    ScrapStringBuffer result;
    unsigned int chunkSize = arFile.m_actualChunkSize;
    ScrapAllocation temp;

    MemoryManager_AutoScrapBuffer_ctor(&result.Buffer);
    size_t zero = 0;
    result.Offset = zero;

    if (chunkSize != 0)
    {
        MemoryManager_AutoScrapBuffer_ctor_uint64(&temp, chunkSize, zero + 8);
        char* pPtr = temp.pPtr;
        temp.Size = zero;
        temp.pPtr = result.Buffer;
        result.Buffer = pPtr;
        result.Offset = zero;
        MemoryManager_AutoScrapBuffer_dtor(&temp);
        TESFile_GetChunkData_char(&arFile, result.Buffer);
    }
    else
    {
        MemoryManager_AutoScrapBuffer_ctor_uint64(&temp, 1, zero + 8);
        temp.Size = zero;
        imp_strcpy_s(temp.pPtr, 1, str_empty);
        char** bufferSlot = &result.Buffer;
        uint64_t* offsetSlot = &result.Offset;
        char* pPtr = temp.pPtr;
        temp.pPtr = *bufferSlot;
        *bufferSlot = pPtr;
        *offsetSlot = temp.Size;
        MemoryManager_AutoScrapBuffer_dtor(&temp);
    }
    return result;
}
}   // namespace ns_LoadTextFromTESFile
