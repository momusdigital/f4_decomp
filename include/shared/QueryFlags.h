#pragma once
#include "f4_common.h"

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};
