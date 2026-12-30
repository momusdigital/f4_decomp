// Functions of bsplatform/BSUserContent in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include "havok_base.h"
#include <intrin.h>
#include "BSTArray_inst.h"
#include <stdlib.h>
#include <vector>
#include <cassert>
#include <type_traits>
#include <utility>
#include "Setting.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/BSTArrayConstIterator.h"

// @f4 0x14256cc50  bsplatform/BSUserContent.cpp:683
namespace ns_BSPlatform_BSUserContent_ReleaseNote_SetReleaseNote {
// BSPlatform::BSUserContent::ReleaseNote::SetReleaseNote  // src: PDB 1.10.155

// A string in the platform's release-note record: dynamic storage is described
// by the first/end pointers, and short content lives in the inline buffer.
struct UgcString  // src: PDB 1.10.155
{
    char* m_first;        // dynamicBuffer._Myfirst
    char* m_last;         // dynamicBuffer end of used storage
    char* m_end;          // dynamicBuffer._Myend
    char* m_capacity;     // dynamicBuffer end of allocated storage
    char m_buffer[0x10];  // inline buffer
};

struct UgcReleaseNote  // src: PDB 1.10.155
{
    UgcString m_id;           // 0x000
    int m_version;            // 0x030
    char m_pad034[4];         // 0x034
    UgcString m_versionName;  // 0x038
    char m_pad068[0x10];      // 0x068
    UgcString m_description;  // 0x078
    char m_pad0a8[0x1f8];     // 0x0a8
    UgcString m_published;    // 0x2a0
    char m_pad2d0[0x18];      // 0x2d0
    UgcString m_updated;      // 0x2e8
};

struct ReleaseNoteString
{
    char* m_data;
    char m_inline[8];
};

struct ReleaseNote  // src: PDB 1.10.155
{
    ReleaseNoteString sDescription;  // 0x00
    ReleaseNoteString sVersionName;  // 0x10
    ReleaseNoteString sPublished;    // 0x20
    ReleaseNoteString sUpdated;      // 0x30
    ReleaseNoteString sId;           // 0x40
    int iVersion;                    // 0x50
    void SetReleaseNote(const UgcReleaseNote* releaseNote);
};

void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* destination, const char* source, int count);
void BSPlatform_BSUserContent_ReleaseNote_Clear(ReleaseNote* note);

void ReleaseNote::SetReleaseNote(const UgcReleaseNote* arReleaseNote)
{
    BSPlatform_BSUserContent_ReleaseNote_Clear(this);

    const char* text = arReleaseNote->m_description.m_first;
    if (arReleaseNote->m_description.m_end == text)
        text = arReleaseNote->m_description.m_buffer;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&sDescription, text, 0);

    text = arReleaseNote->m_versionName.m_first;
    if (arReleaseNote->m_versionName.m_end == text)
        text = arReleaseNote->m_versionName.m_buffer;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&sVersionName, text, 0);

    text = arReleaseNote->m_published.m_first;
    if (arReleaseNote->m_published.m_end == text)
        text = arReleaseNote->m_published.m_buffer;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&sPublished, text, 0);

    text = arReleaseNote->m_updated.m_first;
    if (arReleaseNote->m_updated.m_end == text)
        text = arReleaseNote->m_updated.m_buffer;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&sUpdated, text, 0);

    text = arReleaseNote->m_id.m_first;
    if (arReleaseNote->m_id.m_end == text)
        text = arReleaseNote->m_id.m_buffer;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&sId, text, 0);

    iVersion = arReleaseNote->m_version;
}
}   // namespace ns_BSPlatform_BSUserContent_ReleaseNote_SetReleaseNote

// @f4 0x14256cd20  bsplatform/BSUserContent.cpp:699
namespace ns_BSPlatform_BSUserContent_ReleaseNote_Clear {
uint64_t BSStringT_char_1_DynamicMemoryManagementPol_Set(uint64_t, uint64_t, uint32_t);

extern unsigned char str_empty[];

uint64_t BSPlatform_BSUserContent_ReleaseNote_Clear(uint64_t self)
{
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self, reinterpret_cast<uintptr_t>(str_empty), 0);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self + 0x10, reinterpret_cast<uintptr_t>(str_empty), 0);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self + 0x20, reinterpret_cast<uintptr_t>(str_empty), 0);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self + 0x30, reinterpret_cast<uintptr_t>(str_empty), 0);
    const uint64_t callResult5 = BSStringT_char_1_DynamicMemoryManagementPol_Set(self + 0x40, reinterpret_cast<uintptr_t>(str_empty), 0);
    *reinterpret_cast<uint32_t*>(self + 0x50) = 0;
    return callResult5;
}
}   // namespace ns_BSPlatform_BSUserContent_ReleaseNote_Clear

// @f4 0x14256cfa0  bsplatform/BSUserContent.cpp:85
namespace ns_BSPlatform_BSUserContent_ctor_bnet {
struct Content;
struct BSPlatform_BSUserContent_ctor_bnet;

extern const char str_empty[];

bool BSStringT_char_1_DynamicMemoryManagementPol_Set(void*, const char*, uint64_t);
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSPlatform_BSUserContent_SetContent(BSPlatform_BSUserContent_ctor_bnet*, const Content&);

struct Text
{
    char* data;
    uint32_t sizeInfo;

    Text() : data(0), sizeInfo(0)
    {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(this, str_empty, 0);
    }

    ~Text();
};

struct Detail
{
    char* data;
    uint32_t sizeInfo;
    uint8_t padc[0x4];
    void* value;

    Detail() : data(0), sizeInfo(0)
    {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(this, str_empty, 0);
        value = 0;
    }

    ~Detail();
};

struct ContentStorage
{
    void* data;
    uint32_t capacity;

    ContentStorage()
    {
        BSTArrayHeapAllocator_ctor(this);
    }

    ~ContentStorage();
};

struct ContentCount
{
    uint32_t size;

    ContentCount()
    {
        BSTArrayBase_ctor(this);
    }
};

template <int kPart>
struct ContentList
{
    ContentStorage storage;
    ContentCount count;

    ContentList() : storage(), count()
    {
    }

    ~ContentList();
};

struct BSPlatform_BSUserContent_ctor_bnet
{
    bool ready;
    Text name;
    Text title;
    Text description;
    Text author;
    Text category;
    uint64_t flags;
    uint16_t version;
    uint8_t status;
    Text tag;
    int64_t identifier;
    int32_t index;
    void* first;
    void* second;
    void* third;
    void* fourth;
    uint32_t count;
    Detail detail;
    ContentList<0> files;
    ContentList<1> images;
    ContentList<2> links;
    ContentList<3> requirements;
    ContentList<4> entries;
    ContentList<5> records;

    BSPlatform_BSUserContent_ctor_bnet(const Content& content);
};

BSPlatform_BSUserContent_ctor_bnet::BSPlatform_BSUserContent_ctor_bnet(const Content& arContent)
    : ready(false),
      name(),
      title(),
      description(),
      author(),
      category(),
      flags(0),
      version(0),
      status(0),
      tag(),
      identifier(-1),
      index(-1),
      first(0),
      second(0),
      third(0),
      fourth(0),
      count(0),
      detail(),
      files(),
      images(),
      links(),
      requirements(),
      entries(),
      records()
{
    BSPlatform_BSUserContent_SetContent(this, arContent);
}
}   // namespace ns_BSPlatform_BSUserContent_ctor_bnet

// @f4 0x14256d1b0  bsplatform/BSUserContent.cpp:94
// A user-content record: two identifiers and the size of the file behind it.
struct ContentInfo
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070;
    int32_t projectId;   // 0x78
    int32_t branchId;    // 0x7c
    uint64_t unk080;     // 0x80
    uint64_t fileSize;   // 0x88
};

// True when both identifiers are set and the content has a file behind it.
bool BSPlatform_BSUserContent_IsDownloadable(ContentInfo* info)
{
    bool valid = false;
    if (info->projectId != -1 && info->branchId != -1)
    {
        if (info->fileSize > 0)
            valid = true;
    }
    return valid;
}

// @f4 0x14256d1e0  bsplatform/BSUserContent.cpp:110
namespace ns_BSPlatform_BSUserContent_SetContentIdString {
extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* self, const char* str, uint32_t flags);
extern "C" void* imp_strtoi64;
extern "C" char str_empty;

struct BSUserContent {
    uint8_t unk00[0x48];
    uint8_t unk48[0x10];
    uint32_t unk58;
};

extern "C" void BSPlatform_BSUserContent_SetContentIdString(BSUserContent* self, const char* apContentId)
{
    if (apContentId != nullptr && *apContentId != 0) {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(&self->unk48, apContentId, 0);
        typedef long long (__cdecl *StrToI64Fn)(const char*, char**, int);
        self->unk58 = static_cast<uint32_t>(
            reinterpret_cast<StrToI64Fn>(imp_strtoi64)(apContentId, nullptr, 10));
        return;
    }
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&self->unk48, &str_empty, 0);
    self->unk58 = 0;
}
}   // namespace ns_BSPlatform_BSUserContent_SetContentIdString

// @f4 0x14256d250  bsplatform/BSUserContent.cpp:230
namespace ns_BSPlatform_BSUserContent_AddPlatform {
// Platform values used by the content system.  src: PDB 1.10.155
enum BNetPlatform_ap : int;

struct BSTArrayAllocatorFunctor_ap {
    void* vftable;
    void* allocator;
};


struct PlatformArray_ap {
    void* data;
    uint32_t capacity;
    uint32_t size;
    uint8_t pad[4];
};

struct Iterator_ap {
    BNetPlatform_ap* pCurrent;
};

extern "C" {
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
Iterator_ap* BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_begin_BSUserContent(PlatformArray_ap* array, Iterator_ap* result);
Iterator_ap* BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_BSUserContent(PlatformArray_ap* array, Iterator_ap* result);
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayAllocatorFunctor_ap* functor, uint32_t capacity, uint32_t itemSize);
}

struct BSUserContent {
    uint8_t pad[0xE0];
    PlatformArray_ap Platforms;
    void AddPlatform(BNetPlatform_ap aPlatform);
};

// src: PC_PDB_2019 0x14256d250
void BSUserContent::AddPlatform(BNetPlatform_ap aPlatform)
{
    try {
        PlatformArray_ap* platforms = &Platforms;

        Iterator_ap it;
        Iterator_ap result;
        BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_begin_BSUserContent(platforms, &it);
        Iterator_ap* endIt = BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_BSUserContent(platforms, &result);

        BNetPlatform_ap* current = it.pCurrent;
        bool hasElements = (current != endIt->pCurrent);
        if (hasElements) {
            for (;;) {
                if (*current == aPlatform)
                    return;
                ++current;
                endIt = BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_BSUserContent(platforms, &result);
                bool stillHas = (current != endIt->pCurrent);
                if (!stillHas)
                    break;
            }
        }

        BSTArrayAllocatorFunctor_ap functor;
        functor.vftable = (void*)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = platforms;
        uint32_t index = BSTArrayBase_AddUninitialized((BSTArrayBase*)((char*)platforms + 0x10), &functor,
                                       platforms->capacity, 4);
        __nop();
        if (index != (uint32_t)-1) {
            uint32_t* where = (uint32_t*)platforms->data + index;
            if (where != nullptr)
                *where = aPlatform;
        }
    } catch (...) {
    }
}
}   // namespace ns_BSPlatform_BSUserContent_AddPlatform

// @f4 0x14256d320  bsplatform/BSUserContent.cpp:253
namespace ns_BSPlatform_BSUserContent_RemovePlatform {
struct BSUserContent;
struct Object2;
struct Object3;

struct BSUserContent
{
    uint8_t pad0[0xe0];
    unsigned char me0; // +0xe0
    void RemovePlatform(int apArg2);
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};

void BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_RemoveAt(void*, void*, void*);
void BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_begin_BSUserContent(void*, void*);
Object2* BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_BSUserContent(void*, void*);

void BSUserContent::RemovePlatform(int aPlatform)
{
    void* it;
    __int64 tmp2;
    void* value3;
    void* value;
    Object3* cur;
    BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_begin_BSUserContent(&me0, &it);
    value3 = it;
    if (it != (void*)((BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_BSUserContent(&me0, &tmp2))->m0))
    {
        value = it;
        cur = (Object3*)value;
        do
        {
            if (cur->m0 == aPlatform)
            {
                goto L_6a;
            }
            cur = (Object3*)((uint8_t*)cur + 0x4);
        } while (((void*)(cur)) != (void*)((BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_BSUserContent(&me0, &tmp2))->m0));
        return;
        L_6a: ;
        it = cur;
        BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_RemoveAt(&me0, &tmp2, &it);
        value3 = cur;
    }
}
}   // namespace ns_BSPlatform_BSUserContent_RemovePlatform

// @f4 0x14256d3b0  bsplatform/BSUserContent.cpp:269
namespace ns_BSPlatform_BSUserContent_GetPlatforms {
struct BSUserContent;

struct BSUserContent
{
    uint8_t pad0[0xe0];
    unsigned char me0; // +0xe0
    void GetPlatforms();
};

void BSTArray_CopyTo_BNetPlatform(void*);

void BSUserContent::GetPlatforms()
{
    BSTArray_CopyTo_BNetPlatform(&me0);
}
}   // namespace ns_BSPlatform_BSUserContent_GetPlatforms

// @f4 0x14256d3d0  bsplatform/BSUserContent.cpp:277
namespace ns_BSPlatform_BSUserContent_ClearPlatforms {
struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Frees the block of the array at +0xE0 and empties it, when it has a block.
void BSPlatform_BSUserContent_ClearPlatforms(char* object)
{
    Array* array = reinterpret_cast<Array*>(object + 0xE0);
    if (array->data) {
        array->Deallocate();
        array->size = 0;
    }
}
}   // namespace ns_BSPlatform_BSUserContent_ClearPlatforms

// @f4 0x14256d400  bsplatform/BSUserContent.cpp:286
namespace ns_BSPlatform_BSUserContent_AddCategory {
extern const char str_empty[];      // empty string

struct Entry
{
    const char* name;       // 0x00
    void* extra;            // 0x08
};

struct List
{
    char unknown[1];
};

void BSTArray_begin_MainMenu_ModManager(List* list, Entry** begin);
Entry** BSTArray_end_MainMenu_ModManager(List* list, Entry** end);
void BSTArray_Add_BSUserContent(List* list, const char* name);

class BSUserContent
{
public:
    void BSPlatform_BSUserContent_AddCategory(const char* name);

    char pad00[0xf8];
    List names;               // 0xf8
};

// Adds the name to the list unless an entry with the same name (case-insensitive) exists.
void BSUserContent::BSPlatform_BSUserContent_AddCategory(const char* name)
{
    if (name && *name)
    {
        Entry* first;
        Entry* end;
        BSTArray_begin_MainMenu_ModManager(&names, &first);
        Entry** last = BSTArray_end_MainMenu_ModManager(&names, &end);
        Entry* it = first;
        while (it != *last)
        {
            const char* entryName = it->name ? it->name : "";
            if (_stricmp(entryName, name) == 0)
                return;
            ++it;
            last = BSTArray_end_MainMenu_ModManager(&names, &end);
        }
        BSTArray_Add_BSUserContent(&names, name);
    }
}
}   // namespace ns_BSPlatform_BSUserContent_AddCategory

// @f4 0x14256d4b0  bsplatform/BSUserContent.cpp:312
namespace ns_BSPlatform_BSUserContent_RemoveCategory {
// src: PC_PDB_2019 0x14256d4b0

// One engine string: the character block and the allocator that owns it.
class BSString
{
public:
    char const* c_str() const { return pData ? pData : ""; }

    char* pData;        // 0x00
    char* pAllocator;   // 0x08
};

// Walks a BSTArray element by element.
template <class T>
class BSTArrayIterator
{
public:
    T* pCurrent;        // 0x00
};

// A dynamic array of the engine: the heap block, the element count and the operations the game binds to it.
template <class T, class Allocator>
class BSTArray : public BSTArrayBase
{
public:
    BSTArrayIterator<T> BSTArray_begin_MainMenu_ModManager();
    BSTArrayIterator<T> BSTArray_end_MainMenu_ModManager();
    BSTArrayIterator<T> BSTArray_RemoveAt_BSStringT(BSTArrayIterator<T> const& arWhere);

    Allocator allocator;
};

class BNetImage
{
public:
    void* pData;
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiFormat;
    unsigned int uiMipCount;
};

namespace BSPlatform
{
    class BSUserContent
    {
    public:
        void RemoveCategory(char const* apCategory);

        bool bIsBrief;                                              // 0x000
        BSString sTitle;                                            // 0x008
        BSString sDescription;                                      // 0x018
        BSString sAuthorName;                                       // 0x028
        BSString sAuthorId;                                         // 0x038
        BSString sContentId;                                        // 0x048
        int iContentId;                                             // 0x058
        int iEntitlementId;                                         // 0x05c
        bool bIsPublished;                                          // 0x060
        bool bIsPublic;                                             // 0x061
        bool bIsWIP;                                                // 0x062
        BSString sLastUpdated;                                      // 0x068
        int iProjectId;                                             // 0x078
        int iBranchId;                                              // 0x07c
        int iVersion;                                               // 0x080
        unsigned __int64 uiFileSize;                                // 0x088
        float fRating;                                              // 0x090
        int iRatingCount;                                           // 0x094
        int iViewCount;                                             // 0x098
        int iLikeCount;                                             // 0x09c
        int iFollowerCount;                                         // 0x0a0
        int iTotalDownloadCount;                                    // 0x0a4
        int iWeekDownloadCount;                                     // 0x0a8
        BNetImage PreviewImage;                                     // 0x0b0
        BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;   // 0x0c8
        BSTArray<int, BSTArrayHeapAllocator> Platforms;              // 0x0e0
        BSTArray<BSString, BSTArrayHeapAllocator> Categories;        // 0x0f8
        BSTArray<BSString, BSTArrayHeapAllocator> RequiredMods;      // 0x110
        BSTArray<int, BSTArrayHeapAllocator> RequiredDLC;            // 0x128
        BSTArray<BNetImage, BSTArrayHeapAllocator> ReleaseNotes;     // 0x140
    };
}

void BSPlatform::BSUserContent::RemoveCategory(char const* apCategory)
{
    if (!apCategory || !*apCategory)
        return;

    BSTArrayIterator<BSString> it = Categories.BSTArray_begin_MainMenu_ModManager();
    if (it.pCurrent != Categories.BSTArray_end_MainMenu_ModManager().pCurrent)
    {
        BSString* pCategory = it.pCurrent;
        for (;;)
        {
            if (_stricmp(pCategory->c_str(), apCategory) == 0)
            {
                it.pCurrent = pCategory;
                Categories.BSTArray_RemoveAt_BSStringT(it);
                return;
            }
            ++pCategory;
            if (pCategory == Categories.BSTArray_end_MainMenu_ModManager().pCurrent)
                break;
        }
    }
}
}   // namespace ns_BSPlatform_BSUserContent_RemoveCategory

// @f4 0x14256d570  bsplatform/BSUserContent.cpp:331
namespace ns_BSPlatform_BSUserContent_GetCategories {
struct BSUserContent;

struct BSUserContent
{
    uint8_t pad0[0xf8];
    unsigned char mf8; // +0xf8
    void GetCategories();
};

void BSTArray_CopyTo_BSStringT(void*);

void BSUserContent::GetCategories()
{
    BSTArray_CopyTo_BSStringT(&mf8);
}
}   // namespace ns_BSPlatform_BSUserContent_GetCategories

// @f4 0x14256d590  bsplatform/BSUserContent.cpp:339
namespace ns_BSPlatform_BSUserContent_ClearCategories {
void operator_delete_array(void* object);

struct Entry
{
    ~Entry()
    {
        if (object)
        {
            operator_delete_array(object);
            object = 0;
        }
    }

    void* object;       // 0x00
    void* extra;        // 0x08
};

class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;      // 0x10
};

