#include "f4_common.h"

// void Scaleform::GFx::AS3::RefCountCollector<328>::AddRoot(Scaleform::GFx::AS3::RefCountBaseGC<328> const* root, bool force)
// src: PC_PDB_2019 0x14207db70
namespace Scaleform { namespace GFx { namespace AS3 {

template <int Stat> class RefCountBaseGC
{
public:
    void* vtable;
    unsigned int GenFlags;
    mutable RefCountBaseGC* pNext;
    mutable RefCountBaseGC* pPrev;
    mutable volatile unsigned int RefCount; // read and written exactly once per update in the game's code
};

template <int Stat> class RefCountCollector
{
public:
    struct RootDesc
    {
        const RefCountBaseGC<Stat>* pFirst;
        unsigned int Count;
    };
    enum { Flag_Collecting = 8 };

    void* pad;
    char pad2[8];
    RootDesc Roots[4];
    char pad3[0x94 - 0x50];
    unsigned int Flags;

protected:
    void AddRoot(const RefCountBaseGC<Stat>* root, bool force);
};

// src: PC_PDB_2019 0x14207db70
template <int Stat> void RefCountCollector<Stat>::AddRoot(const RefCountBaseGC<Stat>* root, bool force)
{
    if ((Flags & Flag_Collecting) && !force)
        return;
    RootDesc& rd = Roots[root->GenFlags & 3];
    RefCountBaseGC<Stat>* first = const_cast<RefCountBaseGC<Stat>*>(rd.pFirst);
    root->pPrev = 0;
    root->pNext = first;
    if (rd.pFirst)
        rd.pFirst->pPrev = const_cast<RefCountBaseGC<Stat>*>(root);
    ++rd.Count;
    rd.pFirst = root;
    root->RefCount = (root->RefCount & 0x0FFFFFFF) | 0xB0000000;
}

template class RefCountCollector<328>;

}}}
