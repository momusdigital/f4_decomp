// Functions of bnet/Fingerprint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <vector>
#include <string.h>
#include <algorithm>
#include <windows.h>
#include <Windows.h>
#include <memory>
#include <intrin.h>

// @f4 0x1425af9e0
extern "C" void* bnet_impl_detail_ToValue_ctor_helper_address;
extern "C" void CryptLibrary_Hasher_160_dtor(void* self);

extern "C" void bnet_Fingerprint_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* ptr = *reinterpret_cast<void**>(p + 0x20);
    if (ptr != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper_address)(ptr);
        *reinterpret_cast<void**>(p + 0x20) = nullptr;
        *reinterpret_cast<void**>(p + 0x28) = nullptr;
        *reinterpret_cast<void**>(p + 0x30) = nullptr;
    }
    CryptLibrary_Hasher_160_dtor(self);
}

// @f4 0x142648220
namespace ns_bnet_Fingerprint_ctor {

struct Key
{
    Key();
    ~Key();

    uint64_t value;
};

// The growing part of the string; it frees itself when the rest of the constructor fails.
struct TextBuffer
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    uint16_t* first;
    uint16_t* last;
    uint16_t* end;
};

struct Text
{
    __forceinline Text(const Text& other) : length(0)
    {
        fixed[0] = 0;
        buffer.last = buffer.first;
        const uint64_t count = other.length;
        const uint16_t* first = other.buffer.first;
        const int64_t size = (reinterpret_cast<int64_t>(other.buffer.end) - reinterpret_cast<int64_t>(first)) >> 1;
        bnet_impl_detail_FixedString_Append_wchar_t_49(size != 0 ? first : other.fixed, count);
    }
    void bnet_impl_detail_FixedString_Append_wchar_t_49(const uint16_t* text, uint64_t length);

    TextBuffer buffer;
    uint64_t length;
    uint16_t fixed[1];
};

struct Entry
{
    __forceinline Entry(const Entry& source) : unk08(0), unk10(0), unk18(0), text(source.text) {}

    Key key;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    Text text;          // +0x20
};

__int64 bnet_Fingerprint_ctor(Entry* dest, const Entry& source, __int64 a2)
{
    dest->Entry::Entry(source);
    return reinterpret_cast<__int64>(dest);
}

}   // namespace ns_bnet_Fingerprint_ctor

// @f4 0x142648540
namespace ns_bnet_Fingerprint_operator_assign {
// A UTF-16 string with a small inline buffer: it uses its heap range when one is set, the inline buffer otherwise.
struct InlineWString {
    // copies the other string: starts empty on the inline buffer, then appends its characters

    unsigned __int64 Capacity() const { unsigned __int64 uiCap = pEnd - pBegin; return uiCap; }
    bool IsHeap() const { return Capacity() > 0; }
    const unsigned short* Data() const
    {
        if (IsHeap()) {
            return pBegin;
        }
        return Buffer;
    }
    InlineWString(const InlineWString& arOther) : uiLength(0)
    {
        Buffer[0] = 0;
        pCurrent = pBegin;
        const unsigned __int64 uiCount = arOther.uiLength;
        bnet_impl_detail_FixedString_Append_wchar_t_49(arOther.Data(), uiCount);
    }
    void bnet_impl_detail_FixedString_Append_wchar_t_49(const unsigned short* apData, unsigned __int64 auiCount);

    unsigned short* pBegin;
    unsigned short* pCurrent;
    unsigned short* pEnd;
    unsigned __int64 uiLength;
    unsigned short Buffer[0x30];
};

struct bnet_Fingerprint_operator_assign_Owner {
    bnet_Fingerprint_operator_assign_Owner(const bnet_Fingerprint_operator_assign_Owner& arOther);

    void* pFirst;
    void* pSecond;
    void* pThird;
    bool bFlag;
    InlineWString Text;
};

// bnet_Fingerprint_operator_assign: the copy constructor of the owner.
bnet_Fingerprint_operator_assign_Owner::bnet_Fingerprint_operator_assign_Owner(const bnet_Fingerprint_operator_assign_Owner& arOther)
    : pSecond(0), pThird(0), bFlag(false), Text(arOther.Text)
{
}
}   // namespace ns_bnet_Fingerprint_operator_assign

