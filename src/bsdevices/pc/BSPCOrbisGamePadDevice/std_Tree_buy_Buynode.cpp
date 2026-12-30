// src: PC_PDB_2019 0x141b36010
#include "f4_common.h"
#include <stdlib.h>

extern void (*std_Alloc_destroy_Fn_data)(void*);

inline void operator delete(void* p)
{
    if (std_Alloc_destroy_Fn_data)
        std_Alloc_destroy_Fn_data(p);
    else
        free(p);
}

#define _Buynode0 std_Tree_buy_Buynode0_basic_string
#include <xtree>
#undef _Buynode0

void std_basic_string_Assign_rv(void* dst, void* src);

struct WString {
    wchar_t _Buf[8];
    size_t _Mysize;
    size_t _Myres;

    WString(WString&& src) {
        _Myres = 7;
        _Mysize = 0;
        _Buf[0] = 0;
        std_basic_string_Assign_rv(this, &src);
    }
};

typedef std::_Tree_buy<WString, std::allocator<WString> > Buy;

template<>
Buy::_Nodeptr Buy::std_Tree_buy_Buynode0_basic_string();

template Buy::_Nodeptr Buy::_Buynode<WString>(WString&&);
