#pragma once
#include "f4_common.h"

// Reference-counted script object type information.
struct ScriptObjectTypeInfo
{
	virtual ~ScriptObjectTypeInfo();
	volatile long m_refCount;
};
