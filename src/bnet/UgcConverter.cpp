// Functions of bnet/UgcConverter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>
#include <algorithm>
#include <stdlib.h>
#include <type_traits>

// @f4 0x1426acf80
namespace ns_bnet_UgcConverter_ConvertAuthorArray {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apBlock);   // the library's deallocator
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

namespace _detail {

// A FixedString without overflow: the characters always in place.  src: bnet SDK (mangled names)
template <class Char, unsigned N, bool Overflow, bool Terminate, class Allocator>
class FixedString {
public:
    FixedString& operator=(const Char* apText) {
        Clear();
        Append(apText, bnet_impl_StringUtil_CodePointLength_char(apText));
        return *this;
    }
    void Clear() {
        uiSize = 0;
        aStorage[0] = 0;
    }
    static unsigned __int64 bnet_impl_StringUtil_CodePointLength_char(const Char* apText);   // the text's length (char_traits)

private:
    void Append(const Char* apText, unsigned __int64 auiCount);   // Append

    void* pReserved;
    unsigned __int64 uiSize;
    Char aStorage[N];
};

}  // namespace _detail

template <unsigned N, bool Overflow, bool Terminate, class Allocator>
class FixedString : public _detail::FixedString<char, N, Overflow, Terminate, Allocator> {
public:
    FixedString& operator=(const char* apText) {
        _detail::FixedString<char, N, Overflow, Terminate, Allocator>::operator=(apText);
        return *this;
    }
};

}  // namespace _impl

enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

}  // namespace bnet

typedef bnet::_impl::FixedString<512, false, false, bnet::_impl::StdAllocator<char> > ErrorText;

// The map's LocalFixedString: a FixedString of 40 characters (heap vector, length, characters in place).
struct LocalFixedString {
    LocalFixedString() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    LocalFixedString(LocalFixedString&& arOther);

    std::vector<char, bnet::_impl::StdAllocator<char> > kHeap;
    unsigned __int64 uiLength;
    char acBuffer[40];
};

// The map's DynArray: a FixedVector of 20 strings (heap vector, count, strings in place).
class DynArray {
public:
    unsigned __int64 size() const { return uiCount; }
    unsigned __int64 capacity() const { return !kHeap.empty() ? kHeap.capacity() : 20; }
    void reserve(unsigned __int64 auiCount) {
        if (auiCount > capacity())
            std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_reserve(auiCount);
    }
    void push_back(LocalFixedString&& arValue);
    LocalFixedString& bnet_impl_FixedVector_back_UgcAuthor();          // back()
    void std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_reserve(unsigned __int64 auiCount);   // the heap vector's reserve

private:
    std::vector<LocalFixedString, bnet::_impl::StdAllocator<LocalFixedString> > kHeap;
    unsigned __int64 uiCount;
    unsigned char acStatic[20 * sizeof(LocalFixedString)];
};

// One child node of the reply (16 bytes).
struct NodeRef {
    const void* pNode;
    const void* pExtra;
};

// A FixedVector of 40 child nodes: the heap vector, the count and the nodes in place.
struct NodeArray {
    NodeArray() : pFirst(0), pLast(0), pEnd(0), uiCount(0) {}
    NodeRef* data() const { return pFirst; }
    const NodeRef* beginFrom(const NodeRef* pFirst) const { return pFirst != pLast ? pFirst : acStatic; }
    const NodeRef* endFrom(const NodeRef* pFirst, unsigned __int64 uiSize) const { return pFirst != pLast ? pFirst + uiSize : acStatic + uiSize; }
    unsigned __int64 size() const { return uiCount; }

    NodeRef* pFirst;
    NodeRef* pLast;
    NodeRef* pEnd;
    unsigned __int64 uiCount;
    NodeRef acStatic[40];
};

struct ElementNode;
int bnet_ElementNode_GetSubStringArray_40(const ElementNode* apNode, const char* apName, NodeArray& arNodes);   // GetElementNodeArray
void bnet_JsonSubString_CopyTo_40_1(const NodeRef* apNode, LocalFixedString* apText);                        // converts one user

namespace bnet {
struct UgcConverter {
    static void ConvertAuthorArray(const ElementNode* apNode, DynArray& arUsers, BNetError& arError, ErrorText& arErrorText);
};
}  // namespace bnet

// src: PC_PDB_2019 0x1426acf80: reads the "users" array of an author reply into the user names.
void bnet::UgcConverter::ConvertAuthorArray(const ElementNode* apNode, DynArray& arUsers, bnet::BNetError& arError, ErrorText& arErrorText)
{
    arError = static_cast<bnet::BNetError>(0x0002000000000005ull);
    NodeArray kNodes;
    const int iError = bnet_ElementNode_GetSubStringArray_40(apNode, "users", kNodes);
    NodeRef* pData = kNodes.data();
    if (iError != 0) {
        arErrorText = "Author array converter: \"users\" not found in Json";
        if (pData != 0)
            bnet_impl_detail_ToValue_ctor_helper(pData);
        return;
    }
    arError = bnet::BNET_OK;
    const unsigned __int64 uiUsersSize = arUsers.size();
    const unsigned __int64 uiSize = kNodes.size();
    arUsers.reserve(uiUsersSize + uiSize);
    for (const NodeRef* pNode = kNodes.beginFrom(pData), *pEnd = kNodes.endFrom(pData, uiSize); pNode != pEnd; ++pNode) {
        arUsers.push_back(LocalFixedString());
        bnet_JsonSubString_CopyTo_40_1(pNode, &arUsers.bnet_impl_FixedVector_back_UgcAuthor());
        if (arError != bnet::BNET_OK)
            break;
    }
    if (pData != 0)
        bnet_impl_detail_ToValue_ctor_helper(pData);
}
}   // namespace ns_bnet_UgcConverter_ConvertAuthorArray

// @f4 0x1426ad140
namespace ns_bnet_UgcConverter_ConvertComment {
namespace bnet {
struct JsonSubString {
  const char *data;
  size_t size;
  JsonSubString() : data(0), size(0) {}
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
class ElementNode;
namespace _impl {
template <class T> class StdAllocator {};
template <int Capacity, int Grow = 0, int Flags = 0,
          class Allocator = StdAllocator<char>>
class FixedString {
public:
  char *first, *last, *limit;
  size_t length;
  char buffer[Capacity];
  FixedString() : first(0), limit(0), length(0) {
    buffer[0] = 0;
    last = first;
  }
  ~FixedString() {
    if (first)
      bnet_impl_detail_ToValue_ctor_helper(first);
  }
  size_t heapCapacity() const { return limit - first; }
  const char *text() const { return heapCapacity() ? first : buffer; }
};
template <> class FixedString<512> {
public:
  size_t capacity, length;
  char buffer[512];
};
} // namespace _impl
class UgcComment {
public:
  _impl::FixedString<64, 1, 1> m_username;
  _impl::FixedString<10, 1, 1> m_authorId;
  _impl::FixedString<32, 1, 1> m_commentId;
  _impl::FixedString<512, 1, 0> m_comment;
  _impl::FixedString<256, 1, 1> m_avatar;
  _impl::FixedString<33, 1, 1> m_published, m_updated;
};
enum BNetError : unsigned __int64 {
  Success = 0,
  MissingField = 0x2000000000005ULL
};
class UgcConverter {
public:
  static void ConvertComment(const ElementNode *, UgcComment &, BNetError &,
                             _impl::FixedString<512> &);
};
extern int bnet_ElementNode_GetString(const ElementNode *, const char *, JsonSubString *);
extern int bnet_ElementNode_GetInteger(const ElementNode *, const char *, unsigned *);
extern size_t bnet_impl_StringUtil_CodePointLength_char(const char *);
extern void bnet_impl_detail_FixedString_Append_char_512_0_uint64(void *, const char *, size_t);
extern void bnet_JsonSubString_CopyTo_64_1(const JsonSubString *, void *);
extern void bnet_JsonSubString_CopyTo_32_1(const JsonSubString *, void *);
extern void bnet_JsonSubString_CopyTo_512_1_0(const JsonSubString *, void *);
extern void bnet_JsonSubString_CopyTo_33_1(const JsonSubString *, void *);
extern void bnet_JsonSubString_CopyTo_256_1(const JsonSubString *, void *);
extern void bnet_JsonSubString_CopyTo_10_1(const JsonSubString *, void *);
extern _impl::FixedString<128, 1, 1> &
bnet_impl_detail_FixedString_format_128_1(_impl::FixedString<128, 1, 1> *, const char *, ...);
extern const char str_Content_comment_converter_username_not_f[], str_Content_comment_converter_comment_id_not[], str_Content_comment_converter_comment_not_fo[],
    str_Content_comment_converter_avatar_not_fou[], str_Content_comment_converter_published_not[], str_Content_comment_converter_author_id_not[];
inline void missing(_impl::FixedString<512> &error, const char *message) {
  error.length = 0;
  error.buffer[0] = 0;
  bnet_impl_detail_FixedString_Append_char_512_0_uint64(&error, message, bnet_impl_StringUtil_CodePointLength_char(message));
}
// src: PDB 1.10.155
void UgcConverter::ConvertComment(const ElementNode *node, UgcComment &out,
                                  BNetError &result,
                                  _impl::FixedString<512> &error) {
  result = MissingField;
  JsonSubString field;
  if (bnet_ElementNode_GetString(node, "username", &field))
    return missing(error, str_Content_comment_converter_username_not_f);
  bnet_JsonSubString_CopyTo_64_1(&field, &out.m_username);
  field.data = 0;
  field.size = 0;
  if (bnet_ElementNode_GetString(node, "comment_id", &field))
    return missing(error, str_Content_comment_converter_comment_id_not);
  bnet_JsonSubString_CopyTo_32_1(&field, &out.m_commentId);
  field.data = 0;
  field.size = 0;
  if (bnet_ElementNode_GetString(node, "comment", &field))
    return missing(error, str_Content_comment_converter_comment_not_fo);
  bnet_JsonSubString_CopyTo_512_1_0(&field, &out.m_comment);
  field.data = 0;
  field.size = 0;
  if (!bnet_ElementNode_GetString(node, "updated", &field))
    bnet_JsonSubString_CopyTo_33_1(&field, &out.m_updated);
  field.data = 0;
  field.size = 0;
  if (bnet_ElementNode_GetString(node, "avatar", &field))
    return missing(error, str_Content_comment_converter_avatar_not_fou);
  bnet_JsonSubString_CopyTo_256_1(&field, &out.m_avatar);
  field.data = 0;
  field.size = 0;
  if (bnet_ElementNode_GetString(node, "published", &field))
    return missing(error, str_Content_comment_converter_published_not);
  bnet_JsonSubString_CopyTo_33_1(&field, &out.m_published);
  field.data = 0;
  field.size = 0;
  if (bnet_ElementNode_GetString(node, "author_id", &field)) {
    unsigned authorId = 0;
    if (bnet_ElementNode_GetInteger(node, "author_id", &authorId))
      return missing(error, str_Content_comment_converter_author_id_not);
    _impl::FixedString<128, 1, 1> formatted;
    bnet_impl_detail_FixedString_format_128_1(&formatted, "\"%d\"", authorId);
    field.data = formatted.text();
    field.size = formatted.length;
  }
  bnet_JsonSubString_CopyTo_10_1(&field, &out.m_authorId);
  result = Success;
}
} // namespace bnet
}   // namespace ns_bnet_UgcConverter_ConvertComment

// @f4 0x1426ad480
namespace ns_bnet_UgcConverter_ConvertCommentArray {
namespace std {
// src: MSVC 2012 runtime
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

// The SDK's free hook (StdAllocator::deallocate calls through it).
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet {
namespace _impl {

template <class T> class StdAllocator;

// A vector with room for N elements inline; past that it moves into its heap vector.  src: bnet SDK (mangled names)
template <class T, int N, int A, class Allocator>
class FixedVector {
public:
    FixedVector() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}
    ~FixedVector()
    {
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
        }
    }

    __forceinline size_t size() const { return m_uiSize; }
    __forceinline bool UsesFixed() const { return m_pFirst == m_pLast; }
    __forceinline T* Fixed() { return m_acFixed; }
    __forceinline const T* Fixed() const { return m_acFixed; }
    __forceinline size_t HeapCapacity() const { return m_pEnd - m_pFirst; }
    __forceinline size_t capacity() const { return !UsesFixed() ? HeapCapacity() : N; }

    __forceinline const T* begin() const { return UsesFixed() ? Fixed() : m_pFirst; }
    __forceinline const T* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }

    __forceinline void reserve(size_t auiCount)
    {
        if (auiCount > capacity()) {
            std_vector_reserve_UgcComment(auiCount);
        }
    }

    // Moves to the heap (when needed) and reserves the count.
    void std_vector_reserve_UgcComment(size_t auiCount);
    // Appends a copy (FixedVector::PushBack).
    void bnet_impl_FixedVector_push_back_UgcComment(const T& arValue);
    // The last element (LastSlotAddress).
    T* bnet_impl_FixedVector_back_UgcComment();

