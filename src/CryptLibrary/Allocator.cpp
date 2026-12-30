// Functions of CryptLibrary/Allocator in the original source (src: PDB 1.10.155).
#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <stdint.h>
#include <functional>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <bitset>

// @f4 0x1425e6e00
// A callback slot whose function pointer sits at +0x0.
struct Callback
{
	void (*m_function)(void* a_argument);  // 00

	void CryptLibrary_Allocator_Allocate(void* a_argument);
};

// Calls the stored function with the argument.
void Callback::CryptLibrary_Allocator_Allocate(void* a_argument)
{
	m_function(a_argument);
}