// @f4 0x142648d00
namespace ns_bnet_Fingerprint_allocateBSTR {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 auiSize);

// Allocates a length-prefixed copy of a UTF-16 string: a byte count header, the characters and a terminator.
struct bnet_Fingerprint_allocateBSTR_Owner {
    wchar_t* bnet_Fingerprint_allocateBSTR(const wchar_t* apString);
};

wchar_t* bnet_Fingerprint_allocateBSTR_Owner::bnet_Fingerprint_allocateBSTR(const wchar_t* apString)
{
    const unsigned __int64 uiLength = wcslen(apString);
    unsigned short* pBlock = (unsigned short*)bnet_impl_Memory_s_allocator(uiLength * 2 + 6);
    const unsigned short uiBytes = (unsigned short)(uiLength * 2);
    pBlock[0] = uiBytes;
    pBlock[1] = uiBytes >> 8;
    for (unsigned __int64 i = 0; i < uiLength; ++i) {
        pBlock[2 + i] = apString[i];
    }
    pBlock[2 + uiLength] = 0;
    return (wchar_t*)(pBlock + 2);
}
}   // namespace ns_bnet_Fingerprint_allocateBSTR

// @f4 0x142648db0
struct WideTextBuffer
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    std::vector<wchar_t> heap;
    size_t length;
    wchar_t buffer[32];

    const wchar_t* GetText() const;
};

// src: PC_PDB_2019 0x142648db0
const wchar_t* WideTextBuffer::GetText() const
{
    if (heap.capacity() > 0)
        return &heap[0];
    return buffer;
}

// @f4 0x142648e70
namespace ns_bnet_Fingerprint_connectWMI {
struct GUID
{
    uint32_t data1;
    uint16_t data2;
    uint16_t data3;
    uint8_t data4[8];
};

extern "C" __declspec(dllimport) long __stdcall CoCreateInstance(const GUID& clsid, void* outer, unsigned long context,
                                                                 const GUID& iid, void** object);
extern "C" __declspec(dllimport) long __stdcall CoSetProxyBlanket(void* proxy, unsigned long authnService,
                                                                  unsigned long authzService, wchar_t* serverName,
                                                                  unsigned long authnLevel, unsigned long impLevel,
                                                                  void* authInfo, unsigned long capabilities);

struct IWbemServices;

struct IWbemLocator
{
    virtual long QueryInterface(const GUID& iid, void** object);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual long ConnectServer(wchar_t* networkResource, wchar_t* user, wchar_t* password, wchar_t* locale,
                               long securityFlags, wchar_t* authority, void* context, IWbemServices** services);
};

struct WmiQuery
{
    void* unk00;
    IWbemLocator* locator;
    IWbemServices* services;
};

extern const GUID CLSID_WbemLocator;
extern const GUID IID_IWbemLocator;
extern const wchar_t str_ROOT_CIMV2[];
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* memory);

wchar_t* bnet_Fingerprint_allocateBSTR(WmiQuery* query, const wchar_t* text);

unsigned char bnet_Fingerprint_connectWMI(WmiQuery* query)
{
    if (CoCreateInstance(CLSID_WbemLocator, 0, 1, IID_IWbemLocator, (void**)&query->locator) < 0 || !query->locator)
        return false;

    wchar_t* path = bnet_Fingerprint_allocateBSTR(query, str_ROOT_CIMV2);
    long result = query->locator->ConnectServer(path, 0, 0, 0, 0, 0, 0, &query->services);
    bnet_impl_detail_ToValue_ctor_helper_address(path - 2);
    if (result < 0 || !query->services)
        return false;

    return CoSetProxyBlanket(query->services, 10, 0, 0, 3, 3, 0, 0) >= 0;
}
}   // namespace ns_bnet_Fingerprint_connectWMI

// @f4 0x142648fb0
extern "C" __declspec(dllimport) int __stdcall lstrlenW(const wchar_t* apString);

struct VariantValue
{
    uint16_t vt;
    uint16_t reserved[3];
    union
    {
        int32_t lVal;
        wchar_t* bstrVal;
    };
};