    T* m_pFirst;        // 00
    T* m_pLast;         // 08
    T* m_pEnd;          // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T)];  // 20
};


// The SDK's allocation hook (StdAllocator::allocate calls through it).
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

// A fixed vector of pointers; every operation is written here, as the SDK headers define them.
template <class T, int N, int A, class Allocator>
class FixedVector<T*, N, A, Allocator> {
public:
    FixedVector() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}
    ~FixedVector()
    {
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
        }
    }

    size_t size() const { return m_uiSize; }
    bool UsesFixed() const { return m_pFirst == m_pLast; }
    T** Fixed() { return m_acFixed; }
    T* const* Fixed() const { return reinterpret_cast<T* const*>(m_acFixed); }
    size_t HeapCapacity() const { return m_pEnd - m_pFirst; }
    size_t capacity() const { return !UsesFixed() ? HeapCapacity() : N; }
    T* const* begin() const { return UsesFixed() ? Fixed() : m_pFirst; }
    T* const* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }

    void clear()
    {
        if (!UsesFixed()) {
            m_pLast = m_pFirst;
        }
        m_uiSize = 0;
    }

    void Reallocate(size_t auiCount)
    {
        T** pNew = (bnet_impl_Memory_s_allocator(auiCount * sizeof(T*)));
        size_t uiUsed = m_pLast - m_pFirst;
        for (size_t i = 0; i < uiUsed; ++i) {
            pNew[i] = m_pFirst[i];
        }
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
        }
        m_pFirst = pNew;
        m_pLast = pNew + uiUsed;
        m_pEnd = pNew + auiCount;
    }

    void reserve(size_t auiCount)
    {
        if (auiCount > capacity() && HeapCapacity() < auiCount) {
            if (auiCount > (size_t)-1 / sizeof(T*)) {
                std::_Xlength_error("vector<T> too long");
            }
            Reallocate(auiCount);
        }
    }

    void HeapPushBack(T* apValue)
    {
        if (m_pLast == m_pEnd) {
            Reallocate((m_pEnd - m_pFirst) * 2 + 1);
        }
        *m_pLast++ = apValue;
        m_uiSize = m_pLast - m_pFirst;
    }

    void push_back(T* apValue)
    {
        if (!UsesFixed()) {
            HeapPushBack(apValue);
        } else if (m_uiSize + 1 > N) {
            Reallocate(m_uiSize + 1);
            for (size_t i = 0; i < m_uiSize; ++i) {
                *m_pLast++ = Fixed()[i];
            }
            HeapPushBack(apValue);
        } else {
            Fixed()[m_uiSize++] = apValue;
        }
    }

    T** m_pFirst;       // 00
    T** m_pLast;        // 08
    T** m_pEnd;         // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T*)];    // 20
};

// A string with a fixed buffer.  src: bnet SDK (mangled names)
template <unsigned __int64 Capacity, int A, int B, class Allocator>
class FixedString {
public:
    // Appends text.
    void bnet_impl_detail_FixedString_Append_char_512_0_uint64(const char* apText, size_t auiLength);

    FixedString& operator=(const char* apText)
    {
        m_uiSize = 0;
        m_acBuffer[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(apText, bnet_impl_StringUtil_CodePointLength_char(apText));
        return *this;
    }

    // char_traits length.
    static size_t bnet_impl_StringUtil_CodePointLength_char(const char* apText);

    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    template <class Vector>
    ErrorCode GetElementNodeArray(const char* apName, Vector& arNodes) const;
    // This unit's own copy of GetElementNodeArray (the linker kept both); it touches only what it is given.
    __declspec(noalias) ErrorCode bnet_ElementNode_GetElementNodeArray_25(const char* apName,
        _impl::FixedVector<const ElementNode*, 25, 1, _impl::StdAllocator<const ElementNode*> >& arNodes) const;

    // Finds the named child element of the given kind.
    ErrorCode bnet_ElementNode_GetNodeReference(const char* apName, const ElementNode*& arpChild, int aiKind) const;

    char acHeader[0x30];
    size_t m_uiChildCount;          // 30
    const ElementNode* m_pChildren; // 38
    uint64_t m_uiUnused40;
};

// Collects the children of the named array element.
template <class Vector>
ElementNode::ErrorCode ElementNode::GetElementNodeArray(const char* apName, Vector& arNodes) const
{
    arNodes.clear();
    const ElementNode* pArray;
    ErrorCode eResult = bnet_ElementNode_GetNodeReference(apName, pArray, 2);
    if (eResult == kOK) {
        const ElementNode* pChild = pArray->m_pChildren;
        arNodes.reserve(arNodes.size() + pArray->m_uiChildCount);
        for (; pChild != pArray->m_pChildren + pArray->m_uiChildCount; ++pChild) {
            arNodes.push_back(pChild);
        }
    }
    return eResult;
}

// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

// One comment on user-generated content (layout opaque here: built and destroyed out of line).
class UgcComment {
public:
    char acData[0x4a0];
};

// A comment being built: constructed by the SDK's out-of-line constructor, destroyed by its destructor.
class UgcCommentStorage_bnet_UgcComment_dtor : public UgcComment {
public:
    ~UgcCommentStorage_bnet_UgcComment_dtor();
};
class UgcCommentTemp_bnet_UgcComment_ctor_2 : public UgcCommentStorage_bnet_UgcComment_dtor {
public:
    UgcCommentTemp_bnet_UgcComment_ctor_2();
};

class UgcConverter {
public:
    static void ConvertComment(const ElementNode* apNode, UgcComment& arComment, BNetError& arError,
        _impl::FixedString<0x200, 0, 0, _impl::StdAllocator<char> >& arErrorText);
    // src: PC_PDB_2019 0x1426ad480
    static void ConvertCommentArray(const ElementNode* apRoot,
        _impl::FixedVector<UgcComment, 20, 1, _impl::StdAllocator<UgcComment> >& arComments, BNetError& arError,
        _impl::FixedString<0x200, 0, 0, _impl::StdAllocator<char> >& arErrorText);
};

}  // namespace bnet

typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 25, 1, bnet::_impl::StdAllocator<const bnet::ElementNode*> > ElementNodeArray;
typedef bnet::_impl::FixedVector<bnet::UgcComment, 20, 1, bnet::_impl::StdAllocator<bnet::UgcComment> > UgcCommentArray;

// "missing comments array" message.
extern const char str_Content_comment_array_converter_comments[];

// Parses the "comments" array of a reply into comments; stops at the first element that fails.
// src: PC_PDB_2019 0x1426ad480
void bnet::UgcConverter::ConvertCommentArray(const bnet::ElementNode* apRoot, UgcCommentArray& arComments,
    bnet::BNetError& arError, bnet::_impl::FixedString<0x200, 0, 0, bnet::_impl::StdAllocator<char> >& arErrorText)
{
    arError = static_cast<bnet::BNetError>(0x0002000000000005ull);
    ElementNodeArray kNodes;
    if (apRoot->bnet_ElementNode_GetElementNodeArray_25("comments", kNodes) != bnet::ElementNode::kOK) {
        arErrorText = str_Content_comment_array_converter_comments;
        return;
    }
    arError = bnet::BNET_OK;
    arComments.reserve(arComments.size() + kNodes.size());
    for (const bnet::ElementNode* const* pNode = kNodes.begin(), * const* pEnd = kNodes.end(); pNode != pEnd; ++pNode) {
        arComments.bnet_impl_FixedVector_push_back_UgcComment(bnet::UgcCommentTemp_bnet_UgcComment_ctor_2());
        bnet::UgcConverter::ConvertComment(*pNode, *arComments.bnet_impl_FixedVector_back_UgcComment(), arError, arErrorText);
        if (arError != bnet::BNET_OK) {
            break;
        }
    }
}
}   // namespace ns_bnet_UgcConverter_ConvertCommentArray

// @f4 0x1426ad610
namespace ns_bnet_UgcConverter_ConvertContent {


// Heap free and CRT container orphan function pointers used by bnet::_impl::StdAllocator / std::vector.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void*);

extern const char str_version[];  // "version"
extern const char str_lang[];  // "lang"
extern const char str_description[];  // "description"
extern const char str_name[];  // "name"
extern const char str_price[];  // "price"
extern const char str_rating[];  // "rating"
extern const char str_state[];  // "state"
extern const char str_content_id[];  // "content_id"
extern const char str_categories[];  // "categories"
extern const char str_required_mods[];  // "required_mods"
extern const char str_required_dlc[];  // "required_dlc"
extern const char str_wip[];  // "wip"
extern const char str_cc_mod[];  // "cc_mod"
extern const char str_bundle[];  // "bundle"
extern const char str_entitlement_id[];  // "entitlement_id"
extern const char str_is_public[];  // "is_public"
extern const char str_is_published[];  // "is_published"
extern const char str_product[];  // "product"
extern const char str_platform[];  // "platform"
extern const char str_username[];  // "username"
extern const char str_catalog_item_id[];  // "catalog_item_id"
extern const char str_Content_converter_content_id_not_found_i[];  // "Content converter: \"content_id\" not found in Json"
extern const char str_d_4[];  // "\"%d\""
extern const char str_Content_converter_name_not_found_in_Json[];  // "Content converter: \"name\" not found in Json"
extern const char str_Content_converter_description_not_found[];  // "Content converter: \"description\" not found in Json"
extern const char str_Content_converter_product_not_found_in_J[];  // "Content converter: \"product\" not found in Json"
extern const char str_published[];  // "published"
extern const char str_updated[];  // "updated"
extern const char str_Content_converter_updated_not_found_in_J[];  // "Content converter: \"updated\" not found in Json"
extern const char str_Content_converter_content_id_not_found_a[];  // "Content converter: \"content_id\" not found a required mod in Json"
extern const char str_platform_data[];  // "platform_data"
extern const char str_Content_converter_entitlement_id_not_fou[];  // "Content converter: \"entitlement_id\" not found in Json"
extern const char str_author_id[];  // "author_id"
extern const char str_Content_converter_author_id_not_found_in[];  // "Content converter: \"author_id\" not found in Json"
extern const char str_Content_converter_username_not_found_in[];  // "Content converter: \"username\" not found in Json"
extern const char str_cdp_branch_id[];  // "cdp_branch_id"
extern const char str_cdp_product_id[];  // "cdp_product_id"
extern const char str_Content_converter_version_not_found_in_J[];  // "Content converter: \"version\" not found in Json"
extern const char str_depot_size[];  // "depot_size"
extern const char str_preview_file_url[];  // "preview_file_url"
extern const char str_preview_file_size[];  // "preview_file_size"
extern const char str_Content_converter_preview_file_size_not[];  // "Content converter: \"preview_file_size\" not found in Json"
extern const char str_view_count[];  // "view_count"
extern const char str_Content_converter_view_count_not_found_i[];  // "Content converter: \"view_count\" not found in Json"
extern const char str_follower_count[];  // "follower_count"
extern const char str_Content_converter_follower_count_not_fou[];  // "Content converter: \"follower_count\" not found in Json"
extern const char str_like_count[];  // "like_count"
extern const char str_Content_converter_like_count_not_found_i[];  // "Content converter: \"like_count\" not found in Json"
extern const char str_rating_count[];  // "rating_count"
extern const char str_is_subscribed[];  // "is_subscribed"
extern const char str_Content_converter_is_subscribed_not_foun[];  // "Content converter: \"is_subscribed\" not found in Json"
extern const char str_can_mark_as_public[];  // "can_mark_as_public"
extern const char str_mark_public_date[];  // "mark_public_date"
extern const char str_download_count_all[];  // "download_count_all"
extern const char str_Content_converter_download_count_all_not[];  // "Content converter: \"download_count_all\" not found in Json"
extern const char str_download_count_week[];  // "download_count_week"
extern const char str_Content_converter_download_count_week_no[];  // "Content converter: \"download_count_week\" not found in Json"
extern const char str_media[];  // "media"
extern const char str_Content_converter_catalog_item_id_not_fo[];  // "Content converter: \"catalog_item_id\" not found in Json"
extern const char str_prices[];  // "prices"
extern const char str_ConvertItem_prices_or_price_not_found_in[];  // "ConvertItem: \"prices\" or \"price\" not found in JSON"
extern const char str_Content_converter_state_not_found_on_a_p[];  // "Content converter: \"state\" not found on a platform in platform_data"
extern const char str_Content_converter_state_contained_an_inv[];  // "Content converter: \"state\" contained an invalid value"

// Callees by bound address.
extern int bnet_ElementNode_GetString(const void* node, const char* key, void* out);
extern int bnet_ElementNode_GetInteger(const void* node, const char* key, int* out);
extern int bnet_ElementNode_GetBool(const void* node, const char* key, bool* out);
extern int bnet_ElementNode_GetDouble(const void* node, const char* key, double* out);
extern int bnet_ElementNode_GetNode(const void* node, const char* key, void** out);
extern int bnet_ElementNode_GetSizeType(const void* node, const char* key, unsigned __int64* out);
extern int bnet_ElementNode_GetUnsignedLongLong(const void* node, const char* key, unsigned __int64* out);
extern int bnet_ElementNode_GetSubStringArray_40(const void* node, const char* key, void* out);
extern int bnet_ElementNode_GetElementNodeArray_32(const void* node, const char* key, void* out);
extern int GetJsonElementHelper(const void* node, const char* key, const void** out, int elementType);
extern void* bnet_ElementNode_GetChildren(void* node);

extern void bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_dtor(void* self);
extern void bnet_impl_FixedVector_dtor_JsonSubString_40(void* self);
extern void bnet_impl_detail_FixedString_format_128_1(void* self, const char* format, ...);
extern unsigned __int64 bnet_impl_StringUtil_CodePointLength_char(const char* text);
extern void bnet_impl_detail_FixedString_Append_char_512_0_uint64(void* self, const char* text, unsigned __int64 length);
extern void bnet_impl_detail_FixedString_Append_char_512(void* self, const char* text);
extern void bnet_impl_FixedString_operator_assign_512_0_2(void* self, const char* text);
extern char bnet_JsonSubString_GetSpecialChar(char escaped);
extern unsigned __int64 bnet_impl_StringUtil_UTF16toUTF8_10_1(const char* text, unsigned __int64 length, void* out);
extern unsigned __int64 bnet_impl_StringUtil_UTF16toUTF8_50_1(const char* text, unsigned __int64 length, void* out);
extern void bnet_impl_detail_FixedString_Append_10_uint64(void* self, const char* text, unsigned __int64 length);
extern void bnet_impl_detail_FixedString_Append_50_uint64(void* self, const char* text, unsigned __int64 length);
extern void bnet_impl_detail_FixedString_Append_16_uint64(void* self, const char* text, unsigned __int64 length);
extern void bnet_JsonSubString_CopyTo_128_1(void* subString, void* out);
extern void bnet_JsonSubString_CopyTo_512_1_0(void* subString, void* out);
extern void bnet_JsonSubString_CopyTo_33_1(void* subString, void* out);
extern void bnet_JsonSubString_CopyTo_256_1(void* subString, void* out);
extern void bnet_JsonSubString_CopyTo_40_1(void* subString, void* out);
extern void bnet_JsonSubString_CopyTo_64_1(void* subString, void* out);
extern int bnet_PlatformStringToEnum(const char* platformText);

namespace bnet
{
    enum Platform
    {
        PlatformUnknown = 0
    };

