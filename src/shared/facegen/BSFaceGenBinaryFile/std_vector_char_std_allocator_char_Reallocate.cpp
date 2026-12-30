#include "f4_common.h"
#include <vector>

// src: PC_PDB_2019 0x141b0efd0, 0x141b0f2e0, 0x141b0f450
class MemoryManager
{
public:
    void* Allocate(size_t size, unsigned alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);

    friend void ::operator delete(void* memory);
    friend void* ::operator new(size_t size);
};

// src: PC_PDB_2019 cbuffer and uiinitFence
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// src: PC_PDB_2019 std::_Container_base0::_Orphan_all
extern void (*PTR)(std::_Container_base0*);

// src: PC_PDB_2019 0x1400030d0
inline void* operator new(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
}

// src: PC_PDB_2019 operator delete
inline void operator delete(void* memory)
{
    if (memory != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
    }
}

// src: reasoned name for the character vector used by the face-generation file.
class FaceGenCharVector : public std::vector<char>
{
protected:
    void std_vector_char_std_allocator_char_Reallocate_BSFaceGenBinaryFile(size_type _Count);
};

// src: PC_PDB_2019 0x14066aea0
void FaceGenCharVector::std_vector_char_std_allocator_char_Reallocate_BSFaceGenBinaryFile(size_type _Count)
{
    char* newBuffer = this->_Getal().allocate(_Count);
    this->_Umove(_Myfirst, _Mylast, newBuffer);

    size_type oldSize = size();
    if (_Myfirst != nullptr)
    {
        this->_Destroy(_Myfirst, _Mylast);
        this->_Getal().deallocate(_Myfirst, _Myend - _Myfirst);
    }

    PTR(this);
    _Myend = newBuffer + _Count;
    _Mylast = newBuffer + oldSize;
    _Myfirst = newBuffer;
}
