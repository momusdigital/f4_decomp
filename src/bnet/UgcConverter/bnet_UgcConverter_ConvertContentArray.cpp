#include "f4_common.h"
#include <type_traits>

namespace std {
// src: standard library declaration
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

// The SDK's free hook (StdAllocator::deallocate calls through it).
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet {
namespace _impl {

template <class T> class StdAllocator;

// src: RTTI and the array lookup specialization
template <class T, int N, int Growth, class Allocator>
class FixedVector;

// The SDK's allocation hook (StdAllocator::allocate calls through it).
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

// A fixed vector of pointers with heap overflow.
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
    T** Fixed() { return reinterpret_cast<T**>(&m_kFixed); }
    T* const* Fixed() const { return reinterpret_cast<T* const*>(&m_kFixed); }
    size_t HeapCapacity() const { return m_pEnd - m_pFirst; }
    size_t capacity() const { return !UsesFixed() ? HeapCapacity() : N; }
    struct const_iterator {
        T* const& operator*() const { return *element; }
        bool operator!=(const const_iterator& other) const { return element != other.element; }
        const_iterator& operator++()
        {
            ++element;
            return *this;
        }

        T* const* element;
    };

    const_iterator begin() const
    {
        const_iterator result = {UsesFixed() ? Fixed() : m_pFirst};
        return result;
    }
    const_iterator end() const
    {
        const_iterator result = {!UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize};
        return result;
    }

    void clear()
    {
        if (!UsesFixed()) {
            m_pLast = m_pFirst;
        }
        m_uiSize = 0;
    }

    void Reallocate(size_t auiCount)
    {
        T** pNew = static_cast<T**>(bnet_impl_Memory_s_allocator(auiCount * sizeof(T*)));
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

    T** m_pFirst;
    T** m_pLast;
    T** m_pEnd;
    size_t m_uiSize;
    typename std::aligned_storage<N * sizeof(T*), 8>::type m_kFixed;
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

    uint64_t m_uiStorageMetadata;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

// src: registered array lookup specialization
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Fills the vector with the children of the array node at the path.
    template <class Vector>
    ErrorCode GetElementNodeArray(const char* apName, Vector& arNodes) const
    {
        arNodes.clear();
        const ElementNode* pArray;
        const ErrorCode eError = bnet_ElementNode_GetNodeReference(apName, pArray, 2);
        if (eError != kOK)
            return eError;
        arNodes.reserve(pArray->m_uiChildCount);
        for (const ElementNode* pChild = pArray->m_pChildren; pChild != pArray->m_pChildren + pArray->m_uiChildCount; ++pChild)
            arNodes.push_back(pChild);
        return kOK;
    }

    // Finds the named child element of the given kind.
    ErrorCode bnet_ElementNode_GetNodeReference(const char* apName, const ElementNode*& arpChild, int aiKind) const;

    std::aligned_storage<0x30, 8>::type nodeValue;
    size_t m_uiChildCount;
    const ElementNode* m_pChildren;
    uint64_t nodeAllocatorState;
};

// src: RTTI for the request callbacks and the converter result values.
enum BNetError : unsigned __int64 {
    BNET_OK = 0,
    kMissingContentArray = 0x0002000000000005ULL
};

}  // namespace bnet

// One piece of user-generated content (layout opaque here: built and destroyed out of line).
// src: registered content entry destructor
struct LocalItem {
    std::aligned_storage<0xbfe0, 8>::type content;
};

class UgcContent : public LocalItem {
public:
    ~UgcContent();
};

// The default-constructed content pushed before parsing.  src: registered entry constructor
class BNetPayload : public UgcContent {
public:
    BNetPayload();
};

typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 25, 1, bnet::_impl::StdAllocator<const bnet::ElementNode*> > ElementNodeArray;

// src: registered array append and the 25-slot inline content layout
class DynArray {
public:
    size_t size() const { return uiCount; }
    size_t capacity() const { return pFirst != pLast ? static_cast<size_t>(pEnd - pFirst) : 25; }
    LocalItem* bnet_impl_FixedVector_back_UgcContent();

    void reserve(size_t auiCount)
    {
        if (auiCount > capacity())
            std_vector_reserve_UgcContent(auiCount);
    }
    void push_back(const LocalItem& arValue);
    void std_vector_reserve_UgcContent(size_t auiCount);   // the heap vector's reserve

    LocalItem* pFirst;
    LocalItem* pLast;
    LocalItem* pEnd;
    size_t uiCount;
    LocalItem inlineContents[25];
};
typedef DynArray UgcContentArray;
typedef bnet::_impl::TextBuffer<0x200> ContentErrorText;

// "missing content array" message.
extern const char str_Content_array_converter_content_not_foun[];

// Parses one content element.
void bnet_UgcConverter_ConvertContent(const bnet::ElementNode* apNode, bool abParseDetails, LocalItem* apContent, bnet::BNetError& arError,
    ContentErrorText& arErrorText);

// Parses the "content" array of a reply into content entries; stops at the first element that fails.
// src: reasoned from the code (bnet SDK UGC content list parser)
void bnet_UgcConverter_ConvertContentArray(const bnet::ElementNode& arRoot, bool abParseDetails, UgcContentArray& arContents, bnet::BNetError& arError,
    ContentErrorText& arErrorText)
{
    arError = bnet::kMissingContentArray;
    ElementNodeArray kNodes;
    if (arRoot.GetElementNodeArray("content", kNodes) != bnet::ElementNode::kOK) {
        arErrorText = str_Content_array_converter_content_not_foun;
        return;
    }
    arError = bnet::BNET_OK;
    const size_t requiredCapacity = arContents.size() + kNodes.size();
    arContents.reserve(requiredCapacity);
    for (ElementNodeArray::const_iterator pNode = kNodes.begin(), pEnd = kNodes.end(); pNode != pEnd; ++pNode) {
        arContents.push_back(BNetPayload());
        bnet_UgcConverter_ConvertContent(*pNode, abParseDetails, arContents.bnet_impl_FixedVector_back_UgcContent(), arError, arErrorText);
        if (arError != bnet::BNET_OK) {
            break;
        }
    }
}