    namespace _impl
    {
        template <class T>
        class StdAllocator;
        template <int CharacterCount, int Flag1, int Flag2, class Allocator = StdAllocator<char> >
        class FixedString;
    }

    namespace VCCS
    {
        struct Price;
    }
}

extern void bnet_impl_FixedVector_push_back_FixedString_64(void* self, const bnet::_impl::FixedString<64, 1, 1>& value);
extern void bnet_impl_FixedVector_push_back_FixedString_16(void* self, const bnet::_impl::FixedString<10, 1, 1>& value);
extern void bnet_impl_FixedVector_push_back_FixedString_128(void* self, const bnet::_impl::FixedString<128, 1, 1>& value);

extern void bnet_impl_FixedVector_ctor(void* self);
extern void bnet_impl_FixedVector_dtor_ElementNode_32(void* self);
extern unsigned __int64 bnet_impl_FixedVector_size_ElementNode(void* self);
extern void* bnet_impl_FixedVector_begin_ElementNode_32(void* self);
extern void* bnet_impl_FixedVector_end_ElementNode(void* self);

extern void bnet_MediaConverter_ConvertMedia(void* children, void* mediaImages, void* mediaLinks, void* error, void* message);
extern void bnet_UgcConverter_ConvertReleaseNoteArray(const void* node, void* releaseNotes, void* error, void* message);
extern void bnet_VCCS_Converter_ConvertPrice(const void* node, void* price, void* error, void* message);
extern void* bnet_UgcContent_GetMediaImagesInternal(void* content);
extern void* bnet_UgcContent_GetMediaLinksInternal(void* content);
extern void* bnet_UgcContent_GetRefReleaseNotes(void* content);
extern void bnet_UgcContent_SetIsBrief(void* content, bool isBrief);
extern void bnet_UgcContent_SetWeekDownloadCount(void* content, int weekDownloadCount);
extern bool bnet_UgcContent_IsCreationClubContent(const void* content);
extern void bnet_impl_FixedVector_push_back_VCCS(void* self, const bnet::VCCS::Price& value);
extern void bnet_impl_FixedVector_reserve_VCCS(void* self, unsigned __int64 count);
extern void* bnet_impl_FixedVector_back_Price(void* self);
extern void bnet_VCCS_Price_dtor(void* self);

namespace bnet
{
    namespace _impl
    {
        template <class T>
        class StdAllocator
        {
        public:
            typedef T value_type;
            typedef T* pointer;
            typedef const T* const_pointer;
            typedef T& reference;
            typedef const T& const_reference;
            typedef size_t size_type;
            typedef ptrdiff_t difference_type;

            template <class U>
            struct rebind
            {
                typedef StdAllocator<U> other;
            };

            StdAllocator() {}
            StdAllocator(const StdAllocator&) {}
            template <class U>
            StdAllocator(const StdAllocator<U>&) {}

            pointer allocate(size_type count)
            {
                return static_cast<pointer>(::operator new(count * sizeof(T)));
            }

            void deallocate(pointer ptr, size_type)
            {
                bnet_impl_detail_ToValue_ctor_helper(ptr);
            }

            void construct(pointer ptr, const T& value)
            {
                ::new (ptr) T(value);
            }

            void construct(pointer ptr, T&& value)
            {
                ::new (ptr) T(std::move(value));
            }

            void destroy(pointer ptr)
            {
                ptr->~T();
            }

            size_type max_size() const
            {
                return static_cast<size_type>(-1) / sizeof(T);
            }

            bool operator==(const StdAllocator&) const { return true; }
            bool operator!=(const StdAllocator&) const { return false; }
        };

        namespace _detail
        {
            template <class Character, int CharacterCount, int Flag1, int Flag2, class Allocator>
            class FixedString
            {
            public:
                std::vector<Character, Allocator> m_dynamicBuffer;
                unsigned __int64 m_length;
                Character m_buffer[CharacterCount];

                void clear()
                {
                    m_length = 0;
                    m_buffer[0] = 0;
                    m_dynamicBuffer.clear();
                }

                FixedString() : m_dynamicBuffer()
                {
                    clear();
                }

                FixedString(const Character* text, unsigned __int64 length) : m_dynamicBuffer()
                {
                    clear();
                    bnet_impl_detail_FixedString_Append_16_uint64(this, text, length);
                }

                ~FixedString()
                {
                }

                const Character* c_str() const
                {
                    return m_dynamicBuffer.capacity() != 0 ? &m_dynamicBuffer[0] : m_buffer;
                }
            };
        }

        template <int CharacterCount, int Flag1, int Flag2, class Allocator>
        class FixedString : public _detail::FixedString<char, CharacterCount, Flag1, Flag2, Allocator>
        {
        public:
            typedef _detail::FixedString<char, CharacterCount, Flag1, Flag2, Allocator> Base;

            FixedString() : Base()
            {
            }

            FixedString(const char* text, unsigned __int64 length) : Base(text, length)
            {
            }
        };

        template <int CharacterCount, class Allocator>
        class FixedString<CharacterCount, 0, 0, Allocator>
        {
        public:
            char* m_text;
            unsigned __int64 m_length;
            char m_buffer[CharacterCount];

            void clear()
            {
                m_length = 0;
                m_buffer[0] = 0;
            }

            void Append(const char* text)
            {
                bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, text, bnet_impl_StringUtil_CodePointLength_char(text));
            }

            void Assign(const char* text)
            {
                clear();
                Append(text);
            }

            void AssignShort(const char* text)
            {
                clear();
                bnet_impl_detail_FixedString_Append_char_512(this, text);
            }
        };

        // Raw std::vector<char> buffer layout without a member destructor, for out-of-line dtor types.
        struct RawCharVector : std::_Container_base0
        {
            char* _Myfirst;
            char* _Mylast;
            char* _Myend;

            RawCharVector() : _Myfirst(nullptr), _Mylast(nullptr), _Myend(nullptr)
            {
            }

            void clear()
            {
                _Orphan_all();
                _Mylast = _Myfirst;
            }

            unsigned __int64 capacity() const
            {
                return static_cast<unsigned __int64>(_Myend - _Myfirst);
            }
        };

        // Out-of-line destructor specialization for function-scoped FixedString<128> locals.
        class LongStringLocal
        {
        public:
            RawCharVector m_dynamicBuffer;
            unsigned __int64 m_length;
            char m_buffer[128];

            void clear()
            {
                m_length = 0;
                m_buffer[0] = 0;
                m_dynamicBuffer.clear();
            }

            LongStringLocal() : m_dynamicBuffer()
            {
                clear();
            }

            ~LongStringLocal()
            {
                bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_dtor(this);
            }

            const char* c_str() const
            {
                return m_dynamicBuffer.capacity() != 0 ? m_dynamicBuffer._Myfirst : m_buffer;
            }
        };

        // Out-of-line destructor specialization for authorIdText (with out-of-line _Orphan_all in clear).
        class AuthorLongStringLocal
        {
        public:
            RawCharVector m_dynamicBuffer;
            unsigned __int64 m_length;
            char m_buffer[128];

            AuthorLongStringLocal() : m_dynamicBuffer()
            {
                m_length = 0;
                m_buffer[0] = 0;
                imp_Orphan_all_Container_base0_std_QEAAXXZ(&m_dynamicBuffer);
                m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;
            }

            ~AuthorLongStringLocal()
            {
                bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_dtor(this);
            }

            const char* c_str() const
            {
                return m_dynamicBuffer.capacity() != 0 ? m_dynamicBuffer._Myfirst : m_buffer;
            }
        };

        // Temporary FixedString<128> whose inlined destructor calls _Orphan_all before deallocating.
        class LongStringWithOrphan
        {
        public:
            RawCharVector m_dynamicBuffer;
            unsigned __int64 m_length;
            char m_buffer[128];

            ~LongStringWithOrphan()
            {
                if (m_dynamicBuffer._Myfirst != nullptr)
                {
                    imp_Orphan_all_Container_base0_std_QEAAXXZ(&m_dynamicBuffer);
                    bnet_impl_detail_ToValue_ctor_helper(m_dynamicBuffer._Myfirst);
                }
            }

            const char* c_str() const
            {
                return m_dynamicBuffer.capacity() != 0 ? m_dynamicBuffer._Myfirst : m_buffer;
            }
        };

        template <class T, int Capacity, int Flag, class Allocator = StdAllocator<T> >
        class FixedVector
        {
        public:
            std::vector<T, Allocator> m_dynamic;
            unsigned __int64 m_size;
            typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type m_static[Capacity];

            FixedVector() : m_dynamic(), m_size(0)
            {
            }

            ~FixedVector()
            {
            }

            T* static_data()
            {
                return reinterpret_cast<T*>(m_static);
            }

            T* begin()
            {
                return !m_dynamic.empty() ? &m_dynamic[0] : static_data();
            }

            T* end()
            {
                return !m_dynamic.empty() ? &m_dynamic[0] + m_size : static_data() + m_size;
            }

            void clear_raw()
            {
                if (m_dynamic._Myfirst != m_dynamic._Mylast)
                    m_dynamic._Mylast = m_dynamic._Myfirst;
                m_size = 0;
            }

            void grow_raw(unsigned __int64 newCap)
            {
                if (newCap > static_cast<unsigned __int64>(-1) / sizeof(T))
                    std::_Xlength_error("vector<T> too long");
                unsigned __int64 curCap = static_cast<unsigned __int64>(m_dynamic._Myend - m_dynamic._Myfirst);
                if (newCap <= curCap)
                    return;
                unsigned __int64 count = static_cast<unsigned __int64>(m_dynamic._Mylast - m_dynamic._Myfirst);
                T* buf = static_cast<T*>(::operator new(newCap * sizeof(T)));
                for (unsigned __int64 i = 0; i < count; ++i)
                    ::new ((void*)(buf + i)) T(m_dynamic._Myfirst[i]);
                if (m_dynamic._Myfirst != nullptr)
                    bnet_impl_detail_ToValue_ctor_helper(m_dynamic._Myfirst);
                m_dynamic._Myfirst = buf;
                m_dynamic._Mylast = buf + count;
                m_dynamic._Myend = buf + newCap;
            }

            void reserve_raw(unsigned __int64 count)
            {
                unsigned __int64 cap = (m_dynamic._Myfirst != m_dynamic._Mylast)
                    ? static_cast<unsigned __int64>(m_dynamic._Myend - m_dynamic._Myfirst)
                    : static_cast<unsigned __int64>(Capacity);
                if (count > cap)
                    grow_raw(count);
            }

