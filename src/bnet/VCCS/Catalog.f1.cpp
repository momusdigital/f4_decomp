// Functions of bnet/VCCS/Catalog in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <new>

// @f4 0x14268c4e0
namespace ns_bnet_VCCS_Catalog_AppendCatalogId {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern const char str_d[];

struct CatalogNumber {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[32];
    CatalogNumber() : first(nullptr), limit(nullptr), length(0) {
        local[0] = 0;
        last = first;
    }
    ~CatalogNumber() {
        if (first) bnet_impl_detail_ToValue_ctor_helper(first);
    }
    const char* Data() const { return limit == first ? local : first; }
    CatalogNumber& bnet_impl_detail_FixedString_format_32_1(const char*, ...);
};
class DynFixedString;
void bnet_Url_AppendQuery(DynFixedString*, const char*, const char*);
// src: the catalog_id query key and numeric formatter in the target.
void bnet_VCCS_Catalog_AppendCatalogId(DynFixedString* path, int id)
{
    bnet_Url_AppendQuery(path, "catalog_id", CatalogNumber().bnet_impl_detail_FixedString_format_32_1(str_d, id).Data());
}
}   // namespace ns_bnet_VCCS_Catalog_AppendCatalogId

// @f4 0x14268c590
namespace ns_bnet_VCCS_Catalog_AppendItemId {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern const char str_d[];

struct CatalogNumber {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[32];
    CatalogNumber() : first(nullptr), limit(nullptr), length(0) {
        local[0] = 0;
        last = first;
    }
    ~CatalogNumber() {
        if (first) bnet_impl_detail_ToValue_ctor_helper(first);
    }
    const char* Data() const { return limit == first ? local : first; }
    CatalogNumber& bnet_impl_detail_FixedString_format_32_1(const char*, ...);
};
class DynFixedString;
void bnet_Url_AppendQuery(DynFixedString*, const char*, const char*);
// src: the catalog_item_id query key and numeric formatter in the target.
void bnet_VCCS_Catalog_AppendItemId(DynFixedString* path, int id)
{
    bnet_Url_AppendQuery(path, "catalog_item_id", CatalogNumber().bnet_impl_detail_FixedString_format_32_1(str_d, id).Data());
}
}   // namespace ns_bnet_VCCS_Catalog_AppendItemId

// @f4 0x14268d1f0
namespace ns_bnet_VCCS_Catalog_BuildUrl_char_PageInfo {
// src: reasoned from the strings: builds the bnet VCCS catalog request URL
// "/catalog/v4/catalog-item/list" with include_fulfillments, catalog_external_id,
// start_row and stop_row query parameters.

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);        // bnet heap free hook
extern "C" const char str_Iu[];          // "%llu"-style row format

namespace bnet
{
	template <class T>
	class StdAllocator : public std::allocator<T>
	{
	public:
		template <class U> struct rebind { typedef StdAllocator<U> other; };
		StdAllocator() {}
		template <class U> StdAllocator(const StdAllocator<U>&) {}
		void deallocate(T* ptr, size_t) { bnet_impl_detail_ToValue_ctor_helper(ptr); }
	};

	template <unsigned N>
	class DynFixedString
	{
	public:
		DynFixedString() : m_length(0) { m_buffer[0] = 0; m_heap.clear(); }

		DynFixedString& bnet_impl_detail_FixedString_format_32_1(const char* format, ...);   // Format

		const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }

	private:
		std::vector<char, StdAllocator<char> > m_heap;   // 00
		size_t m_length;                                  // 18
		char m_buffer[N];                                 // 20
	};

	template <class T>
	class Optional
	{
	public:
		Optional(const Optional& rhs);
		~Optional() { if (m_present) m_present = false; }

		bool IsSet() const { return m_present; }
		const T& Get() const { return m_value; }

	private:
		T m_value;
		bool m_present;
	};

	class Url
	{
	public:
		explicit Url(const char* path) { bnet_Url_ctor_char(path); }
		Url(const Url& rhs);
		~Url() { reinterpret_cast<DynFixedString<4000>*>(m_storage)->~DynFixedString(); }

		void bnet_Url_ctor_char(const char* path);                          // constructor body
		void bnet_Url_AppendQuery(const char* key, const char* value);        // AddQueryParameter

	private:
		char m_storage[0x1000];
	};

	namespace VCCS
	{
		namespace Catalog
		{
			struct PageInfo
			{
				unsigned __int64 GetLast() const
				{
					return count ? start + (count - 1) : start;
				}

				unsigned __int64 start;
				unsigned __int64 count;
			};
		}
	}
}

