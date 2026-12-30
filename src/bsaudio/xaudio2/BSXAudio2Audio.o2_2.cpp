// Functions of bsaudio/xaudio2/BSXAudio2Audio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xapo.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x141af4e90  sdk/directx/include/xaudio2.h:1230
namespace ns_XAudio2Create {
// src: PC_PDB_2019 0x141af4e90
struct GUID_141af4e90 { unsigned int Data1; unsigned short Data2; unsigned short Data3; unsigned char Data4[8]; };
extern "C" __declspec(dllimport) long __stdcall CoCreateInstance(const GUID_141af4e90& rclsid, void* pUnkOuter, unsigned int dwClsContext, const GUID_141af4e90& riid, void** ppv);

extern const GUID_141af4e90 GUID_db05ea35_0329_4d4b_a53a_6dead03d3852; // CLSID XAudio2_Debug
extern const GUID_141af4e90 GUID_5a508685_a254_4fba_9b82_9a24b00306af; // CLSID XAudio2
extern const GUID_141af4e90 GUID_8bcf1f58_9fe7_4583_8ac6_e2adc465c8bb; // IID IXAudio2

enum XAUDIO2_WINDOWS_PROCESSOR_SPECIFIER { XAUDIO2_DEFAULT_PROCESSOR = 1 };

struct IXAudio2
{
    virtual long __stdcall QueryInterface(const GUID_141af4e90& riid, void** ppv);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual unsigned int __stdcall GetDeviceCount(unsigned int* pCount);
    virtual long __stdcall GetDeviceDetails(unsigned int Index, void* pDeviceDetails);
    virtual long __stdcall Initialize(unsigned int Flags, XAUDIO2_WINDOWS_PROCESSOR_SPECIFIER XAudio2Processor);
};

long XAudio2Create(IXAudio2** ppXAudio2, unsigned int Flags, XAUDIO2_WINDOWS_PROCESSOR_SPECIFIER XAudio2Processor)
{
    IXAudio2* pXAudio2;
    long hr = CoCreateInstance((Flags & 1) ? GUID_db05ea35_0329_4d4b_a53a_6dead03d3852 : GUID_5a508685_a254_4fba_9b82_9a24b00306af, 0, 1, GUID_8bcf1f58_9fe7_4583_8ac6_e2adc465c8bb, (void**)&pXAudio2);
    if (hr >= 0)
    {
        hr = pXAudio2->Initialize(Flags, XAudio2Processor);
        if (hr >= 0)
            *ppXAudio2 = pXAudio2;
        else
            pXAudio2->Release();
    }
    return hr;
}
}   // namespace ns_XAudio2Create

// @f4 0x141af4f30  sdk/directx/include/xaudio2fx.h:136
namespace ns_XAudio2CreateReverb {
// src: Windows SDK (guiddef.h, objbase.h)
struct GUID_141af4f30
{
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    uint8_t  Data4[8];
};
extern "C" __declspec(dllimport) long __stdcall CoCreateInstance(const GUID_141af4f30& rclsid, void* outer, unsigned long context, const GUID_141af4f30& riid, void** object);

extern const GUID_141af4f30 GUID_c4f82dd4_cb4e_4ce1_8bdb_ee32d4198269;
extern const GUID_141af4f30 GUID_6a93130e_1d53_41d1_a9cf_e758800bb179;
extern const GUID_141af4f30 GUID_00000000_0000_0000_c000_000000000046;

// Creates the COM object, picking the class by bit 0 of the flags.
long XAudio2CreateReverb(void** ppApo, uint32_t Flags)
{
    return CoCreateInstance((Flags & 1) ? GUID_c4f82dd4_cb4e_4ce1_8bdb_ee32d4198269 : GUID_6a93130e_1d53_41d1_a9cf_e758800bb179, NULL, 1 /* CLSCTX_INPROC_SERVER */, GUID_00000000_0000_0000_c000_000000000046, ppApo);
}
}   // namespace ns_XAudio2CreateReverb
