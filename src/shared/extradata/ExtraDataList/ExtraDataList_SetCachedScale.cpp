// src: PC_PDB_2019 0x1400872f0 (function name)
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
    EXTRA_CACHED_SCALE = 0xb0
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

// src: PDB 1.10.155 (members, the constructor from the two scales; the size, 0x20)
class ExtraCachedScale : public BSExtraData
{
public:
    ExtraCachedScale(float af3DScale, float afRefScale)
        : BSExtraData(EXTRA_CACHED_SCALE), f3DScale(af3DScale), fRefScale(afRefScale)
    {
    }

    float f3DScale;
    float fRefScale;
};

// src: PDB 1.10.155 (methods)
class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(unsigned char aeType);
    void SetCachedScale(float af3DScale, float afRefScale);
};

// Caches the reference's 3D and reference scales (in the game's extra data memory context): when both are set they are
// written into the cached scale data, made and added first if the list has none; otherwise the cached scale data is
// removed. The memory context's other arguments do not reach the code: written false, __FILE__ and __LINE__.
void ExtraDataList::SetCachedScale(float af3DScale, float afRefScale)
{
    AutoMemContext memContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    if (af3DScale != 0.0f && afRefScale != 0.0f)
    {
        ExtraCachedScale* pCachedScale = static_cast<ExtraCachedScale*>(GetExtraData(EXTRA_CACHED_SCALE));
        if (pCachedScale)
        {
            pCachedScale->f3DScale = af3DScale;
            pCachedScale->fRefScale = afRefScale;
        }
        else
        {
            AddExtra(new ExtraCachedScale(af3DScale, afRefScale));
        }
    }
    else
    {
        RemoveExtra(EXTRA_CACHED_SCALE);
    }
}
