// Functions of bnet/ConversionUtil/ConvertArrayT in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>
#include <type_traits>
#include <xutility>

// @f4 0x142692850
namespace ns_bnet_ConversionUtil_ConvertArrayT_operator_call_CMS_Message_5_2 {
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
            std_vector_reserve_CMS(auiCount);
        }
    }

    // Moves to the heap (when needed) and reserves the count.
    void std_vector_reserve_CMS(size_t auiCount);
    // Appends a default element.
    void emplace_back();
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

// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

// One parsed element of the reply (layout opaque here: built by its parser).
struct Unknown_Item {
    char acData[0x448];
};

}  // namespace bnet

typedef bnet::_impl::TextBuffer<0x200> Unknown_ErrorText;

// What a reply parser carries: the reply's name, its root, the error and its text.
struct Unknown_Context {
    const char* pName;
    const bnet::ElementNode* pRoot;
    bnet::BNetError* pError;
    Unknown_ErrorText* pErrorText;
};

// "%s: \"%s\" not found in JSON".
extern const char str_s_s_not_found_in_JSON[];

// Formats into the error text.
void bnet_impl_detail_FixedString_format_512_0(Unknown_ErrorText* apText, const char* apFormat, ...);

typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 5, 1, bnet::_impl::StdAllocator<const bnet::ElementNode*> > ElementNodeArray;
typedef bnet::_impl::FixedVector<bnet::Unknown_Item, 5, 1, bnet::_impl::StdAllocator<bnet::Unknown_Item> > Unknown_Array;
typedef bool (*Unknown_Parser)(const bnet::ElementNode* apNode, bnet::Unknown_Item* apItem,
    bnet::BNetError* apError, Unknown_ErrorText* apErrorText);

// Parses the named array of the reply with the given element parser; a missing array is an error unless optional.
// src: reasoned from the code (bnet SDK reply array parser)
bool bnet_ConversionUtil_ConvertArrayT_operator_call_CMS_Message_5_2(const Unknown_Context& arContext, const char* apName, Unknown_Parser apParse,
    Unknown_Array& arItems, bool abOptional)
{
    ElementNodeArray kNodes;
    if (arContext.pRoot->GetElementNodeArray(apName, kNodes) == bnet::ElementNode::kOK) {
        arItems.reserve(kNodes.size());
        for (const bnet::ElementNode* const* pNode = kNodes.begin(), * const* pEnd = kNodes.end(); pNode != pEnd; ++pNode) {
            arItems.emplace_back();
            if (!apParse(*pNode, arItems.back(), arContext.pError, arContext.pErrorText)) {
                return false;
            }
        }
    } else if (!abOptional) {
        bnet_impl_detail_FixedString_format_512_0(arContext.pErrorText, str_s_s_not_found_in_JSON, arContext.pName, apName);
        *arContext.pError = static_cast<bnet::BNetError>(0x0002000000000005ull);
        return false;
    }
    return true;
}
}   // namespace ns_bnet_ConversionUtil_ConvertArrayT_operator_call_CMS_Message_5_2

// @f4 0x1426c87e0
namespace ns_bnet_ConversionUtil_ConvertArrayT_operator_call_int_8 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);   // bnet allocation hook
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);     // bnet free hook

namespace bnet
{
    class ElementNode;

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
            template <class U> struct rebind { typedef StdAllocator<U> other; };

            StdAllocator() {}
            template <class U> StdAllocator(const StdAllocator<U>&) {}

