#pragma once
#include "f4_common.h"
#include "shared/ScriptTypeInfo.h"

// One parameter of a native function: its name and its type.
struct ScriptParameter
{
	void* m_name;
	ScriptTypeInfo m_type;
};