class BSUserContent
{
public:
    void BSPlatform_BSUserContent_ClearCategories();

    char pad000[0xf8];
    PointerArray entries;     // 0xf8
};

void BSUserContent::BSPlatform_BSUserContent_ClearCategories()
{
    PointerArray* arr = &entries;
    Entry* element = (Entry*)arr->data;
    if (element)
    {
        uint32_t count = arr->base.size;
        for (uint32_t i = 0; i < count; ++i)
            element[i].~Entry();
        arr->Deallocate();
        arr->base.size = 0;
    }
}
}   // namespace ns_BSPlatform_BSUserContent_ClearCategories

// @f4 0x14256d600  bsplatform/BSUserContent.cpp:348
namespace ns_BSPlatform_BSUserContent_AddRequiredMod {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* first, const char* second);

// One named entry of the name table.  src: reasoned name
struct NameEntry
{
    const char* m_pName;  // 0x00
    uint64_t m_uField08;  // 0x08
};

// An iterator over the name table.  src: reasoned name
struct NameIterator
{
    NameEntry* m_pEntry;

    NameIterator& operator++()
    {
        ++m_pEntry;
        return *this;
    }
};

// The name table at +0x110 of the owner.  src: reasoned name
struct NameTable
{
    NameEntry* m_pData;     // 0x00
    uint32_t m_uCapacity;   // 0x08
    uint32_t m_uField0c;    // 0x0c
    uint32_t m_uSize;       // 0x10

    NameIterator* BSTArray_begin_MainMenu_ModManager(NameIterator* out);
    NameIterator* BSTArray_end_MainMenu_ModManager(NameIterator* out);
};

// The owner of the name table.  src: reasoned name
struct BSUserContent
{
    uint8_t m_auGap00[0x110];
    NameTable m_kTable;  // 0x110
    void AddRequiredMod(const char* name);
};

extern "C" void BSTArray_Add_BSUserContent(NameTable* table, const char* name);

// src: reasoned name — registers a name unless the table already holds it.
void BSUserContent::AddRequiredMod(const char* name)
{
    if (!name || !*name)
        return;

    NameTable* table = &m_kTable;
    NameIterator temp;
    table->BSTArray_begin_MainMenu_ModManager(&temp);

    NameIterator end;
    NameIterator* stop = table->BSTArray_end_MainMenu_ModManager(&end);
    NameIterator it = temp;
    while (it.m_pEntry != stop->m_pEntry)
    {
        const char* key = it.m_pEntry->m_pName;
        if (_stricmp(key ? key : "", name) == 0)
            return;
        ++it;
        stop = table->BSTArray_end_MainMenu_ModManager(&end);
    }

    BSTArray_Add_BSUserContent(table, name);
}
}   // namespace ns_BSPlatform_BSUserContent_AddRequiredMod

// @f4 0x14256d6b0  bsplatform/BSUserContent.cpp:374
namespace ns_BSPlatform_BSUserContent_RemoveRequiredMod {
struct NameEntry {
    const char* name;
    uint64_t unk08;
};

struct NameIter {
    NameEntry* entry;
};

struct NameList {
    uint8_t state[0x10];
};

struct BSUserContent {
    uint8_t pad[0x110];
    NameList names;         // +0x110
    void RemoveRequiredMod(const char* name);
};

void BSTArray_begin_MainMenu_ModManager(NameList* list, NameIter* out);
NameIter* BSTArray_end_MainMenu_ModManager(NameList* list, NameIter* out);
void BSTArray_RemoveAt_BSStringT(NameList* list, NameIter* out, NameIter* position);

void BSUserContent::RemoveRequiredMod(const char* name)
{
    if (!name || !*name)
        return;
    NameList* list = &names;
    NameIter pos;
    NameIter endTemp;
    BSTArray_begin_MainMenu_ModManager(list, &pos);
    NameIter* last = BSTArray_end_MainMenu_ModManager(list, &endTemp);
    NameEntry* cur = pos.entry;
    if (cur == last->entry)
        return;
    do {
        const char* text = cur->name;
        if (!text)
            text = "";
        if (_stricmp(text, name) == 0) {
            pos.entry = cur;
            BSTArray_RemoveAt_BSStringT(list, &endTemp, &pos);
            return;
        }
        ++cur;
    } while (cur != BSTArray_end_MainMenu_ModManager(list, &endTemp)->entry);
}
}   // namespace ns_BSPlatform_BSUserContent_RemoveRequiredMod

// @f4 0x14256d770  bsplatform/BSUserContent.cpp:393
namespace ns_BSPlatform_BSUserContent_GetRequiredMods {
struct BSUserContent;

struct BSUserContent
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
    void GetRequiredMods();
};

void BSTArray_CopyTo_BSStringT(void*);

void BSUserContent::GetRequiredMods()
{
    BSTArray_CopyTo_BSStringT(&m110);
}
}   // namespace ns_BSPlatform_BSUserContent_GetRequiredMods

// @f4 0x14256d790  bsplatform/BSUserContent.cpp:401
namespace ns_BSPlatform_BSUserContent_ClearRequiredMods {
extern "C" void operator_delete_array(void* ptr);

struct Element {
    void* ptr;
    uint64_t unk08;
};

struct Array {
    Element* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

extern "C" void BSPlatform_BSUserContent_ClearRequiredMods(char* self)
{
    Array* arr = reinterpret_cast<Array*>(self + 0x110);
    Element* data = arr->data;
    if (data != nullptr) {
        uint32_t size = arr->size;
        if (size != 0) {
            Element* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                void* obj = p->ptr;
                if (obj != nullptr) {
                    operator_delete_array(obj);
                    p->ptr = nullptr;
                }
                ++p;
            }
        }
        reinterpret_cast<BSTArrayHeapAllocator*>(arr)->Deallocate();
        arr->size = 0;
    }
}
}   // namespace ns_BSPlatform_BSUserContent_ClearRequiredMods

// @f4 0x14256d800  bsplatform/BSUserContent.cpp:410
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPlatform_BSUserContent_AddRequiredDLC {
// The array's allocator functor for the length of one call.
template <class A> struct FunctorScope
{
	FunctorScope(A* apAllocator) : functor(apAllocator) {}
	~FunctorScope() { functor.allocator = 0; }
	BSTArrayAllocatorFunctor<A> functor;
};

#define BSTARRAY_SPECIAL_MEMBERS

namespace BSPlatform
{
	class BSUserContent
	{
	public:
		enum DLC																// src: PDB 1.10.155
		{
			UGC_DLC_NONE = 0,
			UGC_AUTOMATRON = 1,
			UGC_WASTELAND_WORKSHOP = 2,
			UGC_FAR_HARBOR = 3,
			UGC_CONTRAPTIONS = 4,
			UGC_VAULT_TEC = 5,
			UGC_NUKA_WORLD = 6
		};

		void AddRequiredDLC(DLC aRequiredDLC);

		unsigned char m_unknown[0x128];											// 0x000: title, description, author and image data
		BSTArray<DLC, BSTArrayHeapAllocator> RequiredDLC;						// 0x128
	};
}

// src: PDB 1.10.155 (BSTArrayIterator<DLC>): a cursor over the array's block
template <class T>
class BSTArrayIterator
{
public:
	bool operator!=(const BSTArrayIterator<T>& aRhs) const { return pCurrent != aRhs.pCurrent; }
	BSTArrayIterator<T>& operator++() { ++pCurrent; return *this; }
	T& operator*() const { return *pCurrent; }

	T* pCurrent;
};

typedef BSPlatform::BSUserContent::DLC DLC;
typedef BSTArray<DLC, BSTArrayHeapAllocator> DLCArray;
typedef BSTArrayIterator<DLC> DLCIterator;

// src: PDB 1.10.155: BSTArray<DLC, BSTArrayHeapAllocator>::begin and ::end, out of line in the game
DLCIterator* BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_begin_MainMenu_ModManager(DLCArray& aArray, DLCIterator& aResult);
DLCIterator* BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager(DLCArray& aArray, DLCIterator& aResult);

// src: PC_PDB_2019 0x14256d800
void BSPlatform::BSUserContent::AddRequiredDLC(DLC aRequiredDLC)
{
	if (aRequiredDLC == UGC_DLC_NONE)
		return;

	DLCArray& dlcs = RequiredDLC;

	DLCIterator it;
	DLCIterator last;
	BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_begin_MainMenu_ModManager(dlcs, it);

	bool more = it.pCurrent != BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager(dlcs, last)->pCurrent;
	DLC* pCurrent = it.pCurrent;
	while (more)
	{
		if (*pCurrent == aRequiredDLC)
			return;

		++pCurrent;
		more = pCurrent != BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager(dlcs, last)->pCurrent;
	}

	// the allocator callback the array's growth path hands to AddUninitialized
	uint32_t index;
	{
		FunctorScope<BSTArrayHeapAllocator> scope(&dlcs);
		index = dlcs.AddUninitialized(scope.functor, dlcs.capacity, sizeof(DLC));
	}
	if (index != (uint32_t)-1)
	{
		DLC* pItem = static_cast<DLC*>(dlcs.data) + index;
		if (pItem)
			*pItem = aRequiredDLC;
	}
}
}   // namespace ns_BSPlatform_BSUserContent_AddRequiredDLC
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14256d8d0  bsplatform/BSUserContent.cpp:436
namespace ns_BSPlatform_BSUserContent_RemoveRequiredDLC {
// An iterator over a list of 32-bit ids.
struct IdIterator {
    uint32_t* item;
};

struct IdList;
// begin(), end() and erase(where) of the id list (out-of-line in the game).
IdIterator* BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_begin_MainMenu_ModManager(IdList* list, IdIterator* result);
IdIterator* BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager(IdList* list, IdIterator* result);
IdIterator* BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_RemoveAt(IdList* list, IdIterator* result, IdIterator* where);

struct BSUserContent {
    char pad000[0x128];
    char ids[0x18];  // 128

    void BSPlatform_BSUserContent_RemoveRequiredDLC(uint32_t id);
};

// Remove the first occurrence of `id` from the id list (nothing for id 0).
void BSUserContent::BSPlatform_BSUserContent_RemoveRequiredDLC(uint32_t aRequiredDLC)
{
    if (aRequiredDLC == 0)
    {
        return;
    }
    IdList* list = reinterpret_cast<IdList*>(ids);
    IdIterator it;
    BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_begin_MainMenu_ModManager(list, &it);
    IdIterator end;
    IdIterator* last = BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager(list, &end);
    uint32_t* item = it.item;
    if (item == last->item)
    {
        return;
    }
    do
    {
        if (*item == aRequiredDLC)
        {
            it.item = item;
            BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_RemoveAt(list, &end, &it);
            return;
        }
        ++item;
    } while (item != BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager(list, &end)->item);
}
}   // namespace ns_BSPlatform_BSUserContent_RemoveRequiredDLC

// @f4 0x14256d970  bsplatform/BSUserContent.cpp:455
namespace ns_BSPlatform_BSUserContent_GetRequiredDLC {
struct BSUserContent;

struct BSUserContent
{
    uint8_t pad0[0x128];
    unsigned char m128; // +0x128
    void GetRequiredDLC();
};

void BSTArray_CopyTo_DLC(void*);

void BSUserContent::GetRequiredDLC()
{
    BSTArray_CopyTo_DLC(&m128);
}
}   // namespace ns_BSPlatform_BSUserContent_GetRequiredDLC

// @f4 0x14256d990  bsplatform/BSUserContent.cpp:463
namespace ns_BSPlatform_BSUserContent_ClearRequiredDLC {
struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Frees the block of the array at +0x128 and sets its size to 0, when it has a block.
void BSPlatform_BSUserContent_ClearRequiredDLC(char* object)
{
    Array* array = reinterpret_cast<Array*>(object + 0x128);
    if (array->data) {
        array->Deallocate();
        array->size = 0;
    }
}
}   // namespace ns_BSPlatform_BSUserContent_ClearRequiredDLC

// @f4 0x14256d9c0  bsplatform/BSUserContent.cpp:129
namespace ns_BSPlatform_BSUserContent_GetDetailedImageURL {
extern const char str_empty[];  // an empty string

struct Entry {
    const char* name;
    void* data;
    void* value;
};

// Returns the name of entry `index` of the 0x18-byte entry table at +0xC8; the empty string for a missing name or an
// index past the count at +0xD8.
const char* BSPlatform_BSUserContent_GetDetailedImageURL(char* object, uint32_t auiImage)
{
    const char* name = str_empty;
    if (auiImage < *reinterpret_cast<uint32_t*>(object + 0xD8)) {
        const char* entry = (*reinterpret_cast<Entry**>(object + 0xC8))[auiImage].name;
        if (entry) {
            name = entry;
        }
    }
    return name;
}
}   // namespace ns_BSPlatform_BSUserContent_GetDetailedImageURL

// @f4 0x14256d9f0  bsplatform/BSUserContent.cpp:146
namespace ns_BSPlatform_BSUserContent_GetDetailedImageSize {
struct Entry {
    void* key;
    void* data;
    void* value;
};

// Returns the value (+0x10) of entry `index` of the 0x18-byte entry table at +0xC8, or null past the count at +0xD8.
void* BSPlatform_BSUserContent_GetDetailedImageSize(char* object, uint32_t auiImage)
{
    if (auiImage < *reinterpret_cast<uint32_t*>(object + 0xD8)) {
        return (*reinterpret_cast<Entry**>(object + 0xC8))[auiImage].value;
    }
    return 0;
}
}   // namespace ns_BSPlatform_BSUserContent_GetDetailedImageSize

// @f4 0x14256da20  bsplatform/BSUserContent.cpp:163
// A 0x58-byte table entry; only its name is read here.
struct NamedEntry {
    const char* name;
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
};

struct NamedTable {

    const char* BSPlatform_BSUserContent_GetReleaseNoteDescription(uint32_t index) const;

    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    NamedEntry* entries;
    void* unk148;
    uint32_t count;
};

// Returns the name of the entry at the index, or an empty string.
const char* NamedTable::BSPlatform_BSUserContent_GetReleaseNoteDescription(uint32_t index) const
{
    const char* result = "";
    if (index < count) {
        const NamedEntry& entry = entries[index];
        if (entry.name)
            result = entry.name;
    }
    return result;
}

// @f4 0x14256da60  bsplatform/BSUserContent.cpp:180
namespace ns_BSPlatform_BSUserContent_GetReleaseNoteVersion {
extern const char str_empty[];  // an empty string

struct Entry {
    void* key;
    void* data;
    const char* name;
    char rest[0x40];
};

// Returns the name (+0x10) of entry `index` of the 0x58-byte entry table at +0x140; the empty string for a missing
// name or an index past the count at +0x150.
const char* BSPlatform_BSUserContent_GetReleaseNoteVersion(char* object, uint32_t auiReleaseNote)
{
    const char* name = str_empty;
    if (auiReleaseNote < *reinterpret_cast<uint32_t*>(object + 0x150)) {
        const char* entry = (*reinterpret_cast<Entry**>(object + 0x140))[auiReleaseNote].name;
        if (entry) {
            name = entry;
        }
    }
    return name;
}
}   // namespace ns_BSPlatform_BSUserContent_GetReleaseNoteVersion

// @f4 0x14256da90  bsplatform/BSUserContent.cpp:197
namespace ns_BSPlatform_BSUserContent_GetReleaseNotePublishedDate {
extern const char str_empty[];  // an empty string

struct Entry {
    void* key;
    void* data;
    void* value;
    void* extra;
    const char* label;
    char rest[0x30];
};

// Returns the label (+0x20) of entry `index` of the 0x58-byte entry table at +0x140; the empty string for a missing
// label or an index past the count at +0x150.
const char* BSPlatform_BSUserContent_GetReleaseNotePublishedDate(char* object, uint32_t auiReleaseNote)
{
    const char* label = str_empty;
    if (auiReleaseNote < *reinterpret_cast<uint32_t*>(object + 0x150)) {
        const char* entry = (*reinterpret_cast<Entry**>(object + 0x140))[auiReleaseNote].label;
        if (entry) {
            label = entry;
        }
    }
    return label;
}
}   // namespace ns_BSPlatform_BSUserContent_GetReleaseNotePublishedDate

// @f4 0x14256dac0  bsplatform/BSUserContent.cpp:214
namespace ns_BSPlatform_BSUserContent_GetReleaseNoteUpdatedDate {
extern const char str_empty[];  // an empty string

struct Entry {
    void* key;
    void* data;
    void* value;
    void* extra;
    void* other;
    void* more;
    const char* text;
    char rest[0x20];
};

// Returns the text (+0x30) of entry `index` of the 0x58-byte entry table at +0x140; the empty string for missing text
// or an index past the count at +0x150.
const char* BSPlatform_BSUserContent_GetReleaseNoteUpdatedDate(char* object, uint32_t auiReleaseNote)
{
    const char* text = str_empty;
    if (auiReleaseNote < *reinterpret_cast<uint32_t*>(object + 0x150)) {
        const char* entry = (*reinterpret_cast<Entry**>(object + 0x140))[auiReleaseNote].text;
        if (entry) {
            text = entry;
        }
    }
    return text;
}
}   // namespace ns_BSPlatform_BSUserContent_GetReleaseNoteUpdatedDate

// @f4 0x14256daf0  bsplatform/BSUserContent.cpp:472
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPlatform_BSUserContent_SetContent {
#define BSTARRAY_SPECIAL_MEMBERS

extern const char str_empty[];
template<class Char, int Max, class Policy> class BSStringT {
public:
    Char* pString;
    unsigned short sLen, sMaxLen;
    bool Set(const Char* apString, size_t auiMaxLen = 0);
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    BSStringT(const Char* text) : pString(0), sLen(0), sMaxLen(0) { Set(text); }
    ~BSStringT() { if (pString) delete[] pString; }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace bnet {
enum Platform : int;
template<int N> class FixedString {
public:
    std::vector<char> m_dynamicBuffer;
    size_t m_length;
    char m_buffer[N];
    const char* c_str() const {
        return m_dynamicBuffer.capacity() ? m_dynamicBuffer.data() : m_buffer;
    }
};

template<class T, int N> class FixedVector {
public:
    std::vector<T> m_dynamicBuffer;
    size_t m_length;
    T m_buffer[N];
    const T* cbegin() const {
        return m_dynamicBuffer.empty() ? m_buffer : m_dynamicBuffer.data();
    }
};

class MediaImageFile {
public:
    FixedString<300> m_url;
    int m_format;
    uint64_t m_fileSize;
    int m_size;
    size_t m_width, m_height;
};
class MediaImage {
public:
    FixedString<70> m_name;
    FixedVector<MediaImageFile, 3> m_files;
};
class MediaLink {
public:
    FixedString<70> m_name;
    int m_linkType;
    FixedString<300> m_url;
};
class UgcReleaseNote {
public:
    FixedString<10> m_id;
    int m_version;
    FixedString<32> m_versionName;
    FixedString<512> m_description;
    Platform m_platform;
    FixedString<33> m_published, m_updated;
};
class UgcContent {
public:
    FixedString<10> m_contentId;
    FixedString<128> m_name;
    FixedString<512> m_description;
    FixedString<128> m_product;
    FixedString<33> m_published, m_updated;
    FixedVector<FixedString<64>, 40> m_categories;
    FixedVector<FixedString<10>, 16> m_requiredMods;
    FixedVector<FixedString<128>, 16> m_requiredDlc;
    FixedString<50> m_language;
    FixedVector<Platform, 10> m_platforms;
    int m_entitlementId;
    FixedString<40> m_authorId;
    FixedString<64> m_username;
    int m_projectId, m_branchId, m_version;
    uint64_t m_fileSize;
    FixedString<256> m_urlPreview;
    uint64_t m_previewSize;
    int m_viewCount, m_followerCount, m_likeCount;
    float m_rating;
    int m_ratingCount;
    bool m_isPublished, m_isSubscribed, m_isPublic, m_canBeMarkedPublic;
    FixedString<33> m_canBeMarkedPublicDate;
    bool m_isWip;
    int m_downloadCount, m_weekDownloadCount;
    bool m_isBrief;
    FixedVector<MediaImage, 10> m_mediaImages;
    FixedVector<MediaLink, 10> m_mediaLinks;
    FixedVector<UgcReleaseNote, 10> m_releaseNotes;
};
}

// These end calls take distinct vectors. The image and mod loops advance by their own element sizes.
extern const bnet::MediaImage* bnet_impl_FixedVector_cend_MediaImage(const bnet::FixedVector<bnet::MediaImage, 10>*);
extern const bnet::FixedString<64>* bnet_impl_FixedVector_cend_64_40(const bnet::FixedVector<bnet::FixedString<64>, 40>*);
extern const bnet::FixedString<10>* bnet_impl_FixedVector_cend_FixedString_16(const bnet::FixedVector<bnet::FixedString<10>, 16>*);
extern const bnet::FixedString<128>* bnet_impl_FixedVector_cend_128_16(const bnet::FixedVector<bnet::FixedString<128>, 16>*);
extern const bnet::Platform* bnet_impl_FixedVector_cend_Platform(const bnet::FixedVector<bnet::Platform, 10>*);
extern const bnet::UgcReleaseNote* bnet_impl_FixedVector_cend_UgcReleaseNote(const bnet::FixedVector<bnet::UgcReleaseNote, 10>*);
// The call passes an image and two selectors and reads the URL and file size from its result.
extern const bnet::MediaImageFile* bnet_MediaImage_FindFile(const bnet::MediaImage*, int, int);

template<class T> static inline void Reserve(BSTArray<T, BSTArrayHeapAllocator>& array, unsigned count) {
    array.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array), array.capacity, count, sizeof(T));
}

