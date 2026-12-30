#include "f4_common.h"
#include <new>
#include <vector>

struct HttpTextView {
  const char *text;
  size_t length;
  HttpTextView(const char *start, size_t count) : text(start), length(count) {}
  HttpTextView(const HttpTextView &other)
      : text(other.text), length(other.length) {}
  void trim() {
    while (length && *text == ' ') {
      ++text;
      --length;
    }
    ptrdiff_t last = length - 1;
    while (last >= 0 && text[last] == ' ')
      --last;
    length = last + 1;
  }
};
struct HttpHeaderView {
  HttpTextView name, value;
  HttpHeaderView(const HttpTextView &n, const HttpTextView &v)
      : name(n), value(v) {}
};
typedef std::vector<HttpHeaderView> Headers;
extern void std_vector_Reallocate_HttpHeader_BasicSubString(Headers *, size_t);
extern void std_vector_Reserve_HttpHeader(Headers *, size_t);
namespace std {
template <> inline void vector<HttpHeaderView>::_Reallocate(size_t count) {
  std_vector_Reallocate_HttpHeader_BasicSubString(this, count);
}
template <> inline void vector<HttpHeaderView>::_Reserve(size_t count) {
  std_vector_Reserve_HttpHeader(this, count);
}
} // namespace std
struct DynArray {
  Headers dynamic;
  size_t count;
  unsigned char storage[32 * sizeof(HttpHeaderView)];
  HttpHeaderView *fixed() {
    return reinterpret_cast<HttpHeaderView *>(storage);
  }
  HttpHeaderView *begin() { return dynamic.empty() ? fixed() : dynamic.data(); }
  HttpHeaderView *end() {
    return !dynamic.empty() ? dynamic.data() + count : fixed() + count;
  }
  void MigrateToDynamic(size_t);
  void reserve(size_t requested) {
    if (requested > (!dynamic.empty() ? dynamic.capacity() : 32))
      dynamic.reserve(requested);
  }
  void clear() {
    if (!dynamic.empty())
      dynamic.clear();
    count = 0;
  }
  void append(const HttpHeaderView &header) {
    if (!dynamic.empty()) {
      dynamic.push_back(header);
      count = dynamic.size();
    } else {
      size_t newCount = count + 1;
      if (newCount > 32) {
        MigrateToDynamic(newCount);
        dynamic.push_back(header);
        count = dynamic.size();
      } else {
        new (fixed() + (newCount - 1)) HttpHeaderView(header);
        ++count;
      }
    }
  }
};
struct HttpResponse {
  char responseState[0x230];
  DynArray headers;
  void fallback(const char *);
};
extern size_t bnet_impl_StringUtil_Count(const char *, signed char);
extern const char *FindSignedCharacter(const char *, signed char);
extern const char *bnet_impl_StringUtil_FindString_2(const char *, const char *);
extern const char str_empty_20[];
extern void bnet_HttpResponse_OnHeaderParseError(HttpResponse *, const char *);
extern void std_Sort_HttpHeader(HttpHeaderView *, HttpHeaderView *, ptrdiff_t);

inline void HttpResponse::fallback(const char *text) {
  headers.clear();
  bnet_HttpResponse_OnHeaderParseError(this, text);
}
void bnet_HttpResponse_ParseHeaders(HttpResponse *response, const char *text) {
  if (!text)
    return;
  size_t required = bnet_impl_StringUtil_Count(text, '\n') + 1;
  DynArray &headers = response->headers;
  headers.reserve(required);
  const char *cursor = text;
  while (cursor) {
    HttpTextView rawName(cursor, 0);
    if (!*cursor ||
        (cursor[0] == str_empty_20[0] && cursor[1] == str_empty_20[1]))
      break;
    const char *value = FindSignedCharacter(cursor, ':');
    // The delimiter may be null. Only subtract pointers after validating it.
    rawName.length = reinterpret_cast<uintptr_t>(value) -
                     reinterpret_cast<uintptr_t>(cursor);
    if (!value || !rawName.length) {
      response->fallback(text);
      return;
    }
    size_t nameLength = value - rawName.text;
    ++value;
    cursor = bnet_impl_StringUtil_FindString_2(value, str_empty_20);
    if (!cursor) {
      response->fallback(text);
      return;
    }
    size_t valueLength = cursor - value;
    cursor += 2;
    HttpTextView field(value, valueLength);
    HttpTextView key(rawName.text, nameLength);
    key.trim();
    field.trim();
    headers.append(HttpHeaderView(key, field));
  }
  HttpHeaderView *last = headers.end(), *first = headers.begin();
  std_Sort_HttpHeader(first, last, last - first);
}
