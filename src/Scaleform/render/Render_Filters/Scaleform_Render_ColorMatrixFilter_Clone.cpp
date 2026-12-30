// src: Scaleform GFx 4.3.28, Src/Render/Render_Filters.cpp, ColorMatrixFilter::Clone
// src: PC_PDB_2019 0x1423285e0
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).
#include "f4_common.h"

extern "C" void* memcpy(void*, const void*, size_t);
inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}
extern const __declspec(align(16)) float ColorMatrix_Identity[20];   // ColorMatrix_Identity

namespace Scaleform { class GlobalHeap; }
extern Scaleform::GlobalHeap* Scaleform_Memory_pGlobalHeap;
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void ph0(); virtual void ph1(); virtual void ph2(); virtual void ph3();
    virtual void ph4(); virtual void ph5(); virtual void ph6(); virtual void ph7();
    virtual void ph8(); virtual void ph9();
    virtual void* Alloc(size_t size, const void* info);
};

class GlobalHeap
{
public:
    virtual void ph0(); virtual void ph1(); virtual void ph2(); virtual void ph3();
    virtual void ph4(); virtual void ph5(); virtual void ph6(); virtual void ph7();
    virtual void ph8(); virtual void ph9(); virtual void ph10(); virtual void ph11();
    virtual void ph12(); virtual void ph13(); virtual void ph14();
    virtual MemoryHeap* GetHeapByAddress(const void* addr);
};

class RefCountImplCore
{
public:
    virtual ~RefCountImplCore() {}
    volatile int RefCount;
    RefCountImplCore() : RefCount(1) {}
};

namespace Render {

class Filter : public RefCountImplCore
{
public:
    Filter(int type) : Type(type), Frozen(false) {}
    virtual Filter* Clone(MemoryHeap* heap = 0) const = 0;
protected:
    int  Type;
    bool Frozen;
};

class ColorMatrixFilter : public Filter
{
public:
    ColorMatrixFilter() : Filter(8) { memcpy(MatrixData, ColorMatrix_Identity, sizeof(MatrixData)); }
    virtual Filter* Clone(MemoryHeap* heap = 0) const;
    float MatrixData[20];
};

Filter* ColorMatrixFilter::Clone(MemoryHeap* heap) const
{
    if (!heap)
        heap = Scaleform_Memory_pGlobalHeap->GetHeapByAddress(this);

    ColorMatrixFilter* newFilter = new (heap->Alloc(sizeof(ColorMatrixFilter), 0)) ColorMatrixFilter();
    if (newFilter)
    {
        memcpy(newFilter->MatrixData, MatrixData, sizeof(MatrixData));
    }
    return newFilter;
}

}}
