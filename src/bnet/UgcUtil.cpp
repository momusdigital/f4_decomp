// Functions of bnet/UgcUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>

// @f4 0x1426b4c70
namespace ns_bnet_UgcUtil_AppendFilterParameters {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern void* (*bnet_impl_Memory_s_allocator)(size_t auiSize);   // the library's allocator

namespace bnet {
namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(bnet_impl_Memory_s_allocator(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { bnet_impl_detail_ToValue_ctor_helper(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (apWhere) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

}  // namespace _impl
}  // namespace bnet


struct JsonWriter;

// A bnet FixedString of 16 characters: the heap vector, the length and the characters in place.
struct UTFString
{
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }
    uint64_t size() const { return uiLength; }

    std::vector<char, bnet::_impl::StdAllocator<char> > kHeap;
    uint64_t uiLength;
    char acBuffer[0x10];
};

struct CategoryEntry
{
    UTFString name;
    char extra[0x30];
};

struct JsonArrayBuilder
{
    char* buffer;
    uint64_t capacity;
    uint64_t size;
    uint64_t level;
    bool hasRoot;
    char stack[0x1f7];
    uint64_t depth;
    bool valid;
    bool pretty;

    JsonArrayBuilder()
    {
        buffer = 0;
        size = 0;
        level = 0;
        hasRoot = false;
        capacity = 0;
        depth = 0;
        valid = true;
        pretty = true;
    }
    ~JsonArrayBuilder()
    {
        if (buffer)
            bnet_impl_detail_ToValue_ctor_helper(buffer);
    }
};

// A FixedVector of categories: the heap vector, the count and the entries in place.
struct CategoryArray
{
    const CategoryEntry* begin() const { return !kHeap.empty() ? &*kHeap.begin() : acStatic; }
    const CategoryEntry* end() const { return !kHeap.empty() ? &*kHeap.begin() + uiCount : acStatic + uiCount; }
    uint64_t size() const { return uiCount; }

    std::vector<CategoryEntry, bnet::_impl::StdAllocator<CategoryEntry> > kHeap;
    uint64_t uiCount;
    CategoryEntry acStatic[1];
};

struct ModRecord
{
    UTFString text;
    char unk30[0xf0];
    CategoryArray categories;
    char unk1a0[0xea0];
    UTFString name;
    char unk1070[0x70];
    UTFString franchise;
    char unk1110[0x70];
    UTFString platform;
    UTFString product;
    char unk11e0[0x70];
    bool ccMod;
    bool hasCcMod;
    bool ccStudioMods;
    bool hasCcStudioMods;
};

void bnet_Url_AppendQuery(JsonWriter* writer, const char* key, const char* value);
void bnet_Url_AppendQuery_QueryArray(JsonWriter* writer, const char* key, JsonArrayBuilder* value);
void bnet_QueryArray_Open(JsonArrayBuilder* builder);
void bnet_QueryArray_Push_char(JsonArrayBuilder* builder, const char* value);
void bnet_QueryArray_Close(JsonArrayBuilder* builder);

// Writes a mod record's query fields (and the user name) as JSON members.
void bnet_UgcUtil_AppendFilterParameters(ModRecord* record, const UTFString* username, JsonWriter* writer)
{
    if (username && username->size() > 0)
        bnet_Url_AppendQuery(writer, "username", username->c_str());
    if (!record)
        return;
    if (record->name.size() > 0)
        bnet_Url_AppendQuery(writer, "name", record->name.c_str());
    if (record->franchise.size() > 0)
        bnet_Url_AppendQuery(writer, "franchise", record->franchise.c_str());
    if (record->platform.size() > 0)
        bnet_Url_AppendQuery(writer, "platform", record->platform.c_str());
    if (record->product.size() > 0)
        bnet_Url_AppendQuery(writer, "product", record->product.c_str());
    if (record->text.size() > 0)
        bnet_Url_AppendQuery(writer, "text", record->text.c_str());

    if (record->categories.size() > 0)
    {
        JsonArrayBuilder builder;
        const CategoryEntry* entry = record->categories.begin();
        const CategoryEntry* last = record->categories.end();
        bnet_QueryArray_Open(&builder);
        for (; entry != last; ++entry)
            bnet_QueryArray_Push_char(&builder, entry->name.c_str());
        bnet_QueryArray_Close(&builder);
        bnet_Url_AppendQuery_QueryArray(writer, "category", &builder);
    }

    const char* trueText = "true";
    const char* falseText = "false";
    if (record->hasCcMod)
        bnet_Url_AppendQuery(writer, "cc_mod", record->ccMod ? trueText : falseText);
    if (record->hasCcStudioMods)
        bnet_Url_AppendQuery(writer, "cc_studio_mods", record->ccStudioMods ? trueText : falseText);
}
}   // namespace ns_bnet_UgcUtil_AppendFilterParameters

// @f4 0x1426b4f20
namespace ns_bnet_UgcUtil_GenerateBrowseUrl {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern const char str_d[];
extern const char str_asc[];

// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_char(Url* url, const char* text);
void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor_char(this, text); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
namespace _detail
{
class UgcPageFilterInfo
{
public:
    int sort;
    int order;
    int page;
    int numberResults;
};

class UgcFilterInfo;
class UgcAuthorFilterInfo;
}

class UgcUtil
{
public:
    static Url GenerateBrowseUrl(const char* basePath, const _detail::UgcPageFilterInfo* pageFilter,
                                 const _detail::UgcFilterInfo* filter, const _detail::UgcAuthorFilterInfo* authorFilter);
};
}

void bnet_UgcUtil_AppendFilterParameters(const bnet::_detail::UgcFilterInfo* filter, const bnet::_detail::UgcAuthorFilterInfo* authorFilter, Url* url);
// The query value of a sort setting.
const char* bnet_UgcUtil_GetBrowseSortString(int sort);

// A number formatted as text for a query value.
struct NumberText
{
    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[128];