template<class T> static inline unsigned AppendSlot(BSTArray<T, BSTArrayHeapAllocator>& array) {
    return array.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array), array.capacity, sizeof(T));
}

static inline void AppendString(BSTArray<BSString, BSTArrayHeapAllocator>& array, const char* text) {
    unsigned index = AppendSlot(array);
    if (index != UINT32_MAX) {
        BSString* item = static_cast<BSString*>(array.data) + index;
        new (item) BSString(text);
    }
}

template<class T> static inline unsigned AppendValue(BSTArray<T, BSTArrayHeapAllocator>& array, T value) {
    unsigned index = AppendSlot(array);
    if (index != UINT32_MAX) {
        T* items = static_cast<T*>(array.data);
        new (items + index) T(value);
    }
    return index;
}

namespace BSPlatform {
enum BNetPlatform : int;
BNetPlatform GetBNetPlatform(bnet::Platform aPlatform);

class BNetImage {
public:
    BSString sImageURL;
    uint64_t uiImageSize;
    BNetImage(const char* url, uint64_t size) : sImageURL(url), uiImageSize(size) {}
};
class BSUserContent {
public:
    enum DLC : int;
    class ReleaseNote {
    public:
        BSString sDescription, sVersionName, sPublished, sUpdated, sId;
        int iVersion;
        ReleaseNote() {
            sDescription.Set(str_empty);
            sVersionName.Set(str_empty);
            sPublished.Set(str_empty);
            sUpdated.Set(str_empty);
            sId.Set(str_empty);
            iVersion = 0;
        }
    };
    bool bIsBrief;
    BSString sTitle, sDescription, sAuthorName, sAuthorId, sContentId;
    int iContentId, iEntitlementId;
    bool bIsPublished, bIsPublic, bIsWIP;
    BSString sLastUpdated;
    int iProjectId, iBranchId, iVersion;
    uint64_t uiFileSize;
    float fRating;
    int iRatingCount, iViewCount, iLikeCount, iFollowerCount, iTotalDownloadCount, iWeekDownloadCount;
    BNetImage PreviewImage;
    BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;
    BSTArray<BNetPlatform, BSTArrayHeapAllocator> Platforms;
    BSTArray<BSString, BSTArrayHeapAllocator> Categories, RequiredMods;
    BSTArray<DLC, BSTArrayHeapAllocator> RequiredDLC;
    BSTArray<ReleaseNote, BSTArrayHeapAllocator> ReleaseNotes;

    void Clear();
    void SetContent(const bnet::UgcContent& arContent);
private:
    DLC ConvertDLC(const char* apDLC) const;
};

extern unsigned BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_Add_BSUserContent(BSTArray<BNetImage, BSTArrayHeapAllocator>* self, BNetImage&& amValue);
extern void BSTArray_ConstructItems_ReleaseNote(BSTArray<BSUserContent::ReleaseNote, BSTArrayHeapAllocator>* self,
                          unsigned aiStartIndex, unsigned aiCount, const BSUserContent::ReleaseNote& aP0);

// src: PC_PDB_2019 0x14256daf0
void BSUserContent::SetContent(const bnet::UgcContent& arContent) {
    Clear();
    bIsBrief = arContent.m_isBrief;
    sTitle.Set(arContent.m_name.c_str());
    sDescription.Set(arContent.m_description.c_str());
    sAuthorName.Set(arContent.m_username.c_str());
    sAuthorId.Set(arContent.m_authorId.c_str());
    sContentId.Set(arContent.m_contentId.c_str());
    iContentId = int(_strtoi64(sContentId.pString ? sContentId.pString : str_empty, 0, 10));
    iEntitlementId = arContent.m_entitlementId;
    bIsPublished = arContent.m_isPublished;
    bIsPublic = arContent.m_isPublic;
    bIsWIP = arContent.m_isWip;
    sLastUpdated.Set(arContent.m_updated.c_str());
    iProjectId = arContent.m_projectId;
    iBranchId = arContent.m_branchId;
    iVersion = arContent.m_version;
    uiFileSize = arContent.m_fileSize;
    const float rating = arContent.m_rating;
    fRating = rating;
    iRatingCount = arContent.m_ratingCount;
    iViewCount = arContent.m_viewCount;
    iLikeCount = arContent.m_likeCount;
    iFollowerCount = arContent.m_followerCount;
    iTotalDownloadCount = arContent.m_downloadCount;
    iWeekDownloadCount = arContent.m_weekDownloadCount;
    if (arContent.m_urlPreview.m_length) {
        PreviewImage.sImageURL.Set(arContent.m_urlPreview.c_str());
        PreviewImage.uiImageSize = arContent.m_previewSize;
    }
    if (!arContent.m_isBrief) {
        const auto& images = arContent.m_mediaImages;
        Reserve(DetailedImages, unsigned(images.m_length));
        for (auto image = images.cbegin(); image != bnet_impl_FixedVector_cend_MediaImage(&images); ++image) {
            if (strcmp(image->m_name.c_str(), "preview") == 0)
                continue;
            const auto* file = bnet_MediaImage_FindFile(image, 0, 1);
            if (file) {
                const uint64_t size = file->m_fileSize;
                BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_Add_BSUserContent(&DetailedImages, BNetImage(file->m_url.c_str(), size));
            }
        }
    }

    const auto& categories = arContent.m_categories;
    for (auto category = categories.cbegin(); category != bnet_impl_FixedVector_cend_64_40(&categories); ++category)
        AppendString(Categories, category->c_str());

    const auto& platforms = arContent.m_platforms;
    for (auto platform = platforms.cbegin(); platform != bnet_impl_FixedVector_cend_Platform(&platforms); ++platform) {
        BNetPlatform converted = GetBNetPlatform(*platform);
        const auto& platformArray = Platforms;
        unsigned index = AppendSlot(Platforms);
        BNetPlatform* items = static_cast<BNetPlatform*>(platformArray.data);
        new (items + index) BNetPlatform(converted);
    }

    const auto& mods = arContent.m_requiredMods;
    for (auto mod = mods.cbegin(); mod != bnet_impl_FixedVector_cend_FixedString_16(&mods); ++mod)
        AppendString(RequiredMods, mod->c_str());

    const auto& requirements = arContent.m_requiredDlc;
    for (auto item = requirements.cbegin(); item != bnet_impl_FixedVector_cend_128_16(&requirements); ++item) {
        DLC dlc = ConvertDLC(item->c_str());
        if (dlc)
            AppendValue(RequiredDLC, dlc);
    }

    if (!arContent.m_isBrief) {
        const auto& notes = arContent.m_releaseNotes;
        Reserve(ReleaseNotes, unsigned(notes.m_length));
        for (auto note = notes.cbegin(); note != bnet_impl_FixedVector_cend_UgcReleaseNote(&notes); ++note) {
            ReleaseNote releaseNote;
            releaseNote.sDescription.Set(note->m_description.c_str());
            releaseNote.sVersionName.Set(note->m_versionName.c_str());
            releaseNote.sPublished.Set(note->m_published.c_str());
            releaseNote.sUpdated.Set(note->m_updated.c_str());
            releaseNote.sId.Set(note->m_id.c_str());
            releaseNote.iVersion = note->m_version;
            unsigned index = AppendSlot(ReleaseNotes);
            if (index != UINT32_MAX)
                BSTArray_ConstructItems_ReleaseNote(&ReleaseNotes, index, 1, releaseNote);
        }
    }
}
}
}   // namespace ns_BSPlatform_BSUserContent_SetContent
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14256e320  bsplatform/BSUserContent.cpp:579
namespace ns_BSPlatform_BSUserContent_Clear {
extern bool BSStringT_char_1_DynamicMemoryManagementPol_Set(void *, const char *, size_t);
extern void operator_delete_array(void *) throw();
extern void BSPlatform_BSUserContent_ClearCategories(void *);
extern void BSPlatform_BSUserContent_ClearRequiredMods(void *);
extern const char str_empty[];

template <class Char, int MaxLength> class DynamicMemoryManagementPol {};
template <class Char, int MaxLength, template <class, int> class Policy>
class BSStringT : public Policy<Char, MaxLength> {
public:
  char *pString;
  unsigned short sLen, sMaxLen;
  void clear() { BSStringT_char_1_DynamicMemoryManagementPol_Set(this, str_empty, 0); }
  ~BSStringT() {
    if (pString) {
      operator_delete_array(pString);
      pString = 0;
    }
  }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> ContentString;
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  void Clear() {
    if (data) {
      unsigned count = size;
      if (count) {
        T *item = static_cast<T *>(data);
        for (size_t remaining = count; remaining; --remaining, ++item)
          item->~T();
      }
      Deallocate();
      size = 0;
    }
  }
};
namespace BSPlatform {
struct BNetImage {
  ContentString sImageURL;
  unsigned __int64 uiImageSize;
  void clear() {
    sImageURL.clear();
    uiImageSize = 0;
  }
};
class BSUserContent {
public:
  struct ReleaseNote {
    ContentString text1, text2, text3, text4, text5;
    unsigned __int64 releaseData;
  };
  bool bIsBrief;
  ContentString sTitle;
  ContentString sDescription;
  ContentString sAuthorName;
  ContentString sAuthorId;
  ContentString sContentId;
  int iContentId;
  int iEntitlementId;
  bool bIsPublished;
  bool bIsPublic;
  bool bIsWIP;
  ContentString sLastUpdated;
  int iProjectId;
  int iBranchId;
  int iVersion;
  unsigned __int64 uiFileSize;
  float fRating;
  int iRatingCount;
  int iViewCount;
  int iLikeCount;
  int iFollowerCount;
  int iTotalDownloadCount;
  int iWeekDownloadCount;
  BSPlatform::BNetImage PreviewImage;
  BSTArray<BNetImage> DetailedImages;
  BSTArray<int> Platforms;
  BSTArray<ContentString> Categories;
  BSTArray<ContentString> RequiredMods;
  BSTArray<int> RequiredDLC;
  BSTArray<ReleaseNote> ReleaseNotes;
  void Clear();
};

// src: PC_PDB_2019 0x14256e320
void BSUserContent::Clear() {
  bIsBrief = false;
  sTitle.clear();
  sDescription.clear();
  sAuthorName.clear();
  sAuthorId.clear();
  sContentId.clear();
  iContentId = 0;
  iEntitlementId = 0;
  bIsPublished = false;
  bIsPublic = false;
  bIsWIP = false;
  sLastUpdated.clear();
  iProjectId = -1;
  iBranchId = -1;
  iVersion = -1;
  uiFileSize = 0;
  fRating = 0;
  iRatingCount = 0;
  iViewCount = 0;
  iLikeCount = 0;
  iFollowerCount = 0;
  iTotalDownloadCount = 0;
  iWeekDownloadCount = 0;
  PreviewImage.clear();
  {
    BSTArray<BNetImage> &array = DetailedImages;
    if (array.data) {
      unsigned count = array.size;
      if (count) {
        BNetImage *item = static_cast<BNetImage *>(array.data);
        for (size_t remaining = count; remaining; --remaining, ++item)
          item->~BNetImage();
      }
      array.Deallocate();
      array.size = 0;
    }
  }
  Platforms.Clear();
  BSPlatform_BSUserContent_ClearCategories(this);
  BSPlatform_BSUserContent_ClearRequiredMods(this);
  RequiredDLC.Clear();
  {
    BSTArray<ReleaseNote> &array = ReleaseNotes;
    if (array.data) {
      unsigned count = array.size;
      if (count) {
        ReleaseNote *item = static_cast<ReleaseNote *>(array.data);
        for (size_t remaining = count; remaining; --remaining, ++item)
          item->~ReleaseNote();
      }
      array.Deallocate();
      array.size = 0;
    }
  }
}
} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSUserContent_Clear

// @f4 0x14256e550  bsplatform/BSUserContent.cpp:629
namespace ns_BSPlatform_BSUserContent_operator_assign {
extern unsigned char str_empty[];
void BSStringT_char_1_DynamicMemoryManagementPol_Set(void*, const void*, uint64_t);
bool BSTArray_CopyTo_BNetImage(const void*, void*);
bool BSTArray_CopyTo_BNetPlatform(const void*, void*);
bool BSTArray_CopyTo_BSStringT(const void*, void*);
bool BSTArray_CopyTo_DLC(const void*, void*);
bool BSTArray_CopyTo_ReleaseNote(const void*, void*);

struct BSString
{
    const char* data;
    uint32_t len;
    uint32_t cap;

    const char* c_str() const
    {
        return data ? data : (const char*)str_empty;
    }

    BSString& operator=(const BSString& rhs)
    {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(this, rhs.c_str(), 0);
        return *this;
    }
};

struct BNetImage
{
    BSString sUrl;
    uint64_t unk10;
};

struct Arr : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct BSUserContent
{
    bool bIsBrief;
    BSString sTitle;
    BSString sDescription;
    BSString sAuthorName;
    BSString sAuthorId;
    BSString sContentId;
    int iContentId;
    int iEntitlementId;
    bool bIsPublished;
    bool bIsPublic;
    bool bIsWIP;
    BSString sLastUpdated;
    int iProjectId;
    int iBranchId;
    int iVersion;
    uint64_t uiFileSize;
    float fRating;
    int iRatingCount;
    int iViewCount;
    int iLikeCount;
    int iFollowerCount;
    int iTotalDownloadCount;
    int iWeekDownloadCount;
    BNetImage PreviewImage;
    Arr DetailedImages;
    Arr Platforms;
    Arr Categories;
    Arr RequiredMods;
    Arr RequiredDLC;
    Arr ReleaseNotes;

    BSUserContent& BSPlatform_BSUserContent_operator_assign(const BSUserContent& rhs);
};

BSUserContent& BSUserContent::BSPlatform_BSUserContent_operator_assign(const BSUserContent& rhs)
{
    if (this != &rhs)
    {
        bIsBrief = rhs.bIsBrief;
        sTitle = rhs.sTitle;
        sDescription = rhs.sDescription;
        sAuthorName = rhs.sAuthorName;
        sAuthorId = rhs.sAuthorId;
        sContentId = rhs.sContentId;
        iContentId = rhs.iContentId;
        iEntitlementId = rhs.iEntitlementId;
        bIsPublished = rhs.bIsPublished;
        bIsPublic = rhs.bIsPublic;
        bIsWIP = rhs.bIsWIP;
        sLastUpdated = rhs.sLastUpdated;
        iProjectId = rhs.iProjectId;
        iBranchId = rhs.iBranchId;
        iVersion = rhs.iVersion;
        uiFileSize = rhs.uiFileSize;
        fRating = rhs.fRating;
        iRatingCount = rhs.iRatingCount;
        iViewCount = rhs.iViewCount;
        iLikeCount = rhs.iLikeCount;
        iFollowerCount = rhs.iFollowerCount;
        iTotalDownloadCount = rhs.iTotalDownloadCount;
        iWeekDownloadCount = rhs.iWeekDownloadCount;
        PreviewImage = rhs.PreviewImage;
        BSTArray_CopyTo_BNetImage(&rhs.DetailedImages, &DetailedImages);
        BSTArray_CopyTo_BNetPlatform(&rhs.Platforms, &Platforms);
        BSTArray_CopyTo_BSStringT(&rhs.Categories, &Categories);
        BSTArray_CopyTo_BSStringT(&rhs.RequiredMods, &RequiredMods);
        BSTArray_CopyTo_DLC(&rhs.RequiredDLC, &RequiredDLC);
        BSTArray_CopyTo_ReleaseNote(&rhs.ReleaseNotes, &ReleaseNotes);
    }
    return *this;
}
}   // namespace ns_BSPlatform_BSUserContent_operator_assign

// @f4 0x14256e790  bsplatform/BSUserContent.cpp:715
__declspec(dllimport) int __cdecl _stricmp(const char *s1, const char *s2);

extern const char str_automatron[];  // "automatron"
extern const char str_wasteland_workshop[];  // "wasteland_workshop"
extern const char str_far_harbor[];  // "far_harbor"
extern const char str_contraptions[];  // "contraptions"
extern const char str_vault_tec[];  // "vault-tec"
extern const char str_nuka_world[];  // "nuka-world"

struct BSUserContent;  // src: PDB 1.10.155

unsigned int __fastcall BSPlatform_BSUserContent_ConvertDLC(BSUserContent *restrict /*this*/, const char *apDLC)  // src: PDB 1.10.155 (BSPlatform::BSUserContent::ConvertDLC)
{
    unsigned int result = 0;
    if (apDLC != nullptr && *apDLC != 0)
    {
        if (_stricmp(apDLC, str_automatron) == 0)
            return 1;
        if (_stricmp(apDLC, str_wasteland_workshop) == 0)
            return 2;
        if (_stricmp(apDLC, str_far_harbor) == 0)
            return 3;
        if (_stricmp(apDLC, str_contraptions) == 0)
            return 4;
        if (_stricmp(apDLC, str_vault_tec) == 0)
            return 5;
        if (_stricmp(apDLC, str_nuka_world) == 0)
            result = 6;
    }
    return result;
}

// @f4 0x14256ec00  bsplatform/BSUserContent.cpp:817
namespace ns_BSPlatform_BSCreation_GetDetailedImageURL {
extern const char str_empty[];  // an empty string

struct Entry {
    const char* name;
    void* data;
    void* value;
};

// Returns the name of entry `index` of the 0x18-byte entry table at +0x60; the empty string for a missing name or an
// index past the count at +0x70.
const char* BSPlatform_BSCreation_GetDetailedImageURL(char* object, uint32_t auiImage)
{
    const char* name = str_empty;
    if (auiImage < *reinterpret_cast<uint32_t*>(object + 0x70)) {
        const char* entry = (*reinterpret_cast<Entry**>(object + 0x60))[auiImage].name;
        if (entry) {
            name = entry;
        }
    }
    return name;
}
}   // namespace ns_BSPlatform_BSCreation_GetDetailedImageURL

// @f4 0x14256ec30  bsplatform/BSUserContent.cpp:834
namespace ns_BSPlatform_BSCreation_GetDetailedImageSize {
struct Entry {
    void* key;
    void* data;
    void* value;
};

// Returns the value (+0x10) of entry `index` of the 0x18-byte entry table at +0x60, or null past the count at +0x70.
void* BSPlatform_BSCreation_GetDetailedImageSize(char* object, uint32_t auiImage)
{
    if (auiImage < *reinterpret_cast<uint32_t*>(object + 0x70)) {
        return (*reinterpret_cast<Entry**>(object + 0x60))[auiImage].value;
    }
    return 0;
}
}   // namespace ns_BSPlatform_BSCreation_GetDetailedImageSize

// @f4 0x14256ec50  bsplatform/BSUserContent.cpp:850
namespace ns_BSPlatform_BSCreation_AddCategory {
extern const char str_empty[];      // empty string

struct Entry
{
    const char* name;       // 0x00
    void* extra;            // 0x08
};

struct List
{
    char unknown[1];
};

void BSTArray_begin_MainMenu_ModManager(List* list, Entry** begin);
Entry** BSTArray_end_MainMenu_ModManager(List* list, Entry** end);
void BSTArray_Add_BSUserContent(List* list, const char* name);

class BSCreation
{
public:
    void BSPlatform_BSCreation_AddCategory(const char* name);

