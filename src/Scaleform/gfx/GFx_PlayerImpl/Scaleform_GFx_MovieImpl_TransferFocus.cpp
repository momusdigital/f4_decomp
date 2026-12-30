#include "f4_common.h"

// src: PC_PDB_2019 0x14210abb0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, virtual slots, base
// classes, template arguments)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, SysAllocPaged*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (operator delete)
    template <int Id>
    class NewOverrideBase
    {
    public:
        void operator delete(void* block) { Memory::Free(block); }
    };

    // src: PDB 1.10.155 (member, constructors, destructor, assignment from an object, comparison, Clear, the
    // conversion to a pointer, the member access)
    template <class Element>
    class Ptr
    {
    public:
        __forceinline Ptr(Element* pobj)
        {
            if (pobj)
            {
                pobj->AddRef();
            }
            pObject = pobj;
        }

        __forceinline Ptr(const Ptr& src)
        {
            if (src.pObject)
            {
                src.pObject->AddRef();
            }
            pObject = src.pObject;
        }

        __forceinline ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        // takes over the reference the caller holds
        __forceinline const Ptr& operator=(Element& src)
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = &src;
            return *this;
        }

        __forceinline bool operator==(Element* pobj) const { return pObject == pobj; }

        __forceinline void Clear()
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = 0;
        }

        __forceinline operator Element*() const { return pObject; }
        __forceinline Element* operator->() const { return pObject; }

    private:
        Element* pObject;
    };

    // src: PDB 1.10.155 (slot 0, member, GetRefCount)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int GetRefCount() const { return RefCount; }

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, AddRef, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        __forceinline void AddRef() const { RefCount++; }
        void Release() const;
    };

    class WeakPtrProxy;

    // src: PDB 1.10.155 (base, member, CreateWeakProxy)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    public:
        WeakPtrProxy* CreateWeakProxy() const;

    private:
        WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (base, members, IsAlive, GetObject, AddRef, Release): stays behind when its object dies
    class WeakPtrProxy : public NewOverrideBase<2>
    {
    public:
        __forceinline bool IsAlive() const { return pObject != 0; }
        RefCountWeakSupportImpl* GetObject() const { return pObject; }

        __forceinline void AddRef() { RefCount++; }
        __forceinline void Release()
        {
            if (--RefCount == 0)
            {
                delete this;
            }
        }

    private:
        int RefCount;
        RefCountWeakSupportImpl* pObject;
    };

    // src: PDB 1.10.155 (member, assignment from an object, the conversion to a Ptr, GetObjectThroughProxy)
    template <class Element>
    class WeakPtr
    {
    public:
        __forceinline void operator=(Element* ptr)
        {
            if (ptr)
            {
                pProxy = *ptr->CreateWeakProxy();
            }
            else
            {
                pProxy.Clear();
            }
        }

        operator Ptr<Element>() const { return Ptr<Element>(GetObjectThroughProxy()); }

    private:
        // the object, or none once it has died (the proxy is then let go) or is dying
        __forceinline Element* GetObjectThroughProxy() const
        {
            Element* pobject = 0;

            if (pProxy)
            {
                if (pProxy->IsAlive())
                {
                    pobject = (Element*)pProxy->GetObject();
                    if (pobject->GetRefCount() == 0)
                    {
                        pobject = 0;
                    }
                }
                else
                {
                    pProxy.Clear();
                }
            }
            return pobject;
        }

        mutable Ptr<WeakPtrProxy> pProxy;
    };

    // src: PDB 1.10.155 (base)
    template <class Parent, int Id>
    class RefCountBaseStatImpl : public Parent
    {
    };

    // src: PDB 1.10.155 (base)
    template <class Owner, int Id>
    class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Id>
    {
    };

    namespace GFx
    {
        class InteractiveObject;

        // src: PDB 1.10.155 (enumeration)
        enum FocusMovedType
        {
            GFx_FocusMovedByMouse = 1,
            GFx_FocusMovedByKeyboard = 2,
            GFx_FocusMovedByAS = 3
        };

        // src: PDB 1.10.155 (bases, member, GetParent)
        class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>
        {
        public:
            InteractiveObject* GetParent() const { return pParent; }

        private:
            uint8_t unknown018[0x20];
            InteractiveObject* pParent;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (base, the focus event enumeration, virtual slots 89 and 90 with their names); the
        // slots this function does not call are named by their vtable offsets
        class InteractiveObject : public DisplayObject
        {
        public:
            enum FocusEventType
            {
                KillFocus = 0,
                SetFocus = 1
            };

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
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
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
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual void unknown2c0();
            virtual bool IsFocusEnabled(FocusMovedType fmt) const;
            virtual void OnFocus(FocusEventType event, InteractiveObject* oldOrNewFocusCh, unsigned int controllerIdx,
                                 FocusMovedType fmt);
        };

        // src: PDB 1.10.155 (member; size)
        struct FocusGroupDescr
        {
            uint8_t unknown000[0x28];
            WeakPtr<InteractiveObject> LastFocused;
            uint8_t unknown030[0x30];
        };

        // src: PDB 1.10.155 (slot 0, virtual slot 21 with its name, member, GetAVMVersion); the slots this function
        // does not call are named by their vtable offsets
        class ASMovieRootBase
        {
        public:
            virtual ~ASMovieRootBase();
            virtual void unknownVirtual008();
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
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void NotifyTransferFocus(InteractiveObject* previousFocus, InteractiveObject* pNewFocus,
                                             unsigned int controllerIdx) = 0;

            void AddRef();
            void Release();

            int GetAVMVersion() const { return AVMVersion; }

        private:
            uint8_t unknown008[0x18];
            unsigned char AVMVersion;
        };

        // src: PDB 1.10.155 (member)
        class Movie
        {
        protected:
            uint8_t unknown000[0x18];
            Ptr<ASMovieRootBase> pASMovieRoot;
        };

        // src: PDB 1.10.155 (base, members, GetFocusGroup, TransferFocus)
        class MovieImpl : public Movie
        {
        public:
            FocusGroupDescr& GetFocusGroup(unsigned int controllerIdx)
            {
                return FocusGroups[FocusGroupIndexes[controllerIdx]];
            }

            void TransferFocus(InteractiveObject* pNewFocus, unsigned int controllerIdx, FocusMovedType fmt);

        private:
            uint8_t unknown020[0x2930];
            FocusGroupDescr FocusGroups[16];
            unsigned int FocusGroupsCnt;
            unsigned char FocusGroupIndexes[16];
            bool FocusRectChanged;
        };

        // Moves the controller's focus to pNewFocus: the old focus is told it lost it and the new one that it got
        // it, then the movie root. ActionScript 3 movies record the new focus first (none if it may not take the
        // focus), ActionScript 1 and 2 movies after the old one was told.
        void MovieImpl::TransferFocus(InteractiveObject* pNewFocus, unsigned int controllerIdx, FocusMovedType fmt)
        {
            FocusGroupDescr& group = GetFocusGroup(controllerIdx);
            Ptr<InteractiveObject> previousFocus = group.LastFocused;

            if (previousFocus == pNewFocus)
            {
                return;
            }

            FocusRectChanged = true;

            int vmVersion = pASMovieRoot->GetAVMVersion();

            if (vmVersion == 2)
            {
                if (!pNewFocus || pNewFocus->IsFocusEnabled(fmt))
                {
                    group.LastFocused = pNewFocus;
                }
                else
                {
                    group.LastFocused = 0;
                    pNewFocus = 0;
                }
            }

            if (previousFocus && previousFocus->GetParent())
            {
                previousFocus->OnFocus(InteractiveObject::KillFocus, pNewFocus, controllerIdx, fmt);
            }

            if (vmVersion == 1)
            {
                group.LastFocused = pNewFocus;
            }

            if (pNewFocus)
            {
                pNewFocus->OnFocus(InteractiveObject::SetFocus, previousFocus, controllerIdx, fmt);
            }

            pASMovieRoot->NotifyTransferFocus(previousFocus, pNewFocus, controllerIdx);
        }
    }
}
