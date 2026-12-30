// Functions of Umbra/LinkedList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x142911c80
// An object with a pointer to a 16-bit value at +0x8.
struct ShortPointer
{
	void* unk00;              // 00
	unsigned short* m_value;  // 08

	void Umbra_LinkedList_Umbra_PortalCuller_CellData_unsigned_short_clear();
};

// Clears the 16-bit value the pointer at +0x8 points to.
void ShortPointer::Umbra_LinkedList_Umbra_PortalCuller_CellData_unsigned_short_clear()
{
	*m_value = 0;
}