    char pad00[0x80];
    List names;               // 0x80
};

// Adds the name to the list unless an entry with the same name (case-insensitive) exists.
void BSCreation::BSPlatform_BSCreation_AddCategory(const char* name)
{
    if (name && *name)
    {
        Entry* first;
        Entry* end;
        BSTArray_begin_MainMenu_ModManager(&names, &first);
        Entry** last = BSTArray_end_MainMenu_ModManager(&names, &end);
        Entry* it = first;
        while (it != *last)
        {
            const char* entryName = it->name ? it->name : "";
            if (_stricmp(entryName, name) == 0)
                return;
            ++it;
            last = BSTArray_end_MainMenu_ModManager(&names, &end);
        }
        BSTArray_Add_BSUserContent(&names, name);
    }
}
}   // namespace ns_BSPlatform_BSCreation_AddCategory

// @f4 0x14256ed00  bsplatform/BSUserContent.cpp:876
namespace ns_BSPlatform_BSCreation_RemoveCategory {
struct CategoryString {
    char* text;
    uint16_t length;
    uint16_t capacity;
    uint32_t unk0c;
};

struct CategoriesArray {
    uint64_t unk00;
    uint64_t unk08;
};

struct BSCreation {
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
    CategoriesArray categories;
    void RemoveCategory(const char* category);
};

void BSTArray_begin_MainMenu_ModManager(CategoriesArray* array, CategoryString** beginOut);
CategoryString** BSTArray_end_MainMenu_ModManager(CategoriesArray* array, CategoryString** endOut);
void BSTArray_RemoveAt_BSStringT(CategoriesArray* array, CategoryString** end, CategoryString** iter);

// src: PC_PDB_2019 0x14256ed00
void BSCreation::RemoveCategory(const char* category)
{
    if (!category || !*category)
        return;

    CategoriesArray* categories = &this->categories;
    CategoryString* iterator;
    CategoryString* end;
    BSTArray_begin_MainMenu_ModManager(categories, &iterator);
    CategoryString** endPtr = BSTArray_end_MainMenu_ModManager(categories, &end);

    CategoryString* current = iterator;
    while (current != *endPtr) {
        char* text = current->text;
        if (_stricmp(text ? text : "", category) == 0) {
            iterator = current;
            BSTArray_RemoveAt_BSStringT(categories, &end, &iterator);
            return;
        }
        ++current;
        endPtr = BSTArray_end_MainMenu_ModManager(categories, &end);
    }
}
}   // namespace ns_BSPlatform_BSCreation_RemoveCategory

// @f4 0x14256edc0  bsplatform/BSUserContent.cpp:895
namespace ns_BSPlatform_BSCreation_GetCategories {
struct BSCreation;

struct BSCreation
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
    void GetCategories();
};

void BSTArray_CopyTo_BSStringT(void*);

void BSCreation::GetCategories()
{
    BSTArray_CopyTo_BSStringT(&m80);
}
}   // namespace ns_BSPlatform_BSCreation_GetCategories

// @f4 0x14256edd0  bsplatform/BSUserContent.cpp:903
namespace ns_BSPlatform_BSCreation_ClearCategories {
void operator_delete_array(void* block) throw();

struct BSStringT
{
    ~BSStringT() throw() { Free(); }
    void Free() throw() { if (pString) { operator_delete_array(pString); pString = 0; } }
    char* pString;
    uint16_t sLen;
};

template <class T>
struct BSTArrayOf : BSTArrayHeapAllocator, BSTArrayBase
{
    void Clear() throw()
    {
        if (data)
        {
            T* items = (T*)data;
            for (uint32_t i = 0; i < size; i++)
                items[i].~T();
            Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {
class BSCreation
{
public:
    void ClearCategories();
    char pad[0x80];
    BSTArrayOf<BSStringT> Categories;
};

// src: PC_PDB_2019 0x14256edd0
void BSCreation::ClearCategories()
{
    BSTArrayOf<BSStringT>* array = &Categories;
    BSStringT* items = (BSStringT*)array->data;
    if (items)
    {
        uint32_t n = array->size;
        if (n != 0)
        {
            size_t count = n;
            for (BSStringT* it = items; count != 0; --count, ++it)
                it->~BSStringT();
        }
        array->Deallocate();
        array->size = 0;
    }
}
}
}   // namespace ns_BSPlatform_BSCreation_ClearCategories

// @f4 0x14256ee40  bsplatform/BSUserContent.cpp:912
namespace ns_BSPlatform_BSCreation_SetContentIdString {
struct BSFixedString;
void BSStringT_char_1_DynamicMemoryManagementPol_Set(BSFixedString* string, const char* text, bool caseSensitive);

struct BSCreation {
    void BSPlatform_BSCreation_SetContentIdString(const char* text);

    uint8_t unk00[0x98];
    uint8_t name[0x10];
    int32_t value;
};

// Stores the text and its integer value.
void BSCreation::BSPlatform_BSCreation_SetContentIdString(const char* apContentId) {
    if (apContentId && *apContentId) {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(reinterpret_cast<BSFixedString*>(name), apContentId, false);
        value = static_cast<int32_t>(_strtoi64(apContentId, 0, 10));
    } else {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(reinterpret_cast<BSFixedString*>(name), "", false);
        value = 0;
    }
}
}   // namespace ns_BSPlatform_BSCreation_SetContentIdString

// @f4 0x14256eec0  bsplatform/BSUserContent.cpp:930
struct Unknown
{
    uint8_t unknown000[0xd8];
    uint32_t unknown0d8;
    uint32_t unknown0dc;
    uint8_t unknown0e0[8];
    uint64_t unknown0e8;
};

bool BSPlatform_BSCreation_IsDownloadable(Unknown* object)
{
    bool result = false;
    if (object->unknown0d8 != -1 && object->unknown0dc != -1 && object->unknown0e8 > 0)
        result = true;
    return result;
}

// @f4 0x14256eef0  bsplatform/BSUserContent.cpp:946
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPlatform_BSCreation_SetCreation {
#define BSTARRAY_SPECIAL_MEMBERS

extern const char str_empty[];
template <class Char, int Max, class Policy> class BSStringT {
public:
  Char *pString;
  unsigned short sLen, sMaxLen;
  int SPrintF(const Char *apFormat, ...);
  bool Set(const Char *apString, size_t auiMaxLen = 0);
  BSStringT(const Char *text) : pString(0), sLen(0), sMaxLen(0) { Set(text); }
  ~BSStringT() {
    if (pString)
      delete[] pString;
  }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace bnet {
enum Platform : int;
template <int N> class FixedString {
public:
  std::vector<char> m_dynamicBuffer;
  size_t m_length;
  char m_buffer[N];
  const char *c_str() const { return m_dynamicBuffer.capacity() ? m_dynamicBuffer.data() : m_buffer; }
};

template <class T, int N> class FixedVector {
public:
  std::vector<T> m_dynamicBuffer;
  size_t m_length;
  T m_buffer[N];
  const T *cbegin() const { return m_dynamicBuffer.empty() ? m_buffer : m_dynamicBuffer.data(); }
};

class MediaImageFile {
public:
  FixedString<300> m_url;
  int m_format;
  uint64_t m_fileSize;
  int m_size;
  size_t m_width, m_height;
};
class MediaImage {
public:
  FixedString<70> m_name;
  FixedVector<MediaImageFile, 3> m_files;
};
namespace VCCS {
class Price {
public:
  unsigned m_id;
  uint64_t m_amount, m_originalAmount;
  bool m_isOnSale;
};
} // namespace VCCS
class UgcContent {
public:
  FixedString<10> m_contentId;
  FixedString<128> m_name;
  FixedString<512> m_description;
  FixedString<128> m_product;
  FixedString<33> m_published, m_updated;
  FixedVector<FixedString<64>, 40> m_categories;
  FixedVector<FixedString<10>, 16> m_requiredMods;
  FixedVector<FixedString<128>, 16> m_requiredDlc;
  FixedString<50> m_language;
  FixedVector<Platform, 10> m_platforms;
  int m_entitlementId;
  FixedString<40> m_authorId;
  FixedString<64> m_username;
  int m_projectId, m_branchId, m_version;
  uint64_t m_fileSize;
  FixedString<256> m_urlPreview;
  uint64_t m_previewSize;
  int m_viewCount, m_followerCount, m_likeCount;
  float m_rating;
  int m_ratingCount;
  bool m_isPublished, m_isSubscribed, m_isPublic, m_canBeMarkedPublic;
  FixedString<33> m_canBeMarkedPublicDate;
  bool m_isWip;
  int m_downloadCount, m_weekDownloadCount;
  bool m_isBrief;
  FixedVector<MediaImage, 10> m_mediaImages;
  char linksNotesPlatforms[34608 - 21760];
  bool m_cc_isCreationClubContent;
  unsigned m_cc_catalogItemId;
  struct {
    void *data, *local;
    size_t capacity, length;
    char prices[14464];
  } m_priceList;
  bool m_isBundle;
  const VCCS::Price *GetPrice(const char *externalCurrencyId) const;
};
} // namespace bnet
// The shared end routine here receives the image vector. The loop advances by one image per step.
extern const bnet::MediaImage *bnet_impl_FixedVector_cend_MediaImage(const bnet::FixedVector<bnet::MediaImage, 10> *);
// The category loop advances by one fixed string per step.
extern const bnet::FixedString<64> *bnet_impl_FixedVector_cend_64_40(const bnet::FixedVector<bnet::FixedString<64>, 40> *);
// The call passes an image and two selectors and reads the URL and file size from its result.
extern const bnet::MediaImageFile *bnet_MediaImage_FindFile(const bnet::MediaImage *, int, int);

template <class T> static inline void Reserve(BSTArray<T, BSTArrayHeapAllocator> &array, unsigned count) {
  array.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array), array.capacity, count,
                     sizeof(T));
}

// The category array precedes the string argument.
extern unsigned BSTArray_Add_BSUserContent(BSTArray<BSString, BSTArrayHeapAllocator> *, const char *);
extern const char *BSPlatform_GetVirtualCurrencyId();
namespace BSPlatform {
enum BNetPlatform : int;
BNetPlatform GetBNetPlatform(bnet::Platform aPlatform);

class BNetImage {
public:
  BSString sImageURL;
  uint64_t uiImageSize;
  BNetImage(const char *url, uint64_t size) : sImageURL(url), uiImageSize(size) {}
};
// The array precedes the temporary image passed for insertion.
extern unsigned BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_Add_BSUserContent(BSTArray<BNetImage, BSTArrayHeapAllocator> *self, BNetImage &&amValue);
class BSCreation {
public:
  bool bIsBrief, bIsOwned, bIsBundle;
  BSString sTitle, sDescription, sAuthorName, sAuthorEmail;
  BNetImage PreviewImage;
  BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;
  BNetPlatform Platform;
  BSTArray<BSString, BSTArrayHeapAllocator> Categories;
  BSString sContentId;
  int iContentId, iEntitlementId;
  BSString sCatalogItemId;
  bool bIsPublished, bIsPublic;
  BSString sLastUpdated;
  int iProjectId, iBranchId, iVersion;
  uint64_t uiFileSize;
  bool bOnSale;
  unsigned uiPriceId;
  uint64_t uiOriginalPrice, uiCurrentPrice;
  void Clear();
  void SetCreation(const bnet::UgcContent &arContent);
};
// src: PC_PDB_2019 0x14256eef0
void BSCreation::SetCreation(const bnet::UgcContent &arContent) {
  Clear();
  if (!arContent.m_cc_isCreationClubContent)
    return;
  bIsBrief = arContent.m_isBrief;
  bIsOwned = arContent.m_isSubscribed;
  bIsBundle = arContent.m_isBundle;
  sTitle.Set(arContent.m_name.c_str());
  sDescription.Set(arContent.m_description.c_str());
  sAuthorName.Set(arContent.m_username.c_str());
  sAuthorEmail.Set(str_empty);
  if (arContent.m_urlPreview.m_length) {
    PreviewImage.sImageURL.Set(arContent.m_urlPreview.c_str());
    PreviewImage.uiImageSize = arContent.m_previewSize;
  }
  if (arContent.m_platforms.m_length > 0)
    Platform = GetBNetPlatform(arContent.m_platforms.cbegin()[0]);
  for (auto it = arContent.m_categories.cbegin(); it != bnet_impl_FixedVector_cend_64_40(&arContent.m_categories); ++it)
    BSTArray_Add_BSUserContent(&Categories, it->c_str());
  const auto &catalogItemId = arContent.m_cc_catalogItemId;
  const auto &entitlementId = arContent.m_entitlementId;
  const char *id = arContent.m_contentId.c_str();
  if (id && *id) {
    sContentId.Set(id);
    iContentId = int(_strtoi64(id, 0, 10));
  } else {
    sContentId.Set(str_empty);
    iContentId = 0;
  }
  iEntitlementId = entitlementId;
  sCatalogItemId.SPrintF("%d", static_cast<int>(catalogItemId));
  bIsPublished = arContent.m_isPublished;
  bIsPublic = arContent.m_isPublic;
  sLastUpdated.Set(arContent.m_updated.c_str());
  iProjectId = arContent.m_projectId;
  iBranchId = arContent.m_branchId;
  iVersion = arContent.m_version;
  uiFileSize = arContent.m_fileSize;
  if (arContent.m_priceList.length > 0) {
    const bnet::VCCS::Price *price = arContent.GetPrice(BSPlatform_GetVirtualCurrencyId());
    if (price) {
      bOnSale = price->m_isOnSale;
      uiPriceId = price->m_id;
      uiOriginalPrice = price->m_originalAmount;
      uiCurrentPrice = price->m_amount;
    }
  }
  if (!arContent.m_isBrief) {
    const auto &images = arContent.m_mediaImages;
    Reserve(DetailedImages, unsigned(images.m_length));
    for (auto it = images.cbegin(); it != bnet_impl_FixedVector_cend_MediaImage(&images); ++it) {
      if (strcmp(it->m_name.c_str(), "preview") == 0)
        continue;
      const bnet::MediaImageFile *file = bnet_MediaImage_FindFile(it, 0, 1);
      if (file) {
        const uint64_t size = file->m_fileSize;
        BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_Add_BSUserContent(&DetailedImages, BNetImage(file->m_url.c_str(), size));
      }
    }
  }
}
} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSCreation_SetCreation
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14256f2e0  bsplatform/BSUserContent.cpp:1036
namespace ns_BSPlatform_BSCreation_Clear {
extern bool BSStringT_char_1_DynamicMemoryManagementPol_Set(void *, const char *, size_t);
extern void operator_delete_array(void *) throw();
extern const char str_empty[];

template <class Char, int MaxLength> class DynamicMemoryManagementPol {};
template <class Char, int MaxLength, template <class, int> class Policy>
class BSStringT : public Policy<Char, MaxLength> {
public:
  char *pString;
  unsigned short sLen, sMaxLen;
  void clear() { BSStringT_char_1_DynamicMemoryManagementPol_Set(this, str_empty, 0); }
  ~BSStringT() {
    if (pString) {
      operator_delete_array(pString);
      pString = 0;
    }
  }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> ContentString;
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  __forceinline void Clear() {
    if (data) {
      unsigned count = size;
      if (count) {
        T *item = static_cast<T *>(data);
        for (unsigned i = 0; i < count; ++i)
          item[i].~T();
      }
      Deallocate();
      size = 0;
    }
  }
};
namespace BSPlatform {
enum BNetPlatform {
  BNET_PLATFORM_INVALID = -1
};
BNetPlatform GetCurrentPlatform();
struct BNetImage {
  ContentString sImageURL;
  unsigned __int64 uiImageSize;
  void clear() {
    sImageURL.clear();
    uiImageSize = 0;
  }
};
class BSCreation {
public:
  bool bIsBrief;
  bool bIsOwned;
  bool bIsBundle;
  ContentString sTitle;
  ContentString sDescription;
  ContentString sAuthorName;
  ContentString sAuthorEmail;
  BNetImage PreviewImage;
  BSTArray<BNetImage> DetailedImages;
  BNetPlatform Platform;
  BSTArray<ContentString> Categories;
  ContentString sContentId;
  int iContentId;
  int iEntitlementId;
  ContentString sCatalogItemId;
  bool bIsPublished;
  bool bIsPublic;
  ContentString sLastUpdated;
  int iProjectId;
  int iBranchId;
  int iVersion;
  unsigned __int64 uiFileSize;
  bool bOnSale;
  unsigned int uiPriceId;
  unsigned __int64 uiOriginalPrice;
  unsigned __int64 uiCurrentPrice;
  void Clear();
};

// src: PC_PDB_2019 0x14256f2e0
void BSCreation::Clear() {
  bIsBrief = false;
  bIsOwned = false;
  bIsBundle = false;
  sTitle.clear();
  sDescription.clear();
  sAuthorName.clear();
  sAuthorEmail.clear();
  PreviewImage.clear();
  DetailedImages.Clear();
  Platform = GetCurrentPlatform();
  Categories.Clear();
  sContentId.clear();
  iContentId = 0;
  iEntitlementId = 0;
  sCatalogItemId.clear();
  bIsPublished = false;
  bIsPublic = false;
  sLastUpdated.clear();
  iProjectId = -1;
  iBranchId = -1;
  iVersion = -1;
  uiFileSize = 0;
  bOnSale = false;
  uiPriceId = 0;
  uiOriginalPrice = 0;
  uiCurrentPrice = 0;
}
} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSCreation_Clear

// @f4 0x14256f4a0  bsplatform/BSUserContent.cpp:1080
namespace ns_BSPlatform_BSCreation_operator_assign {
// src: PDB 1.10.155 (function name; members, the string's and the array's members, the enum, parameter names)
// src: RTTI (BSPlatform::BSCreation, BSPlatform::BNetImage, BSTArray, BSStringT, DynamicMemoryManagementPol)
// Private stand-ins until include/ has these types.

template <class Character, int MaxLength>
class DynamicMemoryManagementPol
{
};

template <class Character, int MaxLength, template <class, int> class MemoryPolicy>
class BSStringT : private MemoryPolicy<Character, MaxLength>
{
public:
    bool Set(const Character* apString, unsigned __int64 auiLength);

    const Character* QString() const { return pString ? pString : ""; }

    BSStringT& operator=(const BSStringT& arString)
    {
        Set(arString.QString(), 0);
        return *this;
    }

    Character* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

template <class Item, class HeapAllocator>
class BSTArray : protected HeapAllocator, public BSTArrayBase
{
public:
    template <class DestItem, class DestHeapAllocator>
    bool CopyTo(BSTArray<DestItem, DestHeapAllocator>& arDest) const;

    const BSTArray& operator=(const BSTArray& arArray)
    {
        arArray.CopyTo(*this);
        return *this;
    }
};

namespace BSPlatform
{
    enum BNetPlatform
    {
        BNET_WINDOWS = 0,
        BNET_PS4 = 1,
        BNET_XB1 = 2
    };

    class BNetImage
    {
    public:
        BSStringT<char, -1, DynamicMemoryManagementPol> sImageURL;
        unsigned __int64 uiImageSize;
    };

    class BSCreation
    {
    public:
        BSCreation& operator=(const BSCreation& rhs);

        bool bIsBrief;
        bool bIsOwned;
        bool bIsBundle;
        BSStringT<char, -1, DynamicMemoryManagementPol> sTitle;
        BSStringT<char, -1, DynamicMemoryManagementPol> sDescription;
        BSStringT<char, -1, DynamicMemoryManagementPol> sAuthorName;
        BSStringT<char, -1, DynamicMemoryManagementPol> sAuthorEmail;
        BNetImage PreviewImage;
        BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;
        BNetPlatform Platform;
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> Categories;
        BSStringT<char, -1, DynamicMemoryManagementPol> sContentId;
        int iContentId;
        int iEntitlementId;
        BSStringT<char, -1, DynamicMemoryManagementPol> sCatalogItemId;
        bool bIsPublished;
        bool bIsPublic;
        BSStringT<char, -1, DynamicMemoryManagementPol> sLastUpdated;
        int iProjectId;
        int iBranchId;
        int iVersion;
        unsigned __int64 uiFileSize;
        bool bOnSale;
        unsigned int uiPriceId;
        unsigned __int64 uiOriginalPrice;
        unsigned __int64 uiCurrentPrice;
    };

    // Copies every field of another creation (a user-content entry of the Bethesda.net catalog) into this one.
    BSCreation& BSCreation::operator=(const BSCreation& rhs)
    {
        if (this != &rhs)
        {
            bIsBrief = rhs.bIsBrief;
            bIsOwned = rhs.bIsOwned;
            bIsBundle = rhs.bIsBundle;
            sTitle = rhs.sTitle;
            sDescription = rhs.sDescription;
            sAuthorName = rhs.sAuthorName;
            sAuthorEmail = rhs.sAuthorEmail;
            PreviewImage = rhs.PreviewImage;
            DetailedImages = rhs.DetailedImages;
            Platform = rhs.Platform;
            Categories = rhs.Categories;
            sContentId = rhs.sContentId;
            iContentId = rhs.iContentId;
            iEntitlementId = rhs.iEntitlementId;
            sCatalogItemId = rhs.sCatalogItemId;
            bIsPublished = rhs.bIsPublished;
            bIsPublic = rhs.bIsPublic;
            sLastUpdated = rhs.sLastUpdated;
            iProjectId = rhs.iProjectId;
            iBranchId = rhs.iBranchId;
            iVersion = rhs.iVersion;
            uiFileSize = rhs.uiFileSize;
            bOnSale = rhs.bOnSale;
            uiPriceId = rhs.uiPriceId;
            uiOriginalPrice = rhs.uiOriginalPrice;
            uiCurrentPrice = rhs.uiCurrentPrice;
        }
        return *this;
    }
}
}   // namespace ns_BSPlatform_BSCreation_operator_assign

// @f4 0x14256f6c0  bsplatform/BSUserContent.cpp:1128
namespace ns_BSPlatform_BSSearchParams_AddCategory {
extern const char str_empty[];      // empty string

struct Entry
{
    const char* name;       // 0x00
    void* extra;            // 0x08
};

struct List
{
    char unknown[1];
};

void BSTArray_begin_MainMenu_ModManager(List* list, Entry** begin);
Entry** BSTArray_end_MainMenu_ModManager(List* list, Entry** end);
void BSTArray_Add_BSUserContent(List* list, const char* name);

class BSSearchParams
{
public:
    void BSPlatform_BSSearchParams_AddCategory(const char* name);

    char pad00[0x30];
    List Categories;               // 0x30
};

// Adds the name to the list unless an entry with the same name (case-insensitive) exists.
void BSSearchParams::BSPlatform_BSSearchParams_AddCategory(const char* name)
{
    if (name && *name)
    {
        Entry* first;
        Entry* end;
        BSTArray_begin_MainMenu_ModManager(&Categories, &first);
        Entry** last = BSTArray_end_MainMenu_ModManager(&Categories, &end);
        Entry* it = first;
        while (it != *last)
        {
            const char* entryName = it->name ? it->name : "";
            if (_stricmp(entryName, name) == 0)
                return;
            ++it;
            last = BSTArray_end_MainMenu_ModManager(&Categories, &end);
        }
        BSTArray_Add_BSUserContent(&Categories, name);
    }
}
}   // namespace ns_BSPlatform_BSSearchParams_AddCategory

// @f4 0x14256f770  bsplatform/BSUserContent.cpp:1154
namespace ns_BSPlatform_BSSearchParams_GetCategories {
struct BSSearchParams;

struct BSSearchParams
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    void GetCategories();
};

void BSTArray_CopyTo_BSStringT(void*);

void BSSearchParams::GetCategories()
{
    BSTArray_CopyTo_BSStringT(&m30);
}
}   // namespace ns_BSPlatform_BSSearchParams_GetCategories

// @f4 0x14256f780  bsplatform/BSUserContent.cpp:1162
namespace ns_BSPlatform_BSSearchParams_ClearCategories {
struct BSSearchParams;
struct Object2;
struct Object3;

struct BSSearchParams
{
    uint8_t pad0[0x30];
    void* Categories_pBuffer; // +0x30
    void ClearCategories();
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

struct Object3
{
    void* m0; // +0x0
};

void operator_delete_array(void*);
void BSTArrayHeapAllocator_Deallocate(Object2*);

void BSSearchParams::ClearCategories()
{
    Object3* value7 = (Object3*)Categories_pBuffer;
    Object2* value8 = (Object2*)&Categories_pBuffer;
    if (Categories_pBuffer != 0)
    {
        Object2* sub = (Object2*)&Categories_pBuffer;
        Object3* value6 = (Object3*)Categories_pBuffer;
        if (sub->m10 != 0)
        {
            void* value2 = Categories_pBuffer;
            int value3 = sub->m10;
            Object3* cur = (Object3*)value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                if (cur->m0 != 0)
                {
                    operator_delete_array(cur->m0);
                    cur->m0 = 0;
                }
                cur = (Object3*)((uint8_t*)cur + 0x10);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value7 = value6;
        value8 = sub;
    }
}
}   // namespace ns_BSPlatform_BSSearchParams_ClearCategories

// @f4 0x14256f7f0  bsplatform/BSUserContent.cpp:1170
namespace ns_BSPlatform_BSSearchParams_Clear {
extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* self, const char* name, uint32_t flags);
extern "C" void BSPlatform_BSSearchParams_ClearCategories(void* self);
extern "C" const char str_empty;

extern "C" void BSPlatform_BSSearchParams_Clear(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<uint64_t*>(p) = 0;
    *reinterpret_cast<uint32_t*>(p + 8) = 0;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(p + 0x10, &str_empty, 0);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(p + 0x20, &str_empty, 0);
    BSPlatform_BSSearchParams_ClearCategories(p);
}
}   // namespace ns_BSPlatform_BSSearchParams_Clear

// @f4 0x14256f840  bscore/BSTArray.inl:629
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_Add_BSUserContent {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor's vtable reset after the addition).
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14256f840 (function name, parameter name)
// src: PDB 1.10.155 (class, base, member, method and parameter names, layouts)

// The heap allocator's accessors, which BSTArray.h declares, with the bodies of the game's own copies
// (0x140011fe0, 0x1400248d0); the game's code inlines them.// src: PDB 1.10.155 (the string's memory policy, an empty base)
template <class Character, int MaxLength>
class DynamicMemoryManagementPol
{
};

// src: PDB 1.10.155 (base, members, the constructor from a string, the destructor and Set with their parameters);
// the constructor with the body of the game's own copy 0x140156dd0; a private stand-in until include/ has it
template <class Character, int MaxLength, template <class, int> class MemoryPolicy>
class BSStringT : private MemoryPolicy<Character, MaxLength>
{
public:
    BSStringT(const Character* apString) : pString(0), sLen(0), sMaxLen(0) { Set(apString, 0); }
    ~BSStringT();

    bool Set(const Character* apString, unsigned __int64 auiMaxLen);

private:
    Character* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize and Add with its parameter); the
// inline member with its body as the template defines it
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    template <class ItemArgument>
    unsigned int Add(ItemArgument aP0);

private:
    template <class ItemArgument>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, ItemArgument aP0)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T(aP0);
            ++item;
        }
    }
};

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member template; the body is the template's for this element and argument. A slot is added at
// the end (growing the block when it is full) and the new string is built in it from the given text; the slot's
// index is returned, or 0xFFFFFFFF when nothing could be added.
template <>
template <>
unsigned int BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::Add<const char*>(
    const char* aP0)
{
    unsigned int index = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), QAllocSize(),
                                          sizeof(BSStringT<char, -1, DynamicMemoryManagementPol>));
    if (index != 0xFFFFFFFF)
        ConstructItems<const char*>(index, 1, aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_BSUserContent
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14256f8e0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSUserContent {

template <class Char, int N, class Pol>
class BSStringT
{
public:
    BSStringT(const Char* s) : pString(0), sLen(0) { Set(s, 0); }
    bool Set(const Char* s, size_t maxLen);

    Char* pString;      // 0x00
    uint32_t sLen;      // 0x08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
private:
    template <class U>
    void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, U aP0);
};

// src: PC_PDB_2019 0x14256f8e0
template <class T, class Allocator>
template <class U>
void BSTArray<T, Allocator>::ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, U aP0)
{
    T* ploc = (T*)this->data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        new (ploc) T(aP0);
        ++ploc;
    }
}