            pointer allocate(size_type uiCount) { return (pointer)bnet_impl_Memory_s_allocator(uiCount * sizeof(T)); }
            void deallocate(pointer p, size_type) { bnet_impl_detail_ToValue_ctor_helper(p); }
            size_type max_size() const { return (size_t)-1 / sizeof(T); }
        };

        // Vector with N items stored inline; the heap part is used once it outgrows them.
        template <class T, unsigned N, bool B, class A>
        class FixedVector : public std::vector<T, A>
        {
        public:
            typedef std::vector<T, A> Base;

            uint64_t uiSize;
            char aStorage[N * sizeof(T)];   // real inline buffer: raw bytes for the first N items (constructed in place)

            FixedVector() : uiSize(0) {}

            bool UsesHeap() const { return this->_Myfirst != this->_Mylast; }
            T* begin() { return UsesHeap() ? this->_Myfirst : (T*)aStorage; }
            T* end() { return UsesHeap() ? this->_Myfirst + uiSize : (T*)aStorage + uiSize; }
            uint64_t size() const { return uiSize; }
            uint64_t capacity() const { return UsesHeap() ? Base::capacity() : N; }

            void clear()
            {
                if (UsesHeap())
                    this->_Mylast = this->_Myfirst;
                uiSize = 0;
            }

            void reserve(uint64_t auiCount)
            {
                if (auiCount > capacity())
                    Base::reserve(auiCount);
            }

            void HeapPushBack(const T& arValue)
            {
                if (&arValue < this->_Mylast && this->_Myfirst <= &arValue)
                {
                    uint64_t uiIndex = &arValue - this->_Myfirst;
                    if (this->_Mylast == this->_Myend)
                        this->_Reserve(1);
                    ::new (this->_Mylast) T(this->_Myfirst[uiIndex]);
                    ++this->_Mylast;
                }
                else
                {
                    if (this->_Mylast == this->_Myend)
                        this->_Reserve(1);
                    ::new (this->_Mylast) T(arValue);
                    ++this->_Mylast;
                }
            }

            void push_back(const T& arValue)
            {
                if (UsesHeap())
                {
                    HeapPushBack(arValue);
                    uiSize = this->_Mylast - this->_Myfirst;
                }
                else
                {
                    uint64_t uiNewSize = uiSize + 1;
                    if (uiNewSize > N)
                    {
                        Base::reserve(uiNewSize);
                        for (uint64_t i = 0; i < uiSize; ++i)
                            HeapPushBack(((T*)aStorage)[i]);
                        HeapPushBack(arValue);
                        uiSize = this->_Mylast - this->_Myfirst;
                    }
                    else
                    {
                        ::new ((void*)(aStorage + uiNewSize - 1)) T(arValue);
                        ++uiSize;
                    }
                }
            }
        };
    }

    class ElementNode
    {
    public:
        enum ErrorCode { kOk = 0 };
        enum Type { kObject = 1, kArray = 2 };   // guess

        uint32_t eType;
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiChildCount;
        ElementNode* pChildren;
        uint64_t uiUnknown40;   // meaning unknown

        template <class V>
        ErrorCode GetElementNodeArray(const char* apName, V& arResult) const;
    };

    ElementNode::ErrorCode bnet_ElementNode_GetNodeReference(const ElementNode* apNode, const char* apName, const ElementNode** appResult, ElementNode::Type aeType);

    template <class V>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray(const char* apName, V& arResult) const
    {
        arResult.clear();
        const ElementNode* pArray;
        ErrorCode eError = bnet_ElementNode_GetNodeReference(this, apName, &pArray, kArray);
        if (eError == kOk)
        {
            const ElementNode* pChild = pArray->pChildren;
            arResult.reserve(pArray->uiChildCount);
            for (; pChild != pArray->pChildren + pArray->uiChildCount; ++pChild)
                arResult.push_back(pChild);
        }
        return eError;
    }

    typedef _impl::FixedVector<const ElementNode*, 8, true, _impl::StdAllocator<const ElementNode*> > ElementNodeVector;
    typedef _impl::FixedVector<int, 8, true, _impl::StdAllocator<int> > IntVector;
}

struct ParseContext
{
    const char*         pName;
    bnet::ElementNode*  pNode;
    uint64_t*           pErrorOut;
    void*               pLog;
};

typedef void (*IntFn)(const bnet::ElementNode* apNode, int* apValue, uint64_t* apErrorOut, void* apLog);

int* bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_emplace_back(bnet::IntVector* apArray);   // appends a zero item, returns it
int* bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_back(bnet::IntVector* apArray);   // last item
void* bnet_impl_detail_FixedString_format_512_0(void* apLog, const char* apFormat, ...);   // formatted log line

bool bnet_ConversionUtil_ConvertArrayT_operator_call_int_8(ParseContext* apCtx, const char* apName, IntFn apFn, bnet::IntVector* apArray, bool abQuiet)
{
    bnet::ElementNodeVector kNodes;
    if (apCtx->pNode->GetElementNodeArray(apName, kNodes) == bnet::ElementNode::kOk)
    {
        apArray->reserve(kNodes.size());

        const bnet::ElementNode** ppIt = kNodes.begin();
        const bnet::ElementNode** ppEnd = kNodes.end();
        for (; ppIt != ppEnd; ++ppIt)
        {
            bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_emplace_back(apArray);
            apFn(*ppIt, bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_back(apArray), apCtx->pErrorOut, apCtx->pLog);
            if (*apCtx->pErrorOut != 0)
                return false;
        }
        return true;
    }

    if (!abQuiet)
    {
        bnet_impl_detail_FixedString_format_512_0(apCtx->pLog, "%s: \"%s\" not found in JSON", apCtx->pName, apName);
        *apCtx->pErrorOut = 0x2000000000005ull;
        return false;
    }
    return true;
}
}   // namespace ns_bnet_ConversionUtil_ConvertArrayT_operator_call_int_8

// @f4 0x1426ce1b0
namespace ns_bnet_ConversionUtil_ConvertArrayT_operator_call_Entitlements_Mapping_bool {
extern void* (__cdecl* bnet_impl_Memory_s_allocator)(uint64_t);
extern void (__cdecl* bnet_impl_detail_ToValue_ctor_helper)(void*);

void std_Uninit_move_ElementNode(const void* apFirst, const void* apLast, void* apDest);

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*); }

namespace bnet
{
    class ElementNode;

