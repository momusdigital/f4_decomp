// Functions of bnet/GlobalInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include <stdexcept>
#include <bitset>
#include <memory>

// @f4 0x14264baa0
namespace ns_bnet_GlobalInfo_GetBNETKey {
extern unsigned __int64 bnet_g_bnet;

unsigned __int64 bnet_GlobalInfo_GetBNETKey()
{

	return bnet_g_bnet + 0x1af70;
}
}   // namespace ns_bnet_GlobalInfo_GetBNETKey

// @f4 0x14264bab0
// rewrite: subeq (insights hand-0x140cc8440)

// src: PC_PDB_2019 0x14264bab0 (declaration types; members are read and written at byte offsets)

extern uint64_t bnet_g_bnet;

uint64_t bnet_GlobalInfo_GetBeamKey()
{
    if (*(uint64_t*)((uint8_t*)(uint8_t*)bnet_g_bnet + 0x1b160) - *(uint64_t*)((uint8_t*)(uint8_t*)bnet_g_bnet + 0x1b150) != 0) {
        return *(uint64_t*)((uint8_t*)(uint8_t*)bnet_g_bnet + 0x1b150);
    } else {
        return (bnet_g_bnet + (uint64_t)0x1b170);
    }
}

// @f4 0x14264bb10
namespace ns_bnet_GlobalInfo_GetConnectionProvider {
extern "C" {
    extern void* bnet_g_bnet;
}

extern "C" void* bnet_GlobalInfo_GetConnectionProvider()
{
    void* ptr = bnet_g_bnet;

    if (ptr != nullptr)
    {
        return (void*)((uintptr_t)ptr + 8);
    }

    return nullptr;
}
}   // namespace ns_bnet_GlobalInfo_GetConnectionProvider

// @f4 0x14264bb30
namespace ns_bnet_GlobalInfo_GetCountry {
struct Type;

struct Type
{
	char pad00[0x1b124];
	unsigned int u1b124;
};

extern Type* bnet_g_bnet;

unsigned int bnet_GlobalInfo_GetCountry()
{

	return bnet_g_bnet->u1b124;
}
}   // namespace ns_bnet_GlobalInfo_GetCountry

// @f4 0x14264bb50
namespace ns_bnet_GlobalInfo_GetDefaultLegalDocumentFormat {
struct bnet_GlobalInfo_GetDefaultLegalDocumentFormat_Buffer
{
    const char* begin; // +0x00
    uint64_t    unk08;
    const char* end;   // +0x10
    uint64_t    unk18;
    char        empty[8]; // +0x20
};

struct bnet_GlobalInfo_GetDefaultLegalDocumentFormat_Manager
{
    uint8_t         unk00[0x1b128];
    bnet_GlobalInfo_GetDefaultLegalDocumentFormat_Buffer   buffer; // 0x1b128
};

extern bnet_GlobalInfo_GetDefaultLegalDocumentFormat_Manager* bnet_g_bnet;

// Returns the buffer text, or the inline empty string when the buffer is empty.


const char* bnet_GlobalInfo_GetDefaultLegalDocumentFormat()
{
    bnet_GlobalInfo_GetDefaultLegalDocumentFormat_Buffer& b = bnet_g_bnet->buffer;
    return (b.end - b.begin) ? b.begin : b.empty;
}
}   // namespace ns_bnet_GlobalInfo_GetDefaultLegalDocumentFormat

// @f4 0x14264bba0
extern unsigned __int64 bnet_g_bnet;
void bnet_Fingerprint_c_str(unsigned __int64);

void bnet_GlobalInfo_GetFingerprint()
{
	bnet_Fingerprint_c_str(bnet_g_bnet + 0x1b1b8);
}

// @f4 0x14264bbd0
namespace ns_bnet_GlobalInfo_GetLanguage {
struct Object {
    uint8_t pad0[0x1b120];
    long value;
};
extern Object* bnet_g_bnet;

long bnet_GlobalInfo_GetLanguage(void* p, void* q)
{
    return _InterlockedOr(&bnet_g_bnet->value, 0);
}
}   // namespace ns_bnet_GlobalInfo_GetLanguage

// @f4 0x14264bc00
namespace ns_bnet_GlobalInfo_GetNetworkPlatformInfo {
class bnet_GlobalInfo_GetNetworkPlatformInfo_Part
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();    virtual void Run(); // 0x18
};

struct bnet_GlobalInfo_GetNetworkPlatformInfo_Global
{
    uint64_t           unk00;
    bnet_GlobalInfo_GetNetworkPlatformInfo_Part part; // 0x08
};

extern bnet_GlobalInfo_GetNetworkPlatformInfo_Global* bnet_g_bnet;

// Reasoned: runs the part at 0x08 of the global object.
void bnet_GlobalInfo_GetNetworkPlatformInfo()
{
    bnet_g_bnet->part.Run();
}
}   // namespace ns_bnet_GlobalInfo_GetNetworkPlatformInfo

// @f4 0x14264bc20
namespace ns_bnet_GlobalInfo_GetPlatformOptions {
extern unsigned __int64 bnet_g_bnet;

unsigned __int64 bnet_GlobalInfo_GetPlatformOptions()
{

	return bnet_g_bnet + 0x1c5ec;
}
}   // namespace ns_bnet_GlobalInfo_GetPlatformOptions