template void BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::ConstructItems<const char*>(uint32_t, uint32_t, const char*);
}   // namespace ns_BSTArray_ConstructItems_BSUserContent

// @f4 0x14256f970  bscore/BSTArray.inl:166
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_CopyTo_BSStringT {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T, int N, class Policy>
class BSStringT
{
public:
    bool Set(const char* apString, unsigned __int64 auiLength);

    BSStringT& operator=(const BSStringT& arOther)
    {
        Set(arOther.pString ? arOther.pString : "", 0);
        return *this;
    }

    char* pString;
    uint16_t usLength;
    uint16_t usMaxLength;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator() : pCurrent(0) {}

    const T* pCurrent;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> BSTArray_begin_CreationClubMenu() const;
    BSTArrayConstIterator<T> end() const;
    bool SetSize(uint32_t auiSize);
    uint32_t Add(const T& arItem);

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    bool Reserve(uint32_t auiCount)
    {
        if (Allocator::capacity < auiCount)
            return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, auiCount, sizeof(T));
        return true;
    }

    template <class U, class DestAlloc>
    bool CopyTo(BSTArray<U, DestAlloc>& arDestArray) const;
};

struct BSStringArrayIter {
    const BSString* p;
    BSStringArrayIter(const BSString* ptr) : p(ptr) {}
    bool operator!=(const BSStringArrayIter& o) const { return p != o.p; }
    BSStringArrayIter& operator++() { ++p; return *this; }
    const BSString& operator*() const { return *p; }
};

// src: PC_PDB_2019 0x14256f970
template <>
template <>
bool BSTArray<BSString, BSTArrayHeapAllocator>::CopyTo<BSString, BSTArrayHeapAllocator>(BSTArray<BSString, BSTArrayHeapAllocator>& arDestArray) const
{
    if (arDestArray.size >= size)
    {
        uint32_t index = 0;
        BSTArrayConstIterator<BSString> itObj = BSTArray_begin_CreationClubMenu();
        BSTArrayConstIterator<BSString> lastObj = end();
        for (BSStringArrayIter it(itObj.pCurrent), last(lastObj.pCurrent); it != last; ++it)
        {
            arDestArray[index++] = *it;
        }
        arDestArray.SetSize(size);
    }
    else
    {
        if (!arDestArray.Reserve(size))
            return false;

        uint32_t oldSize = arDestArray.size;
        uint32_t index = 0;
        BSTArrayConstIterator<BSString> itObj = BSTArray_begin_CreationClubMenu();
        BSTArrayConstIterator<BSString> lastObj = end();
        for (BSStringArrayIter it(itObj.pCurrent), last(lastObj.pCurrent); it != last; ++it)
        {
            if (index < oldSize)
            {
                arDestArray[index++] = *it;
            }
            else
            {
                arDestArray.Add(*it);
            }
        }
    }

    return true;
}
}   // namespace ns_BSTArray_CopyTo_BSStringT
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14256fae0  bscore/BSTArray.inl:166
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_CopyTo_BNetImage {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T, int N, class Policy>
class BSStringT
{
public:
    bool Set(const char* apString, unsigned __int64 auiLength);

    BSStringT& operator=(const BSStringT& arOther)
    {
        Set(arOther.pString ? arOther.pString : "", 0);
        return *this;
    }

    char* pString;
    uint16_t usLength;
    uint16_t usMaxLength;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform
{
class BNetImage
{
public:
    BSString kURL;
    uint64_t unk10;
};
}

template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator() : pCurrent(0) {}

    const T* pCurrent;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_begin() const;
    BSTArrayConstIterator<T> end() const;
    bool SetSize(uint32_t auiSize);
    uint32_t Add(const T& arItem);

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    bool Reserve(uint32_t auiCount)
    {
        if (Allocator::capacity < auiCount)
            return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, auiCount, sizeof(T));
        return true;
    }

    template <class U, class DestAlloc>
    bool CopyTo(BSTArray<U, DestAlloc>& arDestArray) const;
};

struct BNetImageArrayIter {
    const BSPlatform::BNetImage* p;
    BNetImageArrayIter(const BSPlatform::BNetImage* ptr) : p(ptr) {}
    bool operator!=(const BNetImageArrayIter& o) const { return p != o.p; }
    BNetImageArrayIter& operator++() { ++p; return *this; }
    const BSPlatform::BNetImage& operator*() const { return *p; }
};

// src: PC_PDB_2019 0x14256fae0
template <>
template <>
bool BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::CopyTo<BSPlatform::BNetImage, BSTArrayHeapAllocator>(BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>& arDestArray) const
{
    if (arDestArray.size >= size)
    {
        uint32_t index = 0;
        BSTArrayConstIterator<BSPlatform::BNetImage> itObj = BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_begin();
        BSTArrayConstIterator<BSPlatform::BNetImage> lastObj = end();
        for (BNetImageArrayIter it(itObj.pCurrent), last(lastObj.pCurrent); it != last; ++it)
        {
            arDestArray[index++] = *it;
        }
        arDestArray.SetSize(size);
    }
    else
    {
        if (!arDestArray.Reserve(size))
            return false;

        uint32_t oldSize = arDestArray.size;
        uint32_t index = 0;
        BSTArrayConstIterator<BSPlatform::BNetImage> itObj = BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_begin();
        BSTArrayConstIterator<BSPlatform::BNetImage> lastObj = end();
        for (BNetImageArrayIter it(itObj.pCurrent), last(lastObj.pCurrent); it != last; ++it)
        {
            if (index < oldSize)
            {
                arDestArray[index++] = *it;
            }
            else
            {
                arDestArray.Add(*it);
            }
        }
    }

    return true;
}
}   // namespace ns_BSTArray_CopyTo_BNetImage
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14256fc90  bscore/BSTArray.inl:166
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_CopyTo_ReleaseNote {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSPlatform
{
    namespace BSUserContent
    {
        class ReleaseNote
        {
        public:
            ReleaseNote& operator=(const ReleaseNote& arOther);
            char pad00[0x58];
        };
    }
}


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayConstIterator<T> const_iterator;

    const_iterator BSTArray_begin_BSPlatform() const;   // begin()
    const_iterator end() const;
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x14256fc90
template <>
template <>
bool BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>::CopyTo<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>(BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>& arDestArray) const
{
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        {
            const const_iterator& rBegin = BSTArray_begin_BSPlatform();
            const const_iterator& rEnd = end();
            for (const_iterator kIter = rBegin, kEnd = rEnd; kIter != kEnd; ++kIter)
                arDestArray[uiIndex++] = *kIter;
        }
        arDestArray.SetSize(size);
        return true;
    }

    const uint32_t uiCapacity = arDestArray.capacity;
    if (uiCapacity < size)
    {
        const bool bAllocated = arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSPlatform::BSUserContent::ReleaseNote));
        if (!bAllocated)
            return bAllocated;
    }

    const uint32_t uiDestSize = arDestArray.size;
    uint32_t uiIndex = 0;
    {
        const const_iterator& rBegin = BSTArray_begin_BSPlatform();
        const const_iterator& rEnd = end();
        for (const_iterator kIter = rBegin, kEnd = rEnd; kIter != kEnd; ++kIter)
        {
            if (uiIndex < uiDestSize)
                arDestArray[uiIndex++] = *kIter;
            else
                arDestArray.Add(*kIter);
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_ReleaseNote
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14256fde0  bscore/BSTArray.inl:166
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_CopyTo_BNetPlatform {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSPlatform {
    enum BNetPlatform {
        kNone = 0
    };
}

struct BNetPlatformConstIter {
    const BSPlatform::BNetPlatform* p;
    BNetPlatformConstIter() : p(0) {}
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BNetPlatformConstIter BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_begin_MainMenu_ModManager() const;
    BNetPlatformConstIter BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_MainMenu_ModManager() const;
    bool BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_SetSize(uint32_t newSize);

    BNetPlatformConstIter begin() const { return BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_begin_MainMenu_ModManager(); }
    BNetPlatformConstIter end() const { return BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_MainMenu_ModManager(); }

    T& operator[](uint32_t index)
    {
        return static_cast<T*>(Allocator::data)[index];
    }

    bool Reserve(uint32_t count)
    {
        if (Allocator::capacity < count)
        {
            return BSTArrayBase::SetAllocSize(
                BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, count, sizeof(T));
        }
        return true;
    }

    void PushBack(const T& item)
    {
        uint32_t idx = BSTArrayBase::AddUninitialized(
            BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu)
        {
            new (&(*this)[idx]) T(item);
        }
    }

    template <class U, class DestAlloc>
    bool CopyTo(BSTArray<U, DestAlloc>& arDestArray) const;
};

// src: PC_PDB_2019 0x14256fde0
template <>
template <>
bool BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>::CopyTo<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>(
    BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>& arDestArray) const
{
    struct Iter {
        const BSPlatform::BNetPlatform* p;
        Iter(const BSPlatform::BNetPlatform* ptr) : p(ptr) {}
        bool operator!=(const Iter& o) const { return p != o.p; }
        Iter& operator++() { ++p; return *this; }
        const BSPlatform::BNetPlatform& operator*() const { return *p; }
    };

    if (arDestArray.size >= size)
    {
        uint32_t index = 0;
        BNetPlatformConstIter itObj = begin();
        BNetPlatformConstIter lastObj = end();
        for (Iter it(itObj.p), last(lastObj.p); it != last; ++it)
        {
            arDestArray[index] = *it;
            ++index;
        }
        arDestArray.BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_SetSize(size);
    }
    else
    {
        if (!arDestArray.Reserve(size))
            return false;

        uint32_t oldSize = arDestArray.size;
        uint32_t index = 0;
        BNetPlatformConstIter itObj = begin();
        BNetPlatformConstIter lastObj = end();
        for (Iter it(itObj.p), last(lastObj.p); it != last; ++it)
        {
            if (index < oldSize)
            {
                arDestArray[index] = *it;
                ++index;
            }
            else
            {
                arDestArray.PushBack(*it);
            }
        }
    }

    return true;
}
}   // namespace ns_BSTArray_CopyTo_BNetPlatform
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14256ff60  bscore/BSTArray.inl:166
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_CopyTo_DLC {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSPlatform {
    namespace BSUserContent {
        enum DLC {
            kDLCNone = 0
        };
    }
}

struct BNetPlatformConstIter {
    const BSPlatform::BSUserContent::DLC* p;
    BNetPlatformConstIter() : p(0) {}
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BNetPlatformConstIter BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_begin_MainMenu_ModManager_2() const;
    BNetPlatformConstIter BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager_2() const;
    bool BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_SetSize(uint32_t newSize);

    BNetPlatformConstIter begin() const { return BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_begin_MainMenu_ModManager_2(); }
    BNetPlatformConstIter end() const { return BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager_2(); }

    T& operator[](uint32_t index)
    {
        return static_cast<T*>(Allocator::data)[index];
    }

    bool Reserve(uint32_t count)
    {
        if (Allocator::capacity < count)
        {
            return BSTArrayBase::SetAllocSize(
                BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, count, sizeof(T));
        }
        return true;
    }

    void PushBack(const T& item)
    {
        uint32_t idx = BSTArrayBase::AddUninitialized(
            BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu)
        {
            new (&(*this)[idx]) T(item);
        }
    }

    template <class U, class DestAlloc>
    bool CopyTo(BSTArray<U, DestAlloc>& arDestArray) const;
};

// src: PC_PDB_2019 0x14256ff60
template <>
template <>
bool BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>::CopyTo<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>(
    BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>& arDestArray) const
{
    struct Iter {
        const BSPlatform::BSUserContent::DLC* p;
        Iter(const BSPlatform::BSUserContent::DLC* ptr) : p(ptr) {}
        bool operator!=(const Iter& o) const { return p != o.p; }
        Iter& operator++() { ++p; return *this; }
        const BSPlatform::BSUserContent::DLC& operator*() const { return *p; }
    };

    if (arDestArray.size >= size)
    {
        uint32_t index = 0;
        BNetPlatformConstIter itObj = begin();
        BNetPlatformConstIter lastObj = end();
        for (Iter it(itObj.p), last(lastObj.p); it != last; ++it)
        {
            arDestArray[index] = *it;
            ++index;
        }
        arDestArray.BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_SetSize(size);
    }
    else
    {
        if (!arDestArray.Reserve(size))
            return false;

        uint32_t oldSize = arDestArray.size;
        uint32_t index = 0;
        BNetPlatformConstIter itObj = begin();
        BNetPlatformConstIter lastObj = end();
        for (Iter it(itObj.p), last(lastObj.p); it != last; ++it)
        {
            if (index < oldSize)
            {
                arDestArray[index] = *it;
                ++index;
            }
            else
            {
                arDestArray.PushBack(*it);
            }
        }
    }

    return true;
}
}   // namespace ns_BSTArray_CopyTo_DLC
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142570160  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_ctor_BSUserContent {
struct BSTArrayHeapAllocator_ctor_ : BSTArrayHeapAllocator
{
    BSTArrayHeapAllocator_ctor_();
    ~BSTArrayHeapAllocator_ctor_();
};

struct BSTArrayBase_ctor_ : BSTArrayBase
{
    BSTArrayBase_ctor_();
};

namespace BSPlatform
{
    namespace BSUserContent
    {
        class ReleaseNote;
    }
}

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    BSTArray();
};

// src: PC_PDB_2019 0x142570160
template <>
BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>::BSTArray()
{
}
}   // namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_ctor_BSUserContent

// @f4 0x142570190  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSPlatform_BSUserContent_ReleaseNote_BSTArrayHeapAllocator_ctor {
// src: PC_PDB_2019 0x142570190
class _BSTArrayHeapAllocator_ctor {
public:
    _BSTArrayHeapAllocator_ctor();
    ~_BSTArrayHeapAllocator_ctor();
    unsigned char pad[16];
};

class _BSTArrayBase_ctor {
public:
    _BSTArrayBase_ctor();
    ~_BSTArrayBase_ctor();
    unsigned char pad[8];
};

class BSTArray : public _BSTArrayHeapAllocator_ctor, public _BSTArrayBase_ctor {
public:
    BSTArray();
};

BSTArray::BSTArray() {}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_ReleaseNote_BSTArrayHeapAllocator_ctor

// @f4 0x142570290  bsplatform/BSUserContent.h:61
namespace ns_BSPlatform_BNetImage_ctor_char {
struct BNetImage;

struct BNetImage
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 uiImageSize;
};

void BSStringT_char_1_DynamicMemoryManagementPol_Set(BNetImage*, unsigned __int64, unsigned int);

BNetImage* BSPlatform_BNetImage_ctor_char(BNetImage* apThis, unsigned __int64 apImageURL, unsigned __int64 auiImageSize)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	BSStringT_char_1_DynamicMemoryManagementPol_Set(apThis, apImageURL, 0);
	apThis->uiImageSize = auiImageSize;
	return apThis;
}
}   // namespace ns_BSPlatform_BNetImage_ctor_char

