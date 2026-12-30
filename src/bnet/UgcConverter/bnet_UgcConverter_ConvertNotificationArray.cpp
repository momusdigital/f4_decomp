#include "f4_common.h"
#include <new>
#include <utility>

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
    T* Get() { return reinterpret_cast<T*>(acBytes); }
    const T* Get() const { return reinterpret_cast<const T*>(acBytes); }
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
    __forceinline T* Fixed() { return reinterpret_cast<T*>(m_acFixed); }
    __forceinline const T* Fixed() const { return reinterpret_cast<const T*>(m_acFixed); }
    __forceinline size_t HeapCapacity() const { return m_pEnd - m_pFirst; }
    __forceinline size_t capacity() const { return !UsesFixed() ? HeapCapacity() : N; }

    __forceinline const T* begin() const { return UsesFixed() ? Fixed() : m_pFirst; }
    __forceinline const T* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }

    __forceinline void reserve(size_t auiCount)
    {
        if (auiCount > capacity()) {
            if (HeapCapacity() < auiCount) {
                if (auiCount > (size_t)-1 / sizeof(T)) {
                    std::_Xlength_error("vector<T> too long");
                }
                std_vector_Reallocate_UgcNotification(auiCount);
            }
        }
    }

    __forceinline void HeapPushBack(T& arValue)
    {
        std_vector_push_back_UgcNotification(arValue);
        m_uiSize = m_pLast - m_pFirst;
    }

    __forceinline void push_back(T&& arValue)
    {
        if (!UsesFixed()) {
            HeapPushBack(arValue);
        } else {
            size_t uiCount = m_uiSize + 1;
            if (uiCount > N) {
                CopyStaticToDynamic(uiCount);
                HeapPushBack(arValue);
            } else {
                ::new (&Fixed()[uiCount - 1]) T(std::move(arValue));
                ++m_uiSize;
            }
        }
    }

    // The heap vector's reallocation (vector::_Reallocate).
    void std_vector_Reallocate_UgcNotification(size_t auiCount);
    // Moves the inline elements into the heap vector, reserving the count.
    void CopyStaticToDynamic(size_t auiCount);
    // The heap vector's push_back.
    void std_vector_push_back_UgcNotification(T& arValue);
    // The last element.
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
    T** Fixed() { return reinterpret_cast<T**>(m_acFixed); }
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
        *reinterpret_cast<char*>(m_auiBuffer) = 0;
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
    uint64_t m_auiBuffer[Capacity / 8];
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
    ErrorCode GetElementNodeArray(const char* apName, Vector& arNodes) const;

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

// One user-generated-content notification.  src: bnet SDK (mangled names; layout from the move constructor)
struct UgcNotification {
    UgcNotification() {}
    UgcNotification(UgcNotification&& arOther);

    _impl::HeapString<0x10> kId;            // 000
    _impl::HeapString<0x18> kType;          // 030
    _impl::HeapString<0x100> kMessage;      // 068
    _impl::HeapString<0x28> kContentId;     // 188
    _impl::HeapString<0x10> kDate;          // 1d0
};

}  // namespace bnet

typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 20, 1, bnet::_impl::StdAllocator<const bnet::ElementNode*> > ElementNodeArray;
typedef bnet::_impl::FixedVector<bnet::UgcNotification, 20, 1, bnet::_impl::StdAllocator<bnet::UgcNotification> > UgcNotificationArray;

// Parses one notification element.
void bnet_UgcConverter_ConvertNotification(const bnet::ElementNode* apNode, bnet::UgcNotification* apNotification, uint64_t& arError,
    bnet::_impl::TextBuffer<0x200>& arErrorText);

// "missing notification array" message.
extern const char str_Content_notification_array_converter_not[];

// Parses the "notification" array of a reply into notifications; stops at the first element that fails.
// src: reasoned from the code (bnet SDK UGC notification reply parser)
void bnet_UgcConverter_ConvertNotificationArray(const bnet::ElementNode& arRoot, UgcNotificationArray& arNotifications, uint64_t& arError,
    bnet::_impl::TextBuffer<0x200>& arErrorText)
{
    arError = 0x0002000000000005ull;
    ElementNodeArray kNodes;
    if (arRoot.GetElementNodeArray("notification", kNodes) != bnet::ElementNode::kOK) {
        arErrorText = str_Content_notification_array_converter_not;
        return;
    }
    arError = 0;
    arNotifications.reserve(arNotifications.size() + kNodes.size());
    for (const bnet::ElementNode* const* pNode = kNodes.begin(), * const* pEnd = kNodes.end(); pNode != pEnd; ++pNode) {
        arNotifications.push_back(bnet::UgcNotification());
        bnet_UgcConverter_ConvertNotification(*pNode, arNotifications.back(), arError, arErrorText);
        if (arError != 0) {
            break;
        }
    }
}
