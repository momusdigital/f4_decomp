#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <functional>

// src: REASONED 0x14258f1b0
//
// std::function<Sig>::function(function&&) for a callback that takes just the result code
// and a 64-bit value: the wrapper hands the source's state to
// _Func_class<...>::_Resetm, which moves the stored callable or steals its pointer.
// The call this body makes names the two-argument form; the 2019 name for this slot reads
// the list-of-strings form that a later slot takes.

namespace BSPlatform
{
enum BNetResult
{
	BNetResult_None
};
}

template std::function<void(BSPlatform::BNetResult, unsigned __int64)>::function(
	std::function<void(BSPlatform::BNetResult, unsigned __int64)>&&);
