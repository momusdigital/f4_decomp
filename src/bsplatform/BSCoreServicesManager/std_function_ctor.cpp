#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <functional>

// src: PC_PDB_2019 0x1425dc760
//
// std::function<Sig>::function(function&&) for the manager's server-status callback.
// The wrapper holds a manager pointer and an inline space; the move constructor leaves
// both in place and hands the source to _Func_class<...>::_Resetm, which moves or steals
// the stored callable.

namespace BSPlatform
{
enum BNetResult
{
	BNetResult_None
};

struct BSExternalServerStatusInfo;
}

template std::function<void(BSPlatform::BNetResult, unsigned __int64,
                            const BSPlatform::BSExternalServerStatusInfo&)>::function(
	std::function<void(BSPlatform::BNetResult, unsigned __int64,
                       const BSPlatform::BSExternalServerStatusInfo&)>&&);
