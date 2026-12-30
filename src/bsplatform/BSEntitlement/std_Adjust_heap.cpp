#include <algorithm>

extern int bnet_impl_StringUtil_Compare_char_uint64(const char *, const char *, size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);

struct StringBuffer {
  char *first, *last, *limit;

  void take(StringBuffer &other) {
    if (this != &other) {
      if (first) {
        bnet_impl_detail_ToValue_ctor_helper(first);
        first = 0;
        last = 0;
        limit = 0;
      }
      first = other.first;
      last = other.last;
      limit = other.limit;
      other.first = 0;
      other.last = 0;
      other.limit = 0;
    }
  }
};
struct InlineString {
  StringBuffer buffer;
  size_t length;
  char local[16];
  void bnet_impl_detail_FixedString_Append_10_uint64(const char *, size_t);
  const char *data() const {
    return buffer.limit != buffer.first ? buffer.first : local;
  }
  void clear() {
    length = 0;
    local[0] = 0;
    buffer.last = buffer.first;
  }
  InlineString &operator=(InlineString &&other) {
    clear();
    if (static_cast<size_t>(other.buffer.limit - other.buffer.first) > 0) {
      buffer.take(other.buffer);
      length = other.length;
    } else {
      bnet_impl_detail_FixedString_Append_10_uint64(other.local, other.length);
    }
    other.clear();
    return *this;
  }
  bool operator<(const InlineString &right) const {
    return bnet_impl_StringUtil_Compare_char_uint64(data(), right.data(),
                         (std::min)(length + 1, right.length + 1)) < 0;
  }
};
extern void std_Push_heap_FixedString(InlineString *, ptrdiff_t, ptrdiff_t,
                          InlineString &&);
namespace std {
template <>
inline void _Push_heap(InlineString *first, ptrdiff_t hole, ptrdiff_t top,
                       InlineString &&value) {
  std_Push_heap_FixedString(first, hole, top, std::move(value));
}
} // namespace std
// src: Child selection and upward insertion identify the heap adjustment
// algorithm.
template void std::_Adjust_heap(InlineString *, ptrdiff_t, ptrdiff_t,
                                InlineString &&);
