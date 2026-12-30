#include "f4_common.h"

// src: PC_PDB_2019 0x1421b3a70 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, layouts, base classes, template arguments, virtual slots, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId) : StatId(statId) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (slots 0-14)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008();
        virtual void unknown010();
        virtual void unknown018();
        virtual void unknown020();
        virtual void unknown028();
        virtual void unknown030();
        virtual void unknown038();
        virtual void unknown040();
        virtual void unknown048();
        virtual void unknown050();
        virtual void unknown058();
        virtual void Free(void* p) = 0;
        virtual void unknown068();
        virtual void* AllocAutoHeap(const void* p, unsigned __int64 size, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (AllocAutoHeap, Free)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* p, unsigned __int64 size, const AllocInfo& info)
        {
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
        }

        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    struct MemAddressStub;

    // src: PDB 1.10.155 (operator new, operator delete)
    template <int Id>
    class NewOverrideBase
    {
    public:
        // the block goes to the heap that owns the given address
        static void* operator new(unsigned __int64 bytes, MemAddressStub* owner)
        {
            return Memory::AllocAutoHeap(owner, bytes, AllocInfo(Id));
        }

        static void operator delete(void* p, MemAddressStub*) { Memory::Free(p); }
        static void operator delete(void* p) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (Free)
    template <class T, int Id>
    struct AllocatorLH_POD
    {
        static void Free(void* p) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (members, constructor, destructor, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) { Policy.Capacity = 0; }
        ~ArrayDataBase() { Allocation::Free(Data); }

        unsigned __int64 GetCapacity() const { return Policy.GetCapacity(); }

        void Reserve(const void* owner, unsigned __int64 capacity);

        // grows by a quarter, gives memory back once under half full
        void ResizeNoConstruct(const void* owner, unsigned __int64 newCount)
        {
            const unsigned __int64 current = Size;
            if (newCount < current)
            {
                if (newCount < (Policy.GetCapacity() >> 1))
                {
                    Reserve(owner, newCount);
                }
            }
            else if (newCount > Policy.GetCapacity())
            {
                Reserve(owner, newCount + (newCount >> 2));
            }
            Size = newCount;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, ValueType, Reserve, Resize, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        typedef T ValueType;

        void Reserve(unsigned __int64 capacity) { ArrayDataBase<T, Allocation, Sizing>::Reserve(this, capacity); }

        void Resize(unsigned __int64 newCount) { this->ResizeNoConstruct(this, newCount); }

        void PushBack(const T& item)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            this->Data[this->Size - 1] = item;
        }
    };

    // src: PDB 1.10.155 (member, Reserve, PushBack, PopBack, At, Back)
    template <class Storage>
    class ArrayBase
    {
    public:
        typedef typename Storage::ValueType ValueType;

        void Reserve(unsigned __int64 capacity)
        {
            if (capacity > Data.GetCapacity())
            {
                Data.Reserve(capacity);
            }
        }

        void PushBack(const ValueType& item) { Data.PushBack(item); }
        void PopBack() { Data.Resize(Data.Size - 1); }

        ValueType& At(unsigned __int64 index) { return Data.Data[index]; }
        ValueType& Back() { return At(Data.Size - 1); }

        Storage Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members)
    struct StringDataPtr
    {
        StringDataPtr() : pStr(0), Size(0) {}

        const char* pStr;
        unsigned __int64 Size;
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                template <class Unit>
                int ReadU30(const Unit*& cursor);

                // src: PDB 1.10.155 (Read)
                inline bool Read(const unsigned char*& cursor, int& value)
                {
                    value = ReadU30(cursor);
                    return true;
                }

                class ConstPool;

                // src: PDB 1.10.155 (Item's members)
                class MetadataInfo : public NewOverrideBase<338>
                {
                public:
                    class Item
                    {
                    public:
                        long KeyInd;
                        long ValueInd;
                    };

                    MetadataInfo() {}

                    StringDataPtr Name;
                    ArrayBase<ArrayData<Item, AllocatorLH_POD<Item, 338>, ArrayDefaultPolicy> > Items;
                };

                // src: PDB 1.10.155 (base, member)
                class MetadataTable : public NewOverrideBase<338>
                {
                public:
                    ArrayLH_POD<MetadataInfo*, 338> Info;
                };

                // src: PDB 1.10.155 (base, members, Read)
                class Reader : public NewOverrideBase<338>
                {
                public:
                    bool Read(int& value) { return Abc::Read(CP, value); }
                    bool Read(const ConstPool& cp, MetadataInfo& obj);
                    bool Read(const ConstPool& cp, MetadataTable& obj);

                    const unsigned __int64 Size;
                    const unsigned char* CP;
                };

                bool Reader::Read(const ConstPool& cp, MetadataTable& obj)
                {
                    bool ok = true;
                    int entries = 0;

                    ok = ok && Read(entries);
                    if (!ok)
                    {
                        return ok;
                    }

                    // one heap block per entry, from the heap that owns this reader
                    obj.Info.Reserve(entries);
                    for (int index = 0; index < entries; ++index)
                    {
                        obj.Info.PushBack(new (reinterpret_cast<MemAddressStub*>(this)) MetadataInfo());

                        ok = ok && Read(cp, *obj.Info.Back());
                        if (!ok)
                        {
                            // drop the entry that failed to read
                            delete obj.Info.Back();
                            obj.Info.PopBack();
                            break;
                        }
                    }

                    return ok;
                }
            }
        }
    }
}
