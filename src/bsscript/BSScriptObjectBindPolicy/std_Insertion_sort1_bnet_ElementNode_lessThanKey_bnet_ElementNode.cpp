#include "f4_common.h"
#include <algorithm>
extern int bnet_impl_StringUtil_Compare_char_uint64(const char *, const char *, size_t);
namespace bnet {
template <class Char> class BasicSubString {
  public:
    const Char *data;
    size_t size;
    BasicSubString(const BasicSubString &other) : data(other.data), size(other.size) {}
    BasicSubString &operator=(const BasicSubString &other) {
        data = other.data;
        size = other.size;
        return *this;
    }
    size_t length() const { return size; }
    bool operator<(const BasicSubString &other) const { return Compare(other) < 0; }

  private:
    int Compare(const BasicSubString &other) const {
        int cmp = bnet_impl_StringUtil_Compare_char_uint64(data, other.data, std::min(length(), other.length()));
        if (!cmp) {
            if (size != other.size)
                return size > other.size ? 1 : -1;
        }
        return cmp;
    }
};
class ElementNode;
namespace _impl {
struct NodeMemoryAllocator {
    virtual void *allocate(size_t) = 0;
    virtual void free(void *) = 0;
};
} // namespace _impl
template <class T> class CustomArrayAllocator {
  public:
    _impl::NodeMemoryAllocator *allocator;
};
namespace _impl {
template <class T, class A> class Array {
  public:
    A allocator;
    size_t count;
    T *data;
    Array(Array &&other) : allocator(other.allocator), count(other.count), data(other.data) {
        other.count = 0;
        other.data = 0;
    }
    Array &operator=(Array &&other) {
        allocator = other.allocator;
        count = other.count;
        data = other.data;
        other.count = 0;
        other.data = 0;
        return *this;
    }
    ~Array() {
        if (data) {
            T *child = data;
            for (size_t left = count; left; --left, ++child)
                if (child)
                    child->~T();
            allocator.allocator->free(data);
        }
        data = 0;
        count = 0;
    }
};
} // namespace _impl
class ElementNode {
  public:
    int type;
    BasicSubString<char> key, text;
    const BasicSubString<char> &GetKey() const { return key; }
    _impl::Array<ElementNode, CustomArrayAllocator<ElementNode>> children;
    CustomArrayAllocator<ElementNode> allocator;
    ~ElementNode() {}
    ElementNode(ElementNode &&other)
        : type(other.type), key(other.key), text(other.text), children(std::move(other.children)),
          allocator(other.allocator) {}
    ElementNode &operator=(ElementNode &&other) {
        type = other.type;
        key = other.key;
        text = other.text;
        children = std::move(other.children);
        allocator = other.allocator;
        return *this;
    }
};
} // namespace bnet
struct lessThanKey {
    bool operator()(const bnet::ElementNode &a, const bnet::ElementNode &b) const {
        return a.GetKey() < b.GetKey();
    }
};
extern bnet::ElementNode *std_Move_backward_bnet_ElementNode_bnet_ElementNode(bnet::ElementNode *, bnet::ElementNode *, bnet::ElementNode *,
                                        std::_Nonscalar_ptr_iterator_tag);
namespace std {
// src: PDB 1.10.155 0x1426dece0
template <>
void _Insertion_sort1(bnet::ElementNode *first, bnet::ElementNode *last, lessThanKey pred,
                      bnet::ElementNode *) {
    if (first == last)
        return;
    for (bnet::ElementNode *next = first; ++next != last;) {
        bnet::ElementNode *hole = next;
        bnet::ElementNode value(std::move(*next));
        if (pred(value, *first)) {
            ++hole;
            std_Move_backward_bnet_ElementNode_bnet_ElementNode(first, next, hole, std::_Ptr_cat(first, hole));
            *first = std::move(value);
        } else {
            for (bnet::ElementNode *prev = hole; pred(value, *--prev); hole = prev)
                *hole = std::move(*prev);
            *hole = std::move(value);
        }
    }
}
} // namespace std
