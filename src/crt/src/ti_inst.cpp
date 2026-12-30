// Functions of crt/src/ti_inst in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142936bf8
// type_info::_type_info_dtor_internal_method (the destructor's body)
void type_info_dtor(void* apThis);
// eh vector destructor iterator
void __stdcall eh_vector_destructor_iterator(void* ptr, size_t size, int count, void (__stdcall* pDtor)(void*));

// src: reasoned name unknown; kept as the placeholder (type_info's vector deleting destructor)
void* type_info_vector_deleting_dtor(void* apThis, unsigned int auiFlags)
{
    if (auiFlags & 2)
    {
        size_t* pBlock = (size_t*)apThis - 1;
        eh_vector_destructor_iterator(apThis, 0x18, (int)*pBlock, type_info_dtor);
        if (auiFlags & 1)
            operator delete(pBlock);
        return pBlock;
    }
    type_info_dtor(apThis);
    if (auiFlags & 1)
        operator delete(apThis);
    return apThis;
}
