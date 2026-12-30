#include "f4_common.h"
#include "MemoryManager.h"

extern char MemoryManager_Instance_cbuffer[];                                  // MemoryManager::cbuffer (PC_PDB_2019 data name)
extern unsigned int MemoryManager_Instance_uiinitFence;                            // MemoryManager::uiinitFence
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitFence); // MemoryManager::UpdateInitState

inline MemoryManager& QMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

inline void __cdecl operator delete(void* apMemory) throw() { QMemoryManager().Deallocate(apMemory, false); }

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pString;
};

namespace bnet
{
    enum BNetError
    {
        BNET_ERROR_NONE
    };

    namespace _impl
    {
        class AsyncOperation;

        template <class T, class E>
        class Observable;

        template <class T_Observable>
        class Observer
        {
        public:
            ~Observer() { Release(); }
            void Release();

            T_Observable* pObservable;
        };
    }

    class AsyncOperationProxy
    {
    public:
        _impl::Observer<_impl::Observable<_impl::AsyncOperation, BNetError> > kObserver;  // 00
        uint64_t uiUnk08;
        uint64_t uiUnk10;
        uint64_t uiUnk18;
    };
}

namespace BSPlatform
{
    class BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequestBase() {}

        void* BSPlatform_BSAsyncRequestBase_scalar_deleting_dtor(unsigned int auiFlags);

        bnet::AsyncOperationProxy asyncProxy;  // 08
        __int64 iCreateTime;                   // 28
        BSFixedString sName;                   // 30
        unsigned int uNameCrc32;               // 38
    };
}

// src: PC_PDB_2019 0x142593e80
// Q14: BSPlatform::BSAsyncRequestBase::`scalar deleting destructor' (compiler-generated), written by hand
void* BSPlatform::BSAsyncRequestBase::BSPlatform_BSAsyncRequestBase_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->BSAsyncRequestBase::~BSAsyncRequestBase();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
