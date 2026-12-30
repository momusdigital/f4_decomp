#include "f4_common.h"
#include <new>
#include <string>

namespace Json {
class OurReader {
public:
    class Token { public: int type_; const char* start_; const char* end_; };
    class ErrorInfo {
    public:
        Token token_;
        std::string message_;
        const char* extra_;
    };
};
}

namespace std {

// src: PC_PDB_2019 0x1414852b0
template <class _FwdIt, class _Diff, class _Alloc, class _Ty>
void _Uninit_def_fill_n(_FwdIt _First, _Diff _Count, _Wrap_alloc<_Alloc>& _Al, _Ty*, _Nonscalar_ptr_iterator_tag)
{
    _FwdIt _Next = _First;
    try {
        for (; 0 < _Count; --_Count, ++_First)
            ::new ((void*)&*_First) _Ty;
    } catch (...) {
        for (; _Next != _First; ++_Next)
            _Al.destroy(_Next);
        throw;
    }
}

template void _Uninit_def_fill_n<Json::OurReader::ErrorInfo*, int, allocator<Json::OurReader::ErrorInfo>, Json::OurReader::ErrorInfo>(Json::OurReader::ErrorInfo*, int, _Wrap_alloc<allocator<Json::OurReader::ErrorInfo> >&, Json::OurReader::ErrorInfo*, _Nonscalar_ptr_iterator_tag);
}
