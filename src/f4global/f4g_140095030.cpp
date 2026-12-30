// src: PC_PDB_2019 0x140095030 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, virtual slots)
#include "f4_common.h"
#include "BSExtraData.h"
#include "MemoryManager.h"
#include "NiRefObject.h"

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the game's global new over the memory manager, and its parameter)
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_EXTRADATA = 0x5e
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (brief
// 026's verified form, 0x141c95bc0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the enumerator this function uses, with its literal value)
enum EXTRA_DATA_TYPE
{
    EXTRA_HAVOK = 1
};

// src: PDB 1.10.155 (member, the assignment from a pointer, Acquire and Release; the size, 0x8)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pPrevious = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pPrevious);
        }
        return *this;
    }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

class bhkWorld;

// src: PDB 1.10.155 (the base and its size, 0x28; the array of collision objects stands unread here)
class CellHfCollision : public NiRefObject
{
private:
    uint8_t unknown010[0x18];
};

// src: PDB 1.10.155 (members, the constructor from a height field; the size, 0x28)
class ExtraHavok : public BSExtraData
{
public:
    ExtraHavok(CellHfCollision* apHeightField);

    NiPointer<bhkWorld> spWorld;
    NiPointer<CellHfCollision> spCellHfCollision;
};

// src: PDB 1.10.155 (methods)
class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetCellHfCollision(CellHfCollision* apHeightField);
};

// Sets the cell's height field collision (in the game's extra data memory context): the havok data's collision is
// replaced when the list has the data; with none, a height field makes the data and adds it. The memory context's other
// arguments do not reach the code: written false, __FILE__ and __LINE__.
void ExtraDataList::SetCellHfCollision(CellHfCollision* apHeightField)
{
    AutoMemContext memContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    ExtraHavok* pHavokData = static_cast<ExtraHavok*>(GetExtraData(EXTRA_HAVOK));
    if (!pHavokData)
    {
        if (apHeightField)
            AddExtra(new ExtraHavok(apHeightField));
    }
    else
    {
        pHavokData->spCellHfCollision = apHeightField;
    }
}
