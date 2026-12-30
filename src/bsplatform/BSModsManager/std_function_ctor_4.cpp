#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <functional>

// src: PC_PDB_2019 0x14258f240
//
// std::function<Sig>::function(function&&) for a callback that receives one user-content
// record by reference: the wrapper hands the source's state to _Func_class<...>::_Resetm,
// which moves the stored callable or steals its pointer.

namespace BSPlatform
{
enum BNetResult
{
	BNetResult_None
};

class BSUserContent;
}

template std::function<void(BSPlatform::BNetResult, unsigned __int64,
                            const BSPlatform::BSUserContent&)>::function(
	std::function<void(BSPlatform::BNetResult, unsigned __int64,
                       const BSPlatform::BSUserContent&)>&&);
