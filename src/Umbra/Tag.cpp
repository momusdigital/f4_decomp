// Functions of Umbra/Tag in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x1428a8ad0
// The object whose 32-bit value at +4 is written back.
struct Target
{
	unsigned int m_first;  // 00
	unsigned int m_value;  // 04
};

// A pending write: the target and the value to give it.
struct PendingValue
{
	Target* m_target;  // 00
	unsigned int m_value;        // 08

	void Umbra_Tag_dtor();
};

// Writes the value into the target, when there is one.
void PendingValue::Umbra_Tag_dtor()
{
	if (m_target)
		m_target->m_value = m_value;
}
