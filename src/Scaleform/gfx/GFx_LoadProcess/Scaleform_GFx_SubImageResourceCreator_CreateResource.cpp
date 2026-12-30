#include "f4_common.h"

// Raw storage for a constructed object is owned by the caller's heap, not by the new-expression.
#pragma warning(disable:4291)

// The matching placement operator for raw storage; it never frees memory.
inline void* operator new(size_t, void* p) { return p; }

namespace Scaleform {

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void MarkUnused1() = 0;
    virtual void MarkUnused2() = 0;
    virtual void MarkUnused3() = 0;
    virtual void MarkUnused4() = 0;
    virtual void MarkUnused5() = 0;
    virtual void MarkUnused6() = 0;
    virtual void MarkUnused7() = 0;
    virtual void MarkUnused8() = 0;
    virtual void MarkUnused9() = 0;
    virtual void* Alloc(size_t size, unsigned int align) = 0;
};

namespace Render {

template <class T>
class Rect
{
public:
    T xMin;
    T yMin;
    T xMax;
    T yMax;
};

}

namespace GFx {

class Resource;
class ResourceBinding;
class ImageResource;
class SubImageResource;
class ResourceHandle;
class LoadStates;

class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        bool GetResourceHandle(ResourceHandle* phandle, class ResourceId id) const;
    };
};

class ResourceId
{
public:
    unsigned int Id;
    ResourceId(unsigned int id) : Id(id) {}
    ResourceId(const ResourceId& other) : Id(other.Id) {}
};

// Data block describing a sub-image: the source image, its resource id and rectangle.
struct SubImageData
{
    unsigned char reserved0[0x10];
    unsigned int SourceId;
    unsigned char reserved1[4];
    ImageResource* pParentImage;
    Render::Rect<unsigned long> SourceRect;
};

class Resource
{
public:
    virtual ~Resource() {}
    virtual unsigned int GetResourceSubType() const;
    virtual unsigned int GetResourceType() const;
    void Release();
};

class ImageResource : public Resource
{
};

class SubImageResource : public Resource
{
public:
    SubImageResource(ImageResource* pImage, ResourceId id,
                     const Render::Rect<unsigned long>& rect, MemoryHeap* pheap);
};

class ResourceBinding
{
public:
    unsigned char reserved0[0x48];
    void* pStage1;
};

class ResourceBindingStage1
{
public:
    unsigned char reserved0[0x38];
    void* pStage2;
};

class ResourceBindingStage2
{
public:
    unsigned char reserved0[0x18];
    void* pStage3;
};

class ResourceBindingStage3
{
public:
    unsigned char reserved0[0x40];
    MovieDataDef::LoadTaskData* pLoadData;
};

class ResourceHandle
{
public:
    unsigned int Type;
    unsigned char reserved[4];
    Resource* pResource;
    Resource* GetResource(const ResourceBinding* pBinding) const;
};

struct ResourceBindData
{
public:
    Resource* pResource;
    ResourceBinding* pBinding;
};

class SubImageResourceCreator
{
private:
    virtual bool CreateResource(void* hdata, ResourceBindData* pbindData,
                                LoadStates* pls, MemoryHeap* pbindHeap) const;
};

// src: PC_PDB_2019 0x142203700
bool SubImageResourceCreator::CreateResource(void* hdata, ResourceBindData* pbindData,
                                             LoadStates* pls, MemoryHeap* pbindHeap) const
{
    SubImageData* data = static_cast<SubImageData*>(hdata);
    ImageResource* pImage = data->pParentImage;

    if (!pImage)
    {
        ResourceHandle rh;
        rh.Type = 0;
        rh.pResource = 0;
        ResourceId id(data->SourceId);
        ResourceBindingStage1* stage1 = static_cast<ResourceBindingStage1*>(pbindData->pBinding->pStage1);
        ResourceBindingStage2* stage2 = static_cast<ResourceBindingStage2*>(stage1->pStage2);
        ResourceBindingStage3* stage3 = static_cast<ResourceBindingStage3*>(stage2->pStage3);
        stage3->pLoadData->GetResourceHandle(&rh, id);
        Resource* pResource = rh.GetResource(pbindData->pBinding);
        if (pResource && (pResource->GetResourceType() & 0xff00) == 0x100)
            pImage = static_cast<ImageResource*>(pResource);
        if (rh.Type == 0 && rh.pResource)
            rh.pResource->Release();
    }

    if (!pImage)
        return false;

    SubImageResource* pNew = 0;
    void* mem = pbindHeap->Alloc(0x80, 0);
    if (mem)
    {
        ResourceId newId(0);
        pNew = new (mem) SubImageResource(pImage, newId, data->SourceRect, pbindHeap);
    }
    if (pbindData->pResource)
        pbindData->pResource->Release();
    pbindData->pResource = pNew;
    return true;
}

}
}
