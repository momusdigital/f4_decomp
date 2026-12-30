#include "f4_common.h"
#include <new>
#include <string.h>

// src: PC_PDB_2019 0x142209ec0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method and enumerator names, layouts and template arguments of the stand-in types; unnamed virtual slots by offset)
namespace Scaleform
{
// src: PDB 1.10.155 (struct, member StatId, the constructor)
struct AllocInfo
{
    unsigned int StatId;

    AllocInfo(unsigned int stat, const char*, unsigned int) : StatId(stat) {}
};

// src: PDB 1.10.155 (class and its slots up to GetAllocHeap)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(unsigned __int64, void*) = 0;
    virtual void DestroyArena(unsigned __int64) = 0;
    virtual bool ArenaIsEmpty(unsigned __int64) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
    virtual void SetLimitHandler(void*) = 0;
    virtual void SetLimit(unsigned __int64) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(unsigned __int64, const AllocInfo*) = 0;
    virtual void* Alloc(unsigned __int64, unsigned __int64, const AllocInfo*) = 0;
    virtual void* Realloc(void*, unsigned __int64) = 0;
    virtual void Free(void*) = 0;
    virtual void* AllocAutoHeap(const void*, unsigned __int64, const AllocInfo*) = 0;
    virtual void* AllocAutoHeap(const void*, unsigned __int64, unsigned __int64, const AllocInfo*) = 0;
    virtual MemoryHeap* GetAllocHeap(const void*) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

// src: PDB 1.10.155 (class, Alloc, Realloc, Free)
class Memory
{
public:
    static void* Alloc(unsigned __int64 bytes, const AllocInfo& tag) { return Scaleform_Memory_pGlobalHeap->Alloc(bytes, &tag); }
    static void* Realloc(void* block, unsigned __int64 bytes) { return Scaleform_Memory_pGlobalHeap->Realloc(block, bytes); }
    static void Free(void* block) { return Scaleform_Memory_pGlobalHeap->Free(block); }
};

// src: PDB 1.10.155 (class template)
template <int Tag>
class NewOverrideBase
{
};

// src: PDB 1.10.155 (class template, member pObject)
template <class Elem>
class Ptr
{
protected:
    Elem* pObject;
};

// src: PDB 1.10.155 (class, member RefCount, the virtual destructor)
class RefCountNTSImplCore
{
protected:
    mutable int RefCount;

public:
    virtual ~RefCountNTSImplCore();
};

// src: PDB 1.10.155 (class, base)
class RefCountNTSImpl : public RefCountNTSImplCore
{
};

class WeakPtrProxy;

// src: PDB 1.10.155 (class, base, member pWeakProxy, the virtual destructor)
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy* pWeakProxy;

public:
    virtual ~RefCountWeakSupportImpl();
};

// src: PDB 1.10.155 (class template, base)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
};

// src: PDB 1.10.155 (class template, base)
template <class Subject, int StatTag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, StatTag>
{
};

// src: PDB 1.10.155 (struct, member Capacity, the constructors, the capacity rules)
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}

    unsigned __int64 GetMinCapacity() const { return 0; }
    unsigned __int64 GetGranularity() const { return 4; }
    bool NeverShrinking() const { return 0; }

    unsigned __int64 GetCapacity() const { return Capacity; }
    void SetCapacity(unsigned __int64 room) { Capacity = room; }

private:
    unsigned __int64 Capacity;
};

// src: PDB 1.10.155 (class template)
template <int StatTag>
class AllocatorBaseLH
{
};

// src: PDB 1.10.155 (class template, Alloc, Realloc, Free); Free lets a null block through
template <int StatTag>
class AllocatorBaseGH
{
public:
    enum { StatId = StatTag };

    static void* Alloc(const void*, unsigned __int64 bytes, const char*, unsigned)
    {
        return Memory::Alloc(bytes, AllocInfo(StatId, 0, 0));
    }
    static void* Realloc(void* block, unsigned __int64 bytes, const char*, unsigned)
    {
        return Memory::Realloc(block, bytes);
    }

    static void Free(void* block)
    {
        if (block)
            Memory::Free(block);
    }
};

// src: PDB 1.10.155 (class template, Construct, ConstructArray, Destruct, DestructArray, IsMovable)
template <class Elem>
class ConstructorMov
{
public:
    static void Construct(void* at) { ::new (at) Elem; }

    static void Construct(void* at, const Elem& from) { ::new (at) Elem(from); }