// @f4 0x1425702d0  bsplatform/BSUserContent.h:55
namespace ns_BSPlatform_BNetImage_ctor_BSUserContent {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);


// The empty string.  src: reasoned (.rdata)
extern const char str_empty[];

// A string that owns its characters.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSStringT {
public:
    BSStringT() : data(0), length(0), capacity(0) { BSStringT_char_1_DynamicMemoryManagementPol_Set(str_empty, 0); }

    // BSStringT<char,-1,DynamicMemoryManagementPol>::Set  // src: modding community (Buffout 4 PDB)
    void BSStringT_char_1_DynamicMemoryManagementPol_Set(const char* text, uint64_t length);

    char* data;
    uint16_t length;
    uint16_t capacity;
};

namespace BSPlatform {
// An image downloaded from Bethesda.net.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BNetImage {
public:
    BNetImage();

    BSStringT url;
    void* texture;
};

// src: modding community (Buffout 4 PDB)
BNetImage::BNetImage() : texture(0)
{
}
}
}   // namespace ns_BSPlatform_BNetImage_ctor_BSUserContent

// @f4 0x142570310  bsplatform/BSUserContent.h:119
namespace ns_BSPlatform_BSUserContent_ReleaseNote_ctor_bnet {
namespace bnet {
class UgcReleaseNote {};
}

struct BSString {
    char* data;
    uint32_t sizeAndCapacity;

    BSString() : data(0), sizeAndCapacity(0) {}
    ~BSString();
};

namespace BSPlatform {
namespace BSUserContent {

struct ReleaseNote;
extern void BSPlatform_BSUserContent_ReleaseNote_SetReleaseNote(ReleaseNote* self, const bnet::UgcReleaseNote& arReleaseNote);

struct ReleaseNote {
    BSString str0;
    BSString str1;
    BSString str2;
    BSString str3;
    BSString str4;

    ReleaseNote(const bnet::UgcReleaseNote& arReleaseNote);
};

// src: PC_PDB_2019 0x142570310
ReleaseNote::ReleaseNote(const bnet::UgcReleaseNote& arReleaseNote) {
    BSPlatform_BSUserContent_ReleaseNote_SetReleaseNote(this, arReleaseNote);
}

}
}
}   // namespace ns_BSPlatform_BSUserContent_ReleaseNote_ctor_bnet

// @f4 0x1425703a0
namespace ns_BSPlatform_BNetImage_operator_assign {
extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* self, void* str, uint32_t flags);
extern "C" char str_empty;

struct Cls {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" Cls* BSPlatform_BNetImage_operator_assign(Cls* self, Cls* src)
{
    void* str = src->unk00;
    void* p = str != nullptr ? str : &str_empty;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self, p, 0);
    self->unk10 = src->unk10;
    return self;
}
}   // namespace ns_BSPlatform_BNetImage_operator_assign

// @f4 0x1425703e0
uint64_t BSStringT_char_1_DynamicMemoryManagementPol_Set(uint64_t, uint64_t, uint32_t);

extern unsigned char str_empty[];

uint64_t BSPlatform_BSUserContent_ReleaseNote_operator_assign(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(arg1, (value1 != 0) ? value1 : reinterpret_cast<uintptr_t>(str_empty), 0);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(arg1 + 0x10, (value3 != 0) ? value3 : reinterpret_cast<uintptr_t>(str_empty), 0);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(arg1 + 0x20, (value5 != 0) ? value5 : reinterpret_cast<uintptr_t>(str_empty), 0);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(arg1 + 0x30, (value7 != 0) ? value7 : reinterpret_cast<uintptr_t>(str_empty), 0);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg2 + 0x40);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(arg1 + 0x40, (value9 != 0) ? value9 : reinterpret_cast<uintptr_t>(str_empty), 0);
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg2 + 0x50);
    *reinterpret_cast<uint32_t*>(arg1 + 0x50) = value11;
    return arg1;
}

// @f4 0x142570520  bscore/BSTArray.inl:602
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_Add_BSUserContent {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor's vtable reset after the addition).
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142570520 (function name, parameter and local names)
// src: PDB 1.10.155 (class, base, member, method and parameter names, layouts)

// The heap allocator's accessors, which BSTArray.h declares, with the bodies of the game's own copies
// (0x140011fe0, 0x1400248d0); the game's code inlines them.// src: PDB 1.10.155 (the string's memory policy, an empty base)
template <class Character, int MaxLength>
class DynamicMemoryManagementPol
{
};

// src: PDB 1.10.155 (base, members, the copy constructor, the destructor, Set and QString with their parameters);
// the copy constructor and QString with the bodies of the game's own copies 0x1407edc40 and 0x14004f6c0; a private
// stand-in until include/ has it
template <class Character, int MaxLength, template <class, int> class MemoryPolicy>
class BSStringT : private MemoryPolicy<Character, MaxLength>
{
public:
    BSStringT(const BSStringT& arString) : pString(0), sLen(0), sMaxLen(0) { Set(arString.QString(), 0); }
    ~BSStringT();

    bool Set(const Character* apString, unsigned __int64 auiMaxLen);
    const Character* QString() const { return pString ? pString : ""; }

private:
    Character* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

namespace BSPlatform
{
// src: PDB 1.10.155 (members; the copy constructor is the compiler's); a private stand-in until include/ has it
class BNetImage
{
private:
    BSStringT<char, -1, DynamicMemoryManagementPol> sImageURL;
    unsigned __int64 uiImageSize;
};
}

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize and Add with its parameter); the
// inline member with its body as the template defines it
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    unsigned int Add(T&& amValue);
};

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for this element. A slot is added at the end (growing the
// block when it is full) and the given image is moved into it; the slot's index is returned.
template <>
unsigned int BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::Add(BSPlatform::BNetImage&& amValue)
{
    unsigned int index = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), QAllocSize(),
                                          sizeof(BSPlatform::BNetImage));
    BSPlatform::BNetImage* ploc = static_cast<BSPlatform::BNetImage*>(QBuffer()) + index;
    new (ploc) BSPlatform::BNetImage(std::move(amValue));
    return index;
}
}   // namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_Add_BSUserContent
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1425705d0  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_Add_BSUserContent {
// src: PDB 1.10.155

namespace BSPlatform { enum BNetPlatform { kNone = 0 }; }

extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern "C" void* BSTArrayBase_IAllocatorFunctor_vftable[];

struct LocalFunctor {
    void* vftable;
    BSTArrayHeapAllocator* allocator;
    __forceinline LocalFunctor(BSTArrayHeapAllocator* a) : vftable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(a) {}
    __forceinline ~LocalFunctor() { vftable = BSTArrayBase_IAllocatorFunctor_vftable; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(BSPlatform::BNetPlatform&& item);
};

template <>
uint32_t BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>::Add(BSPlatform::BNetPlatform&& amValue) {
    uint32_t idx;
    {
        LocalFunctor func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), capacity, sizeof(BSPlatform::BNetPlatform));
    }
    ::new (static_cast<BSPlatform::BNetPlatform*>(data) + idx) BSPlatform::BNetPlatform(amValue);
    return idx;
}
}   // namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_Add_BSUserContent

// @f4 0x142570650  bsplatform/BSUserContent.h:71
namespace ns_BSPlatform_BNetImage_Clear {
struct BNetImage;

struct BNetImage
{
	char pad00[0x10];
	unsigned __int64 u10;
    void Clear();
};

extern char str_empty[];
unsigned __int64 BSStringT_char_1_DynamicMemoryManagementPol_Set(BNetImage*, void*, unsigned int);

void BNetImage::Clear()
{
	unsigned __int64 set = BSStringT_char_1_DynamicMemoryManagementPol_Set(this, str_empty, 0);
	unsigned __int64 v0 = set;
	u10 = 0;
}
}   // namespace ns_BSPlatform_BNetImage_Clear

