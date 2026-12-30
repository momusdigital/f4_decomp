// Functions of bnet/JsonBuilder/LevelData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <stdint.h>
#include <string.h>

// @f4 0x142674cc0
// A 32-bit value at +0x0 with a flag at +0x4.
struct IntAndFlag
{
	int m_value;  // 00
	bool m_flag;  // 04

	IntAndFlag* bnet_impl_JsonBuilder_LevelData_ctor(int a_value);
};

// Stores the value, clears the flag and returns the object.
IntAndFlag* IntAndFlag::bnet_impl_JsonBuilder_LevelData_ctor(int a_value)
{
	m_value = a_value;
	m_flag = false;
	return this;
}