    namespace _impl
    {
        template <class T> class StdAllocator {};

        template <class T, unsigned N, bool B, class A>
        class FixedVector
        {
        public:
            T* pFirst;
            T* pLast;
            T* pEnd;
            uint64_t uiSize;
            char aStorage[N * sizeof(T)];   // inline storage for the first N items

            FixedVector() : pFirst(0), pLast(0), pEnd(0), uiSize(0) {}
            ~FixedVector()
            {
                if (pFirst)
                    bnet_impl_detail_ToValue_ctor_helper(pFirst);
            }

            bool UsesHeap() const { return pFirst != pLast; }
            T* begin() { return UsesHeap() ? pFirst : (T*)aStorage; }
            T* end() { return UsesHeap() ? pFirst + uiSize : (T*)aStorage + uiSize; }
            uint64_t capacity() const { return UsesHeap() ? (uint64_t)(pEnd - pFirst) : N; }

            void clear()
            {
                if (UsesHeap())
                    pLast = pFirst;
                uiSize = 0;
            }

            void reserve(uint64_t auiCount)
            {
                if (auiCount > capacity())
                {
                    if ((uint64_t)(pEnd - pFirst) < auiCount)
                    {
                        if (auiCount > (uint64_t)-1 / sizeof(T))
                            std::_Xlength_error("vector<T> too long");
                        Reallocate(auiCount);
                    }
                }
            }

            void Reallocate(uint64_t auiCount)
            {
                T* pNew = (T*)bnet_impl_Memory_s_allocator(auiCount * sizeof(T));
                std_Uninit_move_ElementNode(pFirst, pLast, pNew);
                uint64_t uiOld = pLast - pFirst;
                if (pFirst)
                    bnet_impl_detail_ToValue_ctor_helper(pFirst);
                pEnd = pNew + auiCount;
                pLast = pNew + uiOld;
                pFirst = pNew;
            }
            void HeapReserve(uint64_t auiCount)
            {
                if ((uint64_t)(pEnd - pFirst) < auiCount)
                {
                    if (auiCount > (uint64_t)-1 / sizeof(T))
                        std::_Xlength_error("vector<T> too long");
                    Reallocate(auiCount);
                }
            }
            void GrowBy(uint64_t auiCount)
            {
                if ((uint64_t)(pEnd - pLast) < auiCount)
                {
                    if ((uint64_t)-1 / sizeof(T) - (uint64_t)(pLast - pFirst) < auiCount)
                        std::_Xlength_error("vector<T> too long");
                    uint64_t uiWanted = (pLast - pFirst) + auiCount;
                    uint64_t uiCapacity = pEnd - pFirst;
                    uiCapacity = ((uint64_t)-1 / sizeof(T) - uiCapacity / 2 < uiCapacity) ? 0 : uiCapacity + uiCapacity / 2;
                    if (uiCapacity < uiWanted)
                        uiCapacity = uiWanted;
                    Reallocate(uiCapacity);
                }
            }
            void ReserveAndCopy(uint64_t auiCount)
            {
                HeapReserve(auiCount);
                for (uint64_t i = 0; i < uiSize; ++i)
                    HeapPushBack(((T*)aStorage)[i]);
            }
            void HeapPushBack(const T& arValue)
            {
                if (&arValue < pLast && pFirst <= &arValue)
                {
                    uint64_t uiIndex = &arValue - pFirst;
                    if (pLast == pEnd)
                        GrowBy(1);
                    ::new (pLast) T(pFirst[uiIndex]);
                    ++pLast;
                }
                else
                {
                    if (pLast == pEnd)
                        GrowBy(1);
                    ::new (pLast) T(arValue);
                    ++pLast;
                }
            }

            void push_back(const T& arValue)
            {
                if (UsesHeap())
                {
                    HeapPushBack(arValue);
                    uiSize = pLast - pFirst;
                }
                else
                {
                    uint64_t uiNewSize = uiSize + 1;
                    if (uiNewSize > N)
                    {
                        ReserveAndCopy(uiNewSize);
                        HeapPushBack(arValue);
                        uiSize = pLast - pFirst;
                    }
                    else
                    {
                        ::new ((void*)(aStorage + uiNewSize - 1)) T(arValue);
                        ++uiSize;
                    }
                }
            }
        };
    }

    class ElementNode
    {
    public:
        enum ErrorCode { kOk = 0 };
        enum Type { kObject = 1, kArray = 2 };   // guess

        uint32_t eType;
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiChildCount;
        ElementNode* pChildren;
        uint64_t uiUnknown40;   // meaning unknown

        template <class V>
        ErrorCode GetElementNodeArray(const char* apName, V& arResult) const;
    };

    ElementNode::ErrorCode bnet_ElementNode_GetNodeReference(const ElementNode* apNode, const char* apName, const ElementNode** appResult, ElementNode::Type aeType);