            void push_back_raw(const T& value)
            {
                if (m_dynamic._Myfirst != m_dynamic._Mylast)
                {
                    if (&value < m_dynamic._Mylast && m_dynamic._Myfirst <= &value)
                    {
                        __int64 idx = &value - m_dynamic._Myfirst;
                        if (m_dynamic._Mylast == m_dynamic._Myend)
                        {
                            unsigned __int64 cap = static_cast<unsigned __int64>(m_dynamic._Myend - m_dynamic._Myfirst);
                            grow_raw(cap + (cap >> 1) + 1);
                        }
                        ::new (m_dynamic._Mylast) T(m_dynamic._Myfirst[idx]);
                    }
                    else
                    {
                        if (m_dynamic._Mylast == m_dynamic._Myend)
                        {
                            unsigned __int64 cap = static_cast<unsigned __int64>(m_dynamic._Myend - m_dynamic._Myfirst);
                            grow_raw(cap + (cap >> 1) + 1);
                        }
                        ::new (m_dynamic._Mylast) T(value);
                    }
                    ++m_dynamic._Mylast;
                    m_size = static_cast<unsigned __int64>(m_dynamic._Mylast - m_dynamic._Myfirst);
                }
                else
                {
                    unsigned __int64 required = m_size + 1;
                    if (required > static_cast<unsigned __int64>(Capacity))
                    {
                        grow_raw(required);
                        for (unsigned __int64 i = 0; i < m_size; ++i)
                        {
                            ::new (m_dynamic._Mylast) T(static_data()[i]);
                            ++m_dynamic._Mylast;
                        }
                        ::new (m_dynamic._Mylast) T(value);
                        ++m_dynamic._Mylast;
                        m_size = static_cast<unsigned __int64>(m_dynamic._Mylast - m_dynamic._Myfirst);
                    }
                    else
                    {
                        ::new ((void*)(static_data() + m_size)) T(value);
                        ++m_size;
                    }
                }
            }
        };

        // Platform FixedVector<Platform, 10, 1> using external vector growth helpers.
        class PlatformFixedVector
        {
        public:
            Platform* m_first;
            Platform* m_last;
            Platform* m_end;
            unsigned __int64 m_size;
            Platform m_static[10];

            void bnet_impl_FixedVector_CopyStaticToDynamic_Platform_10(unsigned __int64 required);
            void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve(unsigned __int64 count);

            void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager(const Platform& value)
            {
                if (inside(&value))
                {
                    __int64 idx = &value - m_first;
                    if (m_last == m_end)
                    {
                        unsigned __int64 count = static_cast<unsigned __int64>(m_last - m_first);
                        unsigned __int64 cap = static_cast<unsigned __int64>(m_end - m_first);
                        if (cap > static_cast<unsigned __int64>(-1) / sizeof(Platform) - 1)
                            std::_Xlength_error("vector<T> too long");
                        unsigned __int64 newCap = cap + (cap >> 1) + 1;
                        Platform* buf = static_cast<Platform*>(::operator new(newCap * sizeof(Platform)));
                        for (unsigned __int64 i = 0; i < count; ++i)
                            buf[i] = m_first[i];
                        if (m_first != nullptr)
                            bnet_impl_detail_ToValue_ctor_helper(m_first);
                        m_first = buf;
                        m_last = buf + count;
                        m_end = buf + newCap;
                    }
                    construct_at(m_last, m_first[idx]);
                }
                else
                {
                    Platform copied = value;
                    if (m_last == m_end)
                    {
                        unsigned __int64 count = static_cast<unsigned __int64>(m_last - m_first);
                        unsigned __int64 cap = static_cast<unsigned __int64>(m_end - m_first);
                        if (cap > static_cast<unsigned __int64>(-1) / sizeof(Platform) - 1)
                            std::_Xlength_error("vector<T> too long");
                        unsigned __int64 newCap = cap + (cap >> 1) + 1;
                        Platform* buf = static_cast<Platform*>(::operator new(newCap * sizeof(Platform)));
                        for (unsigned __int64 i = 0; i < count; ++i)
                            buf[i] = m_first[i];
                        if (m_first != nullptr)
                            bnet_impl_detail_ToValue_ctor_helper(m_first);
                        m_first = buf;
                        m_last = buf + count;
                        m_end = buf + newCap;
                    }
                    construct_at(m_last, copied);
                }
                ++m_last;
            }

            void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2(const Platform& value)
            {
                if (inside(&value))
                {
                    __int64 idx = &value - m_first;
                    if (m_last == m_end)
                    {
                        unsigned __int64 count = static_cast<unsigned __int64>(m_last - m_first);
                        unsigned __int64 cap = static_cast<unsigned __int64>(m_end - m_first);
                        if (cap > static_cast<unsigned __int64>(-1) / sizeof(Platform) - 1)
                            std::_Xlength_error("vector<T> too long");
                        unsigned __int64 newCap = cap + (cap >> 1) + 1;
                        Platform* buf = static_cast<Platform*>(::operator new(newCap * sizeof(Platform)));
                        for (unsigned __int64 i = 0; i < count; ++i)
                            buf[i] = m_first[i];
                        if (m_first != nullptr)
                            bnet_impl_detail_ToValue_ctor_helper(m_first);
                        m_first = buf;
                        m_last = buf + count;
                        m_end = buf + newCap;
                    }
                    construct_at(m_last, m_first[idx]);
                }
                else
                {
                    Platform copied = value;
                    if (m_last == m_end)
                    {
                        unsigned __int64 count = static_cast<unsigned __int64>(m_last - m_first);
                        unsigned __int64 cap = static_cast<unsigned __int64>(m_end - m_first);
                        if (cap > static_cast<unsigned __int64>(-1) / sizeof(Platform) - 1)
                            std::_Xlength_error("vector<T> too long");
                        unsigned __int64 newCap = cap + (cap >> 1) + 1;
                        Platform* buf = static_cast<Platform*>(::operator new(newCap * sizeof(Platform)));
                        for (unsigned __int64 i = 0; i < count; ++i)
                            buf[i] = m_first[i];
                        if (m_first != nullptr)
                            bnet_impl_detail_ToValue_ctor_helper(m_first);
                        m_first = buf;
                        m_last = buf + count;
                        m_end = buf + newCap;
                    }
                    construct_at(m_last, copied);
                }
                ++m_last;
            }

            bool empty_dynamic() const
            {
                return m_first == m_last;
            }

            unsigned __int64 dynamic_size() const
            {
                return static_cast<unsigned __int64>(m_last - m_first);
            }

            bool inside(const Platform* ptr) const
            {
                return ptr < m_last && m_first <= ptr;
            }

            static void construct_at(Platform* ptr, const Platform& value)
            {
                ::new (ptr) Platform(value);
            }

            void push_back_dynamic(const Platform& value)
            {
                if (inside(&value))
                {
                    __int64 index = &value - m_first;
                    if (m_last == m_end)
                        std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve(1);
                    construct_at(m_last, m_first[index]);
                }
                else
                {
                    if (m_last == m_end)
                        std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve(1);
                    construct_at(m_last, value);
                }
                ++m_last;
                m_size = dynamic_size();
            }

            void push_back(const Platform& value)
            {
                if (!empty_dynamic())
                {
                    push_back_dynamic(value);
                }
                else
                {
                    unsigned __int64 required = m_size + 1;
                    if (required > 10)
                    {
                        bnet_impl_FixedVector_CopyStaticToDynamic_Platform_10(required);
                        std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager(value);
                        m_size = dynamic_size();
                    }
                    else
                    {
                        construct_at(&m_static[required - 1], value);
                        ++m_size;
                    }
                }
            }

            void push_back_public(const Platform& value)
            {
                if (!empty_dynamic())
                {
                    push_back_dynamic(value);
                }
                else
                {
                    unsigned __int64 required = m_size + 1;
                    if (required > 10)
                    {
                        bnet_impl_FixedVector_CopyStaticToDynamic_Platform_10(required);
                        push_back_dynamic(value);
                    }
                    else
                    {
                        construct_at(&m_static[required - 1], value);
                        ++m_size;
                    }
                }
            }

            void push_back_private(const Platform& value)
            {
                if (!empty_dynamic())
                {
                    push_back_dynamic(value);
                }
                else
                {
                    unsigned __int64 required = m_size + 1;
                    if (required > 10)
                    {
                        bnet_impl_FixedVector_CopyStaticToDynamic_Platform_10(required);
                        std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2(value);
                        m_size = dynamic_size();
                    }
                    else
                    {
                        construct_at(&m_static[required - 1], value);
                        ++m_size;
                    }
                }
            }
        };

        typedef FixedString<10, 1, 1> ContentIdString;
        typedef FixedString<16, 1, 1> PlatformNameString;
        typedef FixedString<40, 1, 1> AuthorIdString;
        typedef FixedString<50, 1, 1> LanguageString;
        typedef FixedString<64, 1, 1> CategoryString;
        typedef FixedString<128, 1, 1> LongString;
        typedef FixedString<512, 0, 0> ErrorMessageString;
    }

    struct JsonSubString
    {
        char* m_str;
        unsigned __int64 m_length;

        JsonSubString() : m_str(nullptr), m_length(0)
        {
        }

        void Set(const char* text, unsigned __int64 length)
        {
            m_str = const_cast<char*>(text);
            m_length = length;
        }

        _impl::CategoryString bnet_JsonSubString_str_64_1() const;
        _impl::ContentIdString bnet_JsonSubString_str_10_1() const;
        _impl::LongString bnet_JsonSubString_str_128_1() const
        {
            _impl::LongString out;
            char* cursor = m_str;
            char* end = cursor + m_length;
            bool escaped = false;
            for (; cursor != end; ++cursor)
            {
                char decoded;
                if (escaped)
                {
                    if (*cursor == 'u')
                    {
                        cursor += bnet_impl_StringUtil_UTF16toUTF8_10_1(cursor - 1, 6, &out) - 2;
                        escaped = false;
                        continue;
                    }
                    escaped = false;
                    decoded = bnet_JsonSubString_GetSpecialChar(*cursor);
                }
                else if (*cursor == '\\')
                {
                    escaped = true;
                    continue;
                }
                else
                {
                    decoded = *cursor;
                }
                bnet_impl_detail_FixedString_Append_16_uint64(&out, &decoded, 1);
            }
            return out;
        }
        _impl::LongStringWithOrphan bnet_JsonSubString_str_128_1();
        _impl::LongString bnet_JsonSubString_str() const
        {
            _impl::LongString out;
            const char* text = m_str;
            unsigned __int64 len = m_length;
            for (unsigned __int64 i = 0; i < len; ++i)
            {
                char c = text[i];
                bnet_impl_detail_FixedString_Append_16_uint64(&out, &c, 1);
            }
            return out;
        }

        void CopyToContentId(_impl::ContentIdString& out) const
        {
            char* cursor = m_str;
            char* end = cursor + m_length;
            bool escaped = false;
            for (; cursor != end; ++cursor)
            {
                char decoded;
                if (escaped)
                {
                    if (*cursor == 'u')
                    {
                        cursor += bnet_impl_StringUtil_UTF16toUTF8_10_1(cursor - 1, 6, &out) - 2;
                        escaped = false;
                        continue;
                    }
                    escaped = false;
                    decoded = bnet_JsonSubString_GetSpecialChar(*cursor);
                }
                else if (*cursor == '\\')
                {
                    escaped = true;
                    continue;
                }
                else
                {
                    decoded = *cursor;
                }
                bnet_impl_detail_FixedString_Append_10_uint64(&out, &decoded, 1);
            }
        }

        void CopyToLanguage(_impl::LanguageString& out) const
        {
            char* cursor = m_str;
            char* end = cursor + m_length;
            bool escaped = false;
            for (; cursor != end; ++cursor)
            {
                char decoded;
                if (escaped)
                {
                    if (*cursor == 'u')
                    {
                        cursor += bnet_impl_StringUtil_UTF16toUTF8_50_1(cursor - 1, 6, &out) - 2;
                        escaped = false;
                        continue;
                    }
                    escaped = false;
                    decoded = bnet_JsonSubString_GetSpecialChar(*cursor);
                }
                else if (*cursor == '\\')
                {
                    escaped = true;
                    continue;
                }
                else
                {
                    decoded = *cursor;
                }
                bnet_impl_detail_FixedString_Append_50_uint64(&out, &decoded, 1);
            }
        }
    };

    class ElementNode
    {
    public:
        unsigned __int64 m_type;
        JsonSubString m_name;
        unsigned __int64 m_value;
        unsigned __int64 m_flags;
        unsigned __int64 m_subType;
        unsigned __int64 m_childCount;
        ElementNode* m_children;
        unsigned __int64 m_reserved;