bnet::Url bnet_VCCS_Catalog_BuildUrl_char_PageInfo(const char* const& catalogExternalId, const bnet::VCCS::Catalog::PageInfo& page,
	bnet::Optional<bool> includeFulfillments)
{
	bnet::Url url("/catalog/v4/catalog-item/list");
	if (includeFulfillments.IsSet())
		url.bnet_Url_AppendQuery("include_fulfillments", includeFulfillments.Get() ? "true" : "false");
	url.bnet_Url_AppendQuery("catalog_external_id", catalogExternalId);
	if (page.count > 0)
	{
		url.bnet_Url_AppendQuery("start_row", bnet::DynFixedString<32>().bnet_impl_detail_FixedString_format_32_1(str_Iu, page.start).c_str());
		url.bnet_Url_AppendQuery("stop_row", bnet::DynFixedString<32>().bnet_impl_detail_FixedString_format_32_1(str_Iu, page.GetLast()).c_str());
	}
	return url;
}
}   // namespace ns_bnet_VCCS_Catalog_BuildUrl_char_PageInfo

// @f4 0x14268d380
namespace ns_bnet_VCCS_Catalog_BuildUrl_bnet_VCCS_Catalog_CatalogId_PageInfo {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern const char str_Iu[];

// A row number formatted as text for a query value.
struct RowNumber {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[32];
    RowNumber() : first(nullptr), limit(nullptr), length(0) {
        local[0] = 0;
        last = first;
    }
    ~RowNumber() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
        }
    }
    const char* Data() const { return limit == first ? local : first; }
    RowNumber& bnet_impl_detail_FixedString_format_32_1(const char*, ...);
};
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
    size_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
namespace VCCS
{
namespace Catalog
{
enum CatalogId;

// bnet::Optional<IncludeFulfillmentsT, 1>: a value and whether it is present.
struct OptionalBool {
    bool value;
    bool present;
    OptionalBool(const OptionalBool&);
    ~OptionalBool() {
        if (present) {
            present = false;
        }
    }
};
struct PageInfo {
    size_t start;
    size_t count;
    size_t FirstRow() const { return start; }
    size_t RowCount() const { return count; }

    size_t LastRow() const {
        return RowCount() ? FirstRow() + RowCount() - 1 : FirstRow();
    }
};

template <class Id>
Url BuildUrl(Id catalogId, const PageInfo& page, OptionalBool includeFulfillments);
}
}
}

void bnet_VCCS_Catalog_AppendCatalogId_2(Url* url, bnet::VCCS::Catalog::CatalogId catalogId);

// Local to its source file in the original.
// src: PDB 1.10.155 0x14268d380
template <>
Url bnet::VCCS::Catalog::BuildUrl<bnet::VCCS::Catalog::CatalogId&>(CatalogId& catalogId, const PageInfo& page, OptionalBool includeFulfillments)
{
    Url url("/catalog/v4/catalog-item/list");
    if (includeFulfillments.present) {
        bnet_Url_AppendQuery(&url, "include_fulfillments", includeFulfillments.value ? "true" : "false");
    }
    bnet_VCCS_Catalog_AppendCatalogId_2(&url, catalogId);
    if (page.RowCount() > 0) {
        bnet_Url_AppendQuery(&url, "start_row", RowNumber().bnet_impl_detail_FixedString_format_32_1(str_Iu, page.FirstRow()).Data());
        bnet_Url_AppendQuery(&url, "stop_row", RowNumber().bnet_impl_detail_FixedString_format_32_1(str_Iu, page.LastRow()).Data());
    }
    return url;
}
}   // namespace ns_bnet_VCCS_Catalog_BuildUrl_bnet_VCCS_Catalog_CatalogId_PageInfo

// @f4 0x142691290
namespace ns_bnet_VCCS_Catalog_AppendCatalogId_2 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern const char str_d[];

struct CatalogNumber {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[32];
    CatalogNumber() : first(nullptr), limit(nullptr), length(0) {
        local[0] = 0;
        last = first;
    }
    ~CatalogNumber() {
        if (first) bnet_impl_detail_ToValue_ctor_helper(first);
    }
    const char* Data() const { return limit == first ? local : first; }
    CatalogNumber& bnet_impl_detail_FixedString_format_32_1(const char*, ...);
};
class DynFixedString;
void bnet_Url_AppendQuery(DynFixedString*, const char*, const char*);
// src: the catalog_id query key and numeric formatter in the target.
void bnet_VCCS_Catalog_AppendCatalogId_2(DynFixedString* path, int id)
{
    bnet_Url_AppendQuery(path, "catalog_id", CatalogNumber().bnet_impl_detail_FixedString_format_32_1(str_d, id).Data());
}
}   // namespace ns_bnet_VCCS_Catalog_AppendCatalogId_2