    template <class V>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray(const char* apName, V& arResult) const
    {
        arResult.clear();
        const ElementNode* pArray;
        ErrorCode eError = bnet_ElementNode_GetNodeReference(this, apName, &pArray, kArray);
        if (eError == kOk)
        {
            const ElementNode* pChild = pArray->pChildren;
            arResult.reserve(pArray->uiChildCount);
            for (; pChild != pArray->pChildren + pArray->uiChildCount; ++pChild)
                arResult.push_back(pChild);
        }
        return eError;
    }

    typedef _impl::FixedVector<const ElementNode*, 1, true, _impl::StdAllocator<const ElementNode*> > ElementNodeVector;

}

struct ParseContext
{
    const char*         pName;
    bnet::ElementNode*  pNode;
    uint64_t*           pErrorOut;
    void*               pLog;
};

// Growable array of 0x730-byte records, one of them stored inline.
struct RecordArray
{
    uint8_t* pBegin;
    uint8_t* pEnd;
    uint8_t* pCapacityEnd;
};

typedef void (*RecordFn)(const bnet::ElementNode* apNode, uint64_t* apRecord, uint64_t* apErrorOut, void* apLog);

void std_vector_reserve_Entitlements(RecordArray* apArray, uint64_t auiCount);
void bnet_impl_FixedVector_emplace_back_Entitlements(RecordArray* apArray);
void bnet_impl_detail_FixedString_format_512_0(void* apLog, const char* apFormat, const char* apA, const char* apB);
uint64_t LastSlotAddressStride730(const uint64_t* apFirst);

bool bnet_ConversionUtil_ConvertArrayT_operator_call_Entitlements_Mapping_bool(ParseContext* apCtx, const char* apName, RecordFn apFn, RecordArray* apArray, bool abQuiet)
{
    bnet::ElementNodeVector kNodes;
    if (apCtx->pNode->GetElementNodeArray(apName, kNodes) == bnet::ElementNode::kOk)
    {
        uint64_t uiCapacity = (apArray->pBegin != apArray->pEnd) ? (uint64_t)((apArray->pCapacityEnd - apArray->pBegin) / 0x730) : 1;
        if (kNodes.uiSize > uiCapacity)
            std_vector_reserve_Entitlements(apArray, kNodes.uiSize);

        const bnet::ElementNode** ppIt = kNodes.begin();
        const bnet::ElementNode** ppEnd = kNodes.end();
        for (; ppIt != ppEnd; ++ppIt)
        {
            bnet_impl_FixedVector_emplace_back_Entitlements(apArray);
            apFn(*ppIt, (uint64_t*)LastSlotAddressStride730((const uint64_t*)apArray), apCtx->pErrorOut, apCtx->pLog);
            if (*apCtx->pErrorOut != 0)
                return false;
        }
        return true;
    }

    if (!abQuiet)
    {
        bnet_impl_detail_FixedString_format_512_0(apCtx->pLog, "%s: \"%s\" not found in JSON", apCtx->pName, apName);
        *apCtx->pErrorOut = 0x2000000000005ull;
        return false;
    }
    return true;
}
}   // namespace ns_bnet_ConversionUtil_ConvertArrayT_operator_call_Entitlements_Mapping_bool

// @f4 0x1426d0740
namespace ns_bnet_ConversionUtil_ConvertArrayT_operator_call_VCCS_AssociatedMedia {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);   // bnet free hook

namespace bnet {

class ElementNode;

namespace _impl {

template <class T>
class StdAllocator
{
public:
    void deallocate(T* apData) { bnet_impl_detail_ToValue_ctor_helper(apData); }
};

// A vector with N inline elements (raw storage); the heap vector (begin, end, capacity end) is used once it grows.
template <class T, int N, int GROW, class A>
class FixedVector
{
public:
    FixedVector() : m_pBegin(0), m_pEnd(0), m_pCapacityEnd(0), m_uiCount(0) {}
    ~FixedVector()
    {
        if (m_pBegin)
            A().deallocate(m_pBegin);
    }

    size_t size() const { return m_uiCount; }
    size_t capacity() const { return m_pBegin != m_pEnd ? (size_t)(m_pCapacityEnd - m_pBegin) : N; }
    T* begin() { return m_pBegin != m_pEnd ? m_pBegin : (T*)m_aStorage; }
    T* end() { return m_pBegin != m_pEnd ? m_pBegin + m_uiCount : (T*)m_aStorage + m_uiCount; }

    T* m_pBegin;
    T* m_pEnd;
    T* m_pCapacityEnd;
    size_t m_uiCount;
    unsigned char m_aStorage[sizeof(T) * N];
};

}  // namespace _impl

class ElementNode
{
public:
    enum ErrorCode
    {
        kErrorNone = 0
    };

    // A header template in the game, so its unit sees that it keeps no pointer to arOut; noalias states that
    // here (the game never reloads the node array after later calls).
    template <class V>
    __declspec(noalias) ErrorCode GetElementNodeArray(const char* apName, V& arOut) const;
};

}  // namespace bnet

typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 1, 1, bnet::_impl::StdAllocator<const bnet::ElementNode*> > NodeArray;

// One element of the target array (0x4F8 bytes).
struct Element
{
    uint8_t aData[0x4F8];
};

typedef bnet::_impl::FixedVector<Element, 1, 1, bnet::_impl::StdAllocator<Element> > ElementArray;

void std_vector_reserve_AssociatedMedia(ElementArray* apArray, size_t auiCount);       // heap vector reserve
void bnet_impl_FixedVector_emplace_back_AssociatedMedia(ElementArray* apArray);                        // emplace_back
Element* bnet_impl_FixedVector_back_AssociatedMedia(ElementArray* apArray);          // back
void bnet_impl_detail_FixedString_format_512_0(void* apLogger, const char* apFormat, ...);

// Parse state handed to every element reader.
struct JsonContext
{
    const char* pTypeName;               // 00
    const bnet::ElementNode* pNode;      // 08
    uint64_t* pError;                    // 10
    void* pLogger;                       // 18
};

typedef void (*ElementReader)(const bnet::ElementNode* apNode, Element* apOut, uint64_t* apError, void* apLogger);

bool bnet_ConversionUtil_ConvertArrayT_operator_call_VCCS_AssociatedMedia(JsonContext* apContext, const char* apName, ElementReader apReader, ElementArray* apOut, bool abOptional)
{
    NodeArray nodes;
    if (apContext->pNode->GetElementNodeArray(apName, nodes) == bnet::ElementNode::kErrorNone)
    {
        size_t uiCount = nodes.size();
        if (uiCount > apOut->capacity())
            std_vector_reserve_AssociatedMedia(apOut, uiCount);

        for (const bnet::ElementNode** it = nodes.begin(), **itEnd = nodes.end(); it != itEnd; ++it)
        {
            bnet_impl_FixedVector_emplace_back_AssociatedMedia(apOut);
            apReader(*it, bnet_impl_FixedVector_back_AssociatedMedia(apOut), apContext->pError, apContext->pLogger);
            if (*apContext->pError != 0)
                return false;
        }
    }
    else if (!abOptional)
    {
        bnet_impl_detail_FixedString_format_512_0(apContext->pLogger, "%s: \"%s\" not found in JSON", apContext->pTypeName, apName);
        *apContext->pError = 0x2000000000005ULL;
        return false;
    }
    return true;
}
}   // namespace ns_bnet_ConversionUtil_ConvertArrayT_operator_call_VCCS_AssociatedMedia

// @f4 0x1426d08d0
namespace ns_bnet_ConversionUtil_ConvertArrayT_operator_call_VCCS_Fulfillment_Item {
extern void* (__cdecl* bnet_impl_Memory_s_allocator)(uint64_t);
extern void (__cdecl* bnet_impl_detail_ToValue_ctor_helper)(void*);

void std_Uninit_move_ElementNode(const void* apFirst, const void* apLast, void* apDest);

namespace bnet
{
    class ElementNode;

    namespace _impl
    {
        template <class T> class StdAllocator {};

        template <class T, unsigned N, bool B, class A>
        class FixedVector
        {
        public:
            T* pFirst;
            T* pLast;
            T* pEnd;
            uint64_t uiSize;
            char aStorage[N * sizeof(T)];   // inline storage for the first N items

            FixedVector() : pFirst(0), pLast(0), pEnd(0), uiSize(0) {}
            ~FixedVector()
            {
                if (pFirst)
                    bnet_impl_detail_ToValue_ctor_helper(pFirst);
            }

            bool UsesHeap() const { return pFirst != pLast; }
            T* begin() { return UsesHeap() ? pFirst : (T*)aStorage; }
            T* end() { return UsesHeap() ? pFirst + uiSize : (T*)aStorage + uiSize; }
            uint64_t capacity() const { return UsesHeap() ? (uint64_t)(pEnd - pFirst) : N; }

            void clear()
            {
                if (UsesHeap())
                    pLast = pFirst;
                uiSize = 0;
            }

            void reserve(uint64_t auiCount)
            {
                if (auiCount > capacity())
                {
                    if ((uint64_t)(pEnd - pFirst) < auiCount)
                    {
                        if (auiCount > (uint64_t)-1 / sizeof(T))
                            std::_Xlength_error("vector<T> too long");
                        Reallocate(auiCount);
                    }
                }
            }