        int bnet_ElementNode_GetElementNodeArray_16(const char* key, _impl::FixedVector<const ElementNode*, 16, 1>& out) const
        {
            out.clear_raw();
            const ElementNode* arr = nullptr;
            int err = GetJsonElementHelper(this, key, reinterpret_cast<const void**>(&arr), 2);
            if (err != 0)
                return err;
            out.reserve_raw(arr->m_childCount);
            const ElementNode* child = arr->m_children;
            const ElementNode* endChild = child + arr->m_childCount;
            for (; child != endChild; ++child)
                out.push_back_raw(child);
            return err;
        }

        int bnet_ElementNode_GetSubStringArray_16(const char* key, _impl::FixedVector<JsonSubString, 16, 1>& out) const
        {
            out.clear_raw();
            const ElementNode* arr = nullptr;
            int err = GetJsonElementHelper(this, key, reinterpret_cast<const void**>(&arr), 2);
            if (err != 0)
                return err;
            out.reserve_raw(arr->m_childCount);
            const ElementNode* child = arr->m_children;
            const ElementNode* endChild = child + arr->m_childCount;
            for (; child != endChild; ++child)
            {
                if (child->m_type != 1)
                {
                    out.clear_raw();
                    return 2;
                }
                JsonSubString s;
                s.m_str = child->m_name.m_str;
                s.m_length = child->m_name.m_length;
                out.push_back_raw(s);
            }
            return err;
        }

        int bnet_ElementNode_GetSubStringArray_10(const char* key, _impl::FixedVector<JsonSubString, 10, 1>& out) const
        {
            out.clear_raw();
            const ElementNode* arr = nullptr;
            int err = GetJsonElementHelper(this, key, reinterpret_cast<const void**>(&arr), 2);
            if (err != 0)
                return err;
            out.reserve_raw(arr->m_childCount);
            const ElementNode* child = arr->m_children;
            const ElementNode* endChild = child + arr->m_childCount;
            for (; child != endChild; ++child)
            {
                if (child->m_type != 1)
                {
                    out.clear_raw();
                    return 2;
                }
                JsonSubString s;
                s.m_str = child->m_name.m_str;
                s.m_length = child->m_name.m_length;
                out.push_back_raw(s);
            }
            return err;
        }
    };

    namespace _impl
    {
        // Out-of-line destructor wrapper for the function-scoped category vector.
        class CategoryVectorLocal
        {
        public:
            JsonSubString* m_first;
            JsonSubString* m_last;
            JsonSubString* m_end;
            unsigned __int64 m_size;
            std::aligned_storage<sizeof(JsonSubString), std::alignment_of<JsonSubString>::value>::type m_static[40];

            CategoryVectorLocal() : m_first(nullptr), m_last(nullptr), m_end(nullptr), m_size(0)
            {
            }

            ~CategoryVectorLocal()
            {
                bnet_impl_FixedVector_dtor_JsonSubString_40(this);
            }

            JsonSubString* static_data()
            {
                return reinterpret_cast<JsonSubString*>(m_static);
            }

            JsonSubString* begin()
            {
                return m_first != m_last ? m_first : static_data();
            }

            JsonSubString* end()
            {
                return m_first != m_last ? m_first + m_size : static_data() + m_size;
            }
        };

        // Out-of-line ctor/dtor/accessors wrapper for the 32-element price node vector.
        class PriceNodeVectorLocal
        {
        public:
            ElementNode** m_first;
            ElementNode** m_last;
            ElementNode** m_end;
            unsigned __int64 m_size;
            ElementNode* m_static[32];

            PriceNodeVectorLocal()
            {
                bnet_impl_FixedVector_ctor(this);
            }

            ~PriceNodeVectorLocal()
            {
                bnet_impl_FixedVector_dtor_ElementNode_32(this);
            }

            unsigned __int64 size()
            {
                return bnet_impl_FixedVector_size_ElementNode(this);
            }

            ElementNode** begin()
            {
                return static_cast<ElementNode**>(bnet_impl_FixedVector_begin_ElementNode_32(this));
            }

            ElementNode** end()
            {
                return static_cast<ElementNode**>(bnet_impl_FixedVector_end_ElementNode(this));
            }
        };
    }

    struct MediaImageFile
    {
        unsigned char m_storage[376];
    };

    struct MediaImage
    {
        _impl::FixedString<70, 1, 1> m_name;
        _impl::FixedVector<MediaImageFile, 3, 1> m_files;
    };

    struct MediaLink
    {
        _impl::FixedString<70, 1, 1> m_name;
        int m_linkType;
        _impl::FixedString<300, 1, 1> m_url;
    };

    struct UgcReleaseNote
    {
        _impl::FixedString<10, 1, 1> m_id;
        int m_version;
        _impl::FixedString<32, 1, 1> m_versionName;
        _impl::FixedString<512, 1, 0> m_description;
        Platform m_platform;
        _impl::FixedString<33, 1, 1> m_published;
        _impl::FixedString<33, 1, 1> m_updated;
    };

    namespace VCCS
    {
        struct Price
        {
            unsigned char m_storage[0x710];

            ~Price()
            {
                bnet_VCCS_Price_dtor(this);
            }
        };
    }

    class UgcContent
    {
    public:
        _impl::FixedString<10, 1, 1> m_contentId;                                 // +0x0000
        _impl::FixedString<128, 1, 1> m_name;                                     // +0x0030
        _impl::FixedString<512, 1, 0> m_description;                              // +0x00D0
        _impl::FixedString<128, 1, 1> m_product;                                  // +0x02F0
        _impl::FixedString<33, 1, 1> m_published;                                 // +0x0390
        _impl::FixedString<33, 1, 1> m_updated;                                   // +0x03D8
        _impl::FixedVector<_impl::CategoryString, 40, 1> m_categories;            // +0x0420
        _impl::FixedVector<_impl::ContentIdString, 16, 1> m_requiredMods;         // +0x1340
        _impl::FixedVector<_impl::LongString, 16, 1> m_requiredDlc;               // +0x1660
        _impl::FixedString<50, 1, 1> m_language;                                  // +0x2080
        _impl::PlatformFixedVector m_platforms;                                   // +0x20D8
        int m_entitlementId;                                                      // +0x2120
        _impl::FixedString<40, 1, 1> m_authorId;                                  // +0x2128
        _impl::FixedString<64, 1, 1> m_username;                                  // +0x2170
        int m_projectId;                                                          // +0x21D0
        int m_branchId;                                                           // +0x21D4
        int m_version;                                                            // +0x21D8
        unsigned __int64 m_fileSize;                                              // +0x21E0
        _impl::FixedString<256, 1, 1> m_urlPreview;                               // +0x21E8
        unsigned __int64 m_previewSize;                                           // +0x2308
        int m_viewCount;                                                          // +0x2310
        int m_followerCount;                                                      // +0x2314
        int m_likeCount;                                                          // +0x2318
        float m_rating;                                                           // +0x231C
        int m_ratingCount;                                                        // +0x2320
        bool m_isPublished;                                                       // +0x2324
        bool m_isSubscribed;                                                      // +0x2325
        bool m_isPublic;                                                          // +0x2326
        bool m_canBeMarkedPublic;                                                 // +0x2327
        _impl::FixedString<33, 1, 1> m_canBeMarkedPublicDate;                     // +0x2328
        bool m_isWip;                                                             // +0x2370
        int m_downloadCount;                                                      // +0x2374
        int m_weekDownloadCount;                                                  // +0x2378
        bool m_isBrief;                                                           // +0x237C
        _impl::FixedVector<MediaImage, 10, 1> m_mediaImages;                      // +0x2380
        _impl::FixedVector<MediaLink, 10, 1> m_mediaLinks;                        // +0x55E0
        _impl::FixedVector<UgcReleaseNote, 10, 1> m_releaseNotes;                 // +0x69E0
        _impl::PlatformFixedVector m_publicPlatforms;                             // +0x86A0
        _impl::PlatformFixedVector m_privatePlatforms;                            // +0x86E8
        bool m_cc_isCreationClubContent;                                          // +0x8730
        int m_cc_catalogItemId;                                                   // +0x8734
        _impl::FixedVector<VCCS::Price, 8, 1> m_priceList;                        // +0x8738
        bool m_isBundle;                                                          // +0xBFD8

        // Q14: the platform is taken by value; this reproduces the shared frame slot of the platform loop
        void AddPlatform(Platform p) { m_platforms.push_back(p); }
        void AddPublicPlatform(const Platform& p) { m_publicPlatforms.push_back_public(p); }
        void AddPrivatePlatform(const Platform& p) { m_privatePlatforms.push_back_private(p); }
        _impl::FixedString<10, 1, 1>& GetContentId() { return m_contentId; }
        _impl::FixedString<128, 1, 1>& GetName() { return m_name; }
        _impl::FixedString<512, 1, 0>& GetDescription() { return m_description; }
        _impl::FixedString<128, 1, 1>& GetProduct() { return m_product; }
        _impl::FixedString<33, 1, 1>& GetPublished() { return m_published; }
        _impl::FixedString<33, 1, 1>& GetUpdated() { return m_updated; }
        _impl::FixedVector<_impl::CategoryString, 40, 1>& GetCategories() { return m_categories; }
        _impl::FixedVector<_impl::ContentIdString, 16, 1>& GetRequiredMods() { return m_requiredMods; }
        _impl::FixedVector<_impl::LongString, 16, 1>& GetRequiredDlc() { return m_requiredDlc; }
        _impl::FixedString<50, 1, 1>& GetLanguage() { return m_language; }
        void SetEntitlementId(int v) { m_entitlementId = v; }
        _impl::FixedString<40, 1, 1>& GetAuthorId() { return m_authorId; }
        _impl::FixedString<64, 1, 1>& GetUsername() { return m_username; }
        void SetProjectId(int v) { m_projectId = v; }
        void SetBranchId(int v) { m_branchId = v; }
        void SetVersion(int v) { m_version = v; }
        void SetFileSize(unsigned __int64 v) { m_fileSize = v; }
        _impl::FixedString<256, 1, 1>& GetUrlPreview() { return m_urlPreview; }
        void SetPreviewSize(unsigned __int64 v) { m_previewSize = v; }
        void SetViewCount(int v) { m_viewCount = v; }
        void SetFollowerCount(int v) { m_followerCount = v; }
        void SetLikeCount(int v) { m_likeCount = v; }
        void SetRating(float v) { m_rating = v; }
        void SetRatingCount(int v) { m_ratingCount = v; }
        void SetIsPublished(bool v) { m_isPublished = v; }
        void SetIsSubscribed(bool v) { m_isSubscribed = v; }
        void SetIsPublic(bool v) { m_isPublic = v; }
        _impl::FixedString<33, 1, 1>& GetCanBeMarkedPublicDate() { return m_canBeMarkedPublicDate; }
        void SetDownloadCount(int v) { m_downloadCount = v; }
    };

    // 64-bit error enum (the decorated name of the target takes BNetError as an enum); enumerator names are stand-ins
    enum BNetError : unsigned __int64
    {
        BNetError_None = 0,
        BNetError_InvalidData = 0x2000000000005
    };

    struct UgcConverter
    {
        // src: PDB 1.10.155 0x1426ad610
        static void ConvertContent(const ElementNode* node, bool allowMissing, UgcContent& content, BNetError& error,
                                   _impl::ErrorMessageString& message);
    };
}

extern bnet::VCCS::Price bnet_VCCS_Price_ctor_2();

using bnet::_impl::AuthorLongStringLocal;
using bnet::_impl::CategoryVectorLocal;
using bnet::_impl::ErrorMessageString;
using bnet::_impl::FixedString;
using bnet::_impl::FixedVector;
using bnet::_impl::LongStringLocal;
using bnet::_impl::PlatformNameString;
using bnet::_impl::PriceNodeVectorLocal;
using bnet::ElementNode;
using bnet::JsonSubString;
using bnet::Platform;
using bnet::UgcContent;

// Q14: the platform state lookup and its missing-state message sit in a small helper; this keeps the two platform error tails separate
inline bool ReadPlatformState(const ElementNode* platformNode, int& state, ErrorMessageString& message)
{
    if (bnet_ElementNode_GetInteger(platformNode, str_state, &state) != 0)
    {
        message.Assign(str_Content_converter_state_not_found_on_a_p);
        return false;
    }
    return true;
}

// Q14: the missing-field option is carried in a small local object with a constructor; this reproduces the frame and the saved-register layout
struct ConvertOptions
{
    bool allowMissing;