    static void ConstructArray(void* at, unsigned __int64 howMany)
    {
        Elem* item = static_cast<Elem*>(at);
        for (unsigned __int64 done = 0; done < howMany; ++done, ++item)
            Construct(item);
    }

    static void Destruct(Elem* at) { at->~Elem(); }

    static void DestructArray(Elem* at, unsigned __int64 howMany)
    {
        at += howMany - 1;
        for (unsigned __int64 done = 0; done < howMany; ++done, --at)
            at->~Elem();
    }

    static bool IsMovable() { return true; }
};

// src: PDB 1.10.155 (struct template, bases)
template <class Elem, int StatTag>
struct AllocatorLH : AllocatorBaseLH<StatTag>, ConstructorMov<Elem>
{
};

// src: PDB 1.10.155 (struct template, bases)
template <class Elem, int StatTag>
struct AllocatorGH : AllocatorBaseGH<StatTag>, ConstructorMov<Elem>
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy, the constructor, the destructor, GetCapacity,
// Reserve, ResizeNoConstruct); the element type's name is our own word
template <class Elem, class MemoryOps, class GrowthPolicy>
struct ArrayDataBase
{
    typedef Elem ItemType;

    ArrayDataBase()
        : Data(0), Size(0), Policy() {}

    ~ArrayDataBase()
    {
        MemoryOps::DestructArray(Data, Size);
        MemoryOps::Free(Data);
    }

    unsigned __int64 GetCapacity() const
    {
        return Policy.GetCapacity();
    }

    void Reserve(const void* heapHint, unsigned __int64 wanted)
    {
        if (Policy.NeverShrinking() && wanted < GetCapacity())
            return;

        if (wanted < Policy.GetMinCapacity())
            wanted = Policy.GetMinCapacity();

        if (wanted == 0)
        {
            if (Data)
            {
                MemoryOps::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            unsigned __int64 step = Policy.GetGranularity();
            wanted = (wanted + step - 1) / step * step;
            if (Data)
            {
                if (MemoryOps::IsMovable())
                {
                    Data = (Elem*)MemoryOps::Realloc(Data, sizeof(Elem) * wanted, "", 0);
                }
                else
                {
                    Elem* fresh = (Elem*)MemoryOps::Alloc(heapHint, sizeof(Elem) * wanted, "", 0);
                    unsigned __int64 at, kept;
                    kept = (Size < wanted) ? Size : wanted;
                    for (at = 0; at < kept; ++at)
                    {
                        MemoryOps::Construct(&fresh[at], Data[at]);
                        MemoryOps::Destruct(&Data[at]);
                    }
                    for (at = kept; at < Size; ++at)
                    {
                        MemoryOps::Destruct(&Data[at]);
                    }
                    MemoryOps::Free(Data);
                    Data = fresh;
                }
            }
            else
            {
                Data = (Elem*)MemoryOps::Alloc(heapHint, sizeof(Elem) * wanted, "", 0);
            }
            Policy.SetCapacity(wanted);
        }
    }

    void ResizeNoConstruct(const void* heapHint, unsigned __int64 length)
    {
        unsigned __int64 before = Size;

        if (length < before)
        {
            MemoryOps::DestructArray(Data + length, before - length);
            if (length < (Policy.GetCapacity() >> 1))
            {
                Reserve(heapHint, length);
            }
        }
        else if (length > Policy.GetCapacity())
        {
            Reserve(heapHint, length + (length >> 2));
        }
        Size = length;
    }

    Elem* Data;
    unsigned __int64 Size;
    GrowthPolicy Policy;
};

// src: PDB 1.10.155 (struct template, base, the constructor, Resize)
template <class Elem, class MemoryOps, class GrowthPolicy>
struct ArrayData : ArrayDataBase<Elem, MemoryOps, GrowthPolicy>
{
    ArrayData()
        : ArrayDataBase<Elem, MemoryOps, GrowthPolicy>() {}

    void Resize(unsigned __int64 length)
    {
        unsigned __int64 before = this->Size;
        ArrayDataBase<Elem, MemoryOps, GrowthPolicy>::ResizeNoConstruct(this, length);
        if (length > before)
            MemoryOps::ConstructArray(this->Data + before, length - before);
    }
};

// src: PDB 1.10.155 (class template, member Data, the constructor, GetSize, Resize, operator[] in both forms)
template <class Storage>
class ArrayBase
{
public:
    ArrayBase()
        : Data() {}

