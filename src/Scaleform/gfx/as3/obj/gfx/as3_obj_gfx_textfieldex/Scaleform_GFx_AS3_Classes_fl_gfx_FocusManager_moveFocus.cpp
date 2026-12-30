#include "f4_common.h"

// src: PC_PDB_2019 0x142415770 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset; the locals focusInfo and ke)
namespace Scaleform
{
    // src: PDB 1.10.155 (class and its slots up to Free)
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
        virtual void* Alloc(size_t, const void*) = 0;
        virtual void* Alloc(size_t, size_t, const void*) = 0;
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

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    // src: PDB 1.10.155 (class, member RefCount after the virtual table, AddRef, Release)
    class RefCountNTSImplCore
    {
    protected:
        mutable int RefCount;

    public:
        virtual ~RefCountNTSImplCore();

        int GetRefCount() const { return RefCount; }
    };

    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { RefCount++; }
        void Release() const;
    };

    // src: PDB 1.10.155 (class template, member pObject, the reference-counting members, the constructor from a pointer, the destructor, GetPtr, operator->, operator=)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(T* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }
        Ptr(const Ptr& other)
        {
            if (other.pObject)
                other.pObject->AddRef();
            pObject = other.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        Ptr& operator=(T* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        Ptr& operator=(const Ptr& other) { return operator=(other.pObject); }

        T* GetPtr() const { return pObject; }

        void Clear()
        {
            if (pObject)
                pObject->Release();
            pObject = 0;
        }

        T* pObject;
    };

    // src: PDB 1.10.155 (class, members RefCount and pObject, IsAlive, GetObjectA, AddRef, Release)
    class RefCountWeakSupportImpl;

    class WeakPtrProxy : public NewOverrideBase<2>
    {
    public:
        bool IsAlive() const { return pObject != 0; }
        RefCountWeakSupportImpl* GetObjectA() const { return pObject; }
        void AddRef() { ++RefCount; }
        void Release()
        {
            --RefCount;
            if (RefCount == 0)
                delete this;
        }

        int RefCount;
        RefCountWeakSupportImpl* pObject;
    };

    // src: PDB 1.10.155 (class, the reference count after the virtual table and the weak proxy pointer)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    protected:
        mutable WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (class template, member pProxy, the conversion to Ptr, GetObjectThroughProxy)
    template <class T>
    class WeakPtr
    {
    public:
        operator Ptr<T>() const { return Ptr<T>(GetObjectThroughProxy()); }

        mutable Ptr<WeakPtrProxy> pProxy;

    private:
        T* GetObjectThroughProxy() const
        {
            T* target = 0;

            if (pProxy.GetPtr())
            {
                if (pProxy.GetPtr()->IsAlive())
                {
                    target = static_cast<T*>(pProxy.GetPtr()->GetObjectA());
                    if (target->GetRefCount() == 0)
                        target = 0;
                }
                else
                {
                    pProxy.Clear();
                }
            }
            return target;
        }
    };

    // src: PDB 1.10.155 (class, member States)
    // src: PDB 1.10.155 (class, the warning member)
    class Log
    {
    public:
        void LogWarning(const char* fmt, ...);
    };

    class KeyModifiers
    {
    public:
        KeyModifiers() : States(0) {}
        void SetShiftPressed(bool on) { if (on) States |= 0x01; else States &= ~0x01; }

        unsigned char States;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class template RectData, members x1, y1, x2, y2; the float specialization is aligned to 16)
        template <class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template <>
        struct RectData<float>
        {
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (class template, base RectData, the default constructor)
        template <class T>
        struct Rect : public RectData<T>
        {
            Rect() { this->x1 = 0; this->y1 = 0; this->x2 = 0; this->y2 = 0; }
        };
    }
    namespace GFx
    {
        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            const char* pData;
        };

        // src: PDB 1.10.155 (class, member pNode)
        class ASString
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
            bool operator==(const char* text) const { return strcmp(pNode->pData, text) == 0; }

            ASStringNode* pNode;
        };

        struct FocusGroupDescr;
        class DisplayObject;
        class InteractiveObject;

        // src: PDB 1.10.155 (class, the display object base with its reference count, the weak-proxy pointer and AvmObjOffset)
        class AvmInteractiveObjBase;
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
        };

        class AvmInteractiveObjBase : public AvmDisplayObjBase
        {
        };

        // src: PDB 1.10.155 (class, members up to InteractiveObject's sizes; AvmObjOffset)
        class DisplayObject : public RefCountWeakSupportImpl
        {
        public:
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned long*>(this) + AvmObjOffset);
            }

        private:
            unsigned char unknown018[0x55];
            unsigned char AvmObjOffset;
        };

        class InteractiveObject : public DisplayObject
        {
        };

        // src: PDB 1.10.155 (struct, members, the constructor)
        struct ProcessFocusKeyInfo : public NewOverrideBase<327>
        {
            ProcessFocusKeyInfo()
                : pFocusGroup(0), CurFocusIdx(-1), PrevKeyCode(0), KeyCode(0), KeyboardIndex(0), KeysState(0),
                  ManualFocus(false), InclFocusEnabled(false), Initialized(false)
            {
            }

            FocusGroupDescr* pFocusGroup;
            Ptr<InteractiveObject> CurFocused;
            int CurFocusIdx;
            Render::Rect<float> Prev_aRect;
            unsigned long PrevKeyCode;
            unsigned long KeyCode;
            unsigned char KeyboardIndex;
            unsigned char KeysState;
            bool ManualFocus;
            bool InclFocusEnabled;
            bool Initialized;
        };

        // src: PDB 1.10.155 (struct InputEventsQueueEntry with its nested struct KeyEntry, members)
        struct InputEventsQueueEntry
        {
            struct KeyEntry
            {
                unsigned long WcharCode;
                unsigned long Code;
                unsigned char AsciiCode;
                unsigned char KeysState;
                unsigned char KeyboardIndex;
                bool KeyIsDown;
            };
        };

        typedef InputEventsQueueEntry::KeyEntry KeyEntry;

        // src: PDB 1.10.155 (class, the event type enumeration with its enumerator KeyDown)
        class Event
        {
        public:
            enum EventType
            {
                KeyDown = 5
            };
        };

        // src: PDB 1.10.155 (struct, members LastFocused, the stride of the focus groups is its size)
        struct FocusGroupDescr
        {
            unsigned char unknown000[0x28];
            WeakPtr<InteractiveObject> LastFocused;
            unsigned char unknown030[0x30];
        };

        // src: PDB 1.10.155 (class, members FocusGroups and FocusGroupIndexes, the focus methods)
        class MovieImpl
        {
        public:
            void InitFocusKeyInfo(ProcessFocusKeyInfo* info, const KeyEntry& key, bool includeEnabled, FocusGroupDescr* group = 0);
            void ProcessFocusKey(Event::EventType kind, const KeyEntry& key, ProcessFocusKeyInfo* info);
            void FinalizeProcessFocusKey(ProcessFocusKeyInfo* info);

            Ptr<InteractiveObject> GetFocusedCharacter(unsigned controllerIdx)
            {
                return Ptr<InteractiveObject>(GetFocusGroup(controllerIdx).LastFocused);
            }

        private:
            FocusGroupDescr& GetFocusGroup(unsigned controllerIdx) { return FocusGroups[FocusGroupIndexes[controllerIdx]]; }

            unsigned char unknown000[0x2950];
            FocusGroupDescr FocusGroups[16];
            unsigned char unknown2f50[4];
            unsigned char FocusGroupIndexes[16];
        };

        // src: PDB 1.10.155 (class, member pMovieImpl after the reference-counting head, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

        private:
            unsigned char unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        namespace AS3
        {
            class Object;
            class Class;
            class Traits;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class, base)
            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (class template, base, the first three virtual slots, the reference count word)
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr, GetPtr, the assignment from a pointer)
            template <class T>
            class SPtr
            {
            public:
                SPtr& SetPtr(T* object);
                SPtr& operator=(T* object) { return SetPtr(object); }

                T* GetPtr() const { return pObject; }

            public:
                T* pObject;
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class VM
            {
            private:
                unsigned char unknown000[0x2d0];
            };

            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, base, members ParentClass and pPrototype)
            class Class : public Object
            {
            private:
                SPtr<Class> ParentClass;
                SPtr<Object> pPrototype;
            };

            // src: PDB 1.10.155 (class, base, members pMovieRoot and ExtensionsEnabled, the gap between them, GetMovieImpl, GetLog)
            class ASVM : public VM
            {
            public:
                MovieRoot* pMovieRoot;
                unsigned char unknown2d8[0xe8];
                bool ExtensionsEnabled;

                MovieImpl* GetMovieImpl() const { return pMovieRoot->GetMovieImpl(); }
                Log* GetLog() const;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (classes, base, member pDispObj)
                    class DisplayObject : public Object
                    {
                    public:
                        unsigned char unknown040[0x20];
                        GFx::InteractiveObject* pDispObj;
                    };

                    class InteractiveObject : public DisplayObject
                    {
                    public:
                        GFx::InteractiveObject* GetIntObj() { return pDispObj; }
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, members pAS3CollectiblePtr and pAS3RawPtr, GetAS3Obj)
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
                    u.p = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
                    if (u.v & 1)
                        u.v -= 1;
                    return u.p;
                }

                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
                unsigned char unknown018[0x20];
            };

            // src: PDB 1.10.155 (class, bases, GetAS3IntObj)
            class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
            {
            public:
                Instances::fl_display::InteractiveObject* GetAS3IntObj() const
                {
                    return static_cast<Instances::fl_display::InteractiveObject*>(GetAS3Obj());
                }

                virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
            };

            // src: PDB 1.10.155 (ToAvmInteractiveObj)
            inline AvmInteractiveObj* ToAvmInteractiveObj(GFx::InteractiveObject* po)
            {
                if (!po)
                    return 0;
                return static_cast<AvmInteractiveObj*>(po->GetAvmObjImpl()->ToAvmInteractiveObjBase());
            }

            namespace Classes
            {
                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (class, base, moveFocus)
                    class FocusManager : public Class
                    {
                    public:
                        void moveFocus(SPtr<Instances::fl_display::InteractiveObject>& result, const ASString& keyToSimulate, Instances::fl_display::InteractiveObject* startFromMovie, bool includeFocusEnabledChars, unsigned long controllerIdx);
                    };

                    // written after the Scaleform GFx 4.3 source's structure: the focus is moved one step by simulating the named key
                    // for the movie, starting from the given object or the controller's focused one; the object focused afterwards is the result
                    void FocusManager::moveFocus(SPtr<Instances::fl_display::InteractiveObject>& result, const ASString& keyToSimulate, Instances::fl_display::InteractiveObject* startFromMovie, bool includeFocusEnabledChars, unsigned long controllerIdx)
                    {
                        ASVM& machine = static_cast<ASVM&>(GetVM());
                        if (machine.ExtensionsEnabled)
                        {
                            MovieImpl* movie = machine.GetMovieImpl();
                            Ptr<GFx::InteractiveObject> startObject;
                            if (startFromMovie)
                            {
                                startObject = startFromMovie->GetIntObj();
                            }
                            else
                                startObject = movie->GetFocusedCharacter(controllerIdx).GetPtr();

                            short keyValue;
                            KeyModifiers shiftState;
                            // the key values are the 0x26 (up), 0x28 (down), 0x25 (left), 0x27 (right) and 9 (tab) of the key code table
                            if (keyToSimulate == "up")
                                keyValue = 0x26;
                            else if (keyToSimulate == "down")
                                keyValue = 0x28;
                            else if (keyToSimulate == "left")
                                keyValue = 0x25;
                            else if (keyToSimulate == "right")
                                keyValue = 0x27;
                            else if (keyToSimulate == "tab")
                                keyValue = 9;
                            else if (keyToSimulate == "shifttab")
                            {
                                keyValue = 9;
                                shiftState.SetShiftPressed(true);
                            }
                            else
                            {
                                if (machine.GetLog())
                                    machine.GetLog()->LogWarning("moveFocus - invalid string id for key: '%s'",
                                        keyToSimulate.ToCStr());
                                return;
                            }
                            ProcessFocusKeyInfo focusInfo;
                            KeyEntry ke;
                            ke.KeyboardIndex = (unsigned char)controllerIdx;
                            ke.Code = keyValue;
                            ke.KeysState = shiftState.States;
                            movie->InitFocusKeyInfo(&focusInfo, ke, includeFocusEnabledChars);
                            focusInfo.CurFocused = startObject;
                            focusInfo.ManualFocus = true;
                            movie->ProcessFocusKey(Event::KeyDown, ke, &focusInfo);
                            movie->FinalizeProcessFocusKey(&focusInfo);

                            result = ToAvmInteractiveObj(focusInfo.CurFocused.GetPtr())->GetAS3IntObj();
                        }
                    }
                }
            }
        }
    }
}
