#include "f4_common.h"
#include <streambuf>
#include <cstdio>

namespace std {
template <> __declspec(dllimport) char* basic_streambuf<char, char_traits<char> >::gptr() const;
template <> __declspec(dllimport) char* basic_streambuf<char, char_traits<char> >::eback() const;
}

// Layout of the file buffer after its streambuf base (field offsets from the game build).
struct FileBufLayout : public std::basic_streambuf<char, std::char_traits<char> > {
    char* _Set_eback;
    char* _Set_egptr;
    const void* _Pcvt;
    char _Mychar;
    bool _Wrotesome;
    int _State;
    bool _Closef;
    FILE* _Myfile;

    void std_basic_filebuf_char_std_char_traits_char_Set_back();
    int pbackfail(int _Meta);
};

// src: PC_PDB_2019 0x140263330
int FileBufLayout::pbackfail(int _Meta)
{
    if (std::basic_streambuf<char>::gptr() != 0 && std::basic_streambuf<char>::eback() < std::basic_streambuf<char>::gptr() && (_Meta == EOF || std::char_traits<char>::eq_int_type(std::char_traits<char>::to_int_type(std::basic_streambuf<char>::gptr()[-1]), _Meta))) {
        _Gndec();
        return _Meta != EOF ? _Meta : 0;
    } else if (_Myfile == 0 || _Meta == EOF) {
        return EOF;
    } else if (_Pcvt == 0 && ungetc((unsigned char)_Meta, _Myfile) != EOF) {
        return _Meta;
    } else if (std::basic_streambuf<char>::gptr() != &_Mychar) {
        _Mychar = (char)_Meta;
        std_basic_filebuf_char_std_char_traits_char_Set_back();
        return _Meta;
    } else {
        return EOF;
    }
}
