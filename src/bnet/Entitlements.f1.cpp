// Functions of bnet/Entitlements in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <new>
#include <string.h>
#include <type_traits>

// @f4 0x142671a80
namespace ns_bnet_Entitlements_BuildUrl {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_char(Url* url, const char* text);
void bnet_Url_AppendPath(Url* url, const char* segment);
extern const char str_d[];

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

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// A number formatted as text.
struct NumberText
{
    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[32];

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
    const char* Data() const { return limit == first ? local : first; }
    NumberText& bnet_impl_detail_FixedString_format_32_1(const char* format, ...);
};

namespace bnet
{
namespace Entitlements
{
// The original function is local to its source file; this namespace stands in for that file.
namespace ProductEntitlementsFile
{
// src: PDB 1.10.155 0x142671a80
Url BuildUrl(int productId)
{
    Url url("/entitlements/products/");
    bnet_Url_AppendPath(&url, NumberText().bnet_impl_detail_FixedString_format_32_1(str_d, productId).Data());
    bnet_Url_AppendPath(&url, "entitlements");
    return url;
}
}
}
}
}   // namespace ns_bnet_Entitlements_BuildUrl

// @f4 0x1426740b0
namespace ns_bnet_Entitlements_BuildUrl_2 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_char(Url* url, const char* text);
void bnet_Url_AppendPath(Url* url, const char* segment);
extern const char str_d[];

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

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// A number formatted as text.
struct NumberText
{
    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[32];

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
    const char* Data() const { return limit == first ? local : first; }
    NumberText& bnet_impl_detail_FixedString_format_32_1(const char* format, ...);
};

namespace bnet
{
namespace Entitlements
{
// The original function is local to its source file; this namespace stands in for that file.
namespace ConsumeMappingFile
{
// src: PDB 1.10.155 0x1426740b0
Url BuildUrl(int mappingId)
{
    Url url("/entitlements/entitlement-mappings");
    bnet_Url_AppendPath(&url, NumberText().bnet_impl_detail_FixedString_format_32_1(str_d, mappingId).Data());
    bnet_Url_AppendPath(&url, "consume");
    return url;
}
}
}
}
}   // namespace ns_bnet_Entitlements_BuildUrl_2

// @f4 0x1426ccba0
namespace ns_bnet_Entitlements_AppendSearchParams {
namespace bnet {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
class Url;
extern void bnet_Url_AppendQuery(Url *, const char *, const char *);
class SmallString {
public:
  SmallString() {
    m_pHeapBegin = 0;
    m_pHeapCapacity = 0;
    m_uiLength = 0;
    m_acBuffer[0] = 0;
    m_pHeapEnd = 0;
  }

  ~SmallString() {
    if (m_pHeapBegin) {
      bnet_impl_detail_ToValue_ctor_helper(m_pHeapBegin);
      m_pHeapBegin = 0;
      m_pHeapEnd = 0;
      m_pHeapCapacity = 0;
    }
  }

  const char *c_str() const {
    return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin;
  }

  char *m_pHeapBegin;
  char *m_pHeapEnd;
  char *m_pHeapCapacity;
  uint64_t m_uiLength;
  char m_acBuffer[16];
};

SmallString &bnet_impl_detail_FixedString_format_16_1(SmallString &arString, const char *apFormat, ...);

namespace Entitlements {
template <class T> struct OptionalStorage {
  std::_Align_type<T, sizeof(T)> m_data;
  bool present;
  T &get() { return *reinterpret_cast<T *>(&m_data); }
  const T &get() const { return *reinterpret_cast<const T *>(&m_data); }
  OptionalStorage() : present(false) {}
  OptionalStorage(const OptionalStorage &rhs) : present(rhs.present) {
    if (present)
      new (&m_data) T(rhs.get());
  }
  ~OptionalStorage() {
    if (present) {
      get().~T();
      present = false;
    }
  }
};
class OptionalInt : public OptionalStorage<int> {};
class SearchParameters {
public:
  template <size_t N> struct Text {
    char *first, *last, *limit;
    size_t length;
    char local[N];
    const char *data() const {
      if (limit != first)
        return first;
      return local;
    }
  };
  OptionalInt m_productId, m_categoryId, m_franchiseId, m_platformId;
  Text<128> m_productName;
  Text<40> m_categoryName;
  Text<40> m_franchiseName;
  struct IngameId {
    size_t length, metadata;
    char text[256];
  } m_ingameId;
  OptionalInt m_page, m_pageSize;
  OptionalInt GetProductId() const;
  OptionalInt GetCategoryId() const;
  OptionalInt GetFranchiseId() const;
  OptionalInt GetPlatformId() const;
  OptionalInt GetPage() const;
  OptionalInt GetPageSize() const;
};

// src: PC_PDB_2019 0x1426ccba0
void AppendSearchParams(Url &url, const SearchParameters &params) {
  auto addOptional = [&url](const char *key, const OptionalInt &opt) {
    if (opt.present) {
      SmallString value;
      bnet_Url_AppendQuery(&url, key, bnet_impl_detail_FixedString_format_16_1(value, "%d", opt.get()).c_str());
    }
  };

  addOptional("productID", params.GetProductId());
  addOptional("categoryID", params.GetCategoryId());
  addOptional("franchiseID", params.GetFranchiseId());
  addOptional("platformID", params.GetPlatformId());
  {
    const char *text = params.m_productName.data();
    if (strlen(text))
      bnet_Url_AppendQuery(&url, "productName", text);
  }
  {
    const char *text = params.m_categoryName.data();
    if (strlen(text))
      bnet_Url_AppendQuery(&url, "categoryName", text);
  }
  {
    const char *text = params.m_franchiseName.data();
    if (strlen(text))
      bnet_Url_AppendQuery(&url, "franchiseName", text);
  }
  {
    const char *text = params.m_ingameId.text;
    if (strlen(text))
      bnet_Url_AppendQuery(&url, "inGameId", text);
  }
  addOptional("page", params.GetPage());
  addOptional("size", params.GetPageSize());
}
} // namespace Entitlements
} // namespace bnet
}   // namespace ns_bnet_Entitlements_AppendSearchParams
