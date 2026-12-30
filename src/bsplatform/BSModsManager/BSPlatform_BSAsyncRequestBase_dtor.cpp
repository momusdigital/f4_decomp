#include "f4_common.h"

// The kit has no BSFixedString header, so the member is a private stand-in with the same
// class name and a declared destructor: the mangled call resolves to BSFixedString::~BSFixedString
// through the shared symbol map.
class BSFixedString
{
public:
    ~BSFixedString();

    const char* m_pData;
};

// src: PC_PDB_2019 0x1425917d0
// BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase()  - virtual destructor, 64-byte object.
// Cleanup: vtable store, BSFixedString member at +0x30, then the bnet proxy member at +0x08,
// whose inline destructor calls Release().

namespace bnet
{
    enum BNetError
    {
    };

    namespace _impl
    {
        class AsyncOperation
        {
        };

        template <class T, class E>
        class Observable
        {
        };

        // The proxy member's destructor is the header-inline shape: ~Observer() { Release(); }
        template <class T>
        class Observer
        {
        public:
            ~Observer() { Release(); }
            void Release();

            char m_kUnknown[0x20];
        };
    }
}

namespace BSPlatform
{
    class BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequestBase();

        // +0x08
        bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > asyncProxy;
        // +0x28
        __int64 iCreateTime;
        // +0x30
        ::BSFixedString sName;
        // +0x38
        unsigned int uNameCrc32;
    };
}

BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase()
{
}
