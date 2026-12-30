#include "f4_common.h"
#include <ctype.h>
#include <new>
#include <vector>

// The free function through which the allocator releases a dynamic buffer.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet
{
// src: PDB 1.10.155 (enum Platform)
enum Platform
{
    PlatformUnknown = 8
};

namespace _impl
{
// src: PDB 1.10.155 (class template StdAllocator)
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef unsigned __int64 size_type;
    typedef __int64 difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    pointer address(reference value) const { return &value; }
    const_pointer address(const_reference value) const { return &value; }

    pointer allocate(size_type count, const void* hint = 0);
    void deallocate(pointer block, size_type count)
    {
        if (block)
            bnet_impl_detail_ToValue_ctor_helper(block);
    }

    void construct(pointer block, const_reference value)
    {
        if (block)
            new (block) value_type(value);
    }
    void destroy(pointer block) { block->~value_type(); }

    size_type max_size() const { return size_type(-1) / sizeof(value_type); }
};

// src: PDB 1.10.155 (class template FixedString over its dynamic buffer member)
template <int Capacity, bool B1, bool B2, class TAllocator>
class FixedString
{
public:
    bool IsUsingDynamicBuffer() const { return m_dynamicBuffer.capacity() != 0; }

    const char* c_str() const
    {
        const char* result = m_dynamicBuffer.data();
        if (!IsUsingDynamicBuffer())
            result = m_buffer;
        return result;
    }

    std::vector<char, TAllocator> m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[Capacity];
};

} // namespace _impl

// src: PDB 1.10.155 (class template BasicSubString)
class BasicSubString
{
public:
    BasicSubString(const char* data, unsigned __int64 length) : m_data(data), m_length(length) {}

    const char* FindDelimiter(const char* text) const
    {
        const char* end = m_data + m_length;
        while (text != end)
        {
            char c = *text;
            if (isspace(c) || c == ',')
                break;
            ++text;
        }
        return text;
    }

    // BasicSubString::str (src: PDB 1.10.155): the shared map has no name at this address.
    _impl::FixedString<128, 0, 0, _impl::StdAllocator<char>> str() const;

    const char* m_data;
    unsigned __int64 m_length;
};

// PlatformStringToEnum (src: PDB 1.10.155): the shared map has no name at this address.
Platform PlatformStringToEnum(const char* text);

} // namespace bnet

// FixedVector::CopyStaticToDynamic (src: PDB 1.10.155): the shared map names this holder at this address.
class Holder : public std::vector<bnet::Platform, bnet::_impl::StdAllocator<bnet::Platform>>
{
public:
    void ReserveAndCopy(unsigned __int64 newSize);
};

namespace bnet
{
namespace _impl
{
// src: PDB 1.10.155 (class FixedVector; smallest stand-in for the platform instantiation)
class FixedVector : public ::Holder
{
public:
    enum
    {
        Capacity = 8
    };

    bool IsUsingStaticBuffer() const { return empty(); }

    void push_back(const Platform& value)
    {
        if (!IsUsingStaticBuffer())
        {
            std::vector<Platform, StdAllocator<Platform>>::push_back(value);
            m_size = size();
        }
        else
        {
            unsigned __int64 newSize = m_size + 1;
            if (newSize > Capacity)
            {
                ReserveAndCopy(newSize);
                std::vector<Platform, StdAllocator<Platform>>::push_back(value);
                m_size = size();
            }
            else
            {
                get_allocator().construct(&m_staticBuffer[newSize - 1], value);
                ++m_size;
            }
        }
    }

    unsigned __int64 m_size;
    Platform m_staticBuffer[Capacity];
};

} // namespace _impl
} // namespace bnet

// src: PC_PDB_2019 0x1426c9b60
// ParsePlatformsOld<8> in the anonymous namespace of Entitlements (src: PDB 1.10.155): the shared map has no name at this address.
void bnet_Entitlements_ParsePlatformsOld_8(bnet::BasicSubString platforms, bnet::_impl::FixedVector& results)
{
    using namespace bnet;

    while (platforms.m_length > 0)
    {
        char c = *platforms.m_data;
        if (!isspace(c) && c != '[' && c != ']')
            break;
        ++platforms.m_data;
        --platforms.m_length;
    }

    __int64 i = platforms.m_length - 1; // Q14: index of the last character while the trailing brackets are trimmed, kept for the bytes (the PDB lists no such local)
    while (i >= 0)
    {
        char c = platforms.m_data[i];
        if (!isspace(c) && c != '[' && c != ']')
            break;
        --i;
    }
    platforms.m_length = i + 1;
    const char* const& data = platforms.m_data; // Q14: the start of the trimmed list named before the first delimiter search


    const char* tokenEnd = platforms.FindDelimiter(data);

    while (tokenEnd != platforms.m_data + platforms.m_length)
    {

        const char* tokenStart = platforms.m_data;
        unsigned __int64 tokenLength = tokenEnd - tokenStart;

        while (tokenLength > 0)
        {
            char c = *tokenStart;
            if (!isspace(c) && c != '\\' && c != '"')
                break;
            ++tokenStart;
            --tokenLength;
        }

        {
            i = tokenLength - 1; // Q14: the outer index variable reused for the token's trailing quotes
            while (i >= 0)
            {
                char c = tokenStart[i];
                if (!isspace(c) && c != '\\' && c != '"')
                    break;
                --i;
            }
            tokenLength = i + 1;
        }

        Platform platform;
        {
            BasicSubString token(tokenStart, tokenLength);
            platform = PlatformStringToEnum(token.str().c_str());
        }
        if (platform != PlatformUnknown)
            results.push_back(platform);

        unsigned __int64 consumed = tokenEnd - platforms.m_data + 1;
        platforms.m_data += consumed;
        platforms.m_length -= consumed;

        tokenEnd = platforms.FindDelimiter(platforms.m_data);
    }

    {
        const char* tokenStart = platforms.m_data;
        unsigned __int64 tokenLength = platforms.m_length;

        while (tokenLength > 0)
        {
            char c = *tokenStart;
            if (!isspace(c) && c != '\\' && c != '"')
                break;
            ++tokenStart;
            --tokenLength;
        }

        {
            i = tokenLength - 1; // Q14: the outer index variable reused for the token's trailing quotes
            while (i >= 0)
            {
                char c = tokenStart[i];
                if (!isspace(c) && c != '\\' && c != '"')
                    break;
                --i;
            }
            tokenLength = i + 1;
        }

        Platform platform;
        {
            BasicSubString token(tokenStart, tokenLength);
            platform = PlatformStringToEnum(token.str().c_str());
        }
        if (platform != PlatformUnknown)
            results.push_back(platform);
    }
}

