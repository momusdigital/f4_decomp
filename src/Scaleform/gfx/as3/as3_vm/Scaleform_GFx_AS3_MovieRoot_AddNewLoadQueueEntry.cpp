#include "f4_common.h"

namespace Scaleform
{
    class MemoryHeap
    {
    public:
        virtual void CreateArena();
        virtual void DestroyArena();
        virtual bool ArenaIsEmpty();
        virtual MemoryHeap* CreateHeap();
        virtual void SetLimitHandler();
        virtual void SetLimit();
        virtual void AddRef();
        virtual void Release();
        virtual void Reserved40();
        virtual void Reserved48();
        virtual void* Alloc(size_t size, const void* info);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

inline void* operator new(size_t size, Scaleform::MemoryHeap* heap)
{
    return heap->Alloc(size, 0);
}

inline void operator delete(void*, Scaleform::MemoryHeap*)
{
}

namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        volatile int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C& object) : pObject(&object) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* GetPtr() const { return pObject; }
        C* operator->() const { return pObject; }
        operator bool() const { return pObject != 0; }

        C* pObject;
    };

    class String
    {
    public:
        size_t GetLength() const;

        void* pData;
    };

    namespace GFx
    {
        class State : public RefCountVImpl
        {
        };

        class TaskManager : public State
        {
        };

        class StateBag
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
            virtual void SetState(int stateType, State* state);
            virtual State* GetState(int stateType) const;
            virtual State* GetStateAddRef(int stateType) const;

            Ptr<TaskManager> GetTaskManager() const { return *static_cast<TaskManager*>(GetStateAddRef(0x18)); }
        };

        class LoaderImpl
        {
        public:
            static bool IsProtocolImage(const String& url, bool* pbilinear, bool* puserProtocol);
        };

        class MovieDefBindStates;

        class LoadStates : public RefCountVImpl
        {
        public:
            LoadStates(LoaderImpl* ploader, StateBag* pstates, MovieDefBindStates* pbindStates);

            uint8_t unknown10[0x80];
        };

        class MovieDefImpl : public RefCountVImpl
        {
        public:
            uint8_t unknown10[0x18];
            LoaderImpl* pLoaderImpl;  // 0x28
        };

        class LoadQueueEntry
        {
        public:
            enum LoadMethod
            {
                LM_None,
                LM_Url
            };

            virtual ~LoadQueueEntry();

            uint8_t unknown08[0x10];
            String URL;  // 0x18
        };

        class MovieImpl : public RefCountVImpl, public StateBag
        {
        public:
            void AddLoadQueueEntry(LoadQueueEntry* pentry);
            LoaderImpl* GetLoaderImpl() const { return pMainMovieDef->pLoaderImpl; }

            uint8_t unknown18[0x28];
            MemoryHeap* pHeap;          // 0x40
            Ptr<MovieDefImpl> pMainMovieDef;  // 0x48
        };

        namespace AS3
        {
            namespace Instances
            {
                namespace fl_net
                {
                    class URLRequest;
                }
                namespace fl_display
                {
                    class Loader;
                }
            }

            class LoadQueueEntry : public GFx::LoadQueueEntry
            {
            public:
                LoadQueueEntry(Instances::fl_net::URLRequest* request, Instances::fl_display::Loader* loader, GFx::LoadQueueEntry::LoadMethod method, bool quietOpen);

                uint8_t unknown20[0x40];
            };

            class MovieRoot
            {
            public:
                void AddNewLoadQueueEntry(Instances::fl_net::URLRequest* urlRequest, Instances::fl_display::Loader* loader, GFx::LoadQueueEntry::LoadMethod method);
                void AddLoadQueueEntryMT(LoadQueueEntry* pqueueEntry);
                MovieImpl* GetMovieImpl() const { return pMovieImpl; }

                virtual void Reserved00();
                virtual void Reserved08();
                virtual void Reserved10();
                virtual void Reserved18();
                virtual void Reserved20();
                virtual void Reserved28();
                virtual void Reserved30();
                virtual void Reserved38();
                virtual void Reserved40();
                virtual void Reserved48();
                virtual void Reserved50();
                virtual void Reserved58();
                virtual void Reserved60();
                virtual void Reserved68();
                virtual void Reserved70();
                virtual void Reserved78();
                virtual void Reserved80();
                virtual void Reserved88();
                virtual void Reserved90();
                virtual void Reserved98();
                virtual void ReservedA0();
                virtual void ReservedA8();
                virtual void ReservedB0();
                virtual void ReservedB8();
                virtual void ReservedC0();
                virtual void ReservedC8();
                virtual void ReservedD0();
                virtual void ReservedD8();
                virtual void ReservedE0();
                virtual void ReservedE8();
                virtual void ReservedF0();
                virtual void ReservedF8();
                virtual void Reserved100();
                virtual void Reserved108();
                virtual void Reserved110();
                virtual void Reserved118();
                virtual void ProcessLoadQueueEntry(GFx::LoadQueueEntry* pentry, LoadStates* pls);

                volatile int RefCount;
                MovieImpl* pMovieImpl;  // 0x10
            };

            // src: PC_PDB_2019 0x14207d3d0
            void MovieRoot::AddNewLoadQueueEntry(Instances::fl_net::URLRequest* urlRequest, Instances::fl_display::Loader* loader, GFx::LoadQueueEntry::LoadMethod method)
            {
                LoadQueueEntry* pentry = new (pMovieImpl->pHeap) LoadQueueEntry(urlRequest, loader, method, false);
                if (pentry)
                {
                    bool sync;
                    bool imageProtocol = LoaderImpl::IsProtocolImage(pentry->URL, 0, &sync);
                    if (imageProtocol && sync)
                    {
                        Ptr<LoadStates> pls = *new (Scaleform_Memory_pGlobalHeap) LoadStates(GetMovieImpl()->GetLoaderImpl(), GetMovieImpl()->GetStateBagImpl(), 0);
                        ProcessLoadQueueEntry(pentry, pls.GetPtr());
                        delete pentry;
                    }
                    else if (pentry->URL.GetLength() && !imageProtocol && pMovieImpl->GetTaskManager())
                    {
                        AddLoadQueueEntryMT(pentry);
                    }
                    else
                    {
                        pMovieImpl->AddLoadQueueEntry(pentry);
                    }
                }
            }
        }
    }
}