    unsigned __int64 GetSize() const { return Data.Size; }

    void Resize(unsigned __int64 length) { Data.Resize(length); }

    typename Storage::ItemType& operator[](unsigned __int64 position)
    {
        return Data.Data[position];
    }
    const typename Storage::ItemType& operator[](unsigned __int64 position) const
    {
        return Data.Data[position];
    }

protected:
    Storage Data;
};

// src: PDB 1.10.155 (class template, base, the constructor)
template <class Elem, int StatTag, class GrowthPolicy>
class Array : public ArrayBase<ArrayData<Elem, AllocatorGH<Elem, StatTag>, GrowthPolicy> >
{
public:
    Array()
        : ArrayBase<ArrayData<Elem, AllocatorGH<Elem, StatTag>, GrowthPolicy> >() {}
};

// src: PDB 1.10.155 (class template, base)
template <class Elem, int StatTag, class GrowthPolicy>
class ArrayLH : public ArrayBase<ArrayData<Elem, AllocatorLH<Elem, StatTag>, GrowthPolicy> >
{
};

namespace Render
{
class TreeNode;

// src: PDB 1.10.155 (class template, members, the constructors, SetPoint in both forms, the assignment)
template <class Coord>
class Point
{
public:
    Coord x;
    Coord y;

    Point() {}
    Point(Coord nx, Coord ny) { SetPoint(nx, ny); }
    Point(const Point<Coord>& other) { SetPoint(other); }

    void SetPoint(Coord nx, Coord ny)
    {
        x = nx;
        y = ny;
    }
    void SetPoint(const Point<Coord>& other) { SetPoint(other.x, other.y); }

    const Point<Coord>& operator=(const Point<Coord>& other)
    {
        SetPoint(other);
        return *this;
    }
};

// src: PDB 1.10.155 (class template, members)
template <class Coord>
class RectData
{
public:
    Coord x1, y1, x2, y2;
};

// src: PDB 1.10.155 (members; 16-byte alignment on the first member as the library declares it)
template <>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};

// src: PDB 1.10.155 (class template, base, Contains with a point)
template <class Coord>
class Rect : public RectData<Coord>
{
public:
    using RectData<Coord>::x1;
    using RectData<Coord>::y1;
    using RectData<Coord>::x2;
    using RectData<Coord>::y2;

    inline bool Contains(const Point<Coord>& where) const { return ((where.x <= x2) && (where.x >= x1) && (where.y <= y2) && (where.y >= y1)); }
};

// src: PDB 1.10.155 (class template, member)
template <class Coord>
class Matrix2x4Data
{
public:
    Coord M[2][4];
};

// src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
template <>
class Matrix2x4Data<float>
{
public:
    __declspec(align(16)) float M[2][4];
};

// src: PDB 1.10.155 (class template, base, the identity constructor, the copy constructor, SetMatrix, SetIdentity,
// SetInverse, Prepend, Invert, both Transform and both TransformByInverse forms, the assignment, operator*=)
template <class Coord>
class Matrix2x4 : public Matrix2x4Data<Coord>
{
public:
    inline Matrix2x4();
    inline Matrix2x4(const Matrix2x4& source);

    inline void SetMatrix(const Matrix2x4& source);
    void SetIdentity();
    void SetInverse(const Matrix2x4& source);

    Matrix2x4& Prepend(const Matrix2x4& first);
    inline Matrix2x4& Invert();

    void Transform(Point<Coord>* out, const Point<Coord>& from) const;
    inline Point<Coord> Transform(const Point<Coord>& from) const;

    void TransformByInverse(Point<Coord>* out, const Point<Coord>& from) const;
    inline Point<Coord> TransformByInverse(const Point<Coord>& from) const;