struct VariantReader
{
    bool bnet_Fingerprint_getWMIQueryResultDataStartAndSize(const VariantValue& arValue, const void*& arpData, uint32_t& arSize) const;
};

bool VariantReader::bnet_Fingerprint_getWMIQueryResultDataStartAndSize(const VariantValue& arValue, const void*& arpData, uint32_t& arSize) const
{
    switch (arValue.vt)
    {
    case 0:
    case 1:
        return false;
    case 3:
        arpData = &arValue.lVal;
        arSize = 4;
        return true;
    case 8:
        arpData = arValue.bstrVal;
        arSize = lstrlenW(arValue.bstrVal) * 2;
        return true;
    }
    return false;
}

// @f4 0x1426492a0
namespace ns_bnet_Fingerprint_initCOM {
extern "C" __declspec(dllimport) long __stdcall CoInitializeEx(void* reserved, uint32_t coinit);
extern "C" __declspec(dllimport) long __stdcall CoInitializeSecurity(void* secDesc, long cAuthSvc, void* asAuthSvc, void* reserved1, uint32_t authnLevel, uint32_t impLevel, void* authList, uint32_t capabilities, void* reserved3);

struct Cls {
    uint8_t unk00[0x18];
    uint8_t unk18;
};

extern "C" bool bnet_Fingerprint_initCOM(Cls* self)
{
    long hr = CoInitializeEx(nullptr, 0);
    if (hr == static_cast<long>(0x80010106)) {
        hr = CoInitializeEx(nullptr, 2);
    }
    if (static_cast<uint32_t>(hr) > 1) {
        return false;
    }
    self->unk18 = 1;
    long hr2 = CoInitializeSecurity(nullptr, -1, nullptr, nullptr, 0, 3, nullptr, 0, nullptr);
    unsigned int test = static_cast<unsigned int>(hr2) + 0x80000000U;
    if ((test & 0x80000000U) == 0 && hr2 != static_cast<long>(0x80010119)) {
        return false;
    }
    return true;
}
}   // namespace ns_bnet_Fingerprint_initCOM

// @f4 0x142649340
namespace ns_bnet_Fingerprint_queryWMI {
struct IEnumWbemClassObject;
struct IWbemContext;

// Local view of the Windows WMI interface: ExecQuery is vtable slot 20.
struct IWbemServices
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05(); virtual void Slot06(); virtual void Slot07(); virtual void Slot08(); virtual void Slot09();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual long __stdcall ExecQuery(wchar_t* language, wchar_t* query, long flags, IWbemContext* context, IEnumWbemClassObject** result);
};

extern void* (*bnet_impl_Memory_s_allocator_address)(size_t bytes);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);

namespace bnet
{
    class Fingerprint
    {
    private:
        void* unk00;
        void* unk08;
        IWbemServices* services;

        wchar_t* allocateBSTR(const wchar_t* source);

        static wchar_t* AllocString(const wchar_t* source)
        {
            size_t length = wcslen(source);
            unsigned short bytes = static_cast<unsigned short>(length) * 2;
            wchar_t* block = static_cast<wchar_t*>(bnet_impl_Memory_s_allocator_address(length * 2 + 6));
            block[0] = bytes;
            block[1] = bytes >> 8;
            for (size_t i = 0; i < length; ++i)
                block[i + 2] = source[i];
            block[length + 2] = 0;
            return block + 2;
        }

        static void FreeString(wchar_t* text)
        {
            bnet_impl_detail_ToValue_ctor_helper(text - 2);
        }

        bool queryWMI(const wchar_t* query, IEnumWbemClassObject** results);
    };

    // src: symbol bnet::Fingerprint::queryWMI
    bool Fingerprint::queryWMI(const wchar_t* query, IEnumWbemClassObject** results)
    {
        wchar_t* language = AllocString(L"WQL");
        wchar_t* text = allocateBSTR(query);
        long status = services->ExecQuery(language, text, 0x30, 0, results);
        FreeString(language);
        FreeString(text);
        if (status < 0)
            return false;
        return true;
    }
}
}   // namespace ns_bnet_Fingerprint_queryWMI