    explicit ConvertOptions(bool allow) : allowMissing(allow)
    {
    }
};
// src: PDB 1.10.155 0x1426ad610
void bnet::UgcConverter::ConvertContent(const ElementNode* node, bool allowMissing, UgcContent& content,
                                        BNetError& error, ErrorMessageString& message)
{
    const ConvertOptions options(allowMissing);
    error = BNetError_InvalidData;

    LongStringLocal contentIdText;

    JsonSubString contentIdValue;

    if (bnet_ElementNode_GetString(node, str_content_id, &contentIdValue) != 0)
    {
        int contentIdNumber = 0;
        if (bnet_ElementNode_GetInteger(node, str_content_id, &contentIdNumber) != 0)
        {
            message.Assign(str_Content_converter_content_id_not_found_i);
            return;
        }
        bnet_impl_detail_FixedString_format_128_1(&contentIdText, str_d_4, contentIdNumber);
        contentIdValue.m_str = const_cast<char*>(contentIdText.c_str());
        contentIdValue.m_length = contentIdText.m_length;
    }

    contentIdValue.CopyToContentId(content.GetContentId());

    JsonSubString nameValue;
    if (bnet_ElementNode_GetString(node, str_name, &nameValue) != 0)
    {
        message.Assign(str_Content_converter_name_not_found_in_Json);
        return;
    }
    bnet_JsonSubString_CopyTo_128_1(&nameValue, &content.GetName());

    JsonSubString descriptionValue;
    if (bnet_ElementNode_GetString(node, str_description, &descriptionValue) != 0 && !options.allowMissing)
    {
        message.Assign(str_Content_converter_description_not_found);
        return;
    }
    bnet_JsonSubString_CopyTo_512_1_0(&descriptionValue, &content.GetDescription());

    JsonSubString productValue;
    if (bnet_ElementNode_GetString(node, str_product, &productValue) != 0 && !options.allowMissing)
    {
        message.Assign(str_Content_converter_product_not_found_in_J);
        return;
    }
    bnet_JsonSubString_CopyTo_128_1(&productValue, &content.GetProduct());

    JsonSubString publishedValue;
    bnet_ElementNode_GetString(node, str_published, &publishedValue);
    bnet_JsonSubString_CopyTo_33_1(&publishedValue, &content.GetPublished());

    JsonSubString updatedValue;
    if (bnet_ElementNode_GetString(node, str_updated, &updatedValue) != 0)
    {
        message.Assign(str_Content_converter_updated_not_found_in_J);
        return;
    }
    bnet_JsonSubString_CopyTo_33_1(&updatedValue, &content.GetUpdated());

    CategoryVectorLocal categoryValues;
    if (bnet_ElementNode_GetSubStringArray_40(node, str_categories, &categoryValues) == 0)
    {
        JsonSubString* category = categoryValues.begin();
        JsonSubString* categoryEnd = categoryValues.end();
        for (; category != categoryEnd; ++category)
        {
            bnet_impl_FixedVector_push_back_FixedString_64(&content.GetCategories(), category->bnet_JsonSubString_str_64_1());
        }
    }

    {
        FixedVector<const ElementNode*, 16, 1> requiredModNodes;
        if (node->bnet_ElementNode_GetElementNodeArray_16(str_required_mods, requiredModNodes) == 0)
        {
            const ElementNode** requiredMod = requiredModNodes.begin();
            const ElementNode** requiredModEnd = requiredModNodes.end();
            for (; requiredMod != requiredModEnd; ++requiredMod)
            {
                JsonSubString requiredModId;
                if (bnet_ElementNode_GetString(*requiredMod, str_content_id, &requiredModId) != 0)
                {
                    message.Assign(str_Content_converter_content_id_not_found_a);
                    return;
                }
                bnet_impl_FixedVector_push_back_FixedString_16(&content.GetRequiredMods(), requiredModId.bnet_JsonSubString_str_10_1());
            }
        }
    }

    {
        FixedVector<JsonSubString, 16, 1> dlcValues;
        if (node->bnet_ElementNode_GetSubStringArray_16(str_required_dlc, dlcValues) == 0)
        {
            const JsonSubString* dlc = dlcValues.begin();
            const JsonSubString* dlcEnd = dlcValues.end();
            for (; dlc != dlcEnd; ++dlc)
            {
                bnet_impl_FixedVector_push_back_FixedString_128(&content.GetRequiredDlc(), dlc->bnet_JsonSubString_str_128_1());
            }
        }
    }

    JsonSubString languageValue;
    if (bnet_ElementNode_GetString(node, str_lang, &languageValue) == 0)
    {
        languageValue.CopyToLanguage(content.GetLanguage());
    }

    {
        FixedVector<JsonSubString, 10, 1> platformValues;
        if (node->bnet_ElementNode_GetSubStringArray_10(str_platform, platformValues) == 0)
        {
            JsonSubString* platform = platformValues.begin();
            JsonSubString* platformEnd = platformValues.end();
            for (; platform != platformEnd; ++platform)
            {
                content.AddPlatform(static_cast<Platform>(bnet_PlatformStringToEnum(platform->bnet_JsonSubString_str().c_str())));
            }
        }
    }

    {
        ElementNode* platformData;
        if (bnet_ElementNode_GetNode(node, str_platform_data, reinterpret_cast<void**>(&platformData)) == 0)
        {
            ElementNode* platformNode = platformData->m_children;
            ElementNode* platformNodeEnd = platformNode + platformData->m_childCount;
            for (; platformNode != platformNodeEnd; ++platformNode)
            {
                const Platform platform = static_cast<Platform>(bnet_PlatformStringToEnum(
                    PlatformNameString(platformNode->m_name.m_str, platformNode->m_name.m_length).c_str()));

                int platformState;
                if (!ReadPlatformState(platformNode, platformState, message))
                    return;
                switch (platformState)
                {
                case 0:
                    content.AddPrivatePlatform(platform);
                    break;
                case 1:
                    content.AddPublicPlatform(platform);
                    break;
                default:
                    message.Assign(str_Content_converter_state_contained_an_inv);
                    return;
                }
            }
        }
    }

    int entitlementId = -1;
    if (bnet_ElementNode_GetInteger(node, str_entitlement_id, &entitlementId) != 0 && !options.allowMissing)
    {
        message.Assign(str_Content_converter_entitlement_id_not_fou);
        return;
    }
    content.SetEntitlementId(entitlementId);

    AuthorLongStringLocal authorIdText;

    JsonSubString authorIdValue;
    if (bnet_ElementNode_GetString(node, str_author_id, &authorIdValue) != 0 && !options.allowMissing)
    {
        int authorIdNumber = 0;
        if (bnet_ElementNode_GetInteger(node, str_author_id, &authorIdNumber) != 0)
        {
            message.AssignShort(str_Content_converter_author_id_not_found_in);
            return;
        }
        bnet_impl_detail_FixedString_format_128_1(&authorIdText, str_d_4, authorIdNumber);
        authorIdValue.Set(authorIdText.c_str(), authorIdText.m_length);
    }
    bnet_JsonSubString_CopyTo_40_1(&authorIdValue, &content.GetAuthorId());

    JsonSubString usernameValue;
    if (bnet_ElementNode_GetString(node, str_username, &usernameValue) != 0)
    {
        message.Assign(str_Content_converter_username_not_found_in);
        return;
    }
    bnet_JsonSubString_CopyTo_64_1(&usernameValue, &content.GetUsername());

    int projectId = -1;
    int branchId = -1;
    if (bnet_ElementNode_GetInteger(node, str_cdp_branch_id, &branchId) != 0)
    {
        branchId = -1;
    }
    else if (bnet_ElementNode_GetInteger(node, str_cdp_product_id, &projectId) != 0)
    {
        projectId = 20;
    }
    content.SetProjectId(projectId);
    content.SetBranchId(branchId);

    int version = -1;
    if (bnet_ElementNode_GetInteger(node, str_version, &version) != 0)
    {
        message.AssignShort(str_Content_converter_version_not_found_in_J);
        return;
    }
    content.SetVersion(version);

    unsigned __int64 fileSize = 0;
    if (bnet_ElementNode_GetUnsignedLongLong(node, str_depot_size, &fileSize) != 0)
    {
        fileSize = 0;
        JsonSubString fileSizeValue;
        if (bnet_ElementNode_GetString(node, str_depot_size, &fileSizeValue) == 0)
        {
            int fileSizeNumber = atoi(fileSizeValue.bnet_JsonSubString_str_128_1().c_str());
            fileSize = static_cast<unsigned __int64>(std::max(0, fileSizeNumber));
        }
    }
    content.SetFileSize(fileSize);

    JsonSubString previewValue;
    if (bnet_ElementNode_GetString(node, str_preview_file_url, &previewValue) != 0)
    {
        previewValue.m_str = nullptr;
        previewValue.m_length = 0;
    }
    bnet_JsonSubString_CopyTo_256_1(&previewValue, &content.GetUrlPreview());

    unsigned __int64 previewSize = 0;
    if (bnet_ElementNode_GetSizeType(node, str_preview_file_size, &previewSize) != 0)
    {
        previewSize = 0;
        if (previewValue.m_length != 0)
        {
            message.AssignShort(str_Content_converter_preview_file_size_not);
            return;
        }
    }
    content.SetPreviewSize(previewSize);

    int viewCount = 0;
    if (bnet_ElementNode_GetInteger(node, str_view_count, &viewCount) != 0 && !options.allowMissing)
    {
        message.AssignShort(str_Content_converter_view_count_not_found_i);
        return;
    }
    content.SetViewCount(viewCount);

    int followerCount = 0;
    if (bnet_ElementNode_GetInteger(node, str_follower_count, &followerCount) != 0 && !options.allowMissing)
    {
        message.AssignShort(str_Content_converter_follower_count_not_fou);
        return;
    }
    content.SetFollowerCount(followerCount);

    int likeCount = 0;
    if (bnet_ElementNode_GetInteger(node, str_like_count, &likeCount) != 0 && !options.allowMissing)
    {
        message.AssignShort(str_Content_converter_like_count_not_found_i);
        return;
    }
    content.SetLikeCount(likeCount);

    double rating = 0.0;
    bnet_ElementNode_GetDouble(node, str_rating, &rating);
    content.SetRating(static_cast<float>(rating));

    int ratingCount = 0;
    bnet_ElementNode_GetInteger(node, str_rating_count, &ratingCount);
    content.SetRatingCount(ratingCount);

    bool isPublished = true;
    bnet_ElementNode_GetBool(node, str_is_published, &isPublished);
    content.SetIsPublished(isPublished);

    bool isSubscribed = true;
    if (bnet_ElementNode_GetBool(node, str_is_subscribed, &isSubscribed) != 0)
    {
        message.AssignShort(str_Content_converter_is_subscribed_not_foun);
        return;
    }
    content.SetIsSubscribed(isSubscribed);

    bool isPublic = true;
    bnet_ElementNode_GetBool(node, str_is_public, &isPublic);
    content.SetIsPublic(isPublic);

    if (bnet_ElementNode_GetBool(node, str_can_mark_as_public, &content.m_canBeMarkedPublic) != 0)
        content.m_canBeMarkedPublic = true;

    {
        JsonSubString publicDateValue;
        bnet_ElementNode_GetString(node, str_mark_public_date, &publicDateValue);
        bnet_JsonSubString_CopyTo_33_1(&publicDateValue, &content.GetCanBeMarkedPublicDate());
    }

    if (bnet_ElementNode_GetBool(node, str_wip, &content.m_isWip) != 0)
        content.m_isWip = false;

    int downloadCount = 0;
    if (bnet_ElementNode_GetInteger(node, str_download_count_all, &downloadCount) != 0 && !options.allowMissing)
    {
        message.AssignShort(str_Content_converter_download_count_all_not);
        return;
    }
    content.SetDownloadCount(downloadCount);

    int weekDownloadCount = 0;
    if (bnet_ElementNode_GetInteger(node, str_download_count_week, &weekDownloadCount) != 0 && !options.allowMissing)
    {
        message.AssignShort(str_Content_converter_download_count_week_no);
        return;
    }
    bnet_UgcContent_SetWeekDownloadCount(&content, weekDownloadCount);
    bnet_UgcContent_SetIsBrief(&content, options.allowMissing);

    ElementNode* mediaNode = nullptr;
    if (bnet_ElementNode_GetNode(node, str_media, reinterpret_cast<void**>(&mediaNode)) == 0)
    {
        void* mediaLinks = bnet_UgcContent_GetMediaLinksInternal(&content);
        void* mediaImages = bnet_UgcContent_GetMediaImagesInternal(&content);
        bnet_MediaConverter_ConvertMedia(bnet_ElementNode_GetChildren(mediaNode), mediaImages, mediaLinks, &error, &message);
        if (error != BNetError_None)
            return;
    }

    bnet_UgcConverter_ConvertReleaseNoteArray(node, bnet_UgcContent_GetRefReleaseNotes(&content), &error, &message);
    if (error != BNetError_None)
        return;

    if (bnet_ElementNode_GetBool(node, str_cc_mod, &content.m_cc_isCreationClubContent) != 0)
        content.m_cc_isCreationClubContent = false;

    if (bnet_UgcContent_IsCreationClubContent(&content))
    {
        if (bnet_ElementNode_GetInteger(node, str_catalog_item_id, &content.m_cc_catalogItemId) != 0)
        {
            bnet_impl_FixedString_operator_assign_512_0_2(&message, str_Content_converter_catalog_item_id_not_fo);
            return;
        }

        PriceNodeVectorLocal priceNodes;
        if (bnet_ElementNode_GetElementNodeArray_32(node, str_prices, &priceNodes) != 0)
        {
            ElementNode* priceNode = nullptr;
            if (bnet_ElementNode_GetNode(node, str_price, reinterpret_cast<void**>(&priceNode)) == 0)
            {
                bnet_impl_FixedVector_push_back_VCCS(&content.m_priceList, bnet_VCCS_Price_ctor_2());
                bnet_VCCS_Converter_ConvertPrice(priceNode, bnet_impl_FixedVector_back_Price(&content.m_priceList), &error, &message);
                if (error != BNetError_None)
                    return;
            }
            else
            {
                error = BNetError_InvalidData;
                bnet_impl_FixedString_operator_assign_512_0_2(&message, str_ConvertItem_prices_or_price_not_found_in);
                return;
            }
        }
        else
        {
            bnet_impl_FixedVector_reserve_VCCS(&content.m_priceList, priceNodes.size());
            ElementNode** priceNodeIt = priceNodes.begin();
            ElementNode** priceNodeEnd = priceNodes.end();
            for (; priceNodeIt != priceNodeEnd; ++priceNodeIt)
            {
                ElementNode* priceNode = *priceNodeIt;
                bnet_impl_FixedVector_push_back_VCCS(&content.m_priceList, bnet_VCCS_Price_ctor_2());
                bnet_VCCS_Converter_ConvertPrice(priceNode, bnet_impl_FixedVector_back_Price(&content.m_priceList), &error, &message);
                if (error != BNetError_None)
                    return;
            }
        }
    }

    if (bnet_ElementNode_GetBool(node, str_bundle, &content.m_isBundle) != 0)
        content.m_isBundle = false;

    error = BNetError_None;
}
}   // namespace ns_bnet_UgcConverter_ConvertContent