            void Reallocate(uint64_t auiCount)
            {
                T* pNew = (T*)bnet_impl_Memory_s_allocator(auiCount * sizeof(T));
                std_Uninit_move_ElementNode(pFirst, pLast, pNew);
                uint64_t uiOld = pLast - pFirst;
                if (pFirst)
                    bnet_impl_detail_ToValue_ctor_helper(pFirst);
                pEnd = pNew + auiCount;
                pLast = pNew + uiOld;
                pFirst = pNew;
            }
            void HeapReserve(uint64_t auiCount)
            {
                if ((uint64_t)(pEnd - pFirst) < auiCount)
                {
                    if (auiCount > (uint64_t)-1 / sizeof(T))
                        std::_Xlength_error("vector<T> too long");
                    Reallocate(auiCount);
                }
            }
            void GrowBy(uint64_t auiCount)
            {
                if ((uint64_t)(pEnd - pLast) < auiCount)
                {
                    if ((uint64_t)-1 / sizeof(T) - (uint64_t)(pLast - pFirst) < auiCount)
                        std::_Xlength_error("vector<T> too long");
                    uint64_t uiWanted = (pLast - pFirst) + auiCount;
                    uint64_t uiCapacity = pEnd - pFirst;
                    uiCapacity = ((uint64_t)-1 / sizeof(T) - uiCapacity / 2 < uiCapacity) ? 0 : uiCapacity + uiCapacity / 2;
                    if (uiCapacity < uiWanted)
                        uiCapacity = uiWanted;
                    Reallocate(uiCapacity);
                }
            }
            void ReserveAndCopy(uint64_t auiCount)
            {
                HeapReserve(auiCount);
                for (uint64_t i = 0; i < uiSize; ++i)
                    HeapPushBack(((T*)aStorage)[i]);
            }
            void HeapPushBack(const T& arValue)
            {
                if (&arValue < pLast && pFirst <= &arValue)
                {
                    uint64_t uiIndex = &arValue - pFirst;
                    if (pLast == pEnd)
                        GrowBy(1);
                    ::new (pLast) T(pFirst[uiIndex]);
                    ++pLast;
                }
                else
                {
                    if (pLast == pEnd)
                        GrowBy(1);
                    ::new (pLast) T(arValue);
                    ++pLast;
                }
            }

            void push_back(const T& arValue)
            {
                if (UsesHeap())
                {
                    HeapPushBack(arValue);
                    uiSize = pLast - pFirst;
                }
                else
                {
                    uint64_t uiNewSize = uiSize + 1;
                    if (uiNewSize > N)
                    {
                        ReserveAndCopy(uiNewSize);
                        HeapPushBack(arValue);
                        uiSize = pLast - pFirst;
                    }
                    else
                    {
                        ::new ((void*)(aStorage + uiNewSize - 1)) T(arValue);
                        ++uiSize;
                    }
                }
            }
        };
    }

    class ElementNode
    {
    public:
        enum ErrorCode { kOk = 0 };
        enum Type { kArray = 2 };   // guess: the type bnet_ElementNode_GetNodeReference must find

        uint32_t eType;
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiChildCount;
        ElementNode* pChildren;
        uint64_t uiUnknown40;   // meaning unknown

        template <class V>
        ErrorCode GetElementNodeArray(const char* apName, V& arResult) const;
    };

    ElementNode::ErrorCode bnet_ElementNode_GetNodeReference(const ElementNode* apNode, const char* apName, const ElementNode** appResult, ElementNode::Type aeType);

    template <class V>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray(const char* apName, V& arResult) const
    {
        arResult.clear();
        const ElementNode* pArray;
        ErrorCode eError = bnet_ElementNode_GetNodeReference(this, apName, &pArray, kArray);
        if (eError == kOk)
        {
            const ElementNode* pChild = pArray->pChildren;
            arResult.reserve(pArray->uiChildCount);
            for (; pChild != pArray->pChildren + pArray->uiChildCount; ++pChild)
                arResult.push_back(pChild);
        }
        return eError;
    }

    typedef _impl::FixedVector<const ElementNode*, 1, true, _impl::StdAllocator<const ElementNode*> > ElementNodeVector;

}

struct ParseContext
{
    const char*         pName;
    bnet::ElementNode*  pNode;
    uint64_t*           pErrorOut;
    void*               pLog;
};

// Growable array of 0x298-byte records, the first one stored inline.
struct RecordArray
{
    uint8_t* pBegin;
    uint8_t* pEnd;
    uint8_t* pCapacityEnd;
    uint64_t uiCount;
};

typedef void (*RecordFn)(const bnet::ElementNode* apNode, uint64_t* apRecord, uint64_t* apErrorOut, void* apLog);

void std_vector_reserve_Fulfillment(RecordArray* apArray, uint64_t auiCount);
void bnet_impl_FixedVector_emplace_back_Fulfillment(RecordArray* apArray);
void bnet_impl_detail_FixedString_format_512_0(void* apLog, const char* apFormat, const char* apA, const char* apB);
uint64_t LastSlotAddressStride298(const uint64_t* apFirst);

bool bnet_ConversionUtil_ConvertArrayT_operator_call_VCCS_Fulfillment_Item(ParseContext* apCtx, const char* apName, RecordFn apFn, RecordArray* apArray, bool abQuiet)
{
    bnet::ElementNodeVector kNodes;
    if (apCtx->pNode->GetElementNodeArray(apName, kNodes) == bnet::ElementNode::kOk)
    {
        uint64_t uiCapacity = (apArray->pBegin != apArray->pEnd) ? (uint64_t)((apArray->pCapacityEnd - apArray->pBegin) / 0x298) : 1;
        if (kNodes.uiSize > uiCapacity)
            std_vector_reserve_Fulfillment(apArray, kNodes.uiSize);

        const bnet::ElementNode** ppIt = kNodes.begin();
        const bnet::ElementNode** ppEnd = kNodes.end();
        for (; ppIt != ppEnd; ++ppIt)
        {
            bnet_impl_FixedVector_emplace_back_Fulfillment(apArray);
            apFn(*ppIt, (uint64_t*)LastSlotAddressStride298((const uint64_t*)apArray), apCtx->pErrorOut, apCtx->pLog);
            if (*apCtx->pErrorOut != 0)
                return false;
        }
        return true;
    }

    if (!abQuiet)
    {
        bnet_impl_detail_FixedString_format_512_0(apCtx->pLog, "%s: \"%s\" not found in JSON", apCtx->pName, apName);
        *apCtx->pErrorOut = 0x2000000000005ull;
        return false;
    }
    return true;
}
}   // namespace ns_bnet_ConversionUtil_ConvertArrayT_operator_call_VCCS_Fulfillment_Item

