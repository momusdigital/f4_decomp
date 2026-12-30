#include "f4_common.h"
#include <new>
#include <string.h>

// src: PC_PDB_2019 0x14221dbe0 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and template argument names, layouts and virtual slots of the stand-in types; gaps
// are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class template)
    template <int Tag>
    class NewOverrideBase
    {
    };

    template <class Picked>
    class Pickable;

    // src: PDB 1.10.155 (struct, the allocation request's statistics id)
    struct AllocInfo
    {
        explicit AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: PDB 1.10.155 (class and its virtual slots; the slots before Alloc are named by their offset)
    class MemoryHeap
    {
    public:
        virtual void unknown000();
        virtual void unknown008();
        virtual void unknown010();
        virtual void unknown018();
        virtual void unknown020();
        virtual void unknown028();
        virtual void unknown030();
        virtual void unknown038();
        virtual void unknown040();
        virtual void unknown048();
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Realloc(void* oldPtr, size_t newSize) = 0;
        virtual void Free(void* ptr) = 0;
        // the compiler lays overloaded virtuals out in reverse declaration order: the three-argument form comes first so
        // that it takes the later slot
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap; // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class, the allocation entry points)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* thisPtr, size_t size) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, 0); }
        static void* Realloc(void* oldPtr, size_t newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(oldPtr, newSize); }
    };

    // src: PDB 1.10.155 (function template ConstructArray), reduced to the one form PushBack uses
    template <class Elem>
    inline void ConstructArray(Elem* first, size_t count, const Elem& proto)
    {
        for (size_t n = 0; n < count; ++n)
        {
            new (first + n) Elem(proto);
        }
    }

    // src: PDB 1.10.155 (class template, members pHeap, Size, Reserved, Static and Data, PushBack)
    template <class Elem, int Count, int Tag>
    class ArrayStaticBuff
    {
    public:
        typedef Elem ValueType;

        // appends to the fixed buffer while it has room; when it is full the storage moves to the heap at twice the
        // size (the references are moved by a block copy and the rest filled with null pointers), and a full heap
        // array doubles through a realloc; then the value is stored at the end
        void PushBack(const Elem& val)
        {
            if (Size < Count)
            {
                Static[Size++] = val;
                return;
            }
            if (Size == Count)
            {
                Reserved *= 2;
                Data = static_cast<Elem*>(pHeap ? pHeap->Alloc(Reserved * sizeof(Elem), 0)
                                                : Memory::AllocAutoHeap(this, Reserved * sizeof(Elem)));
                memcpy(Data, Static, sizeof(Static));
                ConstructArray(Data + Size, Reserved - Size, Elem());
            }
            else if (Size >= Reserved)
            {
                Reserved *= 2;
                Data = static_cast<Elem*>(Memory::Realloc(Data, Reserved * sizeof(Elem)));
                ConstructArray(Data + Size, Reserved - Size, Elem());
            }
            Data[Size++] = val;
        }

        MemoryHeap* pHeap;
        size_t Size;
        size_t Reserved;
        Elem Static[Count];
        Elem* Data;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class and its virtual destructor)
        class AvmInteractiveObjBase
        {
        public:
            virtual ~AvmInteractiveObjBase();
        };

        // src: PDB 1.10.155 (slots up to ToAvmInteractiveObjBase)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
        };

        class InteractiveObject;

        // src: PDB 1.10.155 (members pParent and AvmObjOffset, GetParent, GetAvmObjImpl)
        class DisplayObjectBase
        {
        public:
            InteractiveObject* GetParent() const { return pParent; }

            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
            }

            uint8_t unknown000[0x38];
            InteractiveObject* pParent;
            uint8_t unknown040[0x2d];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            uint8_t unknown070[0x20];
        };

        // src: PDB 1.10.155 (base)
        class InteractiveObject : public DisplayObject
        {
        public:
            uint8_t unknown090[0x48];
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            class ASRefCountCollector;
            class STPtr;
            class Value;

            template <class Pointee>
            class SPtr;

            template <class Pointee>
            class APtr;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef, Release, ReleaseInternal,
            // the States enumerators); the reference count is the low 22 bits, the state bits are 28 to 30 and the
            // to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it
            // are one gap; the access and friend lines are the library's
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
                friend class RefCountCollector<Id>;
                friend class ASRefCountCollector;
                friend class Value;
                friend class STPtr;
                template <class Pointee>
                friend class SPtr;
                template <class Pointee>
                friend class APtr;
                template <class Picked>
                friend class Scaleform::Pickable;

            private:
                enum States
                {
                    State_InUse,
                    State_InCycle,
                    State_Garbage,
                    State_Root,
                    State_Removed,
                    State_TempInUse
                };

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;

                void Increment() const { ++RefCount; }
                unsigned Decrement() const { return --RefCount & 0x3fffffu; }

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void SetState(States newState) const { RefCount = (RefCount & ~(7u << 28)) | ((newState & 7u) << 28); }
                void ReleaseInternal() const;

            protected:
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const;
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy); defined after its class, as the library's header does
            template <int Id>
            inline void RefCountBaseGC<Id>::Release() const
            {
                if (IsRefCntZero())
                {
                    return;
                }

                Decrement();
                ReleaseInternal();
            }

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, operator=, Set, GetPtr,
            // AddRef, Release); a pointer with its lowest bit set is not counted
            template <class Pointee>
            class SPtr
            {
            public:
                SPtr(Pointee* ptr = 0) : pObject(ptr) { AddRef(); }
                SPtr(const SPtr& other) : pObject(other.pObject) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& operator=(const SPtr& other) { return Set(other); }

                SPtr& Set(const SPtr& other)
                {
                    if (&other != this)
                    {
                        other.AddRef();
                        Release();
                        pObject = other.pObject;
                    }
                    return *this;
                }

                Pointee* GetPtr() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                    {
                        pObject->AddRef();
                    }
                }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                mutable Pointee* pObject;
            };

            // src: PDB 1.10.155 (class, base, the gap after RefCount)
            class Object : public GASRefCountBase
            {
            public:
                uint8_t unknown028[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    public:
                        uint8_t unknown038[0x8];
                    };
                }

                namespace fl_display
                {
                    class DisplayObject;
                }
            }

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, CaptureEventFlow)
                    class EventDispatcher : public fl::Object
                    {
                    protected:
                        void CaptureEventFlow(GFx::DisplayObject* dispObject,
                                              ArrayStaticBuff<SPtr<fl_display::DisplayObject>, 32, 2>& evtFlowArray);

                    public:
                        uint8_t unknown040[0x8];
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (members, GetAS3Obj)
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                Instances::fl_display::DisplayObject* GetAS3Obj() const
                {
                    union
                    {
                        unsigned __int64 v;
                        Instances::fl_display::DisplayObject* p;
                    } u;
                    u.p = (pAS3RawPtr) ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
                    if (u.v & 1)
                    {
                        u.v -= 1;
                    }
                    return u.p;
                }

                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
                DisplayObject* pDispObj;
                const char* pClassName;
                void* AppDomain;
                unsigned char Flags;
            };

            // src: PDB 1.10.155 (bases)
            class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
            {
            public:
                unsigned char MouseOverCnt;
                unsigned char Flags;
            };

            // src: PDB 1.10.155 (ToAvmInteractiveObj)
            inline AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* po)
            {
                if (!po)
                {
                    return 0;
                }
                return static_cast<AvmInteractiveObj*>(po->GetAvmObjImpl()->ToAvmInteractiveObjBase());
            }

            namespace Instances
            {
                namespace fl_events
                {
                    void EventDispatcher::CaptureEventFlow(GFx::DisplayObject* dispObject,
                                                           ArrayStaticBuff<SPtr<fl_display::DisplayObject>, 32, 2>& evtFlowArray)
                    {
                        // the display objects taking part in the event flow; the last element is the topmost parent
                        for (InteractiveObject* ancestor = dispObject->GetParent(); ancestor; ancestor = ancestor->GetParent())
                        {
                            fl_display::DisplayObject* flowTarget = ToAvmInteractiveObj(ancestor)->GetAS3Obj();
                            if (flowTarget)
                            {
                                evtFlowArray.PushBack(flowTarget);
                            }
                        }
                    }
                }
            }
        }
    }
}
