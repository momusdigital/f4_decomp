#include "f4_common.h"

namespace Scaleform {

struct AllocInfo;

// A memory heap; only the allocation entry used here is named.
class MemoryHeap {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void* Alloc(size_t size, const AllocInfo* info = 0);
};

}

inline void* operator new(size_t size, Scaleform::MemoryHeap* heap)
{
    return heap->Alloc(size);
}

inline void operator delete(void*, Scaleform::MemoryHeap*)
{
}

namespace Scaleform {

// The root of the counted classes: starts with one reference.  The count is volatile in the library's own
// declaration (SF_RefCount.h:70).
class RefCountImplCore {
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();

    volatile int RefCount;
};

class String {
public:
    void operator=(const char* str);

    void* pData;
};

class StringLH : public String {
public:
    StringLH();

    using String::operator=;
};

template <class T>
class Ptr {
public:
    T* pObject;
};

// How an array grows.
struct ArrayDefaultPolicy {
    ArrayDefaultPolicy() : Capacity(0) {}

    size_t Capacity;
};

// The storage of an array.
template <class T, class SizePolicy>
struct ArrayDataBase {
    ArrayDataBase() : Data(0), Size(0), Policy() {}

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

// A growing array kept on the heap of its owner.
template <class T>
class ArrayLH {
public:
    ArrayDataBase<T, ArrayDefaultPolicy> Data;
};

}

// The virtual function table of AmpMovieObjectDesc; the shared symbols do not name it.
extern const void* const Scaleform_AmpMovieObjectDesc_vftable[];

namespace Scaleform {

// Stands for AmpMovieObjectDesc's own table: sets it where the compiler would.
class __declspec(novtable) AmpMovieObjectDescTable : public RefCountImplCore {
public:
    AmpMovieObjectDescTable() { *reinterpret_cast<const void* const**>(this) = Scaleform_AmpMovieObjectDesc_vftable; }
};

// A named node of the tree of display objects reported to the profiler.
class __declspec(novtable) AmpMovieObjectDesc : public AmpMovieObjectDescTable {
public:
    StringLH Name;
    ArrayLH<Ptr<AmpMovieObjectDesc> > Children;
};

namespace GFx {

// The shared data of a script string.
class ASStringNode {
public:
    void Release()
    {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    void* pLower;
    unsigned RefCount;
};

// A script string.
class ASString {
public:
    ~ASString() { pNode->Release(); }

    const char* ToCStr() const { return pNode->pData; }

    ASStringNode* pNode;
};

class DisplayObject {
public:
    ASString GetName() const;
};

class DisplayObjContainer : public DisplayObject {
public:
    void GetChildDescTree(AmpMovieObjectDesc* parent, MemoryHeap* heap) const;
};

// The movie a script root belongs to.
class MovieImpl {
public:
    void* unk00[10];
    DisplayObjContainer* pMainMovie;
};

class ASMovieRootBase {
public:
    virtual AmpMovieObjectDesc* GetDisplayObjectsTree(MemoryHeap* heap) const;

    int RefCount;
    MovieImpl* pMovieImpl;
};

namespace AS3 {

class MovieRoot : public ASMovieRootBase {
public:
    virtual AmpMovieObjectDesc* GetDisplayObjectsTree(MemoryHeap* heap) const;
};

// src: PC_PDB_2019 0x1420a5850
AmpMovieObjectDesc* MovieRoot::GetDisplayObjectsTree(MemoryHeap* heap) const
{
    AmpMovieObjectDesc* rootDesc = 0;
    DisplayObjContainer* root = pMovieImpl->pMainMovie;
    if (root) {
        rootDesc = new (heap) AmpMovieObjectDesc();
        rootDesc->Name = root->GetName().ToCStr();
        root->GetChildDescTree(rootDesc, heap);
    }
    return rootDesc;
}

}
}
}