// @f4 0x142649420
namespace ns_bnet_Fingerprint_queryWMIValues {
extern uint8_t str_Win32_Processor;
extern uint8_t str_UniqueID;
extern uint8_t str_ProcessorID;
extern uint8_t str_Name_2;
extern uint8_t str_Manufacturer;
extern uint8_t str_MaxClockSpeed;
extern uint8_t str_Win32_BIOS;
extern uint8_t str_SMBIOSBIOSVersion;
extern uint8_t str_IdentificationCode;
extern uint8_t str_SerialNumber;
extern uint8_t str_ReleaseDate;
extern uint8_t str_Version;
extern uint8_t str_Win32_DiskDrive;
extern uint8_t str_Model;
extern uint8_t str_Signature;
extern uint8_t str_TotalHeads;
extern uint8_t str_Win32_BaseBoard;
extern uint8_t str_Win32_VideoController;
extern uint8_t str_VideoProcessor;
extern uint8_t str_AdapterDACType;
extern uint8_t str_Caption;
extern uint8_t str_AdapterRAM;
extern uint8_t str_AdapterCompatibility;

bool bnet_Fingerprint_handleWMIQueryResult(void* object, void* first, void* second);

struct Object
{
    void* first;
    void* second;
};

bool bnet_Fingerprint_queryWMIValues(void* object)
{
    Object entries[25] = {
        { &str_Win32_Processor, &str_UniqueID },
        { &str_Win32_Processor, &str_ProcessorID },
        { &str_Win32_Processor, &str_Name_2 },
        { &str_Win32_Processor, &str_Manufacturer },
        { &str_Win32_Processor, &str_MaxClockSpeed },
        { &str_Win32_BIOS, &str_Manufacturer },
        { &str_Win32_BIOS, &str_SMBIOSBIOSVersion },
        { &str_Win32_BIOS, &str_IdentificationCode },
        { &str_Win32_BIOS, &str_SerialNumber },
        { &str_Win32_BIOS, &str_ReleaseDate },
        { &str_Win32_BIOS, &str_Version },
        { &str_Win32_DiskDrive, &str_Model },
        { &str_Win32_DiskDrive, &str_Manufacturer },
        { &str_Win32_DiskDrive, &str_Signature },
        { &str_Win32_DiskDrive, &str_TotalHeads },
        { &str_Win32_BaseBoard, &str_Model },
        { &str_Win32_BaseBoard, &str_Manufacturer },
        { &str_Win32_BaseBoard, &str_Name_2 },
        { &str_Win32_BaseBoard, &str_SerialNumber },
        { &str_Win32_VideoController, &str_VideoProcessor },
        { &str_Win32_VideoController, &str_Name_2 },
        { &str_Win32_VideoController, &str_AdapterDACType },
        { &str_Win32_VideoController, &str_Caption },
        { &str_Win32_VideoController, &str_AdapterRAM },
        { &str_Win32_VideoController, &str_AdapterCompatibility },
    };

    for (uint32_t i = 0; i < 25; ++i)
    {
        if (!bnet_Fingerprint_handleWMIQueryResult(object, entries[i].first, entries[i].second))
            return false;
    }
    return true;
}
}   // namespace ns_bnet_Fingerprint_queryWMIValues

// @f4 0x1426496c0
namespace ns_bnet_Fingerprint_retrieveDeviceInformation {
struct Interface
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
};

struct Context
{
    uint64_t unk00;
    Interface* unk08;
    Interface* unk10;
    uint8_t unk18;
};

bool bnet_Fingerprint_initCOM(Context* context);
bool bnet_Fingerprint_connectWMI(Context* context);
bool bnet_Fingerprint_queryWMIValues(void*);
bool bnet_Fingerprint_retrieveDeviceInformationFallback(Context* context);

