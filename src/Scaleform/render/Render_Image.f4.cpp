// Functions of Scaleform/render/Render_Image in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include <windows.h>

// @f4 0x142137900  Scaleform/render/Render_Image.h:1765
namespace ns_Scaleform_Render_SubImage_ctor {
// Scaleform::Render::SubImage vftable
extern const void* const Scaleform_Render_SubImage_vftable[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }

        C* pObject;
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase(T v) : Value(v) {}
        AtomicValueBase() {}
        volatile T Value;
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        AtomicPtr() : AtomicValueBase<C*>(0) {}
    };

    namespace Render
    {
        class Texture;
        class ImageUpdateSync;
        template <class T>
        class Matrix2x4;

        template <class T>
        class Rect
        {
        public:
            Rect() {}
            Rect(const Rect& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
            void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
            T x1, y1, x2, y2;
        };

        class ImageBase : public RefCountImplCore
        {
        public:
            virtual void AddRef();
        };

        class Image : public ImageBase
        {
        public:
            Image() : pUpdateSync(0), pInverseMatrix(0) {}
            virtual ~Image();

            AtomicPtr<Texture> pTexture;
            ImageUpdateSync* pUpdateSync;
            Matrix2x4<float>* pInverseMatrix;
        };

        // The game's Render::SubImage vftable (Scaleform_Render_SubImage_vftable) has no symbol-map name,
        // so the ctor stores it by hand instead of letting the compiler bind ??_7SubImage.
        class __declspec(novtable) SubImage : public Image
        {
        public:
            SubImage(Image* pimage, const Rect<unsigned long>& rect);

            Ptr<Image> pImage;
            Rect<unsigned long> SubRect;
        };

        // src: PC_PDB_2019 0x142137900
        SubImage::SubImage(Image* pimage, const Rect<unsigned long>& rect) : pImage((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_SubImage_vftable, pimage)), SubRect(rect)
        {
        }
    }
}
}   // namespace ns_Scaleform_Render_SubImage_ctor

// @f4 0x1421379a0  Scaleform/render/Render_Image.h:1715
namespace ns_Scaleform_Render_TextureImage_ctor {
namespace Scaleform
{
    // Reference count adjusted with atomic operations.
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;  // +0x08
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        virtual ~RefCountImpl();
    };

    // Pointer field that is read and exchanged atomically.
    template <class C>
    class AtomicPtr
    {
    public:
        AtomicPtr(C* object) { *this = object; }

        C* operator=(C* object)
        {
            Value = object;
            return Value;
        }
        operator C*() const { return Value; }

        C* volatile Value;
    };

    namespace Render
    {
        enum ImageFormat
        {
            Image_None = 0
        };

        template <class T>
        class Size
        {
        public:
            Size(T width, T height) : Width(width), Height(height) {}
            Size(const Size& other) : Width(other.Width), Height(other.Height) {}
            T Width;
            T Height;
        };

        class Texture
        {
        public:
            void Scaleform_RefCountImpl_AddRef();  // AddRef
        };

        class ImageUpdateSync;
        class Matrix2F;

        class ImageBase : public RefCountImpl
        {
        public:
            virtual ~ImageBase();
        };

        class Image : public ImageBase
        {
        public:
            Image(Texture* ptexture, ImageUpdateSync* psync) : pTexture(ptexture), pUpdateSync(psync), pInverseMatrix(0)
            {
                if (ptexture)
                    ptexture->Scaleform_RefCountImpl_AddRef();
            }
            virtual ~Image();

            AtomicPtr<Texture> pTexture;    // +0x10
            ImageUpdateSync* pUpdateSync;   // +0x18
            Matrix2F* pInverseMatrix;       // +0x20
        };

        class TextureImage : public Image
        {
        public:
            TextureImage(ImageFormat format, const Size<unsigned long>& size, unsigned int use, Texture* ptexture, ImageUpdateSync* psync);
            virtual ~TextureImage();

            ImageFormat Format;          // +0x28
            Size<unsigned long> Size;    // +0x2c
            unsigned int Use;            // +0x34
        };

        // src: PC_PDB_2019 0x1421379a0
        TextureImage::TextureImage(ImageFormat format, const Render::Size<unsigned long>& size, unsigned int use, Texture* ptexture, ImageUpdateSync* psync)
            : Image(ptexture, psync), Format(format), Size(size.Width, size.Height), Use(use)
        {
        }
    }
}
}   // namespace ns_Scaleform_Render_TextureImage_ctor

// @f4 0x142137a40  Scaleform/render/Render_Image.cpp:1519
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_TextureManager_ctor {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// Render::TextureManager vftables (RefCountBase part, ImageUpdateSync part)
extern const void* const Scaleform_Render_TextureManager_vftable_RefCountBase[];
extern const void* const Scaleform_Render_TextureManager_vftable_ImageUpdateSync[];
// Render::TextureManager::ServiceCommand vftable
extern const void* const Scaleform_Render_TextureManager_ServiceCommand_vftable[];
// Render::TextureManagerLocks vftable
extern const void* const Scaleform_Render_TextureManagerLocks_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void vf60();
        virtual void vf68();
        virtual void* AllocAutoHeap(const void* paddr, UPInt size, const AllocInfo& info);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    // (RefCountImpl::AddRef/Release are folded into RefCountVImpl's in the game's symbol map)
    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = (T*)&Root; }

        ListNode<B> Root;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    class Lock
    {
    public:
        Lock(unsigned spinCount = 0);

        char cs[40];
    };

    class Mutex
    {
    public:
        Mutex(bool recursive = true, bool multiWait = false);

        void* pImpl;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
    };

    class WaitCondition
    {
    public:
        WaitCondition();

        void* pImpl;
    };

    namespace Render
    {
        class ThreadCommandQueue;
        class TextureCache : public RefCountVImpl
        {
        };
        class DepthStencilSurface;
        struct TextureFormat;

        class Texture : public RefCountBase<Texture, 72>, public ListNode<Texture>
        {
        };

        class DSSurface : public RefCountBase<DSSurface, 72>, public ListNode<DSSurface>
        {
        };

        class SF_NOVTABLE ImageUpdateSync
        {
        public:
            virtual ~ImageUpdateSync();
        };

        class SF_NOVTABLE ThreadCommand : public RefCountBase<ThreadCommand, 2>
        {
        public:
            virtual void Execute() = 0;
        };

        class ImageUpdateQueue
        {
        public:
            ImageUpdateQueue() : unk00(0), unk08(0), unk10(0) {}

            void* unk00;
            void* unk08;
            void* unk10;
        };

        class TextureManager;

        class SF_NOVTABLE TextureManagerLocks : public RefCountBase<TextureManagerLocks, 72>
        {
        public:
            TextureManagerLocks(TextureManager* pmanager) : pManager((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_TextureManagerLocks_vftable, pmanager))
            {
            }

            static void* operator new(UPInt size, const void* paddr) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(paddr, size, AllocInfo(72)); }
            static void operator delete(void* p, const void* paddr);

            TextureManager* pManager;
            Lock ImageLock;
            Mutex TextureMutex;
            WaitCondition TextureInitWC;
        };

        class SF_NOVTABLE TextureManager : public RefCountBase<TextureManager, 72>, public ImageUpdateSync
        {
        public:
            class SF_NOVTABLE ServiceCommand : public ThreadCommand
            {
            public:
                ServiceCommand(TextureManager* pmanager) : pManager(pmanager) { *reinterpret_cast<const void* const**>(this) = Scaleform_Render_TextureManager_ServiceCommand_vftable; }
                virtual void Execute();

                TextureManager* pManager;
            };

            TextureManager(void* renderThreadId, ThreadCommandQueue* commandQueue, TextureCache* textureCache);

            ServiceCommand ServiceCommandInstance;
            void* RenderThreadId;
            ThreadCommandQueue* pRTCommandQueue;
            Ptr<TextureCache> pTextureCache;
            Ptr<TextureManagerLocks> pLocks;
            ImageUpdateQueue ImageUpdates;
            ArrayLH<TextureFormat*, 2, ArrayDefaultPolicy> TextureFormats;
            List<Texture, Texture> Textures;
            List<Texture, Texture> TextureInitQueue;
            List<DSSurface, DSSurface> DepthStencilInitQueue;
        };

        // src: PC_PDB_2019 0x142137a40
        TextureManager::TextureManager(void* renderThreadId, ThreadCommandQueue* commandQueue, TextureCache* textureCache)
            : ServiceCommandInstance((*reinterpret_cast<const void* const**>(static_cast<RefCountBase<TextureManager, 72>*>(this)) = Scaleform_Render_TextureManager_vftable_RefCountBase, *reinterpret_cast<const void* const**>(static_cast<ImageUpdateSync*>(this)) = Scaleform_Render_TextureManager_vftable_ImageUpdateSync, this)), RenderThreadId(renderThreadId), pRTCommandQueue(commandQueue), pTextureCache(textureCache)
        {
            pLocks = *new (this) TextureManagerLocks(this);
        }
    }
}
}   // namespace ns_Scaleform_Render_TextureManager_ctor
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142137fe0
namespace ns_Scaleform_Render_SubImage_dtor {
void Scaleform_RefCountImplCore_dtor(void* object);

namespace Scaleform {

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const void* info);
    virtual void* Alloc(size_t size, size_t align, const void* info);
    virtual void* Realloc(void* p, size_t newSize);
    virtual void Free(void* p);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class C>
class AtomicPtr {
public:
    C* Exchange_NoSync(C* p) { return (C*)_InterlockedExchangePointer((void**)&pObject, p); }
    C* pObject;
};

template <class C>
class Ptr {
public:
    ~Ptr() { if (pObject) pObject->Release(); }
    C* pObject;
};

namespace Render {

struct Matrix2F {
    float M[2][4];
};

class Texture {
public:
    virtual ~Texture();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void ImageLost();
    void Scaleform_RefCountImpl_Release();
};

class __declspec(novtable) ImageBase {
public:
    virtual ~ImageBase() { Scaleform_RefCountImplCore_dtor(this); }
    virtual void AddRef();
    virtual void Release();
    int RefCount;
};

class Image : public ImageBase {
public:
    __forceinline virtual ~Image()
    {
        Texture* ptexture = pTexture.Exchange_NoSync(0);
        if (ptexture)
        {
            ptexture->ImageLost();
            ptexture->Scaleform_RefCountImpl_Release();
        }
        if (pInverseMatrix)
            Scaleform_Memory_pGlobalHeap->Free(pInverseMatrix);
    }

    mutable AtomicPtr<Texture> pTexture;
    void* pUpdateSync;
    Matrix2F* pInverseMatrix;
};

class __declspec(novtable) SubImage : public Image {
public:
    virtual ~SubImage();

    Ptr<Image> pImage;
    unsigned long SubRect[4];
};

// src: PC_PDB_2019 0x142137fe0 (Scaleform/Render/Render_Image.cpp)
SubImage::~SubImage()
{
}

}
}
}   // namespace ns_Scaleform_Render_SubImage_dtor

// @f4 0x1421380b0  Scaleform/render/Render_Image.cpp:1527
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_TextureManager_dtor {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::TextureManager vftables (unnamed in the symbol map)
extern const void* const Scaleform_Render_TextureManager_vftable_RefCountBase[];
extern const void* const Scaleform_Render_TextureManager_vftable_ImageUpdateSync[];
// Scaleform::Render::ImageUpdateSync vftable (unnamed in the symbol map)
extern const void* const Scaleform_Render_ImageUpdateSync_vftable[];
// Scaleform::RefCountImplCore::~RefCountImplCore (unnamed in the symbol map)
void Scaleform_RefCountImplCore_dtor(void* pthis);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
        virtual void VirtualSlot13();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info);
    };

    // Memory::pGlobalHeap
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    template <class T, int SID>
    struct AllocatorLH
    {
        static void* Alloc(const void* pheapAddr, UPInt size)
        {
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, AllocInfo(SID));
        }
        static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
        static void Construct(T* p, const T& src) { ::new (p) T(src); }
        static bool IsMovable() { return true; }
        static void Destruct(T* p) { p->~T(); }
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    struct ArrayDefaultPolicy
    {
        enum { Granularity = 4 };

        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }
        bool NeverShrinking() const { return false; }

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;
        typedef Allocator AllocatorType;

        void Reserve(const void* pheapAddr, UPInt newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
                return;
            if (newCapacity == 0)
            {
                if (Data)
                {
                    Allocator::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                UPInt gran = SizePolicy::Granularity;
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                {
                    if (Allocator::IsMovable())
                    {
                        Data = static_cast<T*>(Allocator::Realloc(Data, sizeof(T) * newCapacity));
                    }
                    else
                    {
                        T* newData = static_cast<T*>(Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity));
                        UPInt i, s;
                        s = (Size < newCapacity) ? Size : newCapacity;
                        for (i = 0; i < s; ++i)
                        {
                            Allocator::Construct(&newData[i], Data[i]);
                            Allocator::Destruct(&Data[i]);
                        }
                        for (i = s; i < Size; ++i)
                            Allocator::Destruct(&Data[i]);
                        Allocator::Free(Data);
                        Data = newData;
                    }
                }
                else
                    Data = static_cast<T*>(Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity));
                Policy.SetCapacity(newCapacity);
            }
        }

        void ResizeNoConstruct(UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                Allocator::DestructArray(Data + newSize, oldSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(this, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(this, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        ~ArrayDataBase()
        {
            Allocator::DestructArray(Data, Size);
            Allocator::Free(Data);
        }

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        void Resize(UPInt newSize) { this->ResizeNoConstruct(newSize); }
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        ValueType& operator[](UPInt index) { return Data.Data[index]; }
        __forceinline void Clear() { Data.Resize(0); }

        void RemoveAt(UPInt index)
        {
            if (Data.Size == 1)
            {
                Clear();
            }
            else
            {
                ArrayData::AllocatorType::Destruct(Data.Data + index);
                memmove(Data.Data + index, Data.Data + index + 1, (Data.Size - 1 - index) * sizeof(ValueType));
                --Data.Size;
            }
        }

        ArrayData Data;
    };
}

namespace Scaleform
{
    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
    {
    };

    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    template <class T, class B = T>
    class List
    {
    public:
        B* pPrev;
        B* pNext;
    };

    namespace Render
    {
        class ThreadCommandQueue;
        class Texture;
        class DepthStencilSurface;

        class TextureFormat
        {
        public:
            virtual ~TextureFormat();
        };

        class TextureCache : public RefCountVImpl
        {
        };

        class TextureManagerLocks : public RefCountVImpl
        {
        };

        class Image : public RefCountVImpl
        {
        };

        // stand-in: only the release (slot 2) is reached here
        class ImageUpdate
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void Release();
        };

        class ImageUpdateQueue
        {
        public:
            ~ImageUpdateQueue()
            {
                for (unsigned i = 0; i < Queue.GetSize(); i++)
                {
                    UPInt v = Queue[i];
                    if (v & 1)
                        ((ImageUpdate*)(v & ~(UPInt)1))->Release();
                    else
                        ((Image*)v)->Release();
                }
            }

            ArrayLH<UPInt> Queue;
        };

        // stand-in for RefCountBase<TextureManager,72>: its core destructor is out of line and unnamed
        class SF_NOVTABLE TextureManagerBase
        {
        public:
            virtual ~TextureManagerBase() { Scaleform_RefCountImplCore_dtor(this); }

            int RefCount;
        };

        // stand-in: its vftable is unnamed, so it is stored here by hand
        class SF_NOVTABLE ImageUpdateSync
        {
        public:
            virtual ~ImageUpdateSync() { *reinterpret_cast<const void* const**>(this) = Scaleform_Render_ImageUpdateSync_vftable; }
        };

        class SF_NOVTABLE TextureManager : public TextureManagerBase, public ImageUpdateSync
        {
        public:
            // stand-in for the ThreadCommand-derived service command (RefCountBase core only)
            class SF_NOVTABLE ServiceCommand
            {
            public:
                virtual ~ServiceCommand() { Scaleform_RefCountImplCore_dtor(this); }

                int RefCount;
                TextureManager* pManager;
            };

            virtual ~TextureManager();

            ServiceCommand ServiceCommandInstance;
            void* RenderThreadId;
            ThreadCommandQueue* pRTCommandQueue;
            Ptr<TextureCache> pTextureCache;
            Ptr<TextureManagerLocks> pLocks;
            ImageUpdateQueue ImageUpdates;
            ArrayLH<TextureFormat*> TextureFormats;
            List<Texture> Textures;
            List<Texture> TextureInitQueue;
            List<DepthStencilSurface> DepthStencilInitQueue;
        };

        // src: PC_PDB_2019 0x1421380b0
        TextureManager::~TextureManager()
        {
            *reinterpret_cast<const void* const**>(this) = Scaleform_Render_TextureManager_vftable_RefCountBase;
            *reinterpret_cast<const void* const**>(static_cast<ImageUpdateSync*>(this)) = Scaleform_Render_TextureManager_vftable_ImageUpdateSync;
            for (unsigned i = 0; i < TextureFormats.GetSize(); i++)
                delete TextureFormats[i];
            TextureFormats.Clear();
        }
    }
}
}   // namespace ns_Scaleform_Render_TextureManager_dtor
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142138b10
namespace ns_Scaleform_Render_TextureImage_scalar_deleting_dtor {
class MemoryHeap
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual void Unknown58();
    virtual void Free(void* memory);   // 0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class RefCountVImpl_Scaleform_RefCountImplCore_dtor
{
public:
    virtual ~RefCountVImpl_Scaleform_RefCountImplCore_dtor();

    void Scaleform_RefCountImpl_Release();   // Release

    uint64_t refCount;
};

namespace Render {

class Texture : public RefCountVImpl_Scaleform_RefCountImplCore_dtor
{
public:
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();       // 0x40
};

class Image : public RefCountVImpl_Scaleform_RefCountImplCore_dtor
{
public:
    virtual ~Image()
    {
        Texture* texture = (Texture*)_InterlockedExchange64((long long*)&pTexture, 0);
        if (texture) {
            texture->Slot8();
            texture->Scaleform_RefCountImpl_Release();
        }
        if (pData)
            Scaleform_Memory_pGlobalHeap->Free(pData);
    }

    Texture* pTexture;      // 0x10
    uint64_t pad18;
    void* pData;            // 0x20
};

class TextureImage : public Image
{
public:
    static void operator delete(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }

    void* Scaleform_Render_TextureImage_scalar_deleting_dtor(uint32_t flags);

    char pad28[0x18];
};

void* TextureImage::Scaleform_Render_TextureImage_scalar_deleting_dtor(uint32_t flags)
{
    this->Image::~Image();
    if (flags & 1)
        operator delete(this);
    return this;
}

}
}
}   // namespace ns_Scaleform_Render_TextureImage_scalar_deleting_dtor

// @f4 0x1421393c0  Scaleform/render/Render_Image.cpp:1174
namespace ns_Scaleform_Render_RawImage_Create {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Image.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Q14: volatile fields/methods copied verbatim from Scaleform GFx 4.3.28 (Kernel/SF_Atomic.h:664,719,733; Kernel/SF_RefCount.h:70).
// src: PC_PDB_2019 0x1421393c0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Max(const T a, const T b);
}}
namespace Scaleform {
struct AtomicOpsRawBase
{
    struct ReleaseSync {  };
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
    typedef LONG64      T;
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::ReleaseSync O_ReleaseSync;
    inline static void  Store_Release(volatile O_T* p, O_T val)  { O_ReleaseSync sync; (sync); *p = val; }
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<8> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_8ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static void  Store_Release(volatile C* p, C val)             { C2T_union u; u.c = val; Ops::Store_Release((PT)p, u.t); }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    volatile T  Value;
    explicit inline AtomicValueBase(T val)    { Ops::Store_Release(&Value, val); }
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
public:
    explicit inline AtomicPtr(T* val) : AtomicValueBase<T*>(val)   { }
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static MemoryHeap*  __stdcall GetGlobalHeap()                 { return Scaleform_Memory_pGlobalHeap; }
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    volatile int    RefCount;
public:
    inline RefCountImplCore() : RefCount(1) { }
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    AddRef();
};
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void      AddRef();
    virtual void      Release();
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
     void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; }            void operator delete(void *p, Scaleform::MemoryHeap*) ;
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size(T width, T height)     { SetSize(width, height); }
    inline Size(const Size<T> &sz)     { SetSize(sz.Width, sz.Height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform {
class FileConstants
{
};
}
namespace Scaleform { namespace Render {
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
ImageSize __stdcall  ImageSize_NextMipSize(ImageSize sz);
struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
    ImagePlane()
        : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) { }
    void        SetData(const ImageSize &sz, UPInt pitch, UPInt dataSize = 0, UByte* pdata = 0)
    {
        Width   = sz.Width;
        Height  = sz.Height;
        Pitch   = pitch;
        DataSize= dataSize;
        pData   = pdata;
    }
};
enum ImageUse
{
    ImageUse_Wrap            = 0x0001,
    ImageUse_GenMipmaps      = 0x0002,
    ImageUse_Update          = 0x0010,
    ImageUse_PartialUpdate   = 0x0020,
    ImageUse_MapSimThread    = 0x0040,
    ImageUse_MapRenderThread = 0x0080,
    ImageUse_Map_Mask        = ImageUse_MapSimThread | ImageUse_MapRenderThread,
    ImageUse_ReadOnly_Mask   = (ImageUse_Update|ImageUse_PartialUpdate|ImageUse_Map_Mask),
    ImageUse_InitOnly       = 0x0100,
    ImageUse_NoDataLoss     = ImageUse_InitOnly,
    ImageUse_RenderTarget    = 0x0400
};
class Palette
{
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    UByte       LevelCount;
    UInt16      RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
private:
    ImagePlane  Plane0;
    bool    allocPlanes(ImageFormat format, unsigned mipLevelCount, bool separateMipmaps = false);
public:
    ImageData()
        : Format(Image_None), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1),
          pPlanes(&Plane0) { }
    void    Clear();
    bool    Initialize(ImageFormat format, unsigned mipLevels,
                       bool separateMipmaps = false)
    {
        Clear();
        return allocPlanes(format, mipLevels, separateMipmaps);
    }
    void            SetPlane(unsigned plane, const ImageSize &sz, UPInt pitch,
                             UPInt dataSize = 0, UByte* pdata = 0)
    {
        pPlanes[plane].SetData(sz, pitch, dataSize, pdata);
    }
    static UPInt  __stdcall    GetFormatPitch(ImageFormat fmt, UInt32 width, unsigned plane = 0);
    static ImageSize __stdcall GetFormatPlaneSize(ImageFormat fmt, const ImageSize& sz, unsigned plane = 0);
    static UPInt  __stdcall    GetMipLevelSize(ImageFormat format, const ImageSize& sz, unsigned plane = 0);
    static UPInt  __stdcall    GetMipLevelsSize(ImageFormat format, const ImageSize& sz,
                                                 unsigned levels, unsigned plane = 0);
};
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class ImageUpdateSync
{
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
public:
    Image(Texture* ptexture = 0, ImageUpdateSync* psync = 0)
        : pTexture(ptexture), pUpdateSync(psync), pInverseMatrix(0)
    {
        if (ptexture)
            ptexture->AddRef();
    }
};
class RawImage : public Image
{
    ImageData Data;
public:
    static RawImage* __stdcall    Create(ImageFormat format, unsigned mipLevels,
                                          const ImageSize& size, unsigned use,
                                          MemoryHeap* pheap = 0,
                                          ImageUpdateSync* pupdateSync = 0);
};
}}
namespace Scaleform { namespace Render {
// @f4-second-body 0x14213a320
UPInt  ImageData::GetFormatPitch(ImageFormat fmt, UInt32 width, unsigned plane)
{
    switch(fmt & ImageFormat_Mask)
    {
    case Image_A8:
    case Image_P8:
    case Image_Y8_U2_V2:
    case Image_Y8_U2_V2_A8:
        (plane);
        return width;
    case Image_R8G8B8A8:
    case Image_B8G8R8A8:
        return width * 4;
    case Image_R8G8B8:
    case Image_B8G8R8:
        return (width * 3 + 3) & ~3;
    case Image_DXT1:
        return (8 * ((width+3) / 4));
    case Image_DXT5:
    case Image_DXT3:
    case Image_BC7:
        return (16 * ((width+3) / 4));
    case Image_PVRTC_RGB_2BPP:
    case Image_PVRTC_RGBA_2BPP:
            return width/4;
    case Image_PVRTC_RGB_4BPP:
    case Image_PVRTC_RGBA_4BPP:
    case Image_ETC1_RGB_4BPP:
    case Image_ETC2_RGB:
    case Image_ETC2_RGBA1:
    case Image_ATCIC:
            return width/2;
    case Image_ATCICA:
    case Image_ETC2_RGBA:
            return width;
    default:
        break;
    }
    return 0;
}
// @f4-second-body 0x14213a4b0
ImageSize  ImageData::GetFormatPlaneSize(ImageFormat fmt, const ImageSize& sz, unsigned plane)
{
    switch(fmt & ImageFormat_Mask)
    {
    case Image_Y8_U2_V2:
    case Image_Y8_U2_V2_A8:
        if ((plane == 1) || (plane == 2))
            return ImageSize(sz.Width / 2, sz.Height / 2);
        break;
    default:
        break;
    }
    return sz;
}
// @f4-second-body 0x14213a950
UPInt ImageData::GetMipLevelSize(ImageFormat format, const ImageSize& sz, unsigned plane)
{
    UPInt levelSize;
    unsigned fmt = unsigned(format) & ImageFormat_Mask;
    if (fmt == Image_DXT1)
        levelSize = Alg::Max<UInt32>(1u, (sz.Width+3) / 4) *
                    Alg::Max<UInt32>(1u, (sz.Height+3) / 4) * 8;
    else if ((fmt >= Image_DXT3 && fmt <= Image_BC7) ||(fmt >= Image_ATCICA && fmt <= Image_ATCICI))
        levelSize = Alg::Max<UInt32>(1u, (sz.Width+3) / 4) *
                    Alg::Max<UInt32>(1u, (sz.Height+3) / 4) * 16;
    else
        levelSize = GetFormatPitch(format, sz.Width, plane) * sz.Height;
    return levelSize;
}
// @f4-second-body 0x14213a9f0
UPInt  ImageData::GetMipLevelsSize(ImageFormat format, const ImageSize& sz,
                                   unsigned levels, unsigned plane)
{
    UPInt     levelsSize = 0;
    ImageSize size(sz);
    for(unsigned lv = levels; lv != 0; lv--)
    {
        levelsSize += ImageData::GetMipLevelSize(format, size, plane);
        size = ImageSize_NextMipSize(size);
    }
    return levelsSize;
}
RawImage* RawImage::Create(ImageFormat format, unsigned mipLevelCount,
                           const ImageSize& size, unsigned use,
                           MemoryHeap* pheap,
                           ImageUpdateSync* pupdateSync)
{
    if (!pheap)
        pheap = Memory::GetGlobalHeap();
    if (use & ImageUse_GenMipmaps)
    {
        if (mipLevelCount != 1)
        {
            return 0;
        }
    }
    RawImage* pimage = new(pheap) RawImage;
    if (!pimage)
    {
rawimage_create_memory_error:
        return 0;
    }
    if (!pimage->Data.Initialize(format, mipLevelCount))
    {
        pimage->Release();
        goto rawimage_create_memory_error;
    }
    pimage->Data.Use     = (UInt16) use;
    pimage->pUpdateSync  = pupdateSync;
    for (unsigned plane = 0; plane < pimage->Data.RawPlaneCount; plane++)
    {
        ImageSize planeSize= ImageData::GetFormatPlaneSize(format, size, plane);
        UPInt     pitch    = ImageData::GetFormatPitch(format, planeSize.Width, plane);
        UPInt     dataSize = ImageData::GetMipLevelsSize(format, planeSize,
                                                         mipLevelCount, plane);
        UByte*    pdata = (UByte*)Scaleform::Memory::AllocInHeap((pheap),(dataSize));
        if (!pdata)
        {
            pimage->Release();
            goto rawimage_create_memory_error;
        }
        pimage->Data.SetPlane(plane, planeSize, pitch, dataSize, pdata);
    }
    return pimage;
}
}}
}   // namespace ns_Scaleform_Render_RawImage_Create

// @f4 0x1421395e0  Scaleform/render/Render_Image.cpp:1067
namespace ns_Scaleform_Render_ImageSource_CreateCompatibleImage {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Image.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421395e0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Render {
class Color
{
};
}}
namespace Scaleform {
struct AtomicOpsRawBase
{
    struct FullSync {  };
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
    typedef LONG64      T;
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    T  Value;
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
public:
    inline T     ExchangeAdd_NoSync(T val)          { return Ops::ExchangeAdd_NoSync(&this->Value, val); }
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static MemoryHeap*  __stdcall GetGlobalHeap()                 { return Scaleform_Memory_pGlobalHeap; }
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    Release();
};
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void      AddRef();
    virtual void      Release();
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
     void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; }            void operator delete(void *p, Scaleform::MemoryHeap*) ;
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class ThreadCommand : public RefCountBase<ThreadCommand, Stat_Default_Mem>
{
};
}}
namespace Scaleform {
class FileConstants
{
};
}
namespace Scaleform { namespace Render {
class DepthStencilBuffer;
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
typedef Rect<UInt32> ImageRect;
struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
    ImagePlane()
        : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) { }
};
enum ImageUse
{
    ImageUse_Wrap            = 0x0001,
    ImageUse_GenMipmaps      = 0x0002,
    ImageUse_Update          = 0x0010,
    ImageUse_PartialUpdate   = 0x0020,
    ImageUse_MapSimThread    = 0x0040,
    ImageUse_MapRenderThread = 0x0080,
    ImageUse_Map_Mask        = ImageUse_MapSimThread | ImageUse_MapRenderThread,
    ImageUse_ReadOnly_Mask   = (ImageUse_Update|ImageUse_PartialUpdate|ImageUse_Map_Mask),
    ImageUse_InitOnly       = 0x0100,
    ImageUse_NoDataLoss     = ImageUse_InitOnly,
    ImageUse_RenderTarget    = 0x0400
};
class Palette
{
    mutable AtomicInt<int> RefCount;
public:
    void Release()  { if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0) Scaleform::Memory::Free((this)); }
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    UByte       LevelCount;
    UInt16      RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
    enum {
        Flag_SeparateMipmaps  = 0x01,
        Flag_AllocPlanes      = 0x02,
        Flag_LocalHeap        = 0x04,
        Flag_ImageMapped      = 0x10
    };
private:
    ImagePlane  Plane0;
    void    freePlanes();
public:
    ImageData()
        : Format(Image_None), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1),
          pPlanes(&Plane0) { }
    ~ImageData()
    {
        freePlanes();
    }
    ImageData& operator=(const ImageData& rhs);
};
class ImageBase;
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class DepthStencilSurface : public RefCountBase<DepthStencilSurface, StatRender_TextureManager_Mem>, public ListNode<DepthStencilSurface>
{
};
class ImageUpdateSync
{
};
class MemoryManager ;
class TextureManager : public RefCountBase<TextureManager, StatRender_TextureManager_Mem>,
                       public ImageUpdateSync
{
public:
    virtual Texture*        CreateTexture(ImageFormat format, unsigned mipLevels,
                                          const ImageSize& size,
                                          unsigned use, ImageBase* pimage = 0,
                                          MemoryManager* mmanager = 0) = 0;
    virtual unsigned        GetTextureFormatSupport() const ;
    virtual unsigned        GetTextureUseCaps(ImageFormat format) = 0;
    virtual bool            IsNonPow2Supported(ImageFormat, UInt16) ;
    virtual DepthStencilSurface* CreateDepthStencilSurface(const ImageSize& size,
                                                           MemoryManager* manager = 0) = 0;
    virtual DepthStencilBuffer* CreateDSBuffer(const ImageSize& size,
                                               MemoryManager* manager = 0);
    virtual bool             CanCreateTextureCurrentThread() const ;
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
public:
    enum ImageType
    {
        Type_ImageBase,
        Type_Image,
        Type_RawImage,
        Type_GradientImage,
        Type_TextureImage,
        Type_SubImage,
        Type_DrawableImage,
        Type_Other
    };
    virtual ImageType       GetImageType() const  ;
    virtual ImageFormat     GetFormat() const   = 0;
    virtual ImageSize       GetSize() const     = 0;
    virtual ImageRect       GetRect() const ;
    virtual unsigned        GetMipmapCount() const = 0;
    typedef void (__stdcall *  CopyScanlineFunc)(UByte* pd, const UByte* ps, UPInt size,
                                                  Palette* psrcColorMap, void* arg);
    static void __stdcall  CopyScanlineDefault(UByte* pd, const UByte* ps,
                                                UPInt size, Palette*, void*);
    virtual bool    Decode(ImageData* pdest, CopyScanlineFunc copyScanline = CopyScanlineDefault,
                           void* arg = 0) const;
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
};
struct ImageCreateArgs
{
    unsigned          Use;
    MemoryHeap*       pHeap;
    TextureManager*   pManager;
    ImageUpdateSync*  pUpdateSync;
    ImageFormat       Format;
    ImageUpdateSync* GetUpdateSync() const { return pUpdateSync ? pUpdateSync : pManager; }
};
class ImageSource : public ImageBase
{
public:
    virtual Image* CreateCompatibleImage(const ImageCreateArgs& args);
};
class RawImage : public Image
{
    ImageData Data;
public:
    static RawImage* __stdcall    Create(ImageFormat format, unsigned mipLevels,
                                          const ImageSize& size, unsigned use,
                                          MemoryHeap* pheap = 0,
                                          ImageUpdateSync* pupdateSync = 0);
    bool                    GetImageData(ImageData* pdata);
};
class TextureImage : public Image
{
    ImageFormat Format;
    ImageSize   Size;
public:
    TextureImage(ImageFormat format, const ImageSize& size, unsigned use,
                 Texture* ptexture = 0, ImageUpdateSync* psync = 0);
    virtual ImageFormat     GetFormat() const       ;
    virtual ImageSize       GetSize() const         ;
    virtual unsigned        GetMipmapCount() const  ;
};
}}
namespace Scaleform { namespace Render {
// @f4-second-body 0x14213d880
void    ImageData::freePlanes()
{
    if (Flags & Flag_AllocPlanes)
    {
        Flags &= ~Flag_AllocPlanes;
        Scaleform::Memory::Free((pPlanes));
    }
    pPlanes = &Plane0;
}
Image* ImageSource::CreateCompatibleImage(const ImageCreateArgs& args)
{
    ImageFormat       format = (args.Format == Render::Image_None) ? GetFormat() : args.Format;
    ImageUpdateSync*  updateSync = args.GetUpdateSync();
    MemoryHeap*       heap = args.pHeap ? args.pHeap : Memory::GetGlobalHeap();
    unsigned imageUse = args.Use;
    unsigned mipmapCount = GetMipmapCount();
    if (mipmapCount > 1)
        imageUse &= (~ImageUse_GenMipmaps);
    if (args.pManager)
    {
        unsigned textureCaps = args.pManager->GetTextureUseCaps(format);
        if ((args.Use & ImageUse_Map_Mask) == (args.Use & textureCaps & ImageUse_Map_Mask))
        {
            if ((textureCaps & ImageUse_NoDataLoss))
            {
                if ( args.pManager->CanCreateTextureCurrentThread() )
                {
                    unsigned textureUse = imageUse|ImageUse_InitOnly;
                    Ptr<Texture> ptexture =
                        *args.pManager->CreateTexture(format, mipmapCount, GetSize(),
                        textureUse, this);
                    if (ptexture)
                    {
                        return new(heap)
                            TextureImage(format, GetSize(), textureUse, ptexture, updateSync);
                    }
                    return 0;
                }
                else
                {
                    imageUse |= ImageUse_InitOnly;
                }
            }
        }
    }
    RawImage* rawImage = RawImage::Create(format, mipmapCount, GetSize(), imageUse,
                                          heap, updateSync);
    if (!rawImage) return 0;
    ImageData rawData;
    rawImage->GetImageData(&rawData);
    if (!Decode(&rawData, &Image::CopyScanlineDefault))
    {
        rawImage->Release();
        return 0;
    }
    return rawImage;
}
// @f4-second-body 0x14213a530
bool RawImage::GetImageData(ImageData* pdata)
{
    *pdata = Data;
    return true;
}
}}
}   // namespace ns_Scaleform_Render_ImageSource_CreateCompatibleImage

// @f4 0x14213b770  Scaleform/render/Render_Image.cpp:1755
namespace ns_Scaleform_Render_Texture_LoseManager {
struct CriticalSectionData
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSectionData* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSectionData* section);

namespace Scaleform
{
    class Lock
    {
    public:
        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        CriticalSectionData cs;
    };

    template <class C>
    class Ptr
    {
    public:
        C* operator->() const { return pObject; }

        C* pObject;
    };

    template <class T>
    class ListNode
    {
    public:
        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            pPrev = pNext = reinterpret_cast<T*>(~static_cast<uintptr_t>(0));
        }

        T* pPrev;  // +0x10 in the texture
        T* pNext;  // +0x18 in the texture
    };

    namespace Render
    {
        class TextureManager;
        class MappedTextureBase;
        class TextureFormat;

        class TextureManagerLocks
        {
        public:
            virtual ~TextureManagerLocks();

            volatile int RefCount;           // +0x08
            TextureManager* pManager;        // +0x10
            Lock TextureMutex;               // +0x18
        };

        class ImageBase
        {
        public:
            virtual ~ImageBase();
            virtual void VSlot01();
            virtual void VSlot02();
            virtual void VSlot03();
            virtual void VSlot04();
            virtual void VSlot05();
            virtual void VSlot06();
            virtual void VSlot07();
            virtual void VSlot08();
            virtual void VSlot09();
            virtual void VSlot10();
            virtual void VSlot11();
            virtual void VSlot12();
            virtual void VSlot13();
            virtual void VSlot14();
            virtual void VSlot15();
            virtual void VSlot16();
            virtual void VSlot17();
            virtual void VSlot18();
            virtual void VSlot19();
            virtual void VSlot20();
            virtual void VSlot21();
            virtual void VSlot22();
            virtual void VSlot23();
            virtual void TextureLost(unsigned int reason);
        };

        class TextureRefCount
        {
        public:
            virtual ~TextureRefCount();

            volatile int RefCount;  // +0x08
        };

        class Texture : public TextureRefCount, public ListNode<Texture>
        {
        public:
            enum CreateState
            {
                State_InitPending,
                State_InitFailed,
                State_Valid,
                State_Dead,
                State_Lost
            };

            virtual void VSlot01();
            virtual void VSlot02();
            virtual void VSlot03();
            virtual void VSlot04();
            virtual void VSlot05();
            virtual void VSlot06();
            virtual void VSlot07();
            virtual void VSlot08();
            virtual void VSlot09();
            virtual void VSlot10();
            virtual void ReleaseHWTextures(bool staging);
            virtual void LoseManager();

            Ptr<TextureManagerLocks> pManagerLocks;  // +0x20
            ImageBase* pImage;                       // +0x28
            uint32_t ImgWidth;                       // +0x30
            uint32_t ImgHeight;                      // +0x34
            CreateState State;                       // +0x38
            uint8_t MipLevels;                       // +0x3c
            uint8_t TextureCount;                    // +0x3d
            uint16_t Use;                            // +0x3e
            uint8_t TextureFlags;                    // +0x40
            MappedTextureBase* pMap;                 // +0x48
            const TextureFormat* pFormat;            // +0x50
            unsigned long textureID;                 // +0x58
        };

        // src: PC_PDB_2019 0x14213b770
        void Texture::LoseManager()
        {
            Lock::Locker lock(&pManagerLocks->TextureMutex);
            RemoveNode();
            pPrev = 0;
            pNext = 0;
            ReleaseHWTextures(true);
            State = State_Lost;
            pFormat = 0;
            ImageBase* image = pImage;
            if (image)
            {
                pImage = 0;
                image->TextureLost(0);
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Texture_LoseManager

// @f4 0x14213b810  Scaleform/render/Render_Image.cpp:1780
namespace ns_Scaleform_Render_Texture_LoseTextureData {
namespace Scaleform {

class Lock {
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    class Locker {
    public:
        Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }

        Lock* pLock;
    };

    CRITICAL_SECTION cs;
};

template <class C>
class Ptr {
public:
    C* operator->() const { return pObject; }

    C* pObject;
};

namespace Render {

class TextureManager;

class TextureManagerLocks {
public:
    virtual ~TextureManagerLocks();

    int RefCount;
    TextureManager* pManager;
    Lock TextureMutex;
};

class ImageBase {
public:
    // Image type 6 is the drawable image (the only type whose texture data is unmapped here).
    enum ImageType {
        Type_DrawableImage = 6,
    };
    enum TextureLossReason {
        TLR_ManagerDestroyed = 0,
        TLR_DeviceLost = 1,
    };

    virtual ~ImageBase();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual ImageType GetImageType() const;
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void TextureLost(TextureLossReason reason);
};

class DrawableImage : public ImageBase {
protected:
    void unmapTextureRT();

    friend class Texture;
};

class MappedTextureBase;

class Texture {
public:
    enum CreateState {
        State_Lost = 3,
    };

    virtual ~Texture();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void ReleaseHWTextures(bool staging);
    virtual void LoseTextureData();

    int RefCount;
    Texture* pPrev;
    Texture* pNext;
    Ptr<TextureManagerLocks> pManagerLocks;
    ImageBase* pImage;
    unsigned long ImgSizeWidth;
    unsigned long ImgSizeHeight;
    CreateState State;
    unsigned char MipLevels;
    unsigned char TextureCount;
    unsigned short Use;
    unsigned char TextureFlags;
    MappedTextureBase* pMap;
};

// src: PC_PDB_2019 0x14213b810
void Texture::LoseTextureData() {
    if (pImage && pImage->GetImageType() == ImageBase::Type_DrawableImage) {
        static_cast<DrawableImage*>(pImage)->unmapTextureRT();
    }

    Lock::Locker lock(&pManagerLocks->TextureMutex);
    ReleaseHWTextures(false);
    State = State_Lost;
    if (pImage) {
        pImage->TextureLost(ImageBase::TLR_DeviceLost);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Texture_LoseTextureData

// @f4 0x14213d3d0  Scaleform/render/Render_Image.cpp:1535
namespace ns_Scaleform_Render_TextureManager_UpdateImage_Image {
namespace Scaleform {

class Mutex
{
public:
    void DoLock();
    void Unlock();

    class Locker
    {
    public:
        Locker(Mutex* m) : pMutex(m) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
        Mutex* pMutex;
    };
};

namespace Render {

class Image;

class TextureManagerLocks
{
public:
    char pad[0x40];
    Mutex ImageLock;            // 0x40
};

class ImageUpdateQueue
{
public:
    void Add(Image* pimage);
};

class ImageUpdateSync
{
public:
    virtual void v0();
    virtual void v1();
};

class TextureManager : public ImageUpdateSync
{
public:
    virtual void UpdateImage(Image* pimage);

    char pad[0x30];
    TextureManagerLocks* pLocks;        // 0x38
    ImageUpdateQueue ImageUpdates;      // 0x40
};

// src: PC_PDB_2019 0x14213d3d0
void TextureManager::UpdateImage(Image* pimage)
{
    Mutex::Locker locker(&pLocks->ImageLock);
    ImageUpdates.Add(pimage);
}

} }
}   // namespace ns_Scaleform_Render_TextureManager_UpdateImage_Image

// @f4 0x14213d420  Scaleform/render/Render_Image.cpp:1541
namespace ns_Scaleform_Render_TextureManager_UpdateImage_ImageUpdate {
namespace Scaleform {

class Mutex
{
public:
    void DoLock();
    void Unlock();

    class Locker
    {
    public:
        Locker(Mutex* m) : pMutex(m) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
        Mutex* pMutex;
    };
};

namespace Render {

class ImageUpdate;

class TextureManagerLocks
{
public:
    char pad[0x40];
    Mutex ImageLock;            // 0x40
};

class ImageUpdateQueue
{
public:
    void Add(ImageUpdate* pimage);
};

class ImageUpdateSync
{
public:
    virtual void v0();
    virtual void v1();
};

class TextureManager : public ImageUpdateSync
{
public:
    virtual void UpdateImage(ImageUpdate* pimage);

    char pad[0x30];
    TextureManagerLocks* pLocks;        // 0x38
    ImageUpdateQueue ImageUpdates;      // 0x40
};

// src: PC_PDB_2019 0x14213d420
void TextureManager::UpdateImage(ImageUpdate* pupdate)
{
    Mutex::Locker locker(&pLocks->ImageLock);
    ImageUpdates.Add(pupdate);
}

} }
}   // namespace ns_Scaleform_Render_TextureManager_UpdateImage_ImageUpdate

// @f4 0x14213da40  Scaleform/render/Render_Image.cpp:1671
namespace ns_Scaleform_Render_TextureManager_postCreateDepthStencilSurface {
// src: PC_PDB_2019 0x14213da40
// Scaleform::Render::TextureManager::postCreateDepthStencilSurface hands a freshly created
// depth-stencil surface to the render thread: when this thread may create textures the
// surface is initialised right away, otherwise it goes on the depth-stencil init queue and
// the call waits until the render thread has initialised it.

namespace Scaleform
{
    class Mutex
    {
    public:
        void DoLock();
        void Unlock();

        void*       m_ownerThread;   // 0x00
        int         m_lockCount;     // 0x08
        int         m_unused;        // 0x0c

        class Locker
        {
        public:
            Locker(Mutex* pmutex);
            ~Locker();

            Mutex* pMutex;
        };
    };

    class WaitCondition
    {
    public:
        bool Wait(Mutex* pmutex, unsigned int timeout);

        void* m_event[2];
    };
}

namespace Scaleform { namespace Render {

    class TextureManager;
    class DepthStencilSurface;

    // Node of the intrusive queues; a surface's node is at +0x10, the manager's queue root
    // is a plain node whose address is the end marker of the queue.
    struct ListNode
    {
        ListNode* pPrev;    // 0x00
        ListNode* pNext;    // 0x08
    };

    class DepthStencilSurface
    {
    public:
        virtual ~DepthStencilSurface();                            // slot 0
        virtual TextureManager* GetTextureManager() const;         // slot 1
        virtual void GetSize(void* psize) const;                   // slot 2
        virtual bool Initialize() = 0;                             // slot 3

        unsigned int RefCount;      // 0x08
        unsigned int RefCountPad;   // 0x0c
        ListNode     Node;          // 0x10
        void*        pManagerLocks; // 0x20
        unsigned int State;         // 0x28
        unsigned int Size[2];       // 0x2c
    };

    class TextureManagerLocks
    {
    public:
        char Reserved[0x40];                                  // 0x00
        Scaleform::Mutex TextureMutex;                        // 0x40
        char Reserved2[0x68 - 0x40 - sizeof(Scaleform::Mutex)];
        Scaleform::WaitCondition InitCondition;               // 0x68
    };

    class ThreadCommandQueue
    {
    public:
        virtual void Unused0();
        virtual void SendCommands(void* pcommand);            // slot 1
    };

    class Texture
    {
    public:
        virtual ~Texture();
    };

    class TextureManager
    {
    public:
        virtual void Unused0();
        virtual Texture* CreateTexture();
        virtual void Unused2();
        virtual unsigned int GetTextureUseCaps();
        virtual void Unused4();
        virtual DepthStencilSurface* CreateDepthStencilSurface();
        virtual void Unused6();
        virtual bool CanCreateTextureCurrentThread() const;     // slot 7
        virtual void Unused8();
        virtual void Unused9();
        virtual void Unused10();
        virtual void Unused11();
        virtual void Unused12();
        virtual void Unused13();
        virtual void Unused14();
        virtual void Unused15();
        virtual void ProcessTextureKillList();                  // slot 16
        virtual void ProcessInitTextures();                     // slot 17

    protected:
        DepthStencilSurface* postCreateDepthStencilSurface(DepthStencilSurface* pdss);

    private:
        char                UnusedBase[0x10];                   // 0x08
        void*               ServiceCommandInstance[3];          // 0x18
        void*               RenderThreadId;                     // 0x30
        ThreadCommandQueue* pRTCommandQueue;                    // 0x38
        void*               pTextureCache;                      // 0x40
        TextureManagerLocks* pLocks;                            // 0x48
        char                ImageUpdates[0x18];                 // 0x50
        char                TextureFormats[0x18];               // 0x68
        char                Textures[0x10];                     // 0x80
        ListNode            DepthStencilInitQueueRoot;          // 0x90
        DepthStencilSurface* DepthStencilInitQueueLast;         // 0xa0
        char                UnusedTail[0x08];                   // 0xa8
    };

    DepthStencilSurface* TextureManager::postCreateDepthStencilSurface(DepthStencilSurface* pdss)
    {
        if (!pdss)
            return 0;

        TextureManagerLocks* pLocks = this->pLocks;
        Mutex::Locker locker(&pLocks->TextureMutex);

        if (CanCreateTextureCurrentThread())
        {
            ProcessTextureKillList();
            ProcessInitTextures();
            pdss->Initialize();
        }
        else
        {
            // Append the surface to the depth-stencil init queue.
            pdss->Node.pPrev = (ListNode*)DepthStencilInitQueueLast;
            pdss->Node.pNext = &DepthStencilInitQueueRoot;
            DepthStencilInitQueueLast->Node.pNext = (ListNode*)pdss;
            DepthStencilInitQueueLast = pdss;

            // Ask the render thread to process the queue; the manager's queue pointer is
            // read here because the render thread can replace it.
            ThreadCommandQueue*& pCommandQueue = pRTCommandQueue;
            if (pCommandQueue)
            {
                this->pLocks->TextureMutex.Unlock();
                pCommandQueue->SendCommands(ServiceCommandInstance);
                this->pLocks->TextureMutex.DoLock();
            }

            while (pdss->State == 0)
                this->pLocks->InitCondition.Wait(&this->pLocks->TextureMutex, 0xFFFFFFFF);
        }

        return pdss;
    }

}}

namespace Scaleform
{
    inline Mutex::Locker::Locker(Mutex* pmutex)
    {
        pMutex = pmutex;
        pMutex->DoLock();
    }

    inline Mutex::Locker::~Locker()
    {
        pMutex->Unlock();
    }
}
}   // namespace ns_Scaleform_Render_TextureManager_postCreateDepthStencilSurface

// @f4 0x14213db50  Scaleform/render/Render_Image.cpp:1613
namespace ns_Scaleform_Render_TextureManager_postCreateTexture {
// src: PC_PDB_2019 0x14213db50 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (DoLock, Unlock, Locker)
    class Mutex
    {
    public:
        class Locker
        {
        public:
            Locker(Mutex* mutex)
            {
                pMutex = mutex;
                pMutex->DoLock();
            }
            ~Locker() { pMutex->Unlock(); }

            Mutex* pMutex;
        };

        void DoLock();
        void Unlock();

        uint8_t unknown000[0x28];
    };

    // src: PDB 1.10.155 (Wait)
    class WaitCondition
    {
    public:
        bool Wait(Mutex* pmutex, unsigned int delay = 0xffffffff);
    };

    // src: PDB 1.10.155 (slot 0, Release)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void Scaleform_RefCountImpl_Release();   // RefCountImpl::Release (src: PDB 1.10.155)

        uint8_t unknown008[0x8];
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T> class Ptr;

    namespace Render
    {
        // src: PDB 1.10.155 (ImageType, slots)
        class ImageBase
        {
        public:
            enum ImageType
            {
                Type_ImageBase = 0,
                Type_Image = 1,
                Type_RawImage = 2
            };

            virtual ~ImageBase();
            virtual void AddRef();
            virtual void Release();
            virtual ImageType GetImageType() const;
        };

        class Image : public ImageBase
        {
        };

        // src: PDB 1.10.155 (freeData)
        class RawImage : public Image
        {
        public:
            void freeData();
        };

        // src: PDB 1.10.155 (ImageUse value)
        enum ImageUse
        {
            ImageUse_NoDataLoss = 0x100
        };

        class TextureManagerLocks;

        // src: PDB 1.10.155 (bases, CreateState, slots, members)
        class Texture : public RefCountImpl, public ListNode<Texture>
        {
        public:
            enum CreateState
            {
                State_InitPending = 0,
                State_InitFailed = 1,
                State_Valid = 2
            };

            virtual bool Initialize() = 0;
            virtual bool IsValid() const = 0;

            void Release() { Scaleform_RefCountImpl_Release(); }

            uint8_t unknown020[0x8];
            ImageBase* pImage;
            uint8_t unknown030[0x8];
            CreateState State;
        };

        // src: PDB 1.10.155 (members)
        class TextureManagerLocks
        {
        public:
            uint8_t unknown000[0x40];
            Mutex TextureMutex;
            WaitCondition TextureInitWC;
        };

        class ThreadCommand
        {
            uint8_t unknown000[0x18];
        };

        // src: PDB 1.10.155 (slot)
        class ThreadCommandQueue
        {
        public:
            virtual ~ThreadCommandQueue();
            virtual void PushThreadCommand(ThreadCommand* command) = 0;
        };
    }

    // src: PDB 1.10.155 (member, operator->)
    template <>
    class Ptr<Render::TextureManagerLocks>
    {
    public:
        Render::TextureManagerLocks* operator->() const { return pObject; }

        Render::TextureManagerLocks* pObject;
    };

    template <class T, class B> class List;

    // src: PDB 1.10.155 (member, PushBack)
    template <>
    class List<Render::Texture, Render::Texture>
    {
    public:
        void PushBack(Render::Texture* p)
        {
            p->pPrev = Root.pPrev;
            p->pNext = (Render::Texture*)&Root;
            Root.pPrev->pNext = p;
            Root.pPrev = p;
        }

        ListNode<Render::Texture> Root;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (slots, members, ServiceCommand, postCreateTexture)
        class TextureManager
        {
        public:
            class ServiceCommand : public ThreadCommand
            {
            };

            virtual ~TextureManager();
            virtual void unknownVirtual008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknownVirtual030();
            virtual bool CanCreateTextureCurrentThread() const;
            virtual void unknownVirtual040();
            virtual void unknown048();
            virtual void unknownVirtual050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void processTextureKillList();
            virtual void processInitTextures();

            uint8_t unknown008[0x10];
            ServiceCommand ServiceCommandInstance;
            uint8_t unknown030[0x8];
            ThreadCommandQueue* pRTCommandQueue;
            uint8_t unknown040[0x8];
            Ptr<TextureManagerLocks> pLocks;
            uint8_t unknown050[0x30];
            List<Texture, Texture> Textures;
            List<Texture, Texture> TextureInitQueue;

        protected:
            Texture* postCreateTexture(Texture* ptexture, unsigned int use);
        };

        Texture* TextureManager::postCreateTexture(Texture* ptexture, unsigned int use)
        {
            if (!ptexture)
            {
                return 0;
            }
            if (!ptexture->IsValid())
            {
                ptexture->Release();
                return 0;
            }

            Mutex::Locker lock(&pLocks->TextureMutex);

            if (CanCreateTextureCurrentThread())
            {
                // finish the earlier requests before this one
                processTextureKillList();
                processInitTextures();

                if (ptexture->Initialize())
                {
                    Textures.PushBack(ptexture);
                }
            }
            else
            {
                // the render thread initializes it: hand it over and wait
                TextureInitQueue.PushBack(ptexture);

                pLocks->TextureMutex.Unlock();
                pRTCommandQueue->PushThreadCommand(&ServiceCommandInstance);
                pLocks->TextureMutex.DoLock();

                while (ptexture->State == Texture::State_InitPending)
                {
                    pLocks->TextureInitWC.Wait(&pLocks->TextureMutex);
                }
            }

            // drop the image unless its data has to be kept; a raw image frees its data too
            if (use & ImageUse_NoDataLoss)
            {
                if (ptexture->pImage && ptexture->pImage->GetImageType() == ImageBase::Type_RawImage)
                {
                    ((RawImage*)ptexture->pImage)->freeData();
                }
                ptexture->pImage = 0;
            }

            if (ptexture->State == Texture::State_InitFailed)
            {
                ptexture->pImage = 0;
                ptexture->Release();
                return 0;
            }

            return ptexture;
        }
    }
}
}   // namespace ns_Scaleform_Render_TextureManager_postCreateTexture