// @f4 0x1426d0a60
namespace ns_bnet_ConversionUtil_ConvertArrayT_operator_call_VCCS_Price_8_bool {
extern void* (__cdecl* bnet_impl_Memory_s_allocator)(uint64_t);
extern void (__cdecl* bnet_impl_detail_ToValue_ctor_helper)(void*);

void std_Uninit_move_ElementNode(const void* apFirst, const void* apLast, void* apDest);

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*); }

namespace bnet
{
    class ElementNode;

    namespace _impl
    {
        template <class T> class StdAllocator {};

        template <class T, unsigned N, bool B, class A>
        class FixedVector
        {
        public:
            T* pFirst;
            T* pLast;
            T* pEnd;
            uint64_t uiSize;
            char aStorage[N * sizeof(T)];   // inline storage for the first N items

            FixedVector() : pFirst(0), pLast(0), pEnd(0), uiSize(0) {}
            ~FixedVector()
            {
                if (pFirst)
                    bnet_impl_detail_ToValue_ctor_helper(pFirst);
            }

            bool UsesHeap() const { return pFirst != pLast; }
            T* begin() { return UsesHeap() ? pFirst : (T*)aStorage; }
            T* end() { return UsesHeap() ? pFirst + uiSize : (T*)aStorage + uiSize; }
            uint64_t capacity() const { return UsesHeap() ? (uint64_t)(pEnd - pFirst) : N; }

            void clear()
            {
                if (UsesHeap())
                    pLast = pFirst;
                uiSize = 0;
            }

            void reserve(uint64_t auiCount)
            {
                if (auiCount > capacity())
                {
                    if ((uint64_t)(pEnd - pFirst) < auiCount)
                    {
                        if (auiCount > (uint64_t)-1 / sizeof(T))
                            std::_Xlength_error("vector<T> too long");
                        Reallocate(auiCount);
                    }
                }
            }

            void Reallocate(uint64_t auiCount)
            {
                T* pNew = (T*)bnet_impl_Memory_s_allocator(auiCount * sizeof(T));
                std_Uninit_move_ElementNode(pFirst, pLast, pNew);
                uint64_t uiOld = pLast - pFirst;
                if (pFirst)
                    bnet_impl_detail_ToValue_ctor_helper(pFirst);
                pEnd = pNew + auiCount;
                pLast = pNew + uiOld;
                pFirst = pNew;
            }
            void HeapReserve(uint64_t auiCount)
            {
                if ((uint64_t)(pEnd - pFirst) < auiCount)
                {
                    if (auiCount > (uint64_t)-1 / sizeof(T))
                        std::_Xlength_error("vector<T> too long");
                    Reallocate(auiCount);
                }
            }
            void GrowBy(uint64_t auiCount)
            {
                if ((uint64_t)(pEnd - pLast) < auiCount)
                {
                    if ((uint64_t)-1 / sizeof(T) - (uint64_t)(pLast - pFirst) < auiCount)
                        std::_Xlength_error("vector<T> too long");
                    uint64_t uiWanted = (pLast - pFirst) + auiCount;
                    uint64_t uiCapacity = pEnd - pFirst;
                    uiCapacity = ((uint64_t)-1 / sizeof(T) - uiCapacity / 2 < uiCapacity) ? 0 : uiCapacity + uiCapacity / 2;
                    if (uiCapacity < uiWanted)
                        uiCapacity = uiWanted;
                    Reallocate(uiCapacity);
                }
            }
            void ReserveAndCopy(uint64_t auiCount)
            {
                HeapReserve(auiCount);
                for (uint64_t i = 0; i < uiSize; ++i)
                    HeapPushBack(((T*)aStorage)[i]);
            }
            void HeapPushBack(const T& arValue)
            {
                if (&arValue < pLast && pFirst <= &arValue)
                {
                    uint64_t uiIndex = &arValue - pFirst;
                    if (pLast == pEnd)
                        GrowBy(1);
                    ::new (pLast) T(pFirst[uiIndex]);
                    ++pLast;
                }
                else
                {
                    if (pLast == pEnd)
                        GrowBy(1);
                    ::new (pLast) T(arValue);
                    ++pLast;
                }
            }