    inline const Matrix2x4& operator=(const Matrix2x4& source)
    {
        SetMatrix(source);
        return *this;
    }
    inline const Matrix2x4& operator*=(const Matrix2x4& first)
    {
        return Prepend(first);
    }
};

// the library defines these after the class template
// src: PDB 1.10.155 (function name)
template <class Coord>
inline Matrix2x4<Coord>::Matrix2x4()
{
    SetIdentity();
}

// src: PDB 1.10.155 (function name)
template <class Coord>
inline Matrix2x4<Coord>::Matrix2x4(const Matrix2x4<Coord>& source)
{
    SetMatrix(source);
}

// src: PDB 1.10.155 (function name)
template <class Coord>
inline void Matrix2x4<Coord>::SetMatrix(const Matrix2x4<Coord>& source)
{
    this->M[0][0] = source.M[0][0];
    this->M[0][1] = source.M[0][1];
    this->M[0][2] = source.M[0][2];
    this->M[0][3] = source.M[0][3];
    this->M[1][0] = source.M[1][0];
    this->M[1][1] = source.M[1][1];
    this->M[1][2] = source.M[1][2];
    this->M[1][3] = source.M[1][3];
}

// src: PC_PDB_2019 0x1420b1650 (function name)
template <class Coord>
inline Matrix2x4<Coord>& Matrix2x4<Coord>::Invert()
{
    SetInverse(Matrix2x4<Coord>(*this));
    return *this;
}

// src: PDB 1.10.155 (function name)
template <class Coord>
inline Point<Coord> Matrix2x4<Coord>::Transform(const Point<Coord>& from) const
{
    Point<Coord> to;
    Transform(&to, from);
    return to;
}

// src: PC_PDB_2019 0x1420d9c30 (function name)
template <class Coord>
inline Point<Coord> Matrix2x4<Coord>::TransformByInverse(const Point<Coord>& from) const
{
    Point<Coord> to;
    TransformByInverse(&to, from);
    return to;
}

// src: PDB 1.10.155 (function name)
// the identity: ones on the diagonal
template <class Coord>
void Matrix2x4<Coord>::SetIdentity()
{
    this->M[0][0] = 1.0f;
    this->M[0][1] = 0.0f;
    this->M[0][2] = 0.0f;
    this->M[0][3] = 0.0f;
    this->M[1][0] = 0.0f;
    this->M[1][1] = 1.0f;
    this->M[1][2] = 0.0f;
    this->M[1][3] = 0.0f;
}

// src: PC_PDB_2019 0x14204f140 (function name)
// first acts before this matrix when points are transformed
template <class Coord>
Matrix2x4<Coord>& Matrix2x4<Coord>::Prepend(const Matrix2x4<Coord>& first)
{
    Matrix2x4<Coord> was = *this;
    this->M[0][0] = was.M[0][0] * first.M[0][0] + was.M[0][1] * first.M[1][0];
    this->M[1][0] = was.M[1][0] * first.M[0][0] + was.M[1][1] * first.M[1][0];
    this->M[0][1] = was.M[0][0] * first.M[0][1] + was.M[0][1] * first.M[1][1];
    this->M[1][1] = was.M[1][0] * first.M[0][1] + was.M[1][1] * first.M[1][1];
    this->M[0][2] = this->M[1][2] = 0;
    this->M[0][3] = was.M[0][0] * first.M[0][3] + was.M[0][1] * first.M[1][3] + was.M[0][3];
    this->M[1][3] = was.M[1][0] * first.M[0][3] + was.M[1][1] * first.M[1][3] + was.M[1][3];
    return *this;
}

// src: PDB 1.10.155 (function name)
// the point through the matrix
template <class Coord>
void Matrix2x4<Coord>::Transform(Point<Coord>* out, const Point<Coord>& from) const
{
    out->x = this->M[0][0] * from.x + this->M[0][1] * from.y + this->M[0][3];
    out->y = this->M[1][0] * from.x + this->M[1][1] * from.y + this->M[1][3];
}

// src: PC_PDB_2019 0x1420d9c50 (function name)
template <class Coord>
void Matrix2x4<Coord>::TransformByInverse(Point<Coord>* out, const Point<Coord>& from) const
{
    Matrix2x4<Coord>(*this).Invert().Transform(out, from);
}

// src: PC_PDB_2019 0x1420cfec0 (function name)
template <class Coord>
void Matrix2x4<Coord>::SetInverse(const Matrix2x4& source)
{
    Coord cross = source.M[0][0] * source.M[1][1] - source.M[0][1] * source.M[1][0];
    if (cross == 0.0f)
    {
        // not invertible: the identity with the translation negated
        SetIdentity();
        this->M[0][3] = -source.M[0][3];
        this->M[1][3] = -source.M[1][3];
    }
    else
    {
        Coord inverse = 1.0f / cross;
        this->M[0][0] = source.M[1][1] * inverse;
        this->M[1][1] = source.M[0][0] * inverse;
        this->M[0][1] = -source.M[0][1] * inverse;
        this->M[1][0] = -source.M[1][0] * inverse;

        this->M[0][3] = -(this->M[0][0] * source.M[0][3] + this->M[0][1] * source.M[1][3]);
        this->M[1][3] = -(this->M[1][0] * source.M[0][3] + this->M[1][1] * source.M[1][3]);
    }
}
}