    NumberText() : first(nullptr), limit(nullptr), length(0)
    {
        local[0] = 0;
        last = first;
    }
    ~NumberText()
    {
        if (first)
            bnet_impl_detail_ToValue_ctor_helper(first);
    }
    void bnet_impl_detail_FixedString_format_128_1(const char* format, ...);
    const char* Data() const { return limit - first ? first : local; }
};

// src: PDB 1.10.155 0x1426b4f20
Url bnet::UgcUtil::GenerateBrowseUrl(const char* basePath, const _detail::UgcPageFilterInfo* pageFilter,
                                     const _detail::UgcFilterInfo* filter, const _detail::UgcAuthorFilterInfo* authorFilter)
{
    Url url(basePath);
    if (pageFilter)
    {
        NumberText number;
        number.bnet_impl_detail_FixedString_format_128_1(str_d, pageFilter->page);
        bnet_Url_AppendQuery(&url, "page", number.Data());
        const char* sort = bnet_UgcUtil_GetBrowseSortString(pageFilter->sort);
        if (*sort)
            bnet_Url_AppendQuery(&url, "sort", sort);
        switch (pageFilter->order)
        {
        case 1: bnet_Url_AppendQuery(&url, "order", str_asc); break;
        case 2: bnet_Url_AppendQuery(&url, "order", "desc"); break;
        }
        number.bnet_impl_detail_FixedString_format_128_1(str_d, pageFilter->numberResults);
        bnet_Url_AppendQuery(&url, "number_results", number.Data());
    }
    bnet_UgcUtil_AppendFilterParameters(filter, authorFilter, &url);
    return url;
}
}   // namespace ns_bnet_UgcUtil_GenerateBrowseUrl

// @f4 0x1426b50a0
namespace ns_bnet_UgcUtil_GenerateBrowseUrlByAuthor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern const char str_d[];

// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_char(Url* url, const char* text);
void bnet_Url_AppendPath(Url* url, const char* segment);
void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor_char(this, text); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
class UgcBrowseInfo
{
public:
    char unk0000[0x1258];
    char filterBlock[0x68];
    int page;
    int numberResults;
};

class UgcUtil
{
public:
    static Url GenerateBrowseUrlByAuthor(const char* basePath, const UgcBrowseInfo& info, const char* authorId);
};
}

void bnet_UgcUtil_AppendFilterParameters(const bnet::UgcBrowseInfo* info, const void* filters, Url* url);

// A number formatted as text for a query value.
struct NumberText
{
    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[128];

    NumberText() : first(nullptr), limit(nullptr), length(0)
    {
        local[0] = 0;
        last = first;
    }
    ~NumberText()
    {
        if (first)
            bnet_impl_detail_ToValue_ctor_helper(first);
    }
    void bnet_impl_detail_FixedString_format_128_1(const char* format, ...);
    const char* Data() const { return limit - first ? first : local; }
};

// src: PDB 1.10.155 0x1426b50a0
Url bnet::UgcUtil::GenerateBrowseUrlByAuthor(const char* basePath, const UgcBrowseInfo& info, const char* authorId)
{
    Url url(basePath);
    bnet_Url_AppendPath(&url, "author");
    NumberText number;
    number.bnet_impl_detail_FixedString_format_128_1(str_d, info.page);
    bnet_Url_AppendQuery(&url, "page", number.Data());
    number.bnet_impl_detail_FixedString_format_128_1(str_d, info.numberResults);
    bnet_Url_AppendQuery(&url, "number_results", number.Data());
    bnet_Url_AppendQuery(&url, "author_id", authorId);
    bnet_UgcUtil_AppendFilterParameters(&info, &info.filterBlock, &url);
    return url;
}
}   // namespace ns_bnet_UgcUtil_GenerateBrowseUrlByAuthor