            void push_back(const T& arValue)
            {
                if (UsesHeap())
                {
                    HeapPushBack(arValue);
                    uiSize = pLast - pFirst;
                }
                else
                {
                    uint64_t uiNewSize = uiSize + 1;
                    if (uiNewSize > N)
                    {
                        ReserveAndCopy(uiNewSize);
                        HeapPushBack(arValue);
                        uiSize = pLast - pFirst;
                    }
                    else
                    {
                        ::new ((void*)(aStorage + uiNewSize - 1)) T(arValue);
                        ++uiSize;
                    }
                }
            }
        };
    }

    class ElementNode
    {
    public:
        enum ErrorCode { kOk = 0 };
        enum Type { kObject = 1, kArray = 2 };   // guess

        uint32_t eType;
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiChildCount;
        ElementNode* pChildren;
        uint64_t uiUnknown40;   // meaning unknown

        template <class V>
        ErrorCode GetElementNodeArray(const char* apName, V& arResult) const;
    };

    ElementNode::ErrorCode bnet_ElementNode_GetNodeReference(const ElementNode* apNode, const char* apName, const ElementNode** appResult, ElementNode::Type aeType);

    template <class V>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray(const char* apName, V& arResult) const
    {
        arResult.clear();
        const ElementNode* pArray;
        ErrorCode eError = bnet_ElementNode_GetNodeReference(this, apName, &pArray, kArray);
        if (eError == kOk)
        {
            const ElementNode* pChild = pArray->pChildren;
            arResult.reserve(pArray->uiChildCount);
            for (; pChild != pArray->pChildren + pArray->uiChildCount; ++pChild)
                arResult.push_back(pChild);
        }
        return eError;
    }

    typedef _impl::FixedVector<const ElementNode*, 8, true, _impl::StdAllocator<const ElementNode*> > ElementNodeVector;

}

struct ParseContext
{
    const char*         pName;
    bnet::ElementNode*  pNode;
    uint64_t*           pErrorOut;
    void*               pLog;
};

// Growable array of 0x710-byte records, eight of them stored inline.
struct RecordArray
{
    uint8_t* pBegin;
    uint8_t* pEnd;
    uint8_t* pCapacityEnd;
    uint64_t uiCount;
};

typedef void (*RecordFn)(const bnet::ElementNode* apNode, uint64_t* apRecord, uint64_t* apErrorOut, void* apLog);

void std_vector_reserve_Price(RecordArray* apArray, uint64_t auiCount);
void bnet_impl_FixedVector_emplace_back_Price(RecordArray* apArray);
void bnet_impl_detail_FixedString_format_512_0(void* apLog, const char* apFormat, const char* apA, const char* apB);
uint64_t LastSlotAddressStride710(const uint64_t* apFirst);

bool bnet_ConversionUtil_ConvertArrayT_operator_call_VCCS_Price_8_bool(ParseContext* apCtx, const char* apName, RecordFn apFn, RecordArray* apArray, bool abQuiet)
{
    bnet::ElementNodeVector kNodes;
    if (apCtx->pNode->GetElementNodeArray(apName, kNodes) == bnet::ElementNode::kOk)
    {
        uint64_t uiCapacity = (apArray->pBegin != apArray->pEnd) ? (uint64_t)((apArray->pCapacityEnd - apArray->pBegin) / 0x710) : 8;
        if (kNodes.uiSize > uiCapacity)
            std_vector_reserve_Price(apArray, kNodes.uiSize);

        const bnet::ElementNode** ppIt = kNodes.begin();
        const bnet::ElementNode** ppEnd = kNodes.end();
        for (; ppIt != ppEnd; ++ppIt)
        {
            bnet_impl_FixedVector_emplace_back_Price(apArray);
            apFn(*ppIt, (uint64_t*)LastSlotAddressStride710((const uint64_t*)apArray), apCtx->pErrorOut, apCtx->pLog);
            if (*apCtx->pErrorOut != 0)
                return false;
        }
        return true;
    }

    if (!abQuiet)
    {
        bnet_impl_detail_FixedString_format_512_0(apCtx->pLog, "%s: \"%s\" not found in JSON", apCtx->pName, apName);
        *apCtx->pErrorOut = 0x2000000000005ull;
        return false;
    }
    return true;
}
}   // namespace ns_bnet_ConversionUtil_ConvertArrayT_operator_call_VCCS_Price_8_bool
