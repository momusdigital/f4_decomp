#pragma once
#include "f4_common.h"

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo() {}
	explicit ScriptTypeInfo(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};
