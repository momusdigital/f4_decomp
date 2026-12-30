// Functions of lib/TheGame/AppPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142a9de70  VC/xmemory0:627
// src: the msvcp import std::locale::id::id(size_t) (declared by hand; the game calls the exported constructor)
namespace std
{
    class locale
    {
    public:
        class id
        {
        public:
            __declspec(dllimport) id(unsigned __int64 value);
            unsigned __int64 _Id;
        };
    };
}

extern std::locale::id std_num_put_id_wchar_t; // the facet id

// Static initialiser of a facet id (std::locale::id(0)).
void init_std_num_put_id_wchar_t_AppPCH()
{
    new (&std_num_put_id_wchar_t) std::locale::id(0);
}
