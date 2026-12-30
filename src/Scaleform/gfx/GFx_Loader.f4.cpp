// Functions of Scaleform/gfx/GFx_Loader in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1420414c0  Scaleform/gfx/GFx_Loader.cpp:307
// GFx::ParseControl vftable
extern const void* const Scaleform_GFx_ParseControl_vftable[];

// an empty function the loader calls first (folded no-op; unnamed in the symbol map)
void GFx_ValidateEvaluation();

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void operator delete(void* p);
    };

    // (RefCountImpl::AddRef/Release are folded into RefCountVImpl's in the game's symbol map)
    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr() { if (pObject) pObject->Release(); }
        operator C*() const { return pObject; }

        C* pObject;
    };

    namespace GFx
    {
        class FileOpenerBase;
        class ZlibSupportBase;

        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_None,
                State_FileOpener = 12,
                State_ParseControl = 16,
                State_ZlibSupport = 29
            };

            State(StateType st) : SType(st) {}
            virtual ~State();

            StateType SType;
        };

        // The game's ParseControl vftable (Scaleform_GFx_ParseControl_vftable) has no symbol-map name, so its ctor stores it by hand.
        class __declspec(novtable) ParseControl : public State
        {
        public:
            enum ParseFlags
            {
                ParseNone = 0
            };

            ParseControl(unsigned parseFlags = ParseNone) : State(State_ParseControl), ParseFlags(parseFlags)
            {
                *reinterpret_cast<const void* const**>(this) = Scaleform_GFx_ParseControl_vftable;
            }

            unsigned ParseFlags;
        };

        class StateBag
        {
        public:
            virtual ~StateBag();
            virtual void vf08();
            virtual void SetState(State::StateType state, State* pstate);
        };

        class ResourceLib : public RefCountBase<ResourceLib, 2>
        {
        public:
            ResourceLib(bool debugHeap);

            void* pWeakLib;
            void* PinSet;
            bool DebugFlag;
        };

        class LoaderImpl : public RefCountBase<LoaderImpl, 2>
        {
        public:
            LoaderImpl(ResourceLib* plib, bool debugHeap);

            void* unk10[13];
        };

        class Loader : public StateBag
        {
        public:
            enum LoadConstants
            {
                LoadDebugHeap = 0x10000000
            };

            struct LoaderConfig
            {
                unsigned DefLoadFlags;
                Ptr<FileOpenerBase> pFileOpener;
                Ptr<ZlibSupportBase> pZLibSupport;
            };

        private:
            void InitLoader(const LoaderConfig& cfg);

        public:
            LoaderImpl* pImpl;
            ResourceLib* pStrongResourceLib;
            unsigned DefLoadFlags;
        };

        // src: PC_PDB_2019 0x1420414c0
        void Loader::InitLoader(const LoaderConfig& cfg)
        {
            GFx_ValidateEvaluation();
            bool debugHeap = (cfg.DefLoadFlags & LoadDebugHeap) != 0;
            DefLoadFlags = cfg.DefLoadFlags;
            pStrongResourceLib = new ResourceLib(debugHeap);
            pImpl = new LoaderImpl(pStrongResourceLib, debugHeap);
            if (pImpl)
            {
                SetState(State::State_FileOpener, (State*)(FileOpenerBase*)cfg.pFileOpener);
                SetState(State::State_ParseControl, Ptr<ParseControl>(*new ParseControl(ParseControl::ParseNone)));
                SetState(State::State_ZlibSupport, (State*)(ZlibSupportBase*)cfg.pZLibSupport);
            }
        }
    }
}
