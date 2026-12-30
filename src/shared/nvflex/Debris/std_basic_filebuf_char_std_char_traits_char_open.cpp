#include "f4_common.h"

#include <stdio.h>
#include <sstream>

namespace std
{
    extern __declspec(dllimport) _Filet* __CLRCALL_PURE_OR_CDECL _Fiopen(
        const char*, ios_base::openmode, int);
}

extern "C" int std_basic_filebuf_char_std_char_traits_char_Init_Stinit;

namespace std
{
    template <class Elem, class Traits>
    class basic_filebuf : public basic_streambuf<Elem, Traits>
    {
    public:
        basic_filebuf<Elem, Traits>* open(const char* filename, ios_base::openmode mode, int protection);

        Elem* _Set_eback;
        Elem* _Set_egptr;
        const codecvt<char, char, int>* _Pcvt;
        char _Mychar;
        bool _Wrotesome;
        int _State;
        bool _Closef;
        _Filet* _Myfile;

        void setConversion(const codecvt<char, char, int>* facet)
        {
            if (facet->always_noconv())
                _Pcvt = 0;
            else
            {
                _Pcvt = facet;
                _Init();
            }
        }
    };
}

// src: PC_PDB_2019 0x140262ed0
template <>
std::basic_filebuf<char, std::char_traits<char> >* std::basic_filebuf<char, std::char_traits<char> >::open(
    const char* _Filename, ios_base::openmode _Mode, int _Prot)
{
    _Filet* file;
    if (_Myfile != 0 || (file = std::_Fiopen(_Filename, _Mode, _Prot)) == 0)
        return 0;

    _Closef = true;
    _Wrotesome = false;
    _Init();

    char** _Pb = (char**)&file->_base;
    char** _Pn = (char**)&file->_ptr;
    int* _Nr = (int*)&file->_cnt;
    int* _Nw = (int*)&file->_cnt;
    _Init(_Pb, _Pn, _Nr, _Pb, _Pn, _Nw);

    _Myfile = file;
    _State = std_basic_filebuf_char_std_char_traits_char_Init_Stinit;
    _Pcvt = 0;

    setConversion(&std::use_facet<std::codecvt<char, char, int> >(getloc()));
    return this;
}
