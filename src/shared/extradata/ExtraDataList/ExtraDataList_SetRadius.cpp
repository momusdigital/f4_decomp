// src: PC_PDB_2019 0x140092110 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, virtual slots)
#include "f4_common.h"
#include "MemoryManager.h"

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
extern __declspec(thread) MEM_CONTEXT etMemContextS;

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
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the enumerator this function uses, with its literal value)
enum EXTRA_DATA_TYPE
{
    EXTRA_RADIUS = 0x59
};

// src: PDB 1.10.155 (members, the constructor from a type, the destructor, the virtual slots; the size, 0x18)
class BSExtraData
{
public:
    BSExtraData(unsigned char aeType) : pNext(0), usFlags(0), cEtype(aeType) {}
    virtual ~BSExtraData();
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
    virtual bool CompareForUI(const BSExtraData* apCompare) const;

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

// src: PDB 1.10.155 (member, the constructor from a radius, CompareImpl; the size, 0x20)
class ExtraRadius : public BSExtraData
{
public:
    ExtraRadius(float afRadius) : BSExtraData(EXTRA_RADIUS), fRadius(afRadius) {}
    virtual bool CompareImpl(const BSExtraData& arCompare) const;

    float fRadius;
};

// src: PDB 1.10.155 (methods)
class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(unsigned char aeType);
    void SetRadius(float afRadius);
};

// Sets the reference's radius (in the game's extra data memory context): a radius of 0 needs no extra data and removes
// it; any other radius is written into the radius data, made and added first if the list has none. The memory
// context's other arguments do not reach the code: written false, __FILE__ and __LINE__.
void ExtraDataList::SetRadius(float afRadius)
{
    AutoMemContext memContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    if (afRadius != 0.0f)
    {
        ExtraRadius* pRadiusData = static_cast<ExtraRadius*>(GetExtraData(EXTRA_RADIUS));
        if (pRadiusData)
            pRadiusData->fRadius = afRadius;
        else
            AddExtra(new ExtraRadius(afRadius));
    }
    else
    {
        RemoveExtra(EXTRA_RADIUS);
    }
}