namespace GFx
{
class ASMovieRootBase;
class CharacterHandle;
class MovieDefImpl;
class MovieDefRootNode;
class InteractiveObject;
class DisplayObject;

// src: PDB 1.10.155 (class, member Id)
class ResourceId
{
    unsigned long Id;
};

// src: PDB 1.10.155 (class template, the virtual destructor)
template <class Owner>
class LogBase
{
public:
    virtual ~LogBase() {}
};

// src: PDB 1.10.155 (class, bases, members, the flag and hit-test enumerators this text uses, the slots this text
// calls, GetDepth, GetClipDepth, DoesScale9GridExist, IsUnloaded, GetWorldMatrix in both forms)
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
public:
    struct GeomDataType;
    struct PerspectiveDataType;
    struct IndirectTransformDataType;

    enum HitTestMask
    {
        HitTest_TestShape = 1,
        HitTest_IgnoreInvisible = 2
    };

    virtual ~DisplayObjectBase();
    virtual void unknown008();
    virtual const Render::Matrix2x4<float>& GetMatrix() const;
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual bool GetVisible() const;
    virtual void unknown1e0();
    virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>&) const;
    virtual void unknown1f0();
    virtual bool PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const;
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual bool IsUsedAsMask() const;

    int GetDepth() const { return Depth; }
    unsigned short GetClipDepth() const { return ClipDepth; }
    bool DoesScale9GridExist() const { return (Flags & Mask_Scale9GridExists) != 0; }
    bool IsUnloaded() const { return (Flags & Mask_Unloaded) != 0; }

    void GetWorldMatrix(Render::Matrix2x4<float>* pmat) const;
    Render::Matrix2x4<float> GetWorldMatrix() const
    {
        Render::Matrix2x4<float> world;
        GetWorldMatrix(&world);
        return world;
    }

protected:
    enum FlagMasks
    {
        Mask_Scale9GridExists = 0x01,
        Mask_Unloaded = 0x10
    };

    ASMovieRootBase* pASRoot;
    ResourceId Id;
    int Depth;
    unsigned int CreateFrame;
    InteractiveObject* pParent;
    mutable float LastHitTestX;
    mutable float LastHitTestY;
    mutable Ptr<Render::TreeNode> pRenNode;
    GeomDataType* pGeomData;
    PerspectiveDataType* pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    unsigned short ClipDepth;
    mutable unsigned short Flags;
    unsigned char BlendMode;
    unsigned char AvmObjOffset;
};

// src: PDB 1.10.155 (class, base, members)
class DisplayObject : public DisplayObjectBase
{
protected:
    struct ScrollRectInfo;

    mutable Ptr<CharacterHandle> pNameHandle;
    DisplayObject* pMaskCharacter;
    ScrollRectInfo* pScrollRect;
    unsigned short Flags;

public:
    // The library's GetMask is out of line and has no name in the shared map.
    // src: PC_PDB_2019 GetMask (no map name; PDB 1.10.155: DisplayObject::GetMask() const)
    DisplayObject* GetMask() const;
};

// src: PDB 1.10.155 (class, base, members, the hit-test flag, IsHitTestDisableFlagSet)
class InteractiveObject : public DisplayObject
{
public:
    InteractiveObject* pPlayNext;
    InteractiveObject* pPlayPrev;
    InteractiveObject* pPlayNextOpt;
    InteractiveObject* pPlayPrevOpt;

protected:
    Ptr<MovieDefImpl> pDefImpl;

    enum FlagMasks
    {
        Mask_HitTestDisable = 0x000800
    };

    unsigned long Flags;
    short TabIndex;
    unsigned short FocusGroupMask;
    unsigned char RollOverCnt;
    void (*pDisplayCallback)(void*);
    void* DisplayCallbackUserPtr;

public:
    bool IsHitTestDisableFlagSet() const { return (Flags & Mask_HitTestDisable) != 0; }
};

// src: PDB 1.10.155 (class, base, the entry class, members, GetCount, GetDisplayObject)
class DisplayList : public NewOverrideBase<322>
{
public:
    // src: PDB 1.10.155 (class, members, GetDisplayObject)
    class DisplayEntry
    {
    private:
        DisplayObjectBase* pCharacter;

    public:
        unsigned int TreeIndex;
        unsigned int MaskTreeIndex;

