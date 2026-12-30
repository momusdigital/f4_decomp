#pragma once
#include "f4_common.h"

struct Thunk
{
	void* pA;
	void (*pFunc)(int, void*, void*);
};