// @f4 0x1426aebd0
namespace ns_bnet_UgcConverter_ConvertCreationClubAuthorData {
// src: reasoned from the heap buffer destructor.
// The bnet heap's deallocator, called with the block to release.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apBlock);
// Returns the length of a null-terminated message.
__declspec(noalias) size_t bnet_impl_StringUtil_CodePointLength_char(const char* apText);

namespace bnet
{

// src: reasoned from the JSON field lookups.
class ElementNode;
enum Country
{
    kCountryUnknown = 0xed
};

// src: reasoned from the status values returned to the caller.
enum BNetError : __int64
{
    kError_None = 0,
    kError_AuthorFieldMissing = 0x2000000000005LL,
    kError_AuthorCountryInvalid = 0x2000000000006LL
};

namespace _impl
{

// src: reasoned from the fixed string layout and heap cleanup.
template<class T>
class StdAllocator
{
public:
    typedef T value_type;

    StdAllocator() {}
    template<class U> StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t) { bnet_impl_detail_ToValue_ctor_helper(ptr); }

    template<class U> struct rebind { typedef StdAllocator<U> other; };
};

namespace _detail
{

// A string of Capacity characters: an in-place buffer, an optional heap overflow buffer and the length.
template<class Char, unsigned Capacity, bool Overflow, bool Terminate, class Allocator>
class FixedString;

// The short form, with a heap overflow buffer.
template<unsigned Capacity, class Allocator>
class FixedString<char, Capacity, true, true, Allocator>
{
public:
    const char* data() const
    {
        if (m_dynamicBuffer.capacity() == 0)
            return m_buffer;
        return m_dynamicBuffer.data();
    }

    std::vector<char, Allocator> m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[Capacity];
};

// The long form, with the in-place buffer only.
template<class Allocator>
class FixedString<char, 512, false, false, Allocator>
{
public:
    void Clear()
    {
        m_length = 0;
        m_buffer[0] = 0;
    }
    void bnet_impl_detail_FixedString_Append_char_512_0_uint64(const char* apText, unsigned __int64 auiLength);
    void Append(const char* apText) { bnet_impl_detail_FixedString_Append_char_512_0_uint64(apText, bnet_impl_StringUtil_CodePointLength_char(apText)); }
    void Append(const char* text, size_t length) { bnet_impl_detail_FixedString_Append_char_512_0_uint64(text, length); }
    void format(const char* apFormat, ...);

    Allocator m_allocator;
    unsigned __int64 m_length;
    char m_buffer[512];
};

} // namespace _detail
} // namespace _impl

typedef _impl::_detail::FixedString<char, 64, true, true, _impl::StdAllocator<char> > FixedString64;
typedef _impl::_detail::FixedString<char, 128, true, true, _impl::StdAllocator<char> > FixedString128;
typedef _impl::_detail::FixedString<char, 512, false, false, _impl::StdAllocator<char> > FixedString512;

// src: reasoned from the character pointer and length.
struct StringRef
{
    StringRef() : mpText(0), muiLength(0) {}
    FixedString128 bnet_JsonSubString_str() const;

    const char* mpText;
    unsigned __int64 muiLength;
};

// The author record of a Creation Club item.
// src: PDB 1.10.155
struct CreationClubAuthorData
{
    FixedString64 m_firstName;
    FixedString64 m_lastName;
    FixedString64 m_username;
    Country m_country;
};

// src: PDB 1.10.155
class UgcConverter
{
public:
    static void ConvertCreationClubAuthorData(const ElementNode* apAuthorNode, CreationClubAuthorData& arAuthor,
                                              BNetError& arError, FixedString512& arErrorText);
};

} // namespace bnet

// The converter's callees.
int bnet_ElementNode_GetString(const bnet::ElementNode* apNode, const char* apName, bnet::StringRef& arValue);
void bnet_JsonSubString_CopyTo_64_1(bnet::StringRef& arValue, bnet::FixedString64& arText);
bnet::Country bnet_CountryStringToEnum(const char* apText);

// Reads the author block of a Creation Club item: the first and last names, the user name and the
// country, and reports the first field that is missing or invalid.
// src: PDB 1.10.155
void bnet::UgcConverter::ConvertCreationClubAuthorData(const bnet::ElementNode* apAuthorNode,
    bnet::CreationClubAuthorData& arAuthor, bnet::BNetError& arError, bnet::FixedString512& arErrorText)
{
    {
        bnet::StringRef kValue;
        if (bnet_ElementNode_GetString(apAuthorNode, "first_name", kValue) == 0)
            bnet_JsonSubString_CopyTo_64_1(kValue, arAuthor.m_firstName);
    }
    {
        bnet::StringRef kValue;
        if (bnet_ElementNode_GetString(apAuthorNode, "last_name", kValue) == 0)
            bnet_JsonSubString_CopyTo_64_1(kValue, arAuthor.m_lastName);
    }
    {
        bnet::StringRef kValue;
        if (bnet_ElementNode_GetString(apAuthorNode, "username", kValue) != 0)
        {
            arErrorText.Clear();
            const size_t length = bnet_impl_StringUtil_CodePointLength_char("Content converter: \"username\" not found in Json (author)");
            arErrorText.Append("Content converter: \"username\" not found in Json (author)", length);
            arError = bnet::kError_AuthorFieldMissing;
            return;
        }
        bnet_JsonSubString_CopyTo_64_1(kValue, arAuthor.m_username);
    }
    {
        bnet::StringRef kValue;
        if (bnet_ElementNode_GetString(apAuthorNode, "country", kValue) != 0)
        {
            arErrorText.Clear();
            const size_t length = bnet_impl_StringUtil_CodePointLength_char("Content converter: \"country\" not found in Json (author)");
            arErrorText.Append("Content converter: \"country\" not found in Json (author)", length);
            arError = bnet::kError_AuthorFieldMissing;
            return;
        }
        arAuthor.m_country = bnet_CountryStringToEnum(kValue.bnet_JsonSubString_str().data());
        if (arAuthor.m_country == bnet::kCountryUnknown)
        {
            arErrorText.format("Content converter: \"country\":\"%.*s\"  not a valid country (author)",
                               (int)kValue.muiLength, kValue.mpText);
            arError = bnet::kError_AuthorCountryInvalid;
            return;
        }
    }
    arError = bnet::kError_None;
}
}   // namespace ns_bnet_UgcConverter_ConvertCreationClubAuthorData

// @f4 0x1426aeda0
namespace ns_bnet_UgcConverter_ConvertNotification {
// src: reasoned names from the notification fields and nearby element and string types
struct ElementNode;

struct BasicSubString
{
    const char* data;
    size_t length;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

template <size_t InlineCapacity>
struct FixedString
{
    char* allocation;
    size_t capacity;
    const char* end;
    size_t length;
    char inlineText[InlineCapacity];

    FixedString() : allocation(0), end(0), length(0)
    {
        inlineText[0] = '\0';
        capacity = 0;
    }

    ~FixedString()
    {
        if (allocation)
            bnet_impl_detail_ToValue_ctor_helper(allocation);
    }

    const char* Data() const
    {
        return end - allocation != 0 ? allocation : inlineText;
    }
};

struct UgcNotification
{
    FixedString<16> action;
    FixedString<24> text;
    FixedString<256> url;
    FixedString<40> published;
    FixedString<128> contentId;
};

struct NotificationParseError
{
    size_t messageCapacity;
    size_t messageLength;
    char message[1];
};

extern const char str_Content_notification_converter_action_no[];
extern const char str_Content_notification_converter_text_not[];
extern const char str_Content_notification_converter_published[];
extern const char str_Content_notification_converter_content_i[];

int bnet_ElementNode_GetString(ElementNode* parser, const char* key, BasicSubString* value);
int bnet_ElementNode_GetInteger(ElementNode* parser, const char* key, int* value);
void bnet_JsonSubString_CopyTo_14_1(const BasicSubString* value, FixedString<16>* action);
void bnet_JsonSubString_CopyTo_20_1(const BasicSubString* value, FixedString<24>* text);
void bnet_JsonSubString_CopyTo_256_1(const BasicSubString* value, FixedString<256>* url);
void bnet_JsonSubString_CopyTo_33_1(const BasicSubString* value, FixedString<40>* published);
void bnet_JsonSubString_CopyTo_10_1(const BasicSubString* value, FixedString<128>* contentId);
void bnet_impl_detail_FixedString_format_128_1(FixedString<128>* buffer, const char* format, ...);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* message);
void bnet_impl_detail_FixedString_Append_char_512_0_uint64(NotificationParseError* error, const char* message, size_t length);

// src: reasoned names for the failure status and field conversions
void bnet_UgcConverter_ConvertNotification(ElementNode* parser, UgcNotification* item, uint64_t* status, NotificationParseError* error)
{
    const uint64_t invalidNotification = 0x2000000000005ULL;
    *status = invalidNotification;

    BasicSubString action = {0, 0};
    if (bnet_ElementNode_GetString(parser, "action", &action) != 0)
    {
        error->messageLength = 0;
        error->message[0] = '\0';
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(error, str_Content_notification_converter_action_no, bnet_impl_StringUtil_CodePointLength_char(str_Content_notification_converter_action_no));
        return;
    }
    bnet_JsonSubString_CopyTo_14_1(&action, &item->action);

    BasicSubString text = {0, 0};
    if (bnet_ElementNode_GetString(parser, "text", &text) != 0)
    {
        error->messageLength = 0;
        error->message[0] = '\0';
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(error, str_Content_notification_converter_text_not, bnet_impl_StringUtil_CodePointLength_char(str_Content_notification_converter_text_not));
        return;
    }
    bnet_JsonSubString_CopyTo_20_1(&text, &item->text);

    BasicSubString url = {0, 0};
    bnet_ElementNode_GetString(parser, "url", &url);
    bnet_JsonSubString_CopyTo_256_1(&url, &item->url);

    BasicSubString published = {0, 0};
    if (bnet_ElementNode_GetString(parser, "published", &published) != 0)
    {
        error->messageLength = 0;
        error->message[0] = '\0';
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(error, str_Content_notification_converter_published, bnet_impl_StringUtil_CodePointLength_char(str_Content_notification_converter_published));
        return;
    }
    bnet_JsonSubString_CopyTo_33_1(&published, &item->published);

    BasicSubString contentId = {0, 0};
    if (bnet_ElementNode_GetString(parser, "content_id", &contentId) != 0)
    {
        int numericId = 0;
        if (bnet_ElementNode_GetInteger(parser, "content_id", &numericId) != 0)
        {
            error->messageLength = 0;
            error->message[0] = '\0';
            bnet_impl_detail_FixedString_Append_char_512_0_uint64(error, str_Content_notification_converter_content_i, bnet_impl_StringUtil_CodePointLength_char(str_Content_notification_converter_content_i));
            return;
        }

        FixedString<128> formattedId;
        bnet_impl_detail_FixedString_format_128_1(&formattedId, "\"%d\"", numericId);
        contentId.data = formattedId.Data();
        contentId.length = formattedId.length;
    }

    bnet_JsonSubString_CopyTo_10_1(&contentId, &item->contentId);
    *status = 0;
}
}   // namespace ns_bnet_UgcConverter_ConvertNotification