// @f4 0x1425706b0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BNetImage {
// src: PC_PDB_2019 0x1425706b0
#pragma pack(push, 4)
template <typename CharT, int MaxLen, class MemoryPolicy>
class BSStringT {
public:
    char* pString; unsigned short sLen; unsigned short sMaxLen;
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    bool Set(char const* s, size_t n);
};
struct BNetImage {
    BSStringT<char, -1, DynamicMemoryManagementPol> name;
    char pad0c[4]; unsigned long long field10;
    BNetImage() : name() { name.Set("", 0); field10 = 0; }
};
#pragma pack(pop)
static unsigned int loadN(unsigned int n) { return n; }
void BSTArray_ConstructDefaultItems_BNetImage(void* ar, unsigned int aiStartIndex, unsigned int aiCount) {
    if (aiCount == 0) return;
    BNetImage* base = *(BNetImage**)ar;
    unsigned int idx = aiStartIndex;
    ar = (void*)(base + idx * 1);
    size_t n = loadN(aiCount);
    do { ::new (ar) BNetImage(); ar = (void*)((BNetImage*)ar + 1); } while (--n != 0);
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BNetImage

// @f4 0x142570730  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_ReleaseNote {
// A pointer with a 32-bit count.
struct F4PtrCount {
    void*    ptr;
    uint32_t count;

    F4PtrCount() : ptr(0), count(0) {}
};

// A pointer with two 16-bit values.
struct F4PtrPair {
    void*    ptr;
    uint16_t lo;
    uint16_t hi;

    F4PtrPair() : ptr(0), lo(0), hi(0) {}
};

struct F4Slot58 {
    F4PtrCount entry00;
    F4PtrPair  entry10;
    F4PtrCount entry20;
    F4PtrCount entry30;
    F4PtrCount entry40;
    uint32_t   value50;
    uint32_t   value54;

    F4Slot58() : value50(0) {}
};

struct F4SlotHolder {
    F4Slot58* slots;
};

// Default-constructs count slots in place, starting at slot index.
void BSTArray_ConstructDefaultItems_ReleaseNote(F4SlotHolder* holder, uint32_t aiStartIndex, uint32_t aiCount)
{
    F4Slot58* slot = holder->slots + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i, ++slot)
        new (slot) F4Slot58;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_ReleaseNote

// @f4 0x142570790  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_BNetPlatform()
{
}

// @f4 0x1425707a0  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_DLC()
{
}

// @f4 0x1425707b0  sdk/bethesdanet/bnet-sdk-cpp/include/vccs/vccstype.h:138
// The holder whose second pointer field this accessor returns.
struct Holder {
    void* unk00;
    void* unk08;
};

// Return the pointer stored at offset 8 of the holder.
void* bnet_VCCS_Price_GetAmount(Holder* self)
{
    return self->unk08;
}

// @f4 0x1425707c0  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcContent.h:114
namespace ns_bnet_UgcContent_GetAuthorId {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct UgcContent {
    char unknown000[0x2128];
    Item* first;
    char unknown2130[0x8];
    Item* other;
    char unknown2140[0x8];
    Item storage;

    Item* bnet_UgcContent_GetAuthorId();
};

// The first item, or the inline storage when both pointers agree.
Item* UgcContent::bnet_UgcContent_GetAuthorId()
{
    return other != first ? first : &storage;
}
}   // namespace ns_bnet_UgcContent_GetAuthorId

// @f4 0x1425707e0  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcContent.h:163
namespace ns_bnet_UgcContent_GetBranchId {
struct UgcContent
{
    uint32_t bnet_UgcContent_GetBranchId() const;

    uint8_t  unk0000[0x21D4];
    uint32_t value; // 0x21D4
};

// Returns the value at 0x21D4.
uint32_t UgcContent::bnet_UgcContent_GetBranchId() const
{
    return value;
}
}   // namespace ns_bnet_UgcContent_GetBranchId

// @f4 0x1425707f0  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcContent.h:84
namespace ns_bnet_UgcContent_GetCategories {
    struct UgcContent { char m_pad[1];
    UgcContent* GetCategories();
};
UgcContent* UgcContent::GetCategories() { return (UgcContent*)(this + 0x420); }
}   // namespace ns_bnet_UgcContent_GetCategories

// @f4 0x142570800  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcContent.h:54
namespace ns_bnet_UgcContent_GetContentId {
struct UgcContent {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
    void* GetContentId();
};

void* UgcContent::GetContentId()
{
    void* rax = field0;
    if (field10 != rax) {
        return rax;
    }
    return &field20;
}
}   // namespace ns_bnet_UgcContent_GetContentId

// @f4 0x142570810  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcContent.h:299
namespace ns_bnet_UgcContent_GetCreationClubCatalogItemId {
struct UgcContent {
    char m_pad_0x0[0x8734];
    int m_value;
    int GetCreationClubCatalogItemId();
};

int UgcContent::GetCreationClubCatalogItemId() { return m_value; }
}   // namespace ns_bnet_UgcContent_GetCreationClubCatalogItemId

// @f4 0x142570820  sdk/bethesdanet/bnet-sdk-cpp/include/vccs/vccstype.h:133
#pragma push_macro("BNET_ASSERT_MSG")
namespace ns_bnet_VCCS_Price_GetCurrencyInfo {
// src: PC_PDB_2019 0x142570820
// bnet::VCCS::Price::GetCurrencyInfo, 137 bytes.
// A price only has currency information once the shop has filled it in: the accessor answers null until then,
// and the two Optional accessors it then goes through each re-check the flag through BNET_ASSERT (Optional.h
// lines 192 and 327). The assertion helper takes the stringised expression, the message, the header and the
// line, and breaks when it asks to.

extern "C"
{
    // bool bnet_impl_OnAssertFail(char const* expression, char const* message, char const* file, int line)
    bool bnet_impl_OnAssertFail(const char* apExpression, const char* apMessage, const char* apFile, int aLine);
}

inline void BNetAssertFailed(const char* apExpression, const char* apMessage, const char* apFile, int aLine)
{
    if (bnet_impl_OnAssertFail(apExpression, apMessage, apFile, aLine))
        __debugbreak();
}

#define BNET_ASSERT_MSG(aExpression, aMessage) { bool const bExpressionOk = (aExpression); if (!bExpressionOk) { BNetAssertFailed(#aExpression, aMessage, "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Optional.h", __LINE__); } }

namespace bnet
{
    namespace VCCS
    {
        namespace Currency
        {
            class Info
            {
            public:
                char m_kFields[0xd8];  // +0x000 the currency and currency type strings, the id and the external id
            };
        }

        // bnet::Optional<T,1>: the value followed by its flag.
        template <class T, int N>
        class Optional
        {
        public:
            bool HasData() const { return m_bHasData; }

            T const& Get() const
            {
#line 192
                BNET_ASSERT_MSG(HasData(), "Optional did not have valid data, check HasData()");
                return *operator->();
            }

            T const* operator->() const
            {
#line 327
                BNET_ASSERT_MSG(HasData(), "Optional did not have valid data, fix the implementation!");
                return &m_data;
            }

            T m_data;        // +0x000
            bool m_bHasData;  // +0x0D8
        };

        class Price
        {
        public:
            Currency::Info const* GetCurrencyInfo() const;

            char m_kHead[0x630];                         // +0x000 the id, amount, tag, times and media
            Optional<Currency::Info, 1> m_currencyInfo;  // +0x630
        };
    }
}

bnet::VCCS::Currency::Info const* bnet::VCCS::Price::GetCurrencyInfo() const
{
    if (m_currencyInfo.HasData())
        return &m_currencyInfo.Get();

    return 0;
}
}   // namespace ns_bnet_VCCS_Price_GetCurrencyInfo
#pragma pop_macro("BNET_ASSERT_MSG")

// @f4 0x1425708b0  sdk/bethesdanet/bnet-sdk-cpp/include/Optional.h:191
namespace ns_bnet_detail_Optional_bnet_VCCS_Currency_Info_GetData {
extern "C" bool bnet_impl_OnAssertFail(const char* a, const char* b, void* c, uint32_t d);
extern "C" char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s;
extern "C" char str_Optional_did_not_have_valid_data_check_H;
extern "C" char str_Optional_did_not_have_valid_data_fix_the;

struct Cls {
    uint8_t unk00[0xd8];
    uint8_t hasData;
};

extern "C" Cls* bnet_detail_Optional_bnet_VCCS_Currency_Info_GetData(Cls* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &str_Optional_did_not_have_valid_data_check_H, &str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0xc0)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &str_Optional_did_not_have_valid_data_fix_the, &str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace ns_bnet_detail_Optional_bnet_VCCS_Currency_Info_GetData

// @f4 0x142570a80  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcContent.h:316
namespace ns_bnet_UgcContent_GetPrice {
extern "C" int bnet_impl_StringUtil_AsciiCaseCompare(const char* left, const char* right);

namespace bnet
{
namespace _impl
{
// src: PDB 1.10.155 (class template FixedString: members, c_str and IsUsingDynamicBuffer)
template <int N>
class FixedString
{
public:
    const char* c_str() const { return IsUsingDynamicBuffer() ? m_dynamicBuffer.data() : m_buffer; }
    bool IsUsingDynamicBuffer() const { return m_dynamicBuffer.capacity() != 0; }

    std::vector<char> m_dynamicBuffer;
    size_t m_length;
    char m_buffer[N];
};

// src: PDB 1.10.155 (class template FixedVector: members, data, size, begin)
template <class T, int N>
class FixedVector
{
public:
    bool IsUsingDynamicBuffer() const { return !m_dynamicBuffer.empty(); }
    const T* data() const { return IsUsingDynamicBuffer() ? m_dynamicBuffer.data() : reinterpret_cast<const T*>(m_buffer); }
    size_t size() const { return m_size; }
    const T* begin() const { return data(); }

    std::vector<T> m_dynamicBuffer;
    size_t m_size;
    unsigned char m_buffer[N * sizeof(T)];
};
}

namespace detail
{
// src: PDB 1.10.155 (class template Optional: members, HasData and GetPtrData)
template <class T>
class Optional
{
public:
    bool HasData() const { return m_hasData; }
    const T* GetPtrData() const { return HasData() ? std::addressof(GetRefData()) : nullptr; }
    const T& GetRefData() const
    {
        assert(m_hasData);
        return reinterpret_cast<const T&>(m_data);
    }

    typename std::aligned_storage<0xd8, 8>::type m_data;
    bool m_hasData;
};
}

namespace VCCS
{
// src: PDB 1.10.155 (class Currency::Info, member m_currencyExternalId and GetExternalId)
class Info
{
public:
    const char* GetExternalId() const { return m_currencyExternalId.c_str(); }

    unsigned char unknown000[0x68];
    _impl::FixedString<80> m_currencyExternalId;
};

// src: PDB 1.10.155 (class Price, member m_currencyInfo and GetCurrencyInfo)
class Price
{
public:
    const Info* GetCurrencyInfo() const { return m_currencyInfo.GetPtrData(); }

    unsigned char unknown000[0x630];
    detail::Optional<Info> m_currencyInfo;
};
}

// src: PDB 1.10.155 (class UgcContent, member m_priceList)
class UgcContent
{
public:
    const VCCS::Price* GetPrice(const char* externalCurrencyId) const;

    unsigned char unknown000[0x8738];
    _impl::FixedVector<VCCS::Price, 8> m_priceList;
};

// src: PC_PDB_2019 0x142570a80
const VCCS::Price* UgcContent::GetPrice(const char* externalCurrencyId) const
{
    const size_t priceCount = m_priceList.size(); // Q14: count read before the element pointer
    const VCCS::Price* price = m_priceList.begin();
    const VCCS::Price* end = price + priceCount;
    for (; price != end; ++price)
    {
        if (price->GetCurrencyInfo() && bnet_impl_StringUtil_AsciiCaseCompare(price->GetCurrencyInfo()->GetExternalId(), externalCurrencyId) == 0)
            return price;
    }
    return nullptr;
}
}
}   // namespace ns_bnet_UgcContent_GetPrice

// @f4 0x142570b40  sdk/bethesdanet/bnet-sdk-cpp/include/vccs/vccstype.h:200
namespace ns_bnet_VCCS_GetPrice {
extern "C" int bnet_impl_StringUtil_AsciiCaseCompare(const char* left, const char* right);

namespace bnet
{
namespace _impl
{
// src: PDB 1.10.155 (class template FixedString: members, c_str and IsUsingDynamicBuffer)
template <int N>
class FixedString
{
public:
    const char* c_str() const { return IsUsingDynamicBuffer() ? m_dynamicBuffer.data() : m_buffer; }
    bool IsUsingDynamicBuffer() const { return m_dynamicBuffer.capacity() != 0; }

    std::vector<char> m_dynamicBuffer;
    size_t m_length;
    char m_buffer[N];
};
}

namespace detail
{
// src: PDB 1.10.155 (class template Optional: members, HasData and GetPtrData)
template <class T>
class Optional
{
public:
    bool HasData() const { return m_hasData; }
    const T* GetPtrData() const { return HasData() ? std::addressof(GetRefData()) : nullptr; }
    const T& GetRefData() const
    {
        assert(m_hasData);
        return reinterpret_cast<const T&>(m_data);
    }

    typename std::aligned_storage<0xd8, 8>::type m_data;
    bool m_hasData;
};
}

template <class T>
class ArrayView
{
public:
    const T* m_array;
    size_t m_size;
};

namespace VCCS
{
// src: PDB 1.10.155 (class Currency::Info, member m_currencyExternalId and GetExternalId)
class Info
{
public:
    const char* GetExternalId() const { return m_currencyExternalId.c_str(); }

    unsigned char unknown000[0x68];
    _impl::FixedString<80> m_currencyExternalId;
};

// src: PDB 1.10.155 (class Price, member m_currencyInfo and GetCurrencyInfo)
class Price
{
public:
    const Info* GetCurrencyInfo() const { return m_currencyInfo.GetPtrData(); }

    unsigned char unknown000[0x630];
    detail::Optional<Info> m_currencyInfo;
};

const Price* GetPrice(const ArrayView<Price>& priceArray, const char* externalCurrencyId);

// src: PC_PDB_2019 0x142570b40
const Price* GetPrice(const ArrayView<Price>& priceArray, const char* externalCurrencyId)
{
    const Price* price = priceArray.m_array;
    const Price* end = price + priceArray.m_size;
    for (; price != end; ++price)
    {
        if (price->GetCurrencyInfo() && bnet_impl_StringUtil_AsciiCaseCompare(price->GetCurrencyInfo()->GetExternalId(), externalCurrencyId) == 0)
            return price;
    }
    return nullptr;
}
}
}
}   // namespace ns_bnet_VCCS_GetPrice

// @f4 0x142570c60  sdk/bethesdanet/bnet-sdk-cpp/include/Optional.h:326
namespace ns_bnet_detail_Optional_bnet_VCCS_Currency_Info_GetRefData_BSUserContent {
extern "C" bool bnet_impl_OnAssertFail(const char* a, const char* b, void* c, uint32_t d);
extern "C" char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s;
extern "C" char str_Optional_did_not_have_valid_data_fix_the;

struct Cls {
    uint8_t unk00[0xD8];
    uint8_t hasData;
};

extern "C" Cls* bnet_detail_Optional_bnet_VCCS_Currency_Info_GetRefData_BSUserContent(Cls* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &str_Optional_did_not_have_valid_data_fix_the, &str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace ns_bnet_detail_Optional_bnet_VCCS_Currency_Info_GetRefData_BSUserContent

// @f4 0x142570e80  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcContent.h:294
uint32_t bnet_UgcContent_IsCreationClubContent(const void* self)
{
    return *(static_cast<const unsigned char*>(self) + 0x8730);
}

// @f4 0x142570e90  sdk/bethesdanet/bnet-sdk-cpp/include/vccs/vccstype.h:148
struct FlagByteView
{
    void *field00;
    void *field08;
    void *field10;
    uint8_t value;
};

uint8_t bnet_VCCS_Price_IsOnSale(const FlagByteView *object)
{
    return object->value;
}

// @f4 0x142570ea0  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcContent.h:183
uint32_t bnet_UgcContent_IsPublic(const void* self)
{
    return *(static_cast<const unsigned char*>(self) + 0x2326);
}

// @f4 0x142570eb0  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcContent.h:173
uint32_t bnet_UgcContent_IsPublished(const void* self)
{
    return *(static_cast<const unsigned char*>(self) + 0x2324);
}

// @f4 0x142570ec0  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcContent.h:178
uint32_t bnet_UgcContent_IsSubscribed(const void* self)
{
    return *(static_cast<const unsigned char*>(self) + 0x2325);
}

// @f4 0x142570ed0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:451
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_10 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_10() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_10() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_10

// @f4 0x142570ee0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:451
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_256 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_256() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_256() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_256

// @f4 0x142570ef0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:451
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_300 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_300() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_300() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_300

// @f4 0x142570f00  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:451
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_512_1_0 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_512_1_0() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_512_1_0() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_512_1_0

// @f4 0x142570f10  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:451
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_33 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_33() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_33() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_33

// @f4 0x142570f20  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:451
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_64 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_64() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_64() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_64

// @f4 0x142570f30  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:451
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_80 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_80() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_80() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_80

// @f4 0x142570f40  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:451
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_128 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_128() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_128() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_128

// @f4 0x142570f50  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:651
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_FixedString_char {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
};

bool bnet_impl_FixedVector_IsUsingDynamicBuffer_FixedString_char(Object* object)
{
    return object->unknown000 != object->unknown008;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_FixedString_char

// @f4 0x142570f60  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:651
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_64_40 {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_64_40();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_64_40()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_64_40

// @f4 0x142570f70  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:651
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_FixedString_128_char {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_FixedString_128_char();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_FixedString_128_char()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_FixedString_128_char

// @f4 0x142570f80  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:651
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_MediaImage {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_MediaImage();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_MediaImage()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_MediaImage

// @f4 0x142570f90  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:651
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_Price {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_Price();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_Price()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_Price

// @f4 0x142570fa0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:651
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_UgcReleaseNote {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_UgcReleaseNote();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_UgcReleaseNote()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_UgcReleaseNote

// @f4 0x142570fb0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:651
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_Platform_10 {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_Platform_10();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_Platform_10()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_Platform_10

// @f4 0x142570fc0  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcContent.h:198
uint32_t bnet_UgcContent_IsWorkInProgress(const void* self)
{
    return *(static_cast<const unsigned char*>(self) + 0x2370);
}

// @f4 0x142570fd0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSStringT {
struct BSStringTChar1DynamicMemoryManagementPol;  // BSStringT<char,-1,DynamicMemoryManagementPol>

// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>, BSTArrayHeapAllocator>
struct BSStringTChar1DynamicMemoryManagementPolArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSStringTChar1DynamicMemoryManagementPolArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(BSStringT<char,-1,DynamicMemoryManagementPol>) */);
}
}   // namespace ns_BSTArray_MoveItems_BSStringT

// @f4 0x142571000  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_MoveItems {
struct BSPlatform_BNetPlatform;  // BSPlatform::BNetPlatform

// BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>
struct BSPlatform_BNetPlatformArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPlatform_BNetPlatformArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 4  /* sizeof(BSPlatform::BNetPlatform) */);
}
}   // namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_MoveItems

// @f4 0x142571030  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_MoveItems {
struct BSPlatform_BSUserContent_DLC;  // BSPlatform::BSUserContent::DLC

// BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContent_DLCArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPlatform_BSUserContent_DLCArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 4  /* sizeof(BSPlatform::BSUserContent::DLC) */);
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_MoveItems

// @f4 0x142571130  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_BSStringT {
extern "C" void operator_delete_array(void*);

struct Item {
    void* ptr;
    uint64_t unk08;
};

struct Arr {
    Item* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

void BSTArray_Remove_BSStringT(Arr* arr, uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t size = arr->base.size;
    if (aiHowMany == size) {
        if (arr->data) {
            Item* it = arr->data;
            if (size) {
                size_t i = size;
                do {
                    if (it->ptr) {
                        operator_delete_array(it->ptr);
                        it->ptr = 0;
                    }
                    ++it;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
        return;
    }
    Item* it = arr->data + aiIndex;
    if (aiHowMany) {
        size_t i = aiHowMany;
        do {
            if (it->ptr) {
                operator_delete_array(it->ptr);
                it->ptr = 0;
            }
            ++it;
            --i;
        } while (i);
    }
    uint32_t moveCount = arr->base.size - aiIndex - aiHowMany;
    arr->base.MoveItems(arr->data, aiIndex, aiIndex + aiHowMany, moveCount, sizeof(Item));
    arr->base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_Remove_BSStringT

// @f4 0x142571210  bscore/BSTArray.inl:1040
void BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 4);
        array->elements.size -= count;
    }
}

// @f4 0x142571270  bscore/BSTArray.inl:1040
void BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 4);
        array->elements.size -= count;
    }
}

// @f4 0x1425712d0  bscore/BSTArray.inl:1076
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_RemoveAt_BSStringT {
#define BSTARRAY_SPECIAL_MEMBERS


template <class Char, int MaxLength, class Policy>
class BSStringT {
    Char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* position) : pCurrent(position) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : pCurrent(other.pCurrent) {}
    const T* pCurrent;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    explicit BSTArrayIterator(T* position) : BSTArrayConstIterator<T>(position) {}
    BSTArrayIterator(const BSTArrayIterator& other) : BSTArrayConstIterator<T>(other) {}
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aWhere);
    unsigned GetIndex(BSTArrayIterator<T> aWhere) const {
        return static_cast<unsigned>(aWhere.pCurrent - static_cast<const T*>(data));
    }
    void Remove(unsigned index, unsigned count);
    BSTArrayIterator<T> end();
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> String;

// src: PC_PDB_2019 0x1425712d0
template <>
BSTArrayIterator<String> BSTArray<String, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<String> aWhere)
{
    const unsigned index = GetIndex(aWhere);
    Remove(index, 1);
    if (size == 0)
        return end();
    return BSTArrayIterator<String>(static_cast<String*>(data) + index);
}
}   // namespace ns_BSTArray_RemoveAt_BSStringT
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142571340  bscore/BSTArray.inl:1076
namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_RemoveAt {
namespace BSPlatform
{
    // The platform identifiers stored in the array.  // src: PDB 1.10.155
    enum BNetPlatform
    {
        BNetPlatform_Unknown = 0
    };
}

// Points at the element to remove.  // src: PDB 1.10.155
template <class T>
struct BSTArrayIterator
{
    T* pCurrent;
};

// The byte distance from the buffer, narrowed when passed to the element helpers.  // src: PDB 1.10.155
struct ArrayIndex
{
    __int64 value;
    ArrayIndex(__int64 v) : value(v) {}
    operator uint32_t() const { return (uint32_t)value; }
};

// Computes the iterator past the last element.  // src: PDB 1.10.155
void BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_BSUserContent(void* self, BSTArrayIterator<BSPlatform::BNetPlatform>* result);

template <class T, class Alloc>
struct BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    // Remove the element at aWhere and return the iterator for the next element.  // src: PC_PDB_2019 0x142571340
    BSTArrayIterator<T>* RemoveAt(BSTArrayIterator<T>* result, const BSTArrayIterator<T>& aWhere)
    {
        uint32_t oldSize = size;
        T* items = (T*)data;
        ArrayIndex index = ((__int64)aWhere.pCurrent - (__int64)items) >> 2;

        if (oldSize == 1)
        {
            if (items != nullptr)
                size = 0;
        }
        else
        {
            MoveItems(items, index, (uint32_t)index + 1, oldSize - index - 1, sizeof(T));
            --size;
        }

        if (size == 0)
            BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_BSUserContent(this, result);
        else
            result->pCurrent = (T*)data + (uint32_t)index;
        return result;
    }
};

// Instantiate only the platform-id array.  // src: PC_PDB_2019 0x142571340
template struct BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1425713e0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_RemoveAt {
namespace BSPlatform
{
    namespace BSUserContent
    {
        enum DLC
        {
            DLC_Unknown = 0
        };
    }
}

// Points at the element to remove.  // src: PDB 1.10.155
template <class T>
struct BSTArrayIterator
{
    T* pCurrent;
};

// The byte distance from the buffer, narrowed when passed to the element helpers.  // src: PDB 1.10.155
struct ArrayIndex
{
    __int64 value;
    ArrayIndex(__int64 v) : value(v) {}
    operator uint32_t() const { return (uint32_t)value; }
};

// Computes the iterator past the last element.  // src: PDB 1.10.155
void BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager(void* self, BSTArrayIterator<BSPlatform::BSUserContent::DLC>* result);

template <class T, class Alloc>
struct BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    // Remove the element at aWhere and return the iterator for the next element.  // src: PC_PDB_2019 0x142571340
    BSTArrayIterator<T>* RemoveAt(BSTArrayIterator<T>* result, const BSTArrayIterator<T>& aWhere)
    {
        uint32_t oldSize = size;
        T* items = (T*)data;
        ArrayIndex index = ((__int64)aWhere.pCurrent - (__int64)items) >> 2;

        if (oldSize == 1)
        {
            if (items != nullptr)
                size = 0;
        }
        else
        {
            MoveItems(items, index, (uint32_t)index + 1, oldSize - index - 1, sizeof(T));
            --size;
        }

        if (size == 0)
            BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager(this, result);
        else
            result->pCurrent = (T*)data + (uint32_t)index;
        return result;
    }
};

// Instantiate only the platform-id array.  // src: PC_PDB_2019 0x142571340
template struct BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_RemoveAt

// @f4 0x142571570  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_SetAllocSize {
extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern "C" bool BSTArrayBase_SetAllocSize(void* self, const void* functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

struct Functor
{
    void* vtable;
    void* owner;
};

struct Array
{
    void* vtable;
    uint32_t capacity;
    uint32_t size;
};

bool BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_SetAllocSize(Array* self, uint32_t aiAllocSize)
{
    try {
        Functor functor;
        functor.vtable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.owner = self;
        return BSTArrayBase_SetAllocSize((char*)self + 0x10, &functor, self->capacity, aiAllocSize, 4);
    } catch (...) {
        throw;
    }
}
}   // namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x142571610  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BSStringT {
extern "C" {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void operator_delete_array(void* ptr);
}

extern "C" void BSTArray_DestructItems_BSStringT(void* arr, uint32_t idx, uint32_t count);

struct BSStr {
    BSStr() : data(0), len(0), maxLen(0) {}
    ~BSStr() {
        if (data) {
            operator_delete_array(data);
            data = 0;
        }
    }
    char* data;
    uint16_t len;
    uint16_t maxLen;
};

struct Arr : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t startIndex, uint32_t count) {
        BSStr* p = static_cast<BSStr*>(data) + startIndex;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) BSStr();
            ++p;
        }
    }
    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x142571610