        DisplayObjectBase* GetDisplayObject() const { return pCharacter; }
    };

    unsigned __int64 GetCount() const { return DisplayObjectArray.GetSize(); }
    DisplayObjectBase* GetDisplayObject(unsigned __int64 index) const { return DisplayObjectArray[index].GetDisplayObject(); }

private:
    ArrayLH<DisplayEntry, 2, ArrayDefaultPolicy> DisplayObjectArray;

    struct DepthToIndexContainer;

    mutable DepthToIndexContainer* DepthToIndexMap;
    DisplayObject* pCachedChar;
    unsigned short ModId;
    unsigned char Flags;
};

// src: PDB 1.10.155 (class, base, members, the slots this text defines, CalcDisplayListHitTestMaskArray)
class DisplayObjContainer : public InteractiveObject
{
protected:
    DisplayList mDisplayList;
    MovieDefRootNode* pRootNode;

public:
    virtual bool PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const;

    void CalcDisplayListHitTestMaskArray(Array<unsigned char, 2, ArrayDefaultPolicy>* phitTest, const Render::Point<float>& pt, bool testShape) const;
};

// src: PC_PDB_2019 0x142208bd0 (function name, parameter names, local names m and p)
// @f4-second-body 0x142208bd0
void DisplayObjContainer::CalcDisplayListHitTestMaskArray(Array<unsigned char, 2, ArrayDefaultPolicy>* phitTest, const Render::Point<float>& pt, bool testShape) const
{
    size_t pos, count = mDisplayList.GetCount();

    // Each clipping child decides the hit test of the children it clips.
    for (pos = 0; pos < count; pos++)
    {
        DisplayObjectBase* clipper = mDisplayList.GetDisplayObject(pos);

        if (clipper->GetClipDepth() > 0)
        {
            if (phitTest->GetSize() == 0)
            {
                phitTest->Resize(count);
                memset(&(*phitTest)[0], 1, count);
            }

            Render::Matrix2x4<float> m = clipper->GetMatrix();
            Render::Point<float> p = m.TransformByInverse(pt);

            (*phitTest)[pos] = clipper->PointTestLocal(p, HitTest_TestShape);

            size_t next = pos + 1;
            while (next < count)
            {
                DisplayObjectBase* other = mDisplayList.GetDisplayObject(next);
                if (other && (other->GetDepth() > clipper->GetClipDepth()))
                    break;
                (*phitTest)[next] = (*phitTest)[pos];
                next++;
            }
            pos = next - 1;
        }
    }
}

// src: PC_PDB_2019 0x142209ec0 (function name, parameter names, the locals m, hitTest, p and matrix)
bool DisplayObjContainer::PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const
{
    if (IsHitTestDisableFlagSet())
        return false;

    if (!DoesScale9GridExist() && !GetBounds(Render::Matrix2x4<float>()).Contains(pt))
        return false;

    if ((hitTestMask & HitTest_IgnoreInvisible) && !GetVisible())
        return false;

    ptrdiff_t slot, count = (ptrdiff_t)mDisplayList.GetCount();

    DisplayObject* maskObj = GetMask();
    if (maskObj)
    {
        if (maskObj->IsUsedAsMask() && !maskObj->IsUnloaded())
        {
            Render::Matrix2x4<float> matrix;
            matrix.SetInverse(maskObj->GetWorldMatrix());
            matrix *= GetWorldMatrix();
            Render::Point<float> p = matrix.Transform(pt);

            if (!maskObj->PointTestLocal(p, hitTestMask))
                return false;
        }
    }

    Array<unsigned char, 2, ArrayDefaultPolicy> hitTest;
    CalcDisplayListHitTestMaskArray(&hitTest, pt, hitTestMask & HitTest_TestShape);

    Render::Matrix2x4<float> m;
    Render::Point<float> p = pt;

    // Backwards: the children drawn on top are tested first.
    for (slot = count - 1; slot >= 0; slot--)
    {
        DisplayObjectBase* child = mDisplayList.GetDisplayObject(slot);

        if ((hitTestMask & HitTest_IgnoreInvisible) && !child->GetVisible())
            continue;

        if (hitTest.GetSize() && (!hitTest[slot] || child->GetClipDepth() > 0))
            continue;

        m = child->GetMatrix();
        p = m.TransformByInverse(pt);

        if (child->PointTestLocal(p, hitTestMask))
            return true;
    }

    return false;
}
}
}
