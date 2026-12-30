// Functions of CryptLibrary/CryptLibrary in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <assert.h>
#include <atomic>
#include <new>

// @f4 0x1425fba10
namespace ns_CryptLibrary_CryptLibrary_Initialize {
extern uint8_t CryptLibrary_CryptLibrary_sInitialized;
extern uint64_t CryptLibrary_CryptLibrary_sAllocator;
extern uint64_t CryptLibrary_Hasher_256_dtor_data;
extern uint32_t CryptLibrary_Compressor_sConfig;
extern char str_src_CryptLibrary_cpp[];
extern char str_sInitialized_CryptLibrary_a[];

struct GlobalPair {
    uint64_t first;
    uint64_t second;
};

void CryptLibrary_CryptLibrary_Initialize(GlobalPair* pair, const uint32_t* value)
{
    if (CryptLibrary_CryptLibrary_sInitialized)
    {
        _wassert((const wchar_t*)str_sInitialized_CryptLibrary_a, (const wchar_t*)str_src_CryptLibrary_cpp, 15);
    }
    CryptLibrary_CryptLibrary_sInitialized = 1;
    CryptLibrary_CryptLibrary_sAllocator = pair->first;
    CryptLibrary_Hasher_256_dtor_data = pair->second;
    CryptLibrary_Compressor_sConfig = *value;
}
}   // namespace ns_CryptLibrary_CryptLibrary_Initialize

// @f4 0x1425fbac0
namespace ns_CryptLibrary_CryptLibrary_Shutdown {
struct HandlePair
{
    unsigned __int64 m_uiHandle;
    unsigned __int64 m_uiContext;
};
extern HandlePair CryptLibrary_CryptLibrary_sAllocator;
extern unsigned char CryptLibrary_CryptLibrary_sInitialized;
void CryptLibrary_CryptLibrary_Shutdown(void)
{
    HandlePair kZero;
    kZero.m_uiHandle = 0;
    kZero.m_uiContext = 0;
    CryptLibrary_CryptLibrary_sAllocator = kZero;
    CryptLibrary_CryptLibrary_sInitialized = (unsigned char)kZero.m_uiHandle;
}
}   // namespace ns_CryptLibrary_CryptLibrary_Shutdown