bool Arr::SetSize(uint32_t aiNewSize) {
    bool ok = true;
    if (aiNewSize == 0) {
        if (data) {
            uint32_t count = size;
            BSStr* p = static_cast<BSStr*>(data);
            for (uint32_t i = 0; i < count; ++i) {
                p->~BSStr();
                ++p;
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(BSStr));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BSStr));
        }
        if (ok) {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        BSTArray_DestructItems_BSStringT(this, aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (ok) {
        size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SetSize_BSStringT

// @f4 0x142571740  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_SetSize {
namespace BSPlatform
{
    class BNetImage
    {
    public:
        ~BNetImage() { if (pixels) { delete[] pixels; pixels = 0; } }

        unsigned char* pixels;
        char pad08[0x10];
    };
}

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t aiNewSize);
private:
    void ConstructDefaultItems(uint32_t index, uint32_t count);
    void DestructItems(uint32_t index, uint32_t count)
    {
        T* p = (T*)data + index;
        if (count) {
            size_t i = count;
            do {
                p->~T();
                ++p;
            } while (--i);
        }
    }
};

// src: PC_PDB_2019 0x142571740
template <>
bool BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (data) {
            DestructItems(0, size);
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(BSPlatform::BNetImage));
            else
                ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BSPlatform::BNetImage));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        } else if (aiNewSize < size) {
            DestructItems(aiNewSize, size - aiNewSize);
        } else {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_SetSize

// @f4 0x142571830  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BSPlatform {
extern "C" {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void operator_delete_array(void* ptr);
}

extern "C" void BSTArray_ConstructDefaultItems_ReleaseNote(void* arr, uint32_t idx, uint32_t count);
extern "C" void BSTArray_DestructItems_BSPlatform(void* arr, uint32_t idx, uint32_t count);

struct BSStr {
    char* data;
    uint16_t len;
    uint16_t maxLen;
    uint32_t unk0c;
};

struct ReleaseNote {
    BSStr s[5];
    uint64_t unk50;
};

struct Arr : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x142571830
bool Arr::SetSize(uint32_t aiNewSize) {
    bool ok = true;
    if (aiNewSize == 0) {
        if (data) {
            uint32_t count = size;
            ReleaseNote* p = static_cast<ReleaseNote*>(data);
            for (uint32_t i = 0; i < count; ++i) {
                if (p->s[4].data) { operator_delete_array(p->s[4].data); p->s[4].data = 0; }
                if (p->s[3].data) { operator_delete_array(p->s[3].data); p->s[3].data = 0; }
                if (p->s[2].data) { operator_delete_array(p->s[2].data); p->s[2].data = 0; }
                if (p->s[1].data) { operator_delete_array(p->s[1].data); p->s[1].data = 0; }
                if (p->s[0].data) { operator_delete_array(p->s[0].data); p->s[0].data = 0; }
                ++p;
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(ReleaseNote));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(ReleaseNote));
        }
        if (ok) {
            BSTArray_ConstructDefaultItems_ReleaseNote(this, size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        BSTArray_DestructItems_BSPlatform(this, aiNewSize, size - aiNewSize);
    } else {
        BSTArray_ConstructDefaultItems_ReleaseNote(this, size, aiNewSize - size);
    }
    if (ok) {
        size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SetSize_BSPlatform

// @f4 0x142571960  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_SetSize {
struct BSPlatform_BNetPlatform;  // BSPlatform::BNetPlatform
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>
struct BSPlatform_BNetPlatformArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSPlatform_BNetPlatformArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 4  /* sizeof(BSPlatform::BNetPlatform) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 4  /* sizeof(BSPlatform::BNetPlatform) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_SetSize

// @f4 0x1425719f0  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_SetSize {
struct BSPlatform_BSUserContent_DLC;  // BSPlatform::BSUserContent::DLC
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContent_DLCArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSPlatform_BSUserContent_DLCArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 4  /* sizeof(BSPlatform::BSUserContent::DLC) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 4  /* sizeof(BSPlatform::BSUserContent::DLC) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_SetSize

// @f4 0x142571b10  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_begin_BSUserContent {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_begin_BSUserContent(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_begin_BSUserContent

// @f4 0x142571b30  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:336
namespace ns_bnet_impl_detail_FixedString_c_str_10_1 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_10_1(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_10_1

// @f4 0x142571b40  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:336
namespace ns_bnet_impl_detail_FixedString_c_str_256_1 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_256_1(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_256_1

// @f4 0x142571b50  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:336
namespace ns_bnet_impl_detail_FixedString_c_str_300_1 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_300_1(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_300_1

// @f4 0x142571b60  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:336
namespace ns_bnet_impl_detail_FixedString_c_str_512_0 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_512_0(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_512_0

// @f4 0x142571b70  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:336
namespace ns_bnet_impl_detail_FixedString_c_str_33_1 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_33_1(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_33_1

// @f4 0x142571b80  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:336
namespace ns_bnet_impl_detail_FixedString_c_str_64_1 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_64_1(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_64_1

// @f4 0x142571b90  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:336
namespace ns_bnet_impl_detail_FixedString_c_str_80_1 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_80_1(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_80_1

// @f4 0x142571ba0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:336
namespace ns_bnet_impl_detail_FixedString_c_str_128_1 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_128_1(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_128_1

// @f4 0x142571bb0  sdk/bethesdanet/bnet-sdk-cpp/include/ArrayView.h:52
__int64 bnet_ArrayView_bnet_VCCS_Price_cbegin(const __int64* value)
{
    return *value;
}

// @f4 0x142571bc0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:248
namespace ns_bnet_impl_FixedVector_cbegin_FixedString_16 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_FixedString_16(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_FixedString_16

// @f4 0x142571bd0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:248
namespace ns_bnet_impl_FixedVector_cbegin_64_40 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_64_40(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_64_40

// @f4 0x142571be0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:248
namespace ns_bnet_impl_FixedVector_cbegin_128_16 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_128_16(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_128_16

// @f4 0x142571bf0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:248
namespace ns_bnet_impl_FixedVector_cbegin_MediaImage {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_MediaImage(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_MediaImage

// @f4 0x142571c00  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:248
namespace ns_bnet_impl_FixedVector_cbegin_UgcReleaseNote {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_UgcReleaseNote(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_UgcReleaseNote

// @f4 0x142571c10  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:248
namespace ns_bnet_impl_FixedVector_cbegin_Platform {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_Platform(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_Platform

// @f4 0x142571c20  sdk/bethesdanet/bnet-sdk-cpp/include/ArrayView.h:56
namespace ns_bnet_ArrayView_bnet_VCCS_Price_cend {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

unsigned __int64 bnet_ArrayView_bnet_VCCS_Price_cend(Object* apThis)
{

	return (apThis->u8 * 0x710) + apThis->u0;
}
}   // namespace ns_bnet_ArrayView_bnet_VCCS_Price_cend

// @f4 0x142571c30  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:269
namespace ns_bnet_impl_FixedVector_cend_FixedString_16 {
int64_t * bnet_impl_FixedVector_cend_FixedString_16(int64_t *self)

{

  if (*self != self[1]) {

    return (int64_t *)(self[3] * 0x30 + *self);

  }

  return self + self[3] * 6 + 4;

}
}   // namespace ns_bnet_impl_FixedVector_cend_FixedString_16

// @f4 0x142571c60  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:269
int64_t * bnet_impl_FixedVector_cend_64_40(int64_t *self)

{

  if (*self != self[1]) {

    return (int64_t *)(self[3] * 0x60 + *self);

  }

  return self + self[3] * 0xc + 4;

}

// @f4 0x142571c90  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:269
namespace ns_bnet_impl_FixedVector_cend_128_16 {
int64_t * bnet_impl_FixedVector_cend_128_16(int64_t *self)

{

  if (*self != self[1]) {

    return (int64_t *)(self[3] * 0xa0 + *self);

  }

  return self + self[3] * 0x14 + 4;

}
}   // namespace ns_bnet_impl_FixedVector_cend_128_16

// @f4 0x142571cc0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:269
uint64_t bnet_impl_FixedVector_cend_MediaImage(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value2 == value3)) {
        return ((value1 * 0x4f0) + value2);
    }
    return (((value1 * 0x4f0) + 0x20) + self);
}

// @f4 0x142571ce0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:269
namespace ns_bnet_impl_FixedVector_cend_UgcReleaseNote {
uint64_t bnet_impl_FixedVector_cend_UgcReleaseNote(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value2 == value3)) {
        return ((value1 * 0x330) + value2);
    }
    return (((value1 * 0x330) + 0x20) + self);
}
}   // namespace ns_bnet_impl_FixedVector_cend_UgcReleaseNote

// @f4 0x142571d00  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:269
namespace ns_bnet_impl_FixedVector_cend_Platform {
struct Buffer {
    int* begin;
    int* end;
    void* unused10;
    int64_t index;
    int local[1];
};

// Returns the address of the current element (+0x18): in the heap block while one is in use, otherwise in the inline
// storage at +0x20.
int* bnet_impl_FixedVector_cend_Platform(Buffer* buffer)
{
    if (buffer->begin != buffer->end) {
        return &buffer->begin[buffer->index];
    }
    return &buffer->local[buffer->index];
}
}   // namespace ns_bnet_impl_FixedVector_cend_Platform

// @f4 0x142571d20  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:319
namespace ns_bnet_impl_FixedVector_data {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_data(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_data

// @f4 0x142571d30  VC/vector:1158
__int64 std_vector_data_FixedString_10(const __int64* value)
{
    return *value;
}

// @f4 0x142571d40  VC/vector:1158
__int64 std_vector_data_FixedString_64(const __int64* value)
{
    return *value;
}

// @f4 0x142571d50  VC/vector:1158
namespace ns_std_vector_data_FixedString_128 {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t std_vector_data_FixedString_128(const Object* object)
{
    return object->value;
}
}   // namespace ns_std_vector_data_FixedString_128

// @f4 0x142571d60  VC/vector:1158
__int64 std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_data_BSUserContent(const __int64* value)
{
    return *value;
}

// @f4 0x142571d70  VC/vector:1158
__int64 std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_data(const __int64* value)
{
    return *value;
}

// @f4 0x142571d80  VC/vector:1158
__int64 std_vector_data_UgcReleaseNote(const __int64* value)
{
    return *value;
}

// @f4 0x142571d90  VC/vector:1158
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_data {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_data(const Object* object)
{
    return object->value;
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_data

// @f4 0x142571da0  VC/vector:1096
namespace ns_std_vector_empty_FixedString_10 {
struct Object
{
    bool std_vector_empty_FixedString_10() const;

    void* first; // 0x00
    void* last; // 0x08
};

// Whether the range is empty.
bool Object::std_vector_empty_FixedString_10() const
{
    return first == last;
}
}   // namespace ns_std_vector_empty_FixedString_10

// @f4 0x142571db0  VC/vector:1096
namespace ns_std_vector_empty_FixedString_64 {
struct Object
{
    bool std_vector_empty_FixedString_64() const;

    void* first; // 0x00
    void* last; // 0x08
};

// Whether the range is empty.
bool Object::std_vector_empty_FixedString_64() const
{
    return first == last;
}
}   // namespace ns_std_vector_empty_FixedString_64

// @f4 0x142571dc0  VC/vector:1096
namespace ns_std_vector_empty_FixedString_128 {
struct Object
{
    bool std_vector_empty_FixedString_128() const;

    void* first; // 0x00
    void* last; // 0x08
};

// Whether the range is empty.
bool Object::std_vector_empty_FixedString_128() const
{
    return first == last;
}
}   // namespace ns_std_vector_empty_FixedString_128

// @f4 0x142571dd0  VC/vector:1096
namespace ns_std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_empty {
struct Object
{
    bool std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_empty() const;

    void* first; // 0x00
    void* last; // 0x08
};

// Whether the range is empty.
bool Object::std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_empty() const
{
    return first == last;
}
}   // namespace ns_std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_empty

// @f4 0x142571de0  VC/vector:1096
namespace ns_std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_empty {
struct Object
{
    bool std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_empty() const;

    void* first; // 0x00
    void* last; // 0x08
};

// Whether the range is empty.
bool Object::std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_empty() const
{
    return first == last;
}
}   // namespace ns_std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_empty

// @f4 0x142571df0  VC/vector:1096
namespace ns_std_vector_empty_UgcReleaseNote {
struct Object
{
    bool std_vector_empty_UgcReleaseNote() const;

    void* first; // 0x00
    void* last; // 0x08
};

// Whether the range is empty.
bool Object::std_vector_empty_UgcReleaseNote() const
{
    return first == last;
}
}   // namespace ns_std_vector_empty_UgcReleaseNote

// @f4 0x142571e00  VC/vector:1096
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_empty {
struct Object
{
    bool std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_empty() const;

    void* first; // 0x00
    void* last; // 0x08
};

// Whether the range is empty.
bool Object::std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_empty() const
{
    return first == last;
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_empty

// @f4 0x142571e10  sdk/bethesdanet/bnet-sdk-cpp/include/ArrayView.h:54
namespace ns_bnet_ArrayView_bnet_VCCS_Price_end {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

unsigned __int64 bnet_ArrayView_bnet_VCCS_Price_end(Object* apThis)
{

	return (apThis->u8 * 0x710) + apThis->u0;
}
}   // namespace ns_bnet_ArrayView_bnet_VCCS_Price_end

// @f4 0x142571e20  bscore/BSTArray.inl:308
namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_BSUserContent {
struct SourceStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" uint64_t* BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_BSUserContent(SourceStruct* self, uint64_t* dest) {
    if (self->unk10 == 0) {
        *dest = 0;
    } else {

        uint32_t count = self->unk10;
        uintptr_t* base = (uintptr_t*)self;
        uintptr_t first_element = base[0];

        *dest = (uint64_t)(first_element + (uint64_t)count * 4);
    }

    return dest;
}
}   // namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_BSUserContent

// @f4 0x142571e50  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:213
namespace ns_bnet_impl_FixedVector_front {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_front(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_front

// @f4 0x142571e60  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:352
namespace ns_bnet_impl_detail_FixedString_length_256 {
struct Object
{
    void *field00;
    void *field08;
    void *field10;
    void *value;
};

void *bnet_impl_detail_FixedString_length_256(const Object *object)
{
    return object->value;
}
}   // namespace ns_bnet_impl_detail_FixedString_length_256

// @f4 0x142571e70  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:343
// A node with three leading pointers and a payload pointer at offset 0x18.
struct PayloadHolder {
    void* unk00;
    void* unk08;
    void* unk10;
    void* payload;
};

// Returns the payload pointer stored in the node.
void* bnet_impl_detail_FixedString_size_256(PayloadHolder* self)
{
    return self->payload;
}

// @f4 0x142571e80  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:574
// A node with three leading pointers and a payload pointer at offset 0x18.
struct PayloadHolderB {
    void* unk00;
    void* unk08;
    void* unk10;
    void* payload;
};

// Returns the payload pointer stored in the node.
void* bnet_impl_FixedVector_size_MediaImage(PayloadHolderB* self)
{
    return self->payload;
}

// @f4 0x142571e90  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:574
// A node with three leading pointers and a payload pointer at offset 0x18.
struct PayloadHolderC {
    void* unk00;
    void* unk08;
    void* unk10;
    void* payload;
};

// Returns the payload pointer stored in the node.
void* bnet_impl_FixedVector_size_VCCS(PayloadHolderC* self)
{
    return self->payload;
}

// @f4 0x142571ea0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:574
struct PointerView
{
    void *field00;
    void *field08;
    void *field10;
    void *value;
};

void *bnet_impl_FixedVector_size_UgcReleaseNote(const PointerView *object)
{
    return object->value;
}

// @f4 0x142571eb0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:574
// A node with three leading pointers and a payload pointer at offset 0x18.
struct PayloadHolderD {
    void* unk00;
    void* unk08;
    void* unk10;
    void* payload;
};

// Returns the payload pointer stored in the node.
void* bnet_impl_FixedVector_size_Platform(PayloadHolderD* self)
{
    return self->payload;
}

// @f4 0x142b40fa0  bscore/bscoremath.h:46
namespace ns_init_DEG_10_BSUserContent {
extern float DEG_1_BSUserContent;
extern float DEG_10_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_10_BSUserContent()
{
    DEG_10_BSUserContent = DEG_1_BSUserContent * 10.0f;
}
}   // namespace ns_init_DEG_10_BSUserContent

// @f4 0x142b40fc0  bscore/bscoremath.h:53
extern float DEG_1_BSUserContent;
extern float DEG_120_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_120_BSUserContent()
{
    DEG_120_BSUserContent = DEG_1_BSUserContent * 120.0f;
}

// @f4 0x142b40fe0  bscore/bscoremath.h:54
namespace ns_init_DEG_135_BSUserContent {
extern float DEG_1_BSUserContent;
extern float DEG_135_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_135_BSUserContent()
{
    DEG_135_BSUserContent = DEG_1_BSUserContent * 135.0f;
}
}   // namespace ns_init_DEG_135_BSUserContent

// @f4 0x142b41000  bscore/bscoremath.h:55
extern float DEG_1_BSUserContent;
extern float DEG_150_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_150_BSUserContent()
{
    DEG_150_BSUserContent = DEG_1_BSUserContent * 150.0f;
}

// @f4 0x142b41020  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSUserContent {
extern float DEG_1_BSUserContent;
extern float DEG_15_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_15_BSUserContent()
{
    DEG_15_BSUserContent = DEG_1_BSUserContent * 15.0f;
}
}   // namespace ns_init_DEG_15_BSUserContent

// @f4 0x142b41040  bscore/bscoremath.h:56
extern float DEG_1_BSUserContent;
extern float DEG_180_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_180_BSUserContent()
{
    DEG_180_BSUserContent = DEG_1_BSUserContent * 180.0f;
}

// @f4 0x142b41060  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSUserContent {
extern "C" float DEG_TO_RAD_BSUserContent;
extern "C" float DEG_1_BSUserContent;

void init_DEG_1_BSUserContent()
{
    float val = DEG_TO_RAD_BSUserContent;
    DEG_1_BSUserContent = val;
}
}   // namespace ns_init_DEG_1_BSUserContent

// @f4 0x142b41080  bscore/bscoremath.h:57
extern float DEG_1_BSUserContent;
extern float DEG_270_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_270_BSUserContent()
{
    DEG_270_BSUserContent = DEG_1_BSUserContent * 270.0f;
}

// @f4 0x142b410a0  bscore/bscoremath.h:48
namespace ns_init_DEG_30_BSUserContent {
extern float DEG_1_BSUserContent;
extern const float real_41f00000;
extern float DEG_30_BSUserContent;

// Static initializer: the derived value is a scaled copy of the base value.
void init_DEG_30_BSUserContent()
{
    DEG_30_BSUserContent = real_41f00000 * DEG_1_BSUserContent;
}
}   // namespace ns_init_DEG_30_BSUserContent

// @f4 0x142b410c0  bscore/bscoremath.h:58
extern float DEG_1_BSUserContent;
extern float DEG_360_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_360_BSUserContent()
{
    DEG_360_BSUserContent = DEG_1_BSUserContent * 360.0f;
}

// @f4 0x142b410e0  bscore/bscoremath.h:49
namespace ns_init_DEG_45_BSUserContent {
extern float DEG_1_BSUserContent;
extern float DEG_45_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_45_BSUserContent()
{
    DEG_45_BSUserContent = DEG_1_BSUserContent * 45.0f;
}
}   // namespace ns_init_DEG_45_BSUserContent

// @f4 0x142b41100  bscore/bscoremath.h:45
extern float DEG_1_BSUserContent;
extern float DEG_5_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_5_BSUserContent()
{
    DEG_5_BSUserContent = DEG_1_BSUserContent * 5.0f;
}

// @f4 0x142b41120  bscore/bscoremath.h:50
namespace ns_init_DEG_60_BSUserContent {
extern float DEG_1_BSUserContent;
extern float DEG_60_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_60_BSUserContent()
{
    DEG_60_BSUserContent = DEG_1_BSUserContent * 60.0f;
}
}   // namespace ns_init_DEG_60_BSUserContent

// @f4 0x142b41140  bscore/bscoremath.h:51
extern float DEG_1_BSUserContent;
extern float DEG_75_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_75_BSUserContent()
{
    DEG_75_BSUserContent = DEG_1_BSUserContent * 75.0f;
}

// @f4 0x142b41160  bscore/bscoremath.h:52
namespace ns_init_DEG_90_BSUserContent {
extern float DEG_1_BSUserContent;
extern float DEG_90_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_90_BSUserContent()
{
    DEG_90_BSUserContent = DEG_1_BSUserContent * 90.0f;
}
}   // namespace ns_init_DEG_90_BSUserContent
