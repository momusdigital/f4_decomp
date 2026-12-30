// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp, MovieDataDef::LoadTaskData::AddScene
// src: PC_PDB_2019 0x1421f65b0
#include "f4_common.h"
#include <intrin.h>

inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned int UInt32;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8();
    virtual void Slot9();
    virtual void* Alloc(UPInt size, void* info);
    virtual void Slot11();
    virtual void Free(void* p);
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct StringData { UPInt Size; long RefCount; char Data[1]; };

class String
{
public:
    UPInt HData;
    ~String()
    {
        StringData* d = (StringData*)(HData & ~(UPInt)3);
        if (_InterlockedDecrement(&d->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(d);
    }
};

class StringDH : public String
{
    MemoryHeap* pHeap;
public:
    void CopyConstructHelper(const String& src, MemoryHeap* heap);
    inline StringDH(MemoryHeap* heap, const String& src) { CopyConstructHelper(src, heap); }
    inline StringDH(const StringDH& s) { CopyConstructHelper(s, s.pHeap); }
    inline MemoryHeap* GetHeap() const { return pHeap; }
};

namespace GFx {

struct FrameLabelInfo;

struct ArrayDataDH_FLI
{
    FrameLabelInfo* Data;
    UPInt Size;
    UPInt Capacity;
    MemoryHeap* pHeap;
    void Scaleform_ArrayDataDH_Append_MovieDataDef(const FrameLabelInfo* src, UPInt count);
    void Scaleform_ArrayDataBase_dtor_FrameLabelInfo();
};

struct ArrayDH_FLI : ArrayDataDH_FLI
{
    inline ArrayDH_FLI(MemoryHeap* heap) { Data = 0; Size = 0; Capacity = 0; pHeap = heap; }
    inline ArrayDH_FLI(const ArrayDH_FLI& a) { Data = 0; Size = 0; Capacity = 0; pHeap = a.pHeap; Scaleform_ArrayDataDH_Append_MovieDataDef(a.Data, a.Size); }
    inline ~ArrayDH_FLI() { Scaleform_ArrayDataBase_dtor_FrameLabelInfo(); }
};

class MovieDataDef
{
public:
    struct SceneInfo
    {
        StringDH      Name;
        UInt32        Offset;
        UInt32        NumFrames;
        ArrayDH_FLI   Labels;

        SceneInfo(MemoryHeap* heap, const String& n, UInt32 off)
            : Name(heap, n), Offset(off), NumFrames(0), Labels(heap) {}
        SceneInfo(const SceneInfo& s) : Name(s.Name), Offset(s.Offset), NumFrames(s.NumFrames), Labels(s.Labels) {}
    };

    struct SceneArray
    {
        SceneInfo* Data;
        UPInt Size;
        UPInt Capacity;
        SceneArray() : Data(0), Size(0), Capacity(0) {}
        void Scaleform_ArrayDataBase_ResizeNoConstruct_SceneInfo(const void* heapAddr, UPInt newSize);
        inline void PushBack(const SceneInfo& val)
        {
            Scaleform_ArrayDataBase_ResizeNoConstruct_SceneInfo(this, Size + 1);
            new(&Data[Size - 1]) SceneInfo(val);
        }
    };

    struct SceneArrayPtr
    {
        SceneArray* pObject;
        void Scaleform_AutoPtr_operator_assign_MovieDataDef(SceneArray* p);
        inline void operator=(SceneArray* p) { Scaleform_AutoPtr_operator_assign_MovieDataDef(p); }
    };

    class LoadTaskData
    {
        char pad0[0x38];
    public:
        MemoryHeap* pHeap;
    private:
        char pad1[0x200 - 0x40];
    public:
        SceneArrayPtr Scenes;

        void AddScene(const String& name, UInt32 off);
    };
};

void MovieDataDef::LoadTaskData::AddScene(const String& name, UInt32 off)
{
    if (!Scenes.pObject)
    {
        void* mem = pHeap->Alloc(sizeof(SceneArray), 0);
        SceneArray* a = mem ? new(mem) SceneArray() : 0;
        Scenes = a;
    }
    Scenes.pObject->PushBack(SceneInfo(pHeap, name, off));
}

}}
