#include "f4_common.h"
#include <comdef.h>
// src: PC_PDB_2019 0x141d1f2f0, compiler COM support header
const char* (_com_error::*errorMessageAccessor)() const = &_com_error::ErrorMessage;