// @f4 0x1426af320
namespace ns_bnet_UgcConverter_ConvertReleaseNote {
struct JsonObject;
struct PlatformString;
struct EscapedStringView {
  PlatformString bnet_JsonSubString_str() const;
  const char *data;
  size_t size;
  EscapedStringView() : data(0), size(0) {}
};
template <unsigned N> struct FixedString {
  char *begin, *end, *heapEnd;
  size_t capacity;
  char local[N];
};
struct ResponseError {
  size_t capacity, length;
  char text[1];
  void assign(const char *message);
};

extern int bnet_ElementNode_GetString(const JsonObject *, const char *, EscapedStringView *);
extern size_t bnet_impl_StringUtil_CodePointLength_char(const char *);
extern void bnet_impl_detail_FixedString_Append_char_512_0_uint64(ResponseError *, const char *, size_t);
extern int bnet_ElementNode_GetInteger(const JsonObject *, const char *, unsigned *);
inline void ResponseError::assign(const char *message) {
  length = 0;
  text[0] = 0;
  bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, message, bnet_impl_StringUtil_CodePointLength_char(message));
}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
struct PlatformString : FixedString<128> {
  ~PlatformString() {
    if (begin)
      bnet_impl_detail_ToValue_ctor_helper(begin);
  }
  const char *c_str() const {
    if (heapEnd - begin)
      return begin;
    return local;
  }
};
struct Note {
  FixedString<16> id;
  unsigned version;
  FixedString<32> versionName;
  FixedString<512> description;
  unsigned platform;
  FixedString<40> published, updated;
};
extern void bnet_JsonSubString_CopyTo_10_1(const EscapedStringView *, FixedString<16> *);
extern void bnet_JsonSubString_CopyTo_32_1(const EscapedStringView *, FixedString<32> *);
extern void bnet_JsonSubString_CopyTo_33_1(const EscapedStringView *, FixedString<40> *);
extern void bnet_JsonSubString_CopyTo_512_1_0(const EscapedStringView *, FixedString<512> *);
extern int bnet_PlatformStringToEnum(const char *);
extern void bnet_impl_detail_FixedString_format_10_1(FixedString<16> *, const char *, ...);
extern void bnet_impl_detail_FixedString_format_32_1(FixedString<32> *, const char *, ...);
extern const char str_d[], str_Content_release_note_converter_note_id_i[], str_Content_release_note_converter_note_id_n[],
    str_Content_release_note_converter_version_n[], str_Content_release_note_converter_updated_n[], str_Content_release_note_converter_published[], str_Content_release_note_converter_descripti[],
    str_Content_release_note_converter_platform[];
void bnet_UgcConverter_ConvertReleaseNote(const JsonObject *object, Note *note,
                   unsigned __int64 *result, ResponseError *error) {
  *result = 0x2000000000005ULL;
  {
    EscapedStringView id;
    int status = bnet_ElementNode_GetString(object, "note_id", &id);
    if (status) {
      if (status == 32) {
        unsigned value;
        if (bnet_ElementNode_GetInteger(object, "note_id", &value))
          return error->assign(str_Content_release_note_converter_note_id_i);
        bnet_impl_detail_FixedString_format_10_1(&note->id, str_d, value);
      } else
        return error->assign(str_Content_release_note_converter_note_id_n);
    } else
      bnet_JsonSubString_CopyTo_10_1(&id, &note->id);
  }
  {
    unsigned version = -1;
    if (bnet_ElementNode_GetInteger(object, "version", &version))
      return error->assign(str_Content_release_note_converter_version_n);
    note->version = version;
  }
  {
    EscapedStringView name;
    if (!bnet_ElementNode_GetString(object, "version_name", &name))
      bnet_JsonSubString_CopyTo_32_1(&name, &note->versionName);
    else
      bnet_impl_detail_FixedString_format_32_1(&note->versionName, str_d, note->version);
  }
  {
    EscapedStringView updated;
    if (bnet_ElementNode_GetString(object, "updated", &updated))
      return error->assign(str_Content_release_note_converter_updated_n);
    bnet_JsonSubString_CopyTo_33_1(&updated, &note->updated);
  }
  {
    EscapedStringView published;
    if (bnet_ElementNode_GetString(object, "published", &published))
      return error->assign(str_Content_release_note_converter_published);
    bnet_JsonSubString_CopyTo_33_1(&published, &note->published);
  }
  {
    EscapedStringView description;
    if (bnet_ElementNode_GetString(object, "description", &description))
      return error->assign(str_Content_release_note_converter_descripti);
    bnet_JsonSubString_CopyTo_512_1_0(&description, &note->description);
  }
  {
    EscapedStringView platform;
    if (bnet_ElementNode_GetString(object, "platform", &platform))
      return error->assign(str_Content_release_note_converter_platform);
    note->platform = bnet_PlatformStringToEnum(platform.bnet_JsonSubString_str().c_str());
  }
  *result = 0;
}
}   // namespace ns_bnet_UgcConverter_ConvertReleaseNote

// @f4 0x1426af680
namespace ns_bnet_UgcConverter_ConvertReleaseNoteArray {
namespace std {
// src: MSVC 2012 runtime
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

// The SDK's free hook (StdAllocator::deallocate calls through it).
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet {
namespace _impl {

// Inline element storage: raw bytes, or a plain array for pointers.
template <class T, int N>
struct FixedStorage {
    __declspec(align(8)) char acBytes[N * sizeof(T)];
    T* Get() { return acBytes; }
    const T* Get() const { return acBytes; }
};

template <class T> class StdAllocator;

// A vector with room for N elements inline; past that it moves into its heap vector.  src: bnet SDK (mangled names)
template <class T, int N, int A, class Allocator>
class FixedVector {
public:
    FixedVector() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}
    ~FixedVector()
    {
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
        }
    }

    __forceinline size_t size() const { return m_uiSize; }
    __forceinline bool UsesFixed() const { return m_pFirst == m_pLast; }
    __forceinline T* Fixed() { return m_acFixed; }
    __forceinline const T* Fixed() const { return m_acFixed; }
    __forceinline size_t HeapCapacity() const { return m_pEnd - m_pFirst; }
    __forceinline size_t capacity() const { return !UsesFixed() ? HeapCapacity() : N; }

    __forceinline const T* begin() const { return UsesFixed() ? Fixed() : m_pFirst; }
    __forceinline const T* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }

    __forceinline void reserve(size_t auiCount)
    {
        if (auiCount > capacity()) {
            std_vector_reserve_UgcReleaseNote(auiCount);
        }
    }

    // Moves to the heap (when needed) and reserves the count.
    void std_vector_reserve_UgcReleaseNote(size_t auiCount);
    // Appends a copy (FixedVector::push_back).
    void push_back(const T& arValue);
    // The last element (LastSlotAddress).
    T* back();

    T* m_pFirst;        // 00
    T* m_pLast;         // 08
    T* m_pEnd;          // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T)];  // 20
};


// The SDK's allocation hook (StdAllocator::allocate calls through it).
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

// A fixed vector of pointers; every operation is written here, as the SDK headers define them.
template <class T, int N, int A, class Allocator>
class FixedVector<T*, N, A, Allocator> {
public:
    FixedVector() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}
    ~FixedVector()
    {
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
        }
    }

    size_t size() const { return m_uiSize; }
    bool UsesFixed() const { return m_pFirst == m_pLast; }
    T** Fixed() { return m_acFixed; }
    T* const* Fixed() const { return reinterpret_cast<T* const*>(m_acFixed); }
    size_t HeapCapacity() const { return m_pEnd - m_pFirst; }
    size_t capacity() const { return !UsesFixed() ? HeapCapacity() : N; }
    T* const* begin() const { return UsesFixed() ? Fixed() : m_pFirst; }
    T* const* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }

    void clear()
    {
        if (!UsesFixed()) {
            m_pLast = m_pFirst;
        }
        m_uiSize = 0;
    }

    void Reallocate(size_t auiCount)
    {
        T** pNew = (bnet_impl_Memory_s_allocator(auiCount * sizeof(T*)));
        size_t uiUsed = m_pLast - m_pFirst;
        for (size_t i = 0; i < uiUsed; ++i) {
            pNew[i] = m_pFirst[i];
        }
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
        }
        m_pFirst = pNew;
        m_pLast = pNew + uiUsed;
        m_pEnd = pNew + auiCount;
    }

    void reserve(size_t auiCount)
    {
        if (auiCount > capacity() && HeapCapacity() < auiCount) {
            if (auiCount > (size_t)-1 / sizeof(T*)) {
                std::_Xlength_error("vector<T> too long");
            }
            Reallocate(auiCount);
        }
    }

    void HeapPushBack(T* apValue)
    {
        if (m_pLast == m_pEnd) {
            Reallocate((m_pEnd - m_pFirst) * 2 + 1);
        }
        *m_pLast++ = apValue;
        m_uiSize = m_pLast - m_pFirst;
    }

    void push_back(T* apValue)
    {
        if (!UsesFixed()) {
            HeapPushBack(apValue);
        } else if (m_uiSize + 1 > N) {
            Reallocate(m_uiSize + 1);
            for (size_t i = 0; i < m_uiSize; ++i) {
                *m_pLast++ = Fixed()[i];
            }
            HeapPushBack(apValue);
        } else {
            Fixed()[m_uiSize++] = apValue;
        }
    }

    T** m_pFirst;       // 00
    T** m_pLast;        // 08
    T** m_pEnd;         // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T*)];    // 20
};

// A string with inline room; longer text goes to the heap part.  src: bnet SDK (mangled names)
template <size_t Capacity>
class HeapString {
public:
    HeapString() : m_pFirst(0), m_pEnd(0), m_uiSize(0)
    {
        m_acBuffer[0] = 0;
        m_pLast = 0;
    }
    ~HeapString() throw()
    {
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
        }
    }

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

// A string with a fixed buffer.
template <size_t Capacity>
class TextBuffer {
public:
    // Appends text (FixedString::Append).
    void bnet_impl_detail_FixedString_Append_char_512_0_uint64(const char* apText, size_t auiLength);

    TextBuffer& operator=(const char* apText)
    {
        m_uiSize = 0;
        m_acBuffer[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(apText, bnet_impl_StringUtil_CodePointLength_char(apText));
        return *this;
    }

    // char_traits length.
    static size_t bnet_impl_StringUtil_CodePointLength_char(const char* apText);

    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    template <class Vector>
    __declspec(noalias) ErrorCode GetElementNodeArray(const char* apName, Vector& arNodes) const;

    // Finds the named child element of the given kind.
    ErrorCode bnet_ElementNode_GetNodeReference(const char* apName, const ElementNode*& arpChild, int aiKind) const;

    char acHeader[0x30];
    size_t m_uiChildCount;          // 30
    const ElementNode* m_pChildren; // 38
    uint64_t m_uiUnused40;
};

// One release note entry.  src: layout from the code (five strings and an index)
struct ReleaseNote {
    ReleaseNote() : iIndex(-1) {}

    _impl::HeapString<0x10> kId;            // 000
    int iIndex;                             // 030
    _impl::HeapString<0x20> kVersion;       // 038
    _impl::HeapString<0x208> kText;         // 078
    _impl::HeapString<0x28> kDate;          // 2a0
    _impl::HeapString<0x28> kPlatform;      // 2e8
};

}  // namespace bnet

typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 10, 1, bnet::_impl::StdAllocator<const bnet::ElementNode*> > ElementNodeArray;
typedef bnet::_impl::FixedVector<bnet::ReleaseNote, 10, 1, bnet::_impl::StdAllocator<bnet::ReleaseNote> > ReleaseNoteArray;

// Parses one release note element.
void bnet_UgcConverter_ConvertReleaseNote(const bnet::ElementNode* apNode, bnet::ReleaseNote* apNote, uint64_t& arError,
    bnet::_impl::TextBuffer<0x200>& arErrorText);

// Parses the "release_notes" array of a reply; stops at the first element that fails.
// src: reasoned from the code (bnet SDK release notes reply parser)
void bnet_UgcConverter_ConvertReleaseNoteArray(const bnet::ElementNode& arRoot, ReleaseNoteArray& arNotes, uint64_t& arError,
    bnet::_impl::TextBuffer<0x200>& arErrorText)
{
    arError = 0;
    ElementNodeArray kNodes;
    if (arRoot.GetElementNodeArray("release_notes", kNodes) == bnet::ElementNode::kOK) {
        arNotes.reserve(arNotes.size() + kNodes.size());
        for (const bnet::ElementNode* const* pNode = kNodes.begin(), * const* pEnd = kNodes.end(); pNode != pEnd; ++pNode) {
            arNotes.push_back(bnet::ReleaseNote());
            bnet_UgcConverter_ConvertReleaseNote(*pNode, arNotes.back(), arError, arErrorText);
            if (arError != 0) {
                break;
            }
        }
    }
}
}   // namespace ns_bnet_UgcConverter_ConvertReleaseNoteArray
