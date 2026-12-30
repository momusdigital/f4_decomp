#include "f4_common.h"
#include <new>
#include <utility>

// The C++ library's string, as far as this unit uses it (VS2012 layout: 16-char buffer, size, capacity).
// src: PC_PDB_2019 (class and member names)
namespace std {
    template <class Elem>
    struct char_traits;
    template <class T>
    class allocator;

    template <class Elem, class Traits, class Alloc>
    class basic_string {
    public:
        static const size_t npos = static_cast<size_t>(-1);

        basic_string(const basic_string& _Right)
        {
            _Tidy();
            assign(_Right, 0, npos);
        }

        basic_string& assign(const basic_string& _Right, size_t _Roff, size_t _Count);

        void _Tidy()
        {
            _Myres = 16 - 1;
            _Mysize = 0;
            _Bx._Buf[0] = Elem();
        }

        union {
            Elem _Buf[16];
            Elem* _Ptr;
        } _Bx;
        size_t _Mysize;
        size_t _Myres;
    };
}

typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > String;

namespace Json {
    // src: PC_PDB_2019 (class name)
    class Reader {
    public:
        // src: PC_PDB_2019 (struct layout)
        struct StructuredError {
            unsigned __int64 offset_start;
            unsigned __int64 offset_limit;
            String message;
        };
    };
}

// std::vector<Json::Reader::StructuredError> (first, last, end of storage).  src: PC_PDB_2019 (class name; the shared
// symbol map names its _Reserve as a member of Json_Reader_StructuredError_Vector)
class Json_Reader_StructuredError_Vector {
public:
    // The allocator wrapper's construct, which forwards to the allocator's (std::_Wrap_alloc).
    struct ElementAllocator {
        template <class Arg>
        void construct(Json::Reader::StructuredError* _Ptr, Arg&& _Arg)
        {
            ::new (_Ptr) Json::Reader::StructuredError(std::forward<Arg>(_Arg));
        }
    };
    struct WrapAlloc {
        template <class Arg>
        void construct(Json::Reader::StructuredError* _Ptr, Arg&& _Arg)
        {
            ElementAllocator al;
            al.construct(_Ptr, std::forward<Arg>(_Arg));
        }
    };

    WrapAlloc _Getal() const { return WrapAlloc(); }
    bool _Inside(const Json::Reader::StructuredError* _Ptr) const { return _Ptr < _Mylast && _Myfirst <= _Ptr; }

    void push_back(const Json::Reader::StructuredError& _Val);
    void _Reserve(size_t _Count);

    Json::Reader::StructuredError* _Myfirst;
    Json::Reader::StructuredError* _Mylast;
    Json::Reader::StructuredError* _Myend;
};

// src: PC_PDB_2019 0x14149ac40 (std::vector<Json::Reader::StructuredError>::push_back(const Json::Reader::StructuredError&))
void Json_Reader_StructuredError_Vector::push_back(const Json::Reader::StructuredError& _Val)
{
    if (_Inside(&_Val)) {
        const size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            _Reserve(1);
        }
        _Getal().construct(_Mylast, _Myfirst[_Idx]);
        ++_Mylast;
    } else {
        if (_Mylast == _Myend) {
            _Reserve(1);
        }
        _Getal().construct(_Mylast, _Val);
        ++_Mylast;
    }
}