bool bnet_Fingerprint_retrieveDeviceInformation(Context* context)
{
    if (!bnet_Fingerprint_initCOM(context))
        return bnet_Fingerprint_retrieveDeviceInformationFallback(context);

    if (!bnet_Fingerprint_connectWMI(context)) {
        if (context->unk08) {
            context->unk08->unk10();
            context->unk08 = 0;
        }
        if (context->unk10) {
            context->unk10->unk10();
            context->unk10 = 0;
        }
        if (context->unk18)
            CoUninitialize();
        return bnet_Fingerprint_retrieveDeviceInformationFallback(context);
    }

    bool result = bnet_Fingerprint_queryWMIValues(context);
    if (context->unk08) {
        context->unk08->unk10();
        context->unk08 = 0;
    }
    if (context->unk10) {
        context->unk10->unk10();
        context->unk10 = 0;
    }
    if (context->unk18)
        CoUninitialize();
    return result;
}
}   // namespace ns_bnet_Fingerprint_retrieveDeviceInformation

// @f4 0x1426498d0
namespace ns_bnet_Fingerprint_retrieveMacAddress {
// Forward declaration for the adapter structure; only the AdapterName field is used in this function.
// The original accesses AdapterName at offset 0x10, so we pad accordingly.
struct IP_ADAPTER_ADDRESSES_LH {
    char pad[0x10];
    char *AdapterName;
};

// The original code uses these as function pointers (global .data variables holding code addresses).
extern unsigned __int64 (__fastcall *bnet_impl_Memory_s_allocator_address)(unsigned __int64 size);
extern unsigned __int64 (__fastcall *bnet_impl_detail_ToValue_ctor_helper)(struct IP_ADAPTER_ADDRESSES_LH *adapter);

// External functions as called from the disassembly.
extern int GetAdaptersAddresses(int a, int b, int c, unsigned __int64 d, unsigned __int64 e);
extern int bnet_impl_StringUtil_CodePointLength_char(char *a1);
extern int CryptLibrary_Hasher_160_AddData(unsigned __int64 *rcx, unsigned __int64 *rdx, int r8d);

int __fastcall bnet_Fingerprint_retrieveMacAddress(unsigned __int64 *a1)
{
    unsigned long result;
    unsigned long SizePointer = 0;

    // First call to GetAdaptersAddresses (get adapter list size?)
    result = GetAdaptersAddresses(0, 0x20u, 0, 0, (unsigned __int64)&SizePointer);

    if (result == 111) // 0x6f – the original treats this as “need to allocate”
    {
        // Obtain a pointer from the executable’s static data at address DAT_1465A34B8,
        // offset by 448 * SizePointer bytes (the game stores an array of IP_ADAPTER_ADDRESSES_LH there).
        struct IP_ADAPTER_ADDRESSES_LH *address = (struct IP_ADAPTER_ADDRESSES_LH *)bnet_impl_Memory_s_allocator_address(448LL * SizePointer);

        // Second call: actually query the adapter list into the allocated buffer.
        if (GetAdaptersAddresses(0, 0x20u, 0, (unsigned __int64)address, (unsigned __int64)&SizePointer) == 0)
        {
            // Process the adapter name extracted from the returned structure.
            int ret = bnet_impl_StringUtil_CodePointLength_char(address->AdapterName);
            // Pass the original argument a1, the adapter name, and the return value of the previous call.
            CryptLibrary_Hasher_160_AddData(a1, (unsigned __int64 *)address->AdapterName, ret);
        }
        // Return the value stored at DAT_1465A34C0, indexed/translated through v3.
        return (int)bnet_impl_detail_ToValue_ctor_helper(address);
    }
    // If the first call did not return 0x6f, just propagate the result.
    return (int)result;
}
}   // namespace ns_bnet_Fingerprint_retrieveMacAddress

// @f4 0x142649a70
namespace ns_bnet_Fingerprint_uninitCOM {
extern "C" void* imp_CoUninitialize;

struct Cls {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
    uint8_t flag18;
};

extern "C" bool bnet_Fingerprint_uninitCOM(Cls* self)
{
    void* p = self->ptr08;
    if (p != nullptr) {
        (*(void(**)(void*))(*(uint64_t*)p + 0x10))(p);
        self->ptr08 = nullptr;
    }
    void* q = self->ptr10;
    if (q != nullptr) {
        (*(void(**)(void*))(*(uint64_t*)q + 0x10))(q);
        self->ptr10 = nullptr;
    }
    if (self->flag18 != 0) {
        reinterpret_cast<void(*)()>(imp_CoUninitialize)();
    }
    return true;
}
}   // namespace ns_bnet_Fingerprint_uninitCOM
