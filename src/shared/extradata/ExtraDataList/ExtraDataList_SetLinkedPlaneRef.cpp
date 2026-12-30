// src: PC_PDB_2019 0x1400910c0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, virtual slots)
#include "f4_common.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"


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
    EXTRA_OCCLUSION_PLANE_REF_DATA = 0x72
};


// src: PDB 1.10.155 (member, the default constructor, IsBitwiseNull; the template's two arguments as the decorated name
// needs them)
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}

    bool IsBitwiseNull() const { return iBits == 0; }

    unsigned int iBits;
};

// src: PDB 1.10.155 (the default and copy constructors it declares)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

// src: PDB 1.10.155 (members, the constructor from a type, the destructor; the size, 0x18)
class BSExtraData
{
public:
    BSExtraData(unsigned char aeType) : pNext(0), usFlags(0), cEtype(aeType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

// src: PDB 1.10.155 (member, the default constructor, whose four null handles the game's own copy shows (0x1400aa570);
// the size, 0x10)
class OcclusionPlaneLinkedRefData
{
public:
    OcclusionPlaneLinkedRefData() {}

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLinkedRefs[4];
};

// src: PDB 1.10.155 (member, the default constructor, as the game's own copy shows it (0x1400a9bb0); the size, 0x20)
class ExtraOcclusionPlaneRefData : public BSExtraData
{
public:
    ExtraOcclusionPlaneRefData() : BSExtraData(EXTRA_OCCLUSION_PLANE_REF_DATA) {}

    OcclusionPlaneLinkedRefData* pData;
};

// src: PDB 1.10.155 (methods)
class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetLinkedPlaneRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, int aiEdge);
};

// Makes sure the reference has occlusion plane data (in the game's extra data memory context): when the list has none
// and the linked reference is set, the data is made with its linked reference handles cleared and added; the edge is
// not read by this build's code. The memory context's other arguments do not reach the code: written false, __FILE__
// and __LINE__.
void ExtraDataList::SetLinkedPlaneRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, int aiEdge)
{
    AutoMemContext memContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    ExtraOcclusionPlaneRefData* pPlaneData =
        static_cast<ExtraOcclusionPlaneRefData*>(GetExtraData(EXTRA_OCCLUSION_PLANE_REF_DATA));
    if (!pPlaneData && !ahRef.IsBitwiseNull())
    {
        pPlaneData = new ExtraOcclusionPlaneRefData;
        pPlaneData->pData = new OcclusionPlaneLinkedRefData;
        AddExtra(pPlaneData);
    }
}
