#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <memory>
#include <utility>
#include <windows.h>
#define SECURITY_WIN32
#include <sspi.h>

size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);
void bnet_impl_FixedVector_push_back_BNetErrorResult(void* log, void* error);
void bnet_impl_Mutex_lock(void* mutex);
void bnet_impl_Mutex_unlock(void* mutex);

extern void* (*bnet_impl_Memory_s_allocator)(size_t size);
extern char str_Secur32_dll_InitSecurityInterface_Functi[];

namespace bnet { namespace _impl {

template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef size_t size_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    template <class U> operator StdAllocator<U>() const { StdAllocator<U> other = {}; return other; }
    T* allocate(size_t count);
    void deallocate(T* block, size_t count);
    template <class U> void destroy(U* object) { object->~U(); }
    template <class U, class V> void construct(U* object, V&& value) { new (object) U(value); }
    size_t max_size() const;
};

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString {
public:
    explicit FixedString(const C* text) : m_size(0)
    {
        m_buffer[0] = 0;
        Append(text, bnet_impl_StringUtil_CodePointLength_char(text));
    }

private:
    void Append(const C* text, size_t length);

    C* m_data;
    size_t m_size;
    C m_buffer[N];
};

} // namespace _detail
}} // namespace bnet::_impl

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char> > ErrorText;

struct ErrorInfo {
    uint64_t code;
    ErrorText text;

    ErrorInfo(uint64_t errorCode, const char* message) : code(errorCode), text(message) {}
};

struct MutexLock {
    void* mutex;
    explicit MutexLock(void* object) : mutex(object) { if (mutex) bnet_impl_Mutex_lock(mutex); }
    ~MutexLock() { if (mutex) bnet_impl_Mutex_unlock(mutex); }
};

struct ModuleFree {
    void operator()(HMODULE* module) const;
};

// A shared module handle: VS2012's std::shared_ptr<HMODULE> (a _Ptr_base that releases its reference when destroyed), with the
// two _Resetp instances this unit calls under their addresses.
class ModuleHandle : public std::_Ptr_base<HMODULE> {
public:
    explicit ModuleHandle(HMODULE* apModule) { std_shared_ptr_HINSTANCE_Resetp_HINSTANCE(apModule); }
    ModuleHandle(HMODULE* apModule, ModuleFree akFree, bnet::_impl::StdAllocator<HMODULE> akAllocator) { std_shared_ptr_Resetp_ModuleDeleter(apModule, akFree, akAllocator); }
    ModuleHandle(ModuleHandle&& arOther) throw() : std::_Ptr_base<HMODULE>(std::move(arOther)) {}
    ~ModuleHandle() throw() { this->_Decref(); }

private:
    void std_shared_ptr_HINSTANCE_Resetp_HINSTANCE(HMODULE* apModule);   // _Resetp
    void std_shared_ptr_Resetp_ModuleDeleter(HMODULE* apModule, ModuleFree akFree, bnet::_impl::StdAllocator<HMODULE> akAllocator);   // _Resetp with deleter and allocator
};

// Takes ownership of the module with a control block that holds the deleter and the allocator.
void ModuleHandle::std_shared_ptr_Resetp_ModuleDeleter(HMODULE* apModule, ModuleFree akFree, bnet::_impl::StdAllocator<HMODULE> akAllocator)
{
    typedef std::_Ref_count_del_alloc<HMODULE, ModuleFree, bnet::_impl::StdAllocator<HMODULE> > Refd;
    bnet::_impl::StdAllocator<Refd> kAllocator = akAllocator;
    try {
        Refd* pRep = kAllocator.allocate(1);
        ::new (pRep) Refd(apModule, akFree, kAllocator);
        this->_Reset0(apModule, pRep);
        std::_Enable_shared(apModule, pRep);
    } catch (...) {
        akFree(apModule);
        throw;
    }
}

struct SecurityContext {
    uint8_t unk00[0x18];
    uint8_t errorLog[0x368];
    uint8_t errorMutex[0x1a4b0];
    SecurityFunctionTableA functionTable;

    ModuleHandle LoadSecurityModule();
};

// src: reasoned from the strings "Security.dll", "Secur32.dll not found" and "InitSecurityInterfaceA"
ModuleHandle SecurityContext::LoadSecurityModule()
{
    HMODULE module = LoadLibraryA("Security.dll");
    if (!module) {
        ErrorInfo error(0x17000000000003, "Secur32.dll not found");
        {
            MutexLock lock(errorMutex);
            bnet_impl_FixedVector_push_back_BNetErrorResult(errorLog, &error);
        }
        return ModuleHandle(0);
    }

    ModuleHandle handle(new (bnet_impl_Memory_s_allocator(sizeof(HMODULE))) HMODULE(module), ModuleFree(),
                        bnet::_impl::StdAllocator<HMODULE>());

    INIT_SECURITY_INTERFACE_A init =
        reinterpret_cast<INIT_SECURITY_INTERFACE_A>(GetProcAddress(module, "InitSecurityInterfaceA"));
    if (!init) {
        ErrorInfo error(0x17000000000003, "Secur32.dll InitSecurityInterface not found");
        {
            MutexLock lock(errorMutex);
            bnet_impl_FixedVector_push_back_BNetErrorResult(errorLog, &error);
        }
        return ModuleHandle(0);
    }

    PSecurityFunctionTableA table = init();
    if (!table) {
        ErrorInfo error(0x17000000000003, str_Secur32_dll_InitSecurityInterface_Functi);
        {
            MutexLock lock(errorMutex);
            bnet_impl_FixedVector_push_back_BNetErrorResult(errorLog, &error);
        }
        return ModuleHandle(0);
    }

    functionTable = *table;
    return handle;
}
