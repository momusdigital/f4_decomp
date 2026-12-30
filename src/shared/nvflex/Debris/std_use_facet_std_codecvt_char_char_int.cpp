#include "f4_common.h"
#include <locale>

extern unsigned __int64 std_Facetptr_std_codecvt_char_char_int_Psave;

// src: PC_PDB_2019 0x140260720
namespace std {
template<>
const codecvt<char, char, int>& use_facet<codecvt<char, char, int> >(
	const locale& _Loc)
{
	_BEGIN_LOCK(_LOCK_LOCALE)
		const locale::facet* _Psave =
			(const locale::facet*)std_Facetptr_std_codecvt_char_char_int_Psave;

		size_t _Id = codecvt<char, char, int>::id;
		const locale::facet* _Pf = _Loc._Getfacet(_Id);

		if (_Pf != 0)
			;
		else if (_Psave != 0)
			_Pf = _Psave;
		else if (codecvt<char, char, int>::_Getcat(&_Psave, &_Loc) ==
			(size_t)(-1))
			abort();
		else
		{
			_Pf = _Psave;
			std_Facetptr_std_codecvt_char_char_int_Psave = (unsigned __int64)_Psave;
			locale::facet* _Pfmod = (codecvt<char, char, int>*)_Psave;
			_Pfmod->_Incref();
			_Facet_Register(_Pfmod);
		}
		return ((const codecvt<char, char, int>&)(*_Pf));
	_END_LOCK()
}
}