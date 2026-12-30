inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace Scaleform {

struct ArrayDefaultPolicy {};

template<class T, int SID>
struct AllocatorDH {};

template<class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;                   // +0x00
    unsigned __int64 Size;     // +0x08
    unsigned __int64 Capacity; // +0x10
    const void* pHeap;         // +0x18

    void ResizeNoConstruct(const void* pheap, unsigned __int64 newSize);

    void Resize(unsigned __int64 newSize) {
        unsigned __int64 oldSize = Size;
        ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize) {
            T* p = Data + oldSize;
            unsigned __int64 count = newSize - oldSize;
            for (unsigned __int64 i = 0; i < count; ++i) {
                if (p + i) {
                    new (p + i) T();
                }
            }
        }
    }

    T Pop();
};

namespace GFx {
namespace AS3 {

struct WeakProxy {
    unsigned int UseCount;
};

struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount; // +0x18
};

struct RefCountBaseGC {
    char pad00[0x20];
    unsigned int RefCount; // +0x20

    void AddRef() {
        RefCount = (RefCount + 1) & 0x8FBFFFFFu;
    }
};

class Value {
public:
    struct VU {
        void* V1;
        void* V2;
    };

    unsigned int Flags;     // +0x00
    unsigned int pad04;     // +0x04
    WeakProxy* pWeakProxy;  // +0x08
    VU value;               // +0x10

    Value() : Flags(0), pWeakProxy(0) {}

    __forceinline Value(const Value& other)
        : Flags(other.Flags)
        , pWeakProxy(other.pWeakProxy)
        , value(other.value)
    {
        other.AddRef();
    }

    int GetKind() const { return static_cast<int>(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void AddRef() const {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                ++pWeakProxy->UseCount;
            } else {
                AddRefInternal();
            }
        }
    }

    void AddRefInternal() const {
        switch (GetKind()) {
        case 10:
            ++static_cast<ASStringNode*>(value.V1)->RefCount;
            break;
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            if (value.V1) {
                static_cast<RefCountBaseGC*>(value.V1)->AddRef();
            }
            break;
        case 16:
        case 17:
            if (value.V2) {
                static_cast<RefCountBaseGC*>(value.V2)->AddRef();
            }
            break;
        default:
            break;
        }
    }
};

}
}

typedef ArrayDataBase<GFx::AS3::Value, AllocatorDH<GFx::AS3::Value, 2>, ArrayDefaultPolicy> ValueArray;

template<>
GFx::AS3::Value ValueArray::Pop() {
    GFx::AS3::Value r(Data[Size - 1]);
    Resize(Size - 1);
    return r;
}

}
