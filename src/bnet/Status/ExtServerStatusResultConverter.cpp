// Functions of bnet/Status/ExtServerStatusResultConverter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <new>

// @f4 0x142696120
namespace ns_bnet_Status_ExtServerStatusResultConverter_ConvertStatusEntry {
// Bethesda.net service status: fills one platform entry of an ExtServerStatusResult from a "platform.response"
// member (platform name -> status text). The name and the raw text are copied, and the text is also parsed into
// a status value (unknown when it is neither "Up" nor "Down").

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);   // the Bethesda.net free function

namespace bnet
{
    // src: reasoned (Bethesda.net error codes are 64-bit)
    enum BNetError : __int64
    {
        kBNetError_None = 0
    };

namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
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
        template <class U>
        StdAllocator(const StdAllocator<U>&) {}

        T* allocate(size_t count);
        void deallocate(T* p, size_t) { bnet_impl_detail_ToValue_ctor_helper(p); }
    };

namespace _detail
{
    // src: shared symbol map (bnet::_impl::_detail::FixedString<CharT, N, ?, ?, Alloc>, reduced)
    template <class CharT, int N, int A, int B, class Alloc>
    class FixedString
    {
    public:
        const CharT* c_str() const { return m_dynamicBuffer.capacity() != 0 ? &m_dynamicBuffer[0] : m_buffer; }

        void Assign(const CharT* str, unsigned __int64 count)
        {
            m_length = 0;
            m_buffer[0] = 0;
            m_dynamicBuffer.clear();
            Append(str, count);
        }

    private:
        void Append(const CharT* str, unsigned __int64 count);

    public:
        std::vector<CharT, Alloc> m_dynamicBuffer;   // 00 used once the text no longer fits the inline buffer
        unsigned __int64 m_length;                  // 18
        CharT m_buffer[N];                          // 20
    };
}
}

    // src: reasoned (a {pointer, length} view into the parsed response)
    struct StringRef
    {
        _impl::_detail::FixedString<char, 128, 1, 1, _impl::StdAllocator<char> > bnet_BasicSubString_char_str() const;   // copy out

        const char* m_data;      // 00
        unsigned __int64 m_size; // 08
    };

    // src: reasoned (one member of a parsed JSON object)
    struct JsonMember
    {
        int m_type;          // 00
        StringRef m_key;     // 08
        StringRef m_value;   // 18
    };

    // src: reasoned (value-or-nothing result of a parse)
    template <class T>
    struct Optional
    {
        ~Optional() { m_hasValue = false; }

        const T& Value() const { return *reinterpret_cast<const T*>(m_storage); }
        T ValueOr(T fallback) const { return m_hasValue ? Value() : fallback; }

        unsigned char m_storage[sizeof(T)];   // 00 the value, constructed in place when present
        bool m_hasValue;                      // 04
    };

namespace Status
{
    // src: shared symbol map (bnet::Status::ExtServerStatusResult::StatusEntry)
    class ExtServerStatusResult
    {
    public:
        enum ServerStatus
        {
            kUp,
            kDown,
            kUnknown
        };

        class StatusEntry
        {
        public:
            _impl::_detail::FixedString<char, 50, 1, 1, _impl::StdAllocator<char> > m_platform;   // 00
            ServerStatus m_status;                                                              // 58
            _impl::_detail::FixedString<char, 64, 1, 1, _impl::StdAllocator<char> > m_message;    // 60
        };
    };
}
}

bnet::Optional<bnet::Status::ExtServerStatusResult::ServerStatus> bnet_Status_StatusEntryValueStringToEnum(const char* text);   // "Up"/"Down" -> status

void bnet_Status_ExtServerStatusResultConverter_ConvertStatusEntry(const bnet::JsonMember& member, bnet::Status::ExtServerStatusResult::StatusEntry& entry,
                   bnet::BNetError& error, void* errorMessage)
{
    error = bnet::kBNetError_None;
    entry.m_platform.Assign(member.m_key.m_data, member.m_key.m_size);
    entry.m_status = bnet_Status_StatusEntryValueStringToEnum(member.m_value.bnet_BasicSubString_char_str().c_str())
                         .ValueOr(bnet::Status::ExtServerStatusResult::kUnknown);
    const bnet::StringRef& value = member.m_value;
    auto& message = entry.m_message;
    message.Assign(value.m_data, value.m_size);
}
}   // namespace ns_bnet_Status_ExtServerStatusResultConverter_ConvertStatusEntry