// @f4 0x14264bc40
extern unsigned __int64 bnet_g_bnet;

unsigned __int64 bnet_GlobalInfo_GetProduct()
{

	return bnet_g_bnet + 0x1aae8;
}

// @f4 0x14264bc50
extern char str_empty;

class BGSProcedureRangeExecState
{
public:
    const void* bnet_GlobalInfo_GetServerToken() const;
};

const void* BGSProcedureRangeExecState::bnet_GlobalInfo_GetServerToken() const
{
    return &str_empty;
}

// @f4 0x14264bc60
namespace ns_bnet_GlobalInfo_GetSuspendTimePoint {
struct Type;
struct Arg1;

struct Type
{
	char pad00[0x1c7b8];
	unsigned __int64 u1c7b8;
};

struct Arg1
{
	unsigned __int64 u0;
};

extern Type* bnet_g_bnet;

Arg1* bnet_GlobalInfo_GetSuspendTimePoint(void*, Arg1* apArg1)
{
	apArg1->u0 = bnet_g_bnet->u1c7b8;
	return apArg1;
}
}   // namespace ns_bnet_GlobalInfo_GetSuspendTimePoint

// @f4 0x14264bc90
namespace ns_bnet_GlobalInfo_GetUserQueue {
extern unsigned __int64 bnet_g_bnet;

unsigned __int64 bnet_GlobalInfo_GetUserQueue()
{

	return bnet_g_bnet + 0x1a950;
}
}   // namespace ns_bnet_GlobalInfo_GetUserQueue

// @f4 0x14264bcb0
namespace ns_bnet_GlobalInfo_HasBNETKey {
extern "C" {
    extern void* bnet_g_bnet;
}

struct bnet_g_bnet_Struct
{
    uint8_t unk00[0x1af68];
    uint64_t unk1af68;
};

extern "C" bool bnet_GlobalInfo_HasBNETKey()
{
    bnet_g_bnet_Struct* obj = (bnet_g_bnet_Struct*)bnet_g_bnet;
    return (obj->unk1af68 > 0);
}
}   // namespace ns_bnet_GlobalInfo_HasBNETKey

// @f4 0x14264bcd0
namespace ns_bnet_GlobalInfo_HasBeamKey {
struct GlobalData
{
    uint8_t unk000000[0x1b150];
    uint64_t begin;
    uint64_t end;
    uint8_t unk1b168[8];
    uint8_t flag;
};

extern GlobalData* bnet_g_bnet;

bool bnet_GlobalInfo_HasBeamKey()
{
    uint8_t* base = (uint8_t*)bnet_g_bnet;
    uint64_t begin = *(uint64_t*)(base + 0x1b150);
    uint64_t end = *(uint64_t*)(base + 0x1b160);
    uint8_t* ptr = (uint8_t*)begin;
    if (end - begin == 0)
        ptr = base + 0x1b170;
    return ptr != 0 && *ptr != 0;
}
}   // namespace ns_bnet_GlobalInfo_HasBeamKey

// @f4 0x14264bd20
namespace ns_bnet_GlobalInfo_HasDefaultLegalDocumentFormat {
extern "C" {
    extern void* bnet_g_bnet;
}

struct bnet_g_bnet_Struct
{
    uint8_t unk00[0x1b140];
    uint64_t unk1b140;
};

extern "C" bool bnet_GlobalInfo_HasDefaultLegalDocumentFormat()
{
    bnet_g_bnet_Struct* obj = (bnet_g_bnet_Struct*)bnet_g_bnet;
    return (obj->unk1b140 > 0);
}
}   // namespace ns_bnet_GlobalInfo_HasDefaultLegalDocumentFormat

// @f4 0x14264bd50
namespace ns_bnet_GlobalInfo_IsSslCertificateIgnored {
struct Type;

struct Type
{
	char pad00[0x1a6d0];
	unsigned char u1a6d0;
};

extern Type* bnet_g_bnet;

unsigned int bnet_GlobalInfo_IsSslCertificateIgnored()
{

	return bnet_g_bnet->u1a6d0;
}
}   // namespace ns_bnet_GlobalInfo_IsSslCertificateIgnored

// @f4 0x14264bd70
namespace ns_bnet_GlobalInfo_IsSystemActive {
// src: PC_PDB_2019 0x14264bd70

// One word of bit flags, held inside a larger game object.
struct SmallBitset
{
    uint32_t words[1];                 // 0x00
};

struct BitsetOwner
{
    unsigned char unk00[0x1a948];      // fields before the bit flags
    SmallBitset bits;        // 0x1a948
};

extern BitsetOwner* bnet_g_bnet;

bool bnet_GlobalInfo_IsSystemActive(int, int position)
{
    size_t pos = (size_t)position;
    if (pos >= 20)
        std::_Xout_of_range("invalid bitset<N> position");
    return (bnet_g_bnet->bits.words[pos / 32] & (1u << (pos % 32))) != 0;
}
}   // namespace ns_bnet_GlobalInfo_IsSystemActive
