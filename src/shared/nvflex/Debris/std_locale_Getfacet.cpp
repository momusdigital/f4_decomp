#include <locale>

// std::locale::_Getfacet, emitted out of line by taking its address; the body
// is the <locale> header's.  src: PC_PDB_2019 0x140262170
inline const std::locale::facet* Get(const std::locale& loc, size_t id)
{
    return loc._Getfacet(id);
}

const std::locale::facet* (*g_pGet)(const std::locale&, size_t) = &Get;