// @f4 0x142696210
namespace ns_bnet_Status_ExtServerStatusResultConverter_ConvertStatuses {
// The allocator hooks of bnet: function pointers in the global allocator objects.
extern void* (*bnet_impl_Memory_s_allocator)(size_t uiSize);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* pBlock);

// "platform.response" contains non-string value
extern const char str_platform_response_contains_non_string_va[];

namespace bnet
{
    // src: PDB 1.10.155
    enum BNetError : __int64;

    namespace _impl
    {
        // src: PDB 1.10.155
        template <class T>
        struct StdAllocator
        {
        };

        // The dynamic tail of a FixedString: the std::vector the text spills into.
        // src: PDB 1.10.155
        struct StringBuffer
        {
            char* _Myfirst;
            char* _Mylast;
            char* _Myend;

            StringBuffer() : _Myfirst(0), _Mylast(0), _Myend(0)
            {
            }

            ~StringBuffer()
            {
                if (_Myfirst)
                    bnet_impl_detail_ToValue_ctor_helper(_Myfirst);
            }
        };

        // bnet::_impl::_detail::FixedString<char,50,1,1,StdAllocator<char> >
        // src: PDB 1.10.155
        struct FixedString50
        {
            StringBuffer m_dynamicBuffer;
            unsigned __int64 m_length;
            char m_buffer[50];

            FixedString50() : m_length(0)
            {
                m_buffer[0] = 0;
                m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;
            }

            void Append(const char* pszText, unsigned __int64 uiLength);
        };

        // bnet::_impl::_detail::FixedString<char,64,1,1,StdAllocator<char> >
        // src: PDB 1.10.155
        struct FixedString64
        {
            StringBuffer m_dynamicBuffer;
            unsigned __int64 m_length;
            char m_buffer[64];

            FixedString64() : m_length(0)
            {
                m_buffer[0] = 0;
                m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;
            }

            void Append(const char* pszText, unsigned __int64 uiLength);
        };

        // bnet::_impl::_detail::FixedString<char,512,0,0,StdAllocator<char> >: the fixed-only string the
        // converter writes its message into.
        // src: PDB 1.10.155
        struct FixedString512
        {
            struct FakeVector
            {
            };

            FakeVector m_dynamicBuffer;
            unsigned __int64 m_length;
            char m_buffer[512];

            void Append(const char* pszText, unsigned __int64 uiLength);
        };
    }

    // src: PDB 1.10.155
    struct ElementNode
    {
        int m_type;                       // +0x00
        int m_unknown04;                  // +0x04
        const char* m_name;               // +0x08
        unsigned __int64 m_nameLength;    // +0x10
        const char* m_value;              // +0x18
        unsigned __int64 m_valueLength;   // +0x20
        unsigned __int64 m_unknown28;     // +0x28
        unsigned __int64 m_childCount;    // +0x30
        ElementNode* m_children;          // +0x38
        unsigned __int64 m_unknown40;     // +0x40
    };

    // Owning pointer with a function-pointer deleter.
    template <class T>
    struct UniquePtr
    {
        T* m_ptr;
        void (*m_deleter)(T*);

        UniquePtr() : m_ptr(0), m_deleter(0)
        {
        }

        UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter)
        {
            arOther.m_ptr = 0;
            arOther.m_deleter = 0;
        }

