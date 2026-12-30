#include "f4_common.h"

// src: PC_PDB_2019 0x1421b3110 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    typedef size_t UPInt;

    // src: PDB 1.10.155 (struct, member StatId, the constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char*, unsigned int) : StatId(statId) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (class and its slots up to AllocAutoHeap)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
        virtual void* AllocAutoHeap(const void*, size_t, const AllocInfo*) = 0;
        virtual void* AllocAutoHeap(const void*, size_t, size_t, const AllocInfo*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (struct: a heap address given by an address inside it)
    struct MemAddressPtr
    {
        MemAddressPtr(const void* p) : Ptr(p) {}

        const void* Ptr;
    };

    // src: PDB 1.10.155 (Free, AllocAutoHeap)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }

        static void* AllocAutoHeap(const void* addr, UPInt size, const AllocInfo& info)
        {
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(addr, size, &info);
        }
    };

    // src: PDB 1.10.155 (class template; the new operators that take a heap address, and the delete operators)
    template <int Id>
    class NewOverrideBase
    {
    public:
        static void* operator new(UPInt sz, MemAddressPtr adr)
        {
            return Memory::AllocAutoHeap(adr.Ptr, sz, AllocInfo(Id, 0, 0));
        }

        static void operator delete(void* p) { Memory::Free(p); }
        static void operator delete(void* p, MemAddressPtr) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (struct, member Capacity, GetCapacity, SetCapacity)
    struct ArrayDefaultPolicy
    {
        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }

        UPInt Capacity;
    };

    // src: PDB 1.10.155 (class template; the allocator of the global heap for plain data)
    template <class T, int Id>
    struct AllocatorLH_POD
    {
        static void Free(void* p) { Memory::Free(p); }

        // a plain value is stored by assignment
        static void Construct(void* p, const T& source) { *static_cast<T*>(p) = source; }
    };

    // src: PDB 1.10.155 (class template, members, Reserve, ResizeNoConstruct)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;

            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(pheapAddr, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }

            Size = newSize;
        }

        void PushBack(const T& val)
        {
            ResizeNoConstruct(this, Size + 1);
            AllocT::Construct(Data + Size - 1, val);
        }

        T* Data;
        UPInt Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (class template, the array of plain data in the global heap: the constructor, the destructor, GetSize,
    // Reserve, PushBack, PopBack, Back, operator[])
    template <class T, int Id, class PolicyT>
    class ArrayLH_POD
    {
    public:
        ArrayLH_POD()
        {
            Data.Data = 0;
            Data.Size = 0;
            Data.Policy.Capacity = 0;
        }

        ~ArrayLH_POD() { AllocatorLH_POD<T, Id>::Free(Data.Data); }

        UPInt GetSize() const { return Data.Size; }

        void Reserve(UPInt newCapacity)
        {
            if (newCapacity > Data.Policy.GetCapacity())
                Data.Reserve(this, newCapacity);
        }

        void PushBack(const T& val) { Data.PushBack(val); }

        void PopBack(UPInt count = 1) { Data.ResizeNoConstruct(this, Data.Size - count); }

        T& Back() { return Data.Data[Data.Size - 1]; }

        T& operator[](UPInt index) { return Data.Data[index]; }

        ArrayDataBase<T, AllocatorLH_POD<T, Id>, PolicyT> Data;
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                class TraitTable;

                // src: PDB 1.10.155 (the 30-bit variable-length read of the byte stream)
                template <class T>
                int ReadU30(const T*& cp);

                // src: PDB 1.10.155 (the read of a signed value out of the byte stream)
                inline bool Read(const unsigned char*& ptr, long& v)
                {
                    v = ReadU30(ptr);
                    return true;
                }

                // src: PDB 1.10.155 (class, member obj_traits)
                class HasTraits : public NewOverrideBase<338>
                {
                public:
                    typedef ArrayLH_POD<long, 338, ArrayDefaultPolicy> ObjectTraits;

                    ObjectTraits& GetObjectTraits() { return obj_traits; }

                private:
                    friend class Reader;

                    ObjectTraits obj_traits;
                };

                // src: PDB 1.10.155 (class, member method_info_ind, the constructor)
                class HasCode : public HasTraits
                {
                public:
                    HasCode() : method_info_ind(-1) {}

                private:
                    friend class Reader;

                    long method_info_ind;
                };

                // src: PDB 1.10.155 (class, base)
                class StaticInfo : public HasCode
                {
                };

                // src: PDB 1.10.155 (class, members flags, name_ind, super_name_ind, protected_namespace_ind and
                // implemented_interfaces, the constructor)
                class Instance : public HasCode
                {
                public:
                    typedef ArrayLH_POD<long, 338, ArrayDefaultPolicy> Interfaces;

                    Instance() : name_ind(-1), super_name_ind(-1), protected_namespace_ind(-1) {}

                private:
                    friend class Reader;

                    unsigned char flags;
                    long name_ind;
                    long super_name_ind;
                    long protected_namespace_ind;
                    Interfaces implemented_interfaces;
                };

                // src: PDB 1.10.155 (class, members inst_info and stat_info, GetInstanceInfo, GetStaticInfo)
                class ClassInfo : public NewOverrideBase<338>
                {
                public:
                    Instance& GetInstanceInfo() { return inst_info; }
                    StaticInfo& GetStaticInfo() { return stat_info; }

                private:
                    friend class Reader;

                    Instance inst_info;
                    StaticInfo stat_info;
                };

                // src: PDB 1.10.155 (class, member Info)
                class ClassTable : public NewOverrideBase<338>
                {
                private:
                    friend class Reader;

                    ArrayLH_POD<ClassInfo*, 338, ArrayDefaultPolicy> Info;
                };

                // src: PDB 1.10.155 (class, member CP, the reads, ReadTraits)
                class Reader : public NewOverrideBase<338>
                {
                public:
                    bool Read(TraitTable& t, ClassTable& obj);

                    bool Read(TraitTable& t, Instance& obj);

                    bool ReadTraits(TraitTable& t, HasTraits::ObjectTraits& traits);

                private:
                    unsigned char unknown008[0x8];
                    const unsigned char* CP;

                    bool Read(long& v) { return Abc::Read(CP, v); }

                    bool Read(TraitTable& t, HasTraits& obj) { return ReadTraits(t, obj.GetObjectTraits()); }

                    bool Read(TraitTable& t, HasCode& obj)
                    {
                        bool result = true;

                        result = result
                            && Read(obj.method_info_ind)
                            && Read(t, static_cast<HasTraits&>(obj));

                        result = result && (obj.method_info_ind >= 0);

                        return result;
                    }

                    bool Read(TraitTable& t, StaticInfo& obj)
                    {
                        bool result = true;

                        result = Read(t, static_cast<HasCode&>(obj));

                        return result;
                    }
                };

                // src: PC_PDB_2019 0x1421b3110 (function name, parameter names)
                // written after the Scaleform GFx 4.3 source
                bool Reader::Read(TraitTable& t, ClassTable& obj)
                {
                    bool result = true;

                    long count = 0;
                    int i;

                    result = result && Read(count);

                    obj.Info.Reserve(count);
                    for (i = 0; result && (i < count); ++i)
                    {
                        obj.Info.PushBack(new (MemAddressPtr(this)) ClassInfo());

                        Instance& inst_info = obj.Info.Back()->GetInstanceInfo();

                        result = result && Read(t, inst_info);
                        if (!result)
                        {
                            delete obj.Info.Back();
                            obj.Info.PopBack();
                            break;
                        }
                    }

                    for (i = 0; result && (i < count); ++i)
                    {
                        StaticInfo& stat_info = obj.Info[i]->GetStaticInfo();

                        result = result && Read(t, stat_info);
                    }

                    return result;
                }
            }
        }
    }
}
