namespace Scaleform {

class RefCountVImpl {
public:
    void Release();
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr(T* p = 0) : pObject(p) {}
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }
    operator T*() const { return pObject; }
};

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void* Alloc(unsigned __int64 size, const void* info = 0); // +0x50
};

namespace Render {
namespace ContextImpl {
class Context {};
}
}

namespace GFx {

class ImageCreator : public RefCountVImpl {};

class StateBag {
public:
    virtual ~StateBag();
    virtual void v08();
    virtual void v10();
    virtual RefCountVImpl* GetStateAddRef(int state) const; // +0x18

    Ptr<ImageCreator> GetImageCreator() const {
        return Ptr<ImageCreator>(static_cast<ImageCreator*>(GetStateAddRef(14)));
    }
};

class DrawingContext {
public:
    char pad00[0x10];
    DrawingContext* pPrev; // +0x10
    DrawingContext* pNext; // +0x18
    char pad20[0xb0]; // total 0xd0

    static void* operator new(unsigned __int64 sz, MemoryHeap* heap) {
        return heap->Alloc(sz, 0);
    }
    static void operator delete(void*, MemoryHeap*) {}

protected:
    DrawingContext(Render::ContextImpl::Context& context, ImageCreator* imgCreator);

    friend struct LocalMovieImpl;
};

struct ListNode {
    DrawingContext* pPrev; // +0x00 (at +0x2fb0)
    DrawingContext* pNext; // +0x08
};

struct LocalMovieImpl {
    char pad00[0x10];
    StateBag Bag; // +0x10
    char pad18[0x28];
    MemoryHeap* pHeap; // +0x40
    char pad48[0x2f58];
    char ListRoot[0x10]; // +0x2fa0
    DrawingContext* pTail; // +0x2fb0
    char pad2fb8[0x28];
    Render::ContextImpl::Context RenderContext; // +0x2fe0

    DrawingContext* CreateDrawingContext();
};

DrawingContext* LocalMovieImpl::CreateDrawingContext() {
    DrawingContext* p = new (pHeap) DrawingContext(RenderContext, Bag.GetImageCreator());
    p->pPrev = pTail;
    p->pNext = reinterpret_cast<DrawingContext*>(ListRoot);
    pTail->pNext = p;
    pTail = p;
    return p;
}

}
}