        ~UniquePtr()
        {
            if (m_deleter)
                m_deleter(m_ptr);
            m_ptr = 0;
        }
    };

    namespace Status
    {
        // src: PDB 1.10.155
        struct ExtServerStatusResult
        {
            // src: PDB 1.10.155
            struct StatusEntry
            {
                ~StatusEntry() throw() {}
                _impl::FixedString50 m_name;
                int m_value;
                _impl::FixedString64 m_valueRepresentation;
            };

            // src: PDB 1.10.155
            template <int Capacity>
            struct FixedVector
            {
                StatusEntry* _Myfirst;
                StatusEntry* _Mylast;
                StatusEntry* _Myend;
                unsigned __int64 m_size;
                unsigned __int8 m_buffer[Capacity * sizeof(StatusEntry)];

                FixedVector() : _Myfirst(0), _Mylast(0), _Myend(0), m_size(0)
                {
                }

                bool empty() const { return _Myfirst == _Mylast; }
                unsigned __int64 capacity() const { return !empty() ? (unsigned __int64)(_Myend - _Myfirst) : Capacity; }
                StatusEntry* data() { return !empty() ? _Myfirst : m_buffer; }
                StatusEntry& back() { return !empty() ? _Myfirst[m_size - 1] : ((StatusEntry*)m_buffer)[m_size - 1]; }

                void reserve(unsigned __int64 uiCount)
                {
                    if (uiCount > capacity())
                        std_vector_reserve_Status(this, uiCount);
                }
            };

            FixedVector<4> m_statuses;
        };

        // src: PDB 1.10.155
        struct ExtServerStatusResultConverter
        {
            static UniquePtr<ExtServerStatusResult> ConvertStatuses(const ElementNode* pNode,
                BNetError& arError, _impl::FixedString512& arMessage);
        };
    }

    namespace _impl
    {
        // bnet's own allocator: allocate, then build in place.
        template <class T>
        struct Memory
        {
            static T* New()
            {
                T* pObject = (T*)bnet_impl_Memory_s_allocator(sizeof(T));
                return pObject ? new (pObject) T : 0;
            }
        };

        // The factory that wraps a raw object into a UniquePtr with its deleter.
        template <class T>
        struct UniquePtrFactory
        {
            static UniquePtr<T> Create(T* pObject);
        };
    }
}

// Out-of-line members of bnet's containers, at their own addresses.
void bnet_impl_FixedVector_push_back_Status(bnet::Status::ExtServerStatusResult::FixedVector<4>* pVector,
                             const bnet::Status::ExtServerStatusResult::StatusEntry* pEntry);
extern "C" void std_vector_reserve_Status(bnet::Status::ExtServerStatusResult::FixedVector<4>* pVector,
                             unsigned __int64 uiCount);
extern "C" void bnet_Status_ExtServerStatusResultConverter_ConvertStatusEntry(const bnet::ElementNode* pNode,
                             bnet::Status::ExtServerStatusResult::StatusEntry* pEntry,
                             bnet::BNetError* pError, bnet::_impl::FixedString512* pMessage);
bnet::UniquePtr<bnet::Status::ExtServerStatusResult> bnet_impl_UniquePtrFactory_Create_bnet_Status_ExtServerStatusResult(bnet::Status::ExtServerStatusResult* pObject) throw();
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(bnet::_impl::FixedString512* pString, const char* pszText,
                             unsigned __int64 uiLength);
extern "C" unsigned __int64 bnet_impl_StringUtil_CodePointLength_char(const char* pszText);

// src: PDB 1.10.155 bnet::Status::ExtServerStatusResultConverter::ConvertStatuses
bnet::UniquePtr<bnet::Status::ExtServerStatusResult>
bnet::Status::ExtServerStatusResultConverter::ConvertStatuses(const ElementNode* pNode,
    BNetError& arError, _impl::FixedString512& arMessage)
{
    ExtServerStatusResult* pResult = _impl::Memory<ExtServerStatusResult>::New();
    arError = (BNetError)0;

    pResult->m_statuses.reserve(pNode->m_childCount);

    const ElementNode* pChild = pNode->m_children;
    const ElementNode* pEnd = pChild + pNode->m_childCount;

    while (pChild != pEnd)
    {
        if (pChild->m_type != 3)
        {
            arMessage.m_length = 0;
            arMessage.m_buffer[0] = 0;
            bnet_impl_detail_FixedString_Append_char_512_0_uint64(&arMessage, str_platform_response_contains_non_string_va, bnet_impl_StringUtil_CodePointLength_char(str_platform_response_contains_non_string_va));
            arError = (BNetError)0x2000000000006LL;
            return UniquePtr<ExtServerStatusResult>();
        }

        {
            ExtServerStatusResult::StatusEntry kEntry;
            bnet_impl_FixedVector_push_back_Status(&pResult->m_statuses, &kEntry);
        }

        bnet_Status_ExtServerStatusResultConverter_ConvertStatusEntry(pChild, &pResult->m_statuses.back(), &arError, &arMessage);

        if (arError != (BNetError)0)
            return UniquePtr<ExtServerStatusResult>();

        ++pChild;
    }

    {
        UniquePtr<ExtServerStatusResult> result(bnet_impl_UniquePtrFactory_Create_bnet_Status_ExtServerStatusResult(pResult));
        return result;
    }
}
}   // namespace ns_bnet_Status_ExtServerStatusResultConverter_ConvertStatuses
