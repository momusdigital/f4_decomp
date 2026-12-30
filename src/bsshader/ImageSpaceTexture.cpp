// Functions of bsshader/ImageSpaceTexture in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include "MemoryManager.h"
#include "shared/Texture.h"
#include "types/ImageSpaceTexture.h"

// @f4 0x1428cd910  bsshader/ImageSpaceTexture.cpp:42
void ImageSpaceTexture_dtor(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}

// @f4 0x1428cd920  bsshader/ImageSpaceTexture.cpp:81
namespace ns_ImageSpaceTexture_SetTextureRenderTarget {
struct ImageSpaceTexture;

#pragma pack(push, 1)
struct ImageSpaceTexture
{
	char pad00[0x8];
	unsigned __int64 pTexture;
	unsigned int iRenderTarget;
	unsigned __int64 u14;
    void SetTextureRenderTarget(int auiArg1);
};
#pragma pack(pop)

void ImageSpaceTexture::SetTextureRenderTarget(int aiRenderTarget)
{
	iRenderTarget = (unsigned int)aiRenderTarget;
	pTexture = 0;
	u14 = 0xffffffffffffffff;
}
}   // namespace ns_ImageSpaceTexture_SetTextureRenderTarget

// @f4 0x1428cd940  bsshader/ImageSpaceTexture.cpp:93
namespace ns_ImageSpaceTexture_SetTextureDepthBuffer {
class NiTexture;
struct ImageSpaceTexture {
    char pad00[8];
    NiTexture* pTexture;      // 08
    int32_t iRenderTarget;   // 10
    uint32_t iDepthBuffer;   // 14
    int32_t iStencilBuffer;  // 18
    void SetTextureDepthBuffer(int kind);
};

// Initializes to the kind with no data and two invalid indices.
void ImageSpaceTexture::SetTextureDepthBuffer(int aiDepthBuffer)
{
    iRenderTarget = -1;
    iStencilBuffer = -1;
    pTexture = 0;
    iDepthBuffer = aiDepthBuffer;
}
}   // namespace ns_ImageSpaceTexture_SetTextureDepthBuffer

// @f4 0x1428cd960  bsshader/ImageSpaceTexture.cpp:105
namespace ns_ImageSpaceTexture_SetTextureStencilBuffer {
struct ImageSpaceTexture;

struct ImageSpaceTexture
{
	char pad00[0x8];
	unsigned __int64 pTexture;
	unsigned __int64 u10;
	unsigned int iStencilBuffer;
    void SetTextureStencilBuffer(int auiArg1);
};

void ImageSpaceTexture::SetTextureStencilBuffer(int aiStencilBuffer)
{
	u10 = 0xffffffffffffffff;
	pTexture = 0;
	iStencilBuffer = (unsigned int)aiStencilBuffer;
}
}   // namespace ns_ImageSpaceTexture_SetTextureStencilBuffer

// @f4 0x1428cd980  bsshader/ImageSpaceTexture.cpp:117
namespace ns_ImageSpaceTexture_SetTexture {
class NiTexture;
struct ImageSpaceTexture {
    char pad00[8];
    void* pTexture;      // 08
    int64_t handle;  // 10
    int32_t iStencilBuffer;   // 18
    void SetTexture(NiTexture* data);
};

// Initializes with the data, an invalid handle and an invalid index.
void ImageSpaceTexture::SetTexture(NiTexture* apTex)
{
    pTexture = apTex;
    handle = -1;
    iStencilBuffer = -1;
}
}   // namespace ns_ImageSpaceTexture_SetTexture

// @f4 0x1428cd9a0  bsshader/ImageSpaceTexture.cpp:278
namespace ns_ImageSpaceTexture_GetDimensions {
extern int32_t BSGraphics_gRenderTargetManager[];

struct ImageSpaceTexture {
    uint64_t unk00;
    uint64_t pTexture;
    int32_t iRenderTarget;
    int32_t iDepthBuffer;
    int32_t iStencilBuffer;
    void GetDimensions(int32_t* outFirst, int32_t* outSecond);
};

void ImageSpaceTexture::GetDimensions(int32_t* auiWidth_out, int32_t* auiHeight_out)
{
    if (pTexture != 0)
        return;

    if (iRenderTarget >= 0)
    {
        int64_t index = (int64_t)iRenderTarget;
        *auiWidth_out = BSGraphics_gRenderTargetManager[index * 8];
        index = (int64_t)iRenderTarget;
        *auiHeight_out = BSGraphics_gRenderTargetManager[index * 8 + 1];
        return;
    }

    if (iDepthBuffer >= 0)
    {
        int64_t index = (int64_t)iDepthBuffer;
        *auiWidth_out = BSGraphics_gRenderTargetManager[index * 6 + 800];
        index = (int64_t)iDepthBuffer;
        *auiHeight_out = BSGraphics_gRenderTargetManager[index * 6 + 801];
        return;
    }

    if (iStencilBuffer >= 0)
    {
        int64_t index = (int64_t)iStencilBuffer;
        *auiWidth_out = BSGraphics_gRenderTargetManager[index * 6 + 800];
        index = (int64_t)iStencilBuffer;
        *auiHeight_out = BSGraphics_gRenderTargetManager[index * 6 + 801];
    }
}
}   // namespace ns_ImageSpaceTexture_GetDimensions

// @f4 0x1428cda50  bsshader/ImageSpaceTexture.cpp:71
// Answers the block's secondary link.
void* ImageSpaceTexture_GetTexture(void** block)
{
    return block[1];
}

// @f4 0x1428cda60  bsshader/ImageSpaceTexture.cpp:48
namespace ns_ImageSpaceTexture_GetRenderTarget {
struct ImageSpaceTexture {
    uint64_t unk00;
    uint64_t pTexture;
    int iRenderTarget;
    int GetRenderTarget();
};

int ImageSpaceTexture::GetRenderTarget() {
    return iRenderTarget;
}
}   // namespace ns_ImageSpaceTexture_GetRenderTarget

// @f4 0x1428cda70  bsshader/ImageSpaceTexture.cpp:54
namespace ns_ImageSpaceTexture_GetDepthBuffer {
struct ImageSpaceTexture {
    uint64_t unk00;
    uint64_t pTexture;
    uint32_t iRenderTarget;
    int iDepthBuffer;
    int GetDepthBuffer();
};

int ImageSpaceTexture::GetDepthBuffer() {
    return iDepthBuffer;
}
}   // namespace ns_ImageSpaceTexture_GetDepthBuffer

// @f4 0x1428cda80  bsshader/ImageSpaceTexture.cpp:60
namespace ns_ImageSpaceTexture_GetStencilBuffer {
struct ImageSpaceTexture {
    uint64_t unk00;
    uint64_t pTexture;
    uint64_t unk10;
    int iStencilBuffer;
    int GetStencilBuffer();
};

int ImageSpaceTexture::GetStencilBuffer() {
    return iStencilBuffer;
}
}   // namespace ns_ImageSpaceTexture_GetStencilBuffer

// @f4 0x1428cda90  bsshader/ImageSpaceTexture.cpp:130
namespace ns_ImageSpaceTexture_ClearTexture {
#pragma pack(push, 4)
class NiTexture;
struct ImageSpaceTexture {
    char pad00[8];
    NiTexture* pTexture;      // 08
    int64_t handle;  // 10
    int32_t iStencilBuffer;   // 18
    void* extra;     // 1C
    void ClearTexture();
};
#pragma pack(pop)

// Initializes with no data, an invalid handle and index, and no extra data.
void ImageSpaceTexture::ClearTexture()
{
    handle = -1;
    iStencilBuffer = -1;
    pTexture = 0;
    extra = 0;
}
}   // namespace ns_ImageSpaceTexture_ClearTexture

// @f4 0x1428cdab0  bsshader/ImageSpaceTexture.cpp:146

void ImageSpaceTexture::SetFilterMode(int value) {
    iFilterMode = value;
}

// @f4 0x1428cdac0  bsshader/ImageSpaceTexture.cpp:156

void ImageSpaceTexture::SetClampMode(int value) {
    iClampMode = value;
}

// @f4 0x1428cdad0  bsshader/ImageSpaceTexture.cpp:165
namespace ns_ImageSpaceTexture_SetToDevice {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum TextureFilterMode
    {
        TEXTURE_FILTER_MODE_NEAREST,
        TEXTURE_FILTER_MODE_BILERP,
        TEXTURE_FILTER_MODE_TRILERP,
        TEXTURE_FILTER_MODE_ANISO,
        TEXTURE_FILTER_MODE_COMP_BILERP
    };

    class Texture;

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;          // 000
    uint32_t vsResourceModifiedBits;    // 004
    uint32_t vsSamplerModifiedBits;     // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;    // 014
    uint32_t psSamplerModifiedBits;     // 018
    uint32_t unk01C;
    uint32_t unk020;
    uint32_t unk024;
    uint32_t unk028;
    uint32_t unk02C;
    uint32_t unk030;
    uint32_t unk034;
    uint32_t unk038;
    uint32_t unk03C;
    uint32_t unk040;
    uint32_t unk044;
    uint32_t unk048;
    uint32_t unk04C;
    uint32_t unk050;
    uint32_t unk054;
    uint32_t unk058;
    uint32_t unk05C;
    uint32_t unk060;
    uint32_t unk064;
    uint32_t unk068;
    uint32_t unk06C;
    uint32_t unk070;
    uint32_t unk074;
    uint32_t unk078;
    uint32_t unk07C;
    uint32_t unk080;
    uint32_t unk084;
    uint32_t unk088;
    uint32_t unk08C;
    uint32_t unk090;
    uint32_t unk094;
    uint32_t unk098;
    uint32_t unk09C;
    uint32_t unk0A0;
    uint32_t unk0A4;
    uint32_t unk0A8;
    uint32_t unk0AC;
    uint32_t unk0B0;
    uint32_t unk0B4;
    uint32_t unk0B8;
    uint32_t unk0BC;
    uint32_t unk0C0;
    uint32_t unk0C4;
    uint32_t unk0C8;
    uint32_t unk0CC;
    uint32_t unk0D0;
    uint32_t unk0D4;
    uint32_t unk0D8;
    uint32_t vsTextureAddressMode[16];  // 0DC
    uint32_t unk11C;
    uint32_t unk120;
    uint32_t unk124;
    uint32_t unk128;
    uint32_t unk12C;
    uint32_t unk130;
    uint32_t unk134;
    uint32_t unk138;
    uint32_t unk13C;
    uint32_t unk140;
    uint32_t unk144;
    uint32_t unk148;
    uint32_t unk14C;
    uint32_t unk150;
    uint32_t unk154;
    uint32_t unk158;
    uint32_t unk15C;
    void* vsTexture[16];                // 160
    uint32_t vsTextureMinLodMode[16];   // 1E0
    uint32_t unk220;
    uint32_t unk224;
    uint32_t unk228;
    uint32_t unk22C;
    uint32_t unk230;
    uint32_t unk234;
    uint32_t unk238;
    uint32_t unk23C;
    uint32_t unk240;
    uint32_t unk244;
    uint32_t unk248;
    uint32_t unk24C;
    uint32_t unk250;
    uint32_t unk254;
    uint32_t unk258;
    uint32_t unk25C;
    uint32_t unk260;
    uint32_t unk264;
    uint32_t unk268;
    uint32_t unk26C;
    uint32_t unk270;
    uint32_t unk274;
    uint32_t unk278;
    uint32_t unk27C;
    uint32_t unk280;
    uint32_t unk284;
    uint32_t unk288;
    uint32_t unk28C;
    uint32_t unk290;
    uint32_t unk294;
    uint32_t unk298;
    uint32_t unk29C;
    uint32_t unk2A0;
    uint32_t unk2A4;
    uint32_t unk2A8;
    uint32_t unk2AC;
    uint32_t unk2B0;
    uint32_t unk2B4;
    uint32_t unk2B8;
    uint32_t unk2BC;
    uint32_t unk2C0;
    uint32_t unk2C4;
    uint32_t unk2C8;
    uint32_t unk2CC;
    uint32_t unk2D0;
    uint32_t unk2D4;
    uint32_t unk2D8;
    uint32_t unk2DC;
    uint32_t unk2E0;
    uint32_t unk2E4;
    uint32_t unk2E8;
    uint32_t unk2EC;
    uint32_t unk2F0;
    uint32_t unk2F4;
    uint32_t unk2F8;
    uint32_t unk2FC;
    uint32_t unk300;
    uint32_t unk304;
    uint32_t unk308;
    uint32_t unk30C;
    uint32_t unk310;
    uint32_t unk314;
    uint32_t unk318;
    uint32_t unk31C;
    uint32_t unk320;
    uint32_t unk324;
    uint32_t unk328;
    uint32_t unk32C;
    uint32_t unk330;
    uint32_t unk334;
    uint32_t unk338;
    uint32_t unk33C;
    uint32_t unk340;
    uint32_t unk344;
    uint32_t unk348;
    uint32_t unk34C;
    uint32_t unk350;
    uint32_t unk354;
    uint32_t unk358;
    uint32_t unk35C;
    uint32_t psTextureAddressMode[16];  // 360
    uint32_t psTextureFilterMode[16];   // 3A0
    void* psTexture[16];                // 3E0
    uint32_t psTextureMinLodMode[16];   // 460
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint64_t unkA68;
    uint64_t unkA70;
    uint64_t unkA78;
    uint64_t unkA80;
    uint64_t unkA88;
    uint64_t unkA90;
    uint64_t unkA98;
    uint64_t unkAA0;
    uint64_t unkAA8;
    uint64_t unkAB0;
    uint64_t unkAB8;
    uint64_t unkAC0;
    uint64_t unkAC8;
    uint64_t unkAD0;
    uint64_t unkAD8;
    uint64_t unkAE0;
    uint64_t unkAE8;
    uint64_t unkAF0;
    uint64_t unkAF8;
    uint64_t unkB00;
    uint64_t unkB08;
    uint64_t unkB10;
    uint64_t unkB18;
    uint64_t unkB20;
    uint64_t unkB28;
    uint64_t unkB30;
    uint64_t unkB38;
    uint64_t unkB40;
    uint64_t unkB48;
    uint64_t unkB50;
    uint64_t unkB58;
    uint64_t unkB60;
    uint64_t unkB68;
    uint64_t unkB70;
    uint64_t unkB78;
    uint64_t unkB80;
    uint64_t unkB88;
    uint64_t unkB90;
    uint64_t unkB98;
    uint64_t unkBA0;
    uint64_t unkBA8;
    uint64_t unkBB0;
    uint64_t unkBB8;
    uint64_t unkBC0;
    uint64_t unkBC8;
    uint64_t unkBD0;
    uint64_t unkBD8;
    uint64_t unkBE0;
    uint64_t unkBE8;
    uint64_t unkBF0;
    uint64_t unkBF8;
    uint64_t unkC00;
    uint64_t unkC08;
    uint64_t unkC10;
    uint64_t unkC18;
    uint64_t unkC20;
    uint64_t unkC28;
    uint64_t unkC30;
    uint64_t unkC38;
    uint64_t unkC40;
    uint64_t unkC48;
    uint64_t unkC50;
    uint64_t unkC58;
    uint64_t unkC60;
    uint64_t unkC68;
    uint64_t unkC70;
    uint64_t unkC78;
    uint64_t unkC80;
    uint64_t unkC88;
    uint64_t unkC90;
    uint64_t unkC98;
    uint64_t unkCA0;
    uint64_t unkCA8;
    uint64_t unkCB0;
    uint64_t unkCB8;
    uint64_t unkCC0;
    uint64_t unkCC8;
    uint64_t unkCD0;
    uint64_t unkCD8;
    uint64_t unkCE0;
    uint64_t unkCE8;
    uint64_t unkCF0;
    uint64_t unkCF8;
    uint64_t unkD00;
    uint64_t unkD08;
    uint64_t unkD10;
    uint64_t unkD18;
    uint64_t unkD20;
    uint64_t unkD28;
    uint64_t unkD30;
    uint64_t unkD38;
    uint64_t unkD40;
    uint64_t unkD48;
    uint64_t unkD50;
    uint64_t unkD58;
    uint64_t unkD60;
    uint64_t unkD68;
    uint64_t unkD70;
    uint64_t unkD78;
    uint64_t unkD80;
    uint64_t unkD88;
    uint64_t unkD90;
    uint64_t unkD98;
    uint64_t unkDA0;
    uint64_t unkDA8;
    uint64_t unkDB0;
    uint64_t unkDB8;
    uint64_t unkDC0;
    uint64_t unkDC8;
    uint64_t unkDD0;
    uint64_t unkDD8;
    uint64_t unkDE0;
    uint64_t unkDE8;
    uint64_t unkDF0;
    uint64_t unkDF8;
    uint64_t unkE00;
    uint64_t unkE08;
    uint64_t unkE10;
    uint64_t unkE18;
    uint64_t unkE20;
    uint64_t unkE28;
    uint64_t unkE30;
    uint64_t unkE38;
    uint64_t unkE40;
    uint64_t unkE48;
    uint64_t unkE50;
    uint64_t unkE58;
    uint64_t unkE60;
    uint64_t unkE68;
    uint64_t unkE70;
    uint64_t unkE78;
    uint64_t unkE80;
    uint64_t unkE88;
    uint64_t unkE90;
    uint64_t unkE98;
    uint64_t unkEA0;
    uint64_t unkEA8;
    uint64_t unkEB0;
    uint64_t unkEB8;
    uint64_t unkEC0;
    uint64_t unkEC8;
    uint64_t unkED0;
    uint64_t unkED8;
    uint64_t unkEE0;
    uint64_t unkEE8;
    uint64_t unkEF0;
    uint64_t unkEF8;
    uint64_t unkF00;
    uint64_t unkF08;
    uint64_t unkF10;
    uint64_t unkF18;
    uint64_t unkF20;
    uint64_t unkF28;
    uint64_t unkF30;
    uint64_t unkF38;
    uint64_t unkF40;
    uint64_t unkF48;
    uint64_t unkF50;
    uint64_t unkF58;
    uint64_t unkF60;
    uint64_t unkF68;
    uint64_t unkF70;
    uint64_t unkF78;
    uint64_t unkF80;
    uint64_t unkF88;
    uint64_t unkF90;
    uint64_t unkF98;
    uint64_t unkFA0;
    uint64_t unkFA8;
    uint64_t unkFB0;
    uint64_t unkFB8;
    uint64_t unkFC0;
    uint64_t unkFC8;
    uint64_t unkFD0;
    uint64_t unkFD8;
    uint64_t unkFE0;
    uint64_t unkFE8;
    uint64_t unkFF0;
    uint64_t unkFF8;
    uint64_t unk1000;
    uint64_t unk1008;
    uint64_t unk1010;
    uint64_t unk1018;
    uint64_t unk1020;
    uint64_t unk1028;
    uint64_t unk1030;
    uint64_t unk1038;
    uint64_t unk1040;
    uint64_t unk1048;
    uint64_t unk1050;
    uint64_t unk1058;
    uint64_t unk1060;
    uint64_t unk1068;
    uint64_t unk1070;
    uint64_t unk1078;
    uint64_t unk1080;
    uint64_t unk1088;
    uint64_t unk1090;
    uint64_t unk1098;
    uint64_t unk10A0;
    uint64_t unk10A8;
    uint64_t unk10B0;
    uint64_t unk10B8;
    uint64_t unk10C0;
    uint64_t unk10C8;
    uint64_t unk10D0;
    uint64_t unk10D8;
    uint64_t unk10E0;
    uint64_t unk10E8;
    uint64_t unk10F0;
    uint64_t unk10F8;
    uint64_t unk1100;
    uint64_t unk1108;
    uint64_t unk1110;
    uint64_t unk1118;
    uint64_t unk1120;
    uint64_t unk1128;
    uint64_t unk1130;
    uint64_t unk1138;
    uint64_t unk1140;
    uint64_t unk1148;
    uint64_t unk1150;
    uint64_t unk1158;
    uint64_t unk1160;
    uint64_t unk1168;
    uint64_t unk1170;
    uint64_t unk1178;
    uint64_t unk1180;
    uint64_t unk1188;
    uint64_t unk1190;
    uint64_t unk1198;
    uint64_t unk11A0;
    uint64_t unk11A8;
    uint64_t unk11B0;
    uint64_t unk11B8;
    uint64_t unk11C0;
    uint64_t unk11C8;
    uint64_t unk11D0;
    uint64_t unk11D8;
    uint64_t unk11E0;
    uint64_t unk11E8;
    uint64_t unk11F0;
    uint64_t unk11F8;
    uint64_t unk1200;
    uint64_t unk1208;
    uint64_t unk1210;
    uint64_t unk1218;
    uint64_t unk1220;
    uint64_t unk1228;
    uint64_t unk1230;
    uint64_t unk1238;
    uint64_t unk1240;
    uint64_t unk1248;
    uint64_t unk1250;
    uint64_t unk1258;
    uint64_t unk1260;
    uint64_t unk1268;
    uint64_t unk1270;
    uint64_t unk1278;
    uint64_t unk1280;
    uint64_t unk1288;
    uint64_t unk1290;
    uint64_t unk1298;
    uint64_t unk12A0;
    uint64_t unk12A8;
    uint64_t unk12B0;
    uint64_t unk12B8;
    uint64_t unk12C0;
    uint64_t unk12C8;
    uint64_t unk12D0;
    uint64_t unk12D8;
    uint64_t unk12E0;
    uint64_t unk12E8;
    uint64_t unk12F0;
    uint64_t unk12F8;
    uint64_t unk1300;
    uint64_t unk1308;
    uint64_t unk1310;
    uint64_t unk1318;
    uint64_t unk1320;
    uint64_t unk1328;
    uint64_t unk1330;
    uint64_t unk1338;
    uint64_t unk1340;
    uint64_t unk1348;
    uint64_t unk1350;
    uint64_t unk1358;
    uint64_t unk1360;
    uint64_t unk1368;
    uint64_t unk1370;
    uint64_t unk1378;
    uint64_t unk1380;
    uint64_t unk1388;
    uint64_t unk1390;
    uint64_t unk1398;
    uint64_t unk13A0;
    uint64_t unk13A8;
    uint64_t unk13B0;
    uint64_t unk13B8;
    uint64_t unk13C0;
    uint64_t unk13C8;
    uint64_t unk13D0;
    uint64_t unk13D8;
    uint64_t unk13E0;
    uint64_t unk13E8;
    uint64_t unk13F0;
    uint64_t unk13F8;
    uint64_t unk1400;
    uint64_t unk1408;
    uint64_t unk1410;
    uint64_t unk1418;
    uint64_t unk1420;
    uint64_t unk1428;
    uint64_t unk1430;
    uint64_t unk1438;
    uint64_t unk1440;
    uint64_t unk1448;
    uint64_t unk1450;
    uint64_t unk1458;
    uint64_t unk1460;
    uint64_t unk1468;
    uint64_t unk1470;
    uint64_t unk1478;
    uint64_t unk1480;
    uint64_t unk1488;
    uint64_t unk1490;
    uint64_t unk1498;
    uint64_t unk14A0;
    uint64_t unk14A8;
    uint64_t unk14B0;
    uint64_t unk14B8;
    uint64_t unk14C0;
    uint64_t unk14C8;
    uint64_t unk14D0;
    uint64_t unk14D8;
    uint64_t unk14E0;
    uint64_t unk14E8;
    uint64_t unk14F0;
    uint64_t unk14F8;
    uint64_t unk1500;
    uint64_t unk1508;
    uint64_t unk1510;
    uint64_t unk1518;
    uint64_t unk1520;
    uint64_t unk1528;
    uint64_t unk1530;
    uint64_t unk1538;
    uint64_t unk1540;
    uint64_t unk1548;
    uint64_t unk1550;
    uint64_t unk1558;
    uint64_t unk1560;
    uint64_t unk1568;
    uint64_t unk1570;
    uint64_t unk1578;
    uint64_t unk1580;
    uint64_t unk1588;
    uint64_t unk1590;
    uint64_t unk1598;
    uint64_t unk15A0;
    uint64_t unk15A8;
    uint64_t unk15B0;
    uint64_t unk15B8;
    uint64_t unk15C0;
    uint64_t unk15C8;
    uint64_t unk15D0;
    uint64_t unk15D8;
    uint64_t unk15E0;
    uint64_t unk15E8;
    uint64_t unk15F0;
    uint64_t unk15F8;
    uint64_t unk1600;
    uint64_t unk1608;
    uint64_t unk1610;
    uint64_t unk1618;
    uint64_t unk1620;
    uint64_t unk1628;
    uint64_t unk1630;
    uint64_t unk1638;
    uint64_t unk1640;
    uint64_t unk1648;
    uint64_t unk1650;
    uint64_t unk1658;
    uint64_t unk1660;
    uint64_t unk1668;
    uint64_t unk1670;
    uint64_t unk1678;
    uint64_t unk1680;
    uint64_t unk1688;
    uint64_t unk1690;
    uint64_t unk1698;
    uint64_t unk16A0;
    uint64_t unk16A8;
    uint64_t unk16B0;
    uint64_t unk16B8;
    uint64_t unk16C0;
    uint64_t unk16C8;
    uint64_t unk16D0;
    uint64_t unk16D8;
    uint64_t unk16E0;
    uint64_t unk16E8;
    uint64_t unk16F0;
    uint64_t unk16F8;
    uint64_t unk1700;
    uint64_t unk1708;
    uint64_t unk1710;
    uint64_t unk1718;
    uint64_t unk1720;
    uint64_t unk1728;
    uint64_t unk1730;
    uint64_t unk1738;
    uint64_t unk1740;
    uint64_t unk1748;
    uint64_t unk1750;
    uint64_t unk1758;
    uint64_t unk1760;
    uint64_t unk1768;
    uint64_t unk1770;
    uint64_t unk1778;
    uint64_t unk1780;
    uint64_t unk1788;
    uint64_t unk1790;
    uint64_t unk1798;
    uint64_t unk17A0;
    uint64_t unk17A8;
    uint64_t unk17B0;
    uint64_t unk17B8;
    uint64_t unk17C0;
    uint64_t unk17C8;
    uint64_t unk17D0;
    uint64_t unk17D8;
    uint64_t unk17E0;
    uint64_t unk17E8;
    uint64_t unk17F0;
    uint64_t unk17F8;
    uint64_t unk1800;
    uint64_t unk1808;
    uint64_t unk1810;
    uint64_t unk1818;
    uint64_t unk1820;
    uint64_t unk1828;
    uint64_t unk1830;
    uint64_t unk1838;
    uint64_t unk1840;
    uint64_t unk1848;
    uint64_t unk1850;
    uint64_t unk1858;
    uint64_t unk1860;
    uint64_t unk1868;
    uint64_t unk1870;
    uint64_t unk1878;
    uint64_t unk1880;
    uint64_t unk1888;
    uint64_t unk1890;
    uint64_t unk1898;
    uint64_t unk18A0;
    uint64_t unk18A8;
    uint64_t unk18B0;
    uint64_t unk18B8;
    uint64_t unk18C0;
    uint64_t unk18C8;
    uint64_t unk18D0;
    uint64_t unk18D8;
    uint64_t unk18E0;
    uint64_t unk18E8;
    uint64_t unk18F0;
    uint64_t unk18F8;
    uint64_t unk1900;
    uint64_t unk1908;
    uint64_t unk1910;
    uint64_t unk1918;
    uint64_t unk1920;
    uint64_t unk1928;
    uint64_t unk1930;
    uint64_t unk1938;
    uint64_t unk1940;
    uint64_t unk1948;
    uint64_t unk1950;
    uint64_t unk1958;
    uint64_t unk1960;
    uint64_t unk1968;
    uint64_t unk1970;
    uint64_t unk1978;
    uint64_t unk1980;
    uint64_t unk1988;
    uint64_t unk1990;
    uint64_t unk1998;
    uint64_t unk19A0;
    uint64_t unk19A8;
    uint64_t unk19B0;
    uint64_t unk19B8;
    uint64_t unk19C0;
    uint64_t unk19C8;
    uint64_t unk19D0;
    uint64_t unk19D8;
    uint64_t unk19E0;
    uint64_t unk19E8;
    uint64_t unk19F0;
    uint64_t unk19F8;
    uint64_t unk1A00;
    uint64_t unk1A08;
    uint64_t unk1A10;
    uint64_t unk1A18;
    uint64_t unk1A20;
    uint64_t unk1A28;
    uint64_t unk1A30;
    uint64_t unk1A38;
    uint64_t unk1A40;
    uint64_t unk1A48;
    uint64_t unk1A50;
    uint64_t unk1A58;
    uint64_t unk1A60;
    uint64_t unk1A68;
    uint64_t unk1A70;
    uint64_t unk1A78;
    uint64_t unk1A80;
    uint64_t unk1A88;
    uint64_t unk1A90;
    uint64_t unk1A98;
    uint64_t unk1AA0;
    uint64_t unk1AA8;
    uint64_t unk1AB0;
    uint64_t unk1AB8;
    uint64_t unk1AC0;
    uint64_t unk1AC8;
    uint64_t unk1AD0;
    uint64_t unk1AD8;
    uint64_t unk1AE0;
    uint64_t unk1AE8;
    uint64_t unk1AF0;
    uint64_t unk1AF8;
    uint64_t unk1B00;
    uint64_t unk1B08;
    uint64_t unk1B10;
    uint64_t unk1B18;
    uint64_t unk1B20;
    uint64_t unk1B28;
    uint64_t unk1B30;
    uint64_t unk1B38;
    uint64_t unk1B40;
    uint64_t unk1B48;
    uint64_t unk1B50;
    uint64_t unk1B58;
    uint64_t unk1B60;
    uint64_t unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* BSGraphics_pCurContext;
extern RenderThreadContext* BSGraphics_pDefaultContext;

namespace BSGraphics
{
class Renderer
{
public:
    // src: PC_PDB_2019 0x140aec4b0
    void SetTexture(uint32_t slot, Texture* texture);

    // src: reasoned name
    void SetTextureMode(uint32_t slot, TextureAddressMode addressMode, TextureFilterMode filterMode)
    {
        RenderThreadContext* context = BSGraphics_pCurContext;
        RendererShadowState* state;
        if (context) {
            state = &context->shadowState;
        } else {
            state = &BSGraphics_pDefaultContext->shadowState;
        }
        if (state->psTextureAddressMode[slot] != addressMode) {
            state->psTextureAddressMode[slot] = addressMode;
            state->psSamplerModifiedBits |= 1 << slot;
        }
        if (state->psTextureFilterMode[slot] != filterMode) {
            state->psTextureFilterMode[slot] = filterMode;
            state->psSamplerModifiedBits |= 1 << slot;
        }
    }
};

class RenderTargetManager
{
public:
    // src: PC_PDB_2019 0x141d31e50
    void SetTextureRenderTarget(uint32_t slot, int target, bool copy);
    // src: PC_PDB_2019 0x141d31ff0
    void SetTextureDepth(uint32_t slot, int target);
    // src: PC_PDB_2019 0x141d32170
    void SetTextureStencil(uint32_t slot, int target);
};
}

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;

class NiTexture
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t unk18;
    uint64_t m_pkPrev;
    uint64_t m_pkNext;
    uint64_t spStream_pPtr;
    BSGraphics::Texture* rendererTexture;  // 38
};

// A texture bound for an image-space shader: a render target, a depth or stencil buffer, or a plain texture.
class ImageSpaceTexture
{
public:
    bool isRenderTarget;                        // 00
    NiTexture* texture;                         // 08
    int renderTarget;                           // 10
    int depthBuffer;                            // 14
    int stencilBuffer;                          // 18
    BSGraphics::TextureFilterMode filterMode;   // 1C
    BSGraphics::TextureAddressMode addressMode; // 20

    void SetToDevice(uint32_t slot);
};

// src: PC_PDB_2019 0x1428cdad0
void ImageSpaceTexture::SetToDevice(uint32_t auiStage)
{
    BSGraphics_gRenderer.SetTextureMode(auiStage, addressMode, filterMode);
    if (renderTarget >= 0) {
        BSGraphics_gRenderTargetManager.SetTextureRenderTarget(auiStage, renderTarget, false);
    } else if (depthBuffer >= 0) {
        BSGraphics_gRenderTargetManager.SetTextureDepth(auiStage, depthBuffer);
    } else if (stencilBuffer >= 0) {
        BSGraphics_gRenderTargetManager.SetTextureStencil(auiStage, stencilBuffer);
    } else {
        BSGraphics_gRenderer.SetTexture(auiStage, texture->rendererTexture);
    }
}
}   // namespace ns_ImageSpaceTexture_SetToDevice

// @f4 0x1428cdbd0  bsshader/ImageSpaceTexture.cpp:193
namespace ns_ImageSpaceTexture_SetCSTextureToDevice {
// ImageSpaceTexture::SetCSTextureToDevice  // src: PDB 1.10.155

extern unsigned tls_index;                  // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) void* BSGraphics_pCurContext;  // BSGraphics::pCurrentContext  // src: PDB 1.10.155
extern void* BSGraphics_pDefaultContext;                     // BSGraphics::pDefaultContext  // src: CommonLibF4
extern unsigned char BSGraphics_gRenderTargetManager[];           // BSGraphics::gRenderTargetManager  // src: PDB 1.10.155
extern unsigned char BSGraphics_gRenderer[];           // BSGraphics::gRenderer  // src: PDB 1.10.155

// BSGraphics::RenderTargetManager::SetCSTextureRenderTarget  // src: PDB 1.10.155
extern void BSGraphics_RenderTargetManager_SetCSTextureRenderTarget(void* aManager, unsigned int aStage, int aRenderTarget, bool aUnknown);

// BSGraphics::RenderTargetManager::SetCSTextureDepthStencil  // src: PDB 1.10.155
extern void BSGraphics_RenderTargetManager_SetCSTextureDepthStencil(void* aManager, unsigned int aStage, int aDepthBuffer);

// BSGraphics::Renderer::SetCSTexture  // src: PDB 1.10.155
extern void BSGraphics_Renderer_SetCSTexture(void* aRenderer, unsigned int aStage, void* aRendererTexture);

struct NiTexture
{
    char pad_0000[0x38];
    void* pRendererTexture; // 0x38  // src: PDB 1.10.155
};

struct ImageSpaceTexture
{
    bool bForceAniso;               // 0x00  // src: PDB 1.10.155
    char pad_0001[7];
    NiTexture* pTexture;            // 0x08  // src: PDB 1.10.155
    int iRenderTarget;              // 0x10  // src: PDB 1.10.155
    int iDepthBuffer;               // 0x14  // src: PDB 1.10.155
    int iStencilBuffer;             // 0x18  // src: PDB 1.10.155
    int iFilterMode;                // 0x1C  // src: PDB 1.10.155
    int iClampMode;                 // 0x20  // src: PDB 1.10.155
    bool AcquiredTarget;            // 0x24  // src: PDB 1.10.155
    void SetCSTextureToDevice(unsigned int auiStage);
};

struct BSGraphicsRendererShadowState
{
    char pad_0000[0x20];
    int uiCSTextureStateDirty;      // 0x0020  // src: PDB 1.10.155
    char pad_0024[0x47C];
    int eCSTextureAddressMode[16];  // 0x04A0  // src: PDB 1.10.155
    int eCSTextureFilterMode[16];   // 0x04E0  // src: PDB 1.10.155
};

struct BSGraphicsRenderer
{
    char pad_0000[0x1B70];
    BSGraphicsRendererShadowState shadowState; // 0x1B70  // src: PDB 1.10.155
};

void ImageSpaceTexture::SetCSTextureToDevice(unsigned int auiStage)
{
    int iFilterMode = this->iFilterMode;
    int iClampMode = this->iClampMode;
    BSGraphicsRendererShadowState* shadowState;
    if (BSGraphics_pCurContext != nullptr)
        shadowState = &((BSGraphicsRenderer*)BSGraphics_pCurContext)->shadowState;
    else
        shadowState = &((BSGraphicsRenderer*)BSGraphics_pDefaultContext)->shadowState;

    if (shadowState->eCSTextureAddressMode[auiStage] != iClampMode)
    {
        shadowState->eCSTextureAddressMode[auiStage] = iClampMode;
        shadowState->uiCSTextureStateDirty |= 1 << auiStage;
    }
    if (shadowState->eCSTextureFilterMode[auiStage] != iFilterMode)
    {
        shadowState->eCSTextureFilterMode[auiStage] = iFilterMode;
        shadowState->uiCSTextureStateDirty |= 1 << auiStage;
    }

    int iRenderTarget = this->iRenderTarget;
    if (iRenderTarget >= 0)
    {
        BSGraphics_RenderTargetManager_SetCSTextureRenderTarget(BSGraphics_gRenderTargetManager, auiStage, iRenderTarget, false);
    }
    else
    {
        int iDepthBuffer = this->iDepthBuffer;
        if (iDepthBuffer >= 0)
        {
            BSGraphics_RenderTargetManager_SetCSTextureDepthStencil(BSGraphics_gRenderTargetManager, auiStage, iDepthBuffer);
        }
        else
        {
            BSGraphics_Renderer_SetCSTexture(BSGraphics_gRenderer, auiStage, pTexture->pRendererTexture);
        }
    }
}
}   // namespace ns_ImageSpaceTexture_SetCSTextureToDevice

// @f4 0x1428cdcb0  bsshader/ImageSpaceTexture.cpp:215
namespace ns_ImageSpaceTexture_SetVSTextureToDevice {
struct ThreadState {
    uint8_t pad0[0x8];
    uint32_t flags;
    uint8_t padc[0xd0];
    uint32_t values1[16];
    uint32_t values2[16];
};

struct RawState {
    uint8_t pad00[0x1b70];
    ThreadState data;
};

extern __declspec(thread) RawState* BSGraphics_pCurContext;
extern RawState* BSGraphics_pDefaultContext;
extern unsigned char BSGraphics_gRenderTargetManager[];
extern unsigned char BSGraphics_gRenderer[];

struct NiTexture {
    uint8_t pad0[0x38];
    void* ptr38;
};

struct ImageSpaceTexture {
    bool bForceAniso;
    uint8_t pad1[0x7];
    NiTexture* pTexture;
    int32_t iRenderTarget;
    int32_t iDepthBuffer;
    int32_t iStencilBuffer;
    uint32_t iFilterMode;
    uint32_t iClampMode;
    bool AcquiredTarget;

    void SetVSTextureToDevice(uint32_t auiStage);
};

void BSGraphics_RenderTargetManager_SetVSTextureRenderTarget(void* target, uint32_t stage, int32_t renderTarget, bool flag);
void BSGraphics_RenderTargetManager_SetVSTextureDepthStencil(void* target, uint32_t stage, int32_t depthBuffer);
void BSGraphics_Renderer_SetVSTexture(void* target, uint32_t stage, void* texture);

void ImageSpaceTexture::SetVSTextureToDevice(uint32_t auiStage)
{
    uint32_t filterMode = (&iFilterMode)[0];
    uint32_t clampMode = (&iClampMode)[0];
    RawState* statePtr = BSGraphics_pCurContext;
    ThreadState* state = statePtr ? &statePtr->data : &BSGraphics_pDefaultContext->data;
    if (state->values1[auiStage] != clampMode) {
        state->values1[auiStage] = clampMode;
        state->flags |= 1 << auiStage;
    }
    if (state->values2[auiStage] != filterMode) {
        state->values2[auiStage] = filterMode;
        state->flags |= 1 << auiStage;
    }
    if (iRenderTarget >= 0) {
        BSGraphics_RenderTargetManager_SetVSTextureRenderTarget(BSGraphics_gRenderTargetManager, auiStage, iRenderTarget, false);
        return;
    }
    if (iDepthBuffer >= 0) {
        BSGraphics_RenderTargetManager_SetVSTextureDepthStencil(BSGraphics_gRenderTargetManager, auiStage, iDepthBuffer);
        return;
    }
    BSGraphics_Renderer_SetVSTexture(BSGraphics_gRenderer, auiStage, pTexture->ptr38);
}
}   // namespace ns_ImageSpaceTexture_SetVSTextureToDevice

// @f4 0x1428cdd90  bsshader/ImageSpaceTexture.cpp:243
// src: PC_PDB_2019 0x1428cdd90

extern "C" __declspec(thread) char* BSGraphics_pCurContext;
extern "C" char* BSGraphics_pDefaultContext;

namespace BSGraphics {

enum TextureFilterMode : int {};
enum TextureAddressMode : int {};

} // namespace BSGraphics

class NiTexture;

typedef struct
{
    uint32_t m_flags0;                // +0x00
    char pad04[0x10];
    uint32_t m_flagsStage;            // +0x14
    char pad18[0x10];
    uint8_t m_byte28;                 // +0x28
    uint8_t m_byte29;                 // +0x29
    char pad2a[0x3b6];
    void* m_stage[16];                // +0x3e0
} RenderState;

void ImageSpaceTexture::ClearFromDevice(unsigned int auiStage)
{
    uint32_t idx = auiStage;

    if (iDepthBuffer >= 0)
    {
        char* pRaw = BSGraphics_pCurContext;
        RenderState* pState = pRaw ? (RenderState*)(pRaw + 0x1b70)
                                             : (RenderState*)(BSGraphics_pDefaultContext + 0x1b70);

        if (pState->m_stage[idx] != 0)
        {
            pState->m_stage[idx] = 0;
            pState->m_byte28 = 0;
            pState->m_flagsStage |= 1u << idx;
            pState->m_flags0 |= 1;
        }
    }

    if (iStencilBuffer >= 0)
    {
        char* pRaw = BSGraphics_pCurContext;
        RenderState* pState = pRaw ? (RenderState*)(pRaw + 0x1b70)
                                             : (RenderState*)(BSGraphics_pDefaultContext + 0x1b70);

        if (pState->m_stage[idx] != 0)
        {
            pState->m_stage[idx] = 0;
            pState->m_byte29 = 0;
            pState->m_flagsStage |= 1u << idx;
            pState->m_flags0 |= 1;
        }
    }
    else
    {
        char* pRaw = BSGraphics_pCurContext;
        RenderState* pState = pRaw ? (RenderState*)(pRaw + 0x1b70)
                                             : (RenderState*)(BSGraphics_pDefaultContext + 0x1b70);

        if (pState->m_stage[idx] != 0)
        {
            pState->m_stage[idx] = 0;
            pState->m_flagsStage |= 1u << idx;
        }
    }
}

// @f4 0x1428cded0  bsshader/ImageSpaceTexture.cpp:265
struct Arg1;
struct Object;

struct Arg1
{
	unsigned char u0;
	char pad01[0x7];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

struct Object
{
	unsigned char u0;
	char pad01[0x7];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

Object* ImageSpaceTexture_operator_assign(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = (unsigned char)apArg1->u0;
	apThis->u10 = apArg1->u10;
	apThis->u14 = apArg1->u14;
	apThis->u18 = apArg1->u18;
	apThis->u8 = apArg1->u8;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	return apThis;
}

// @f4 0x1428cdf00  bsshader/ImageSpaceTexture.h:81
namespace ns_ImageSpaceTexture_QIsDepthBuffer {
// An object with signed 32-bit values at +0x14 and +0x18 (the fields before them are not known here).
class NiTexture;
struct ImageSpaceTexture
{
	void* unk00;
	NiTexture* pTexture;
	int iRenderTarget;
	int iDepthBuffer;   // 14
	int iStencilBuffer;  // 18

	int ImageSpaceTexture_QIsDepthBuffer();
	int ImageSpaceTexture_QIsStencilBuffer();
};

// Is the value at +0x14 zero or more?
int ImageSpaceTexture::ImageSpaceTexture_QIsDepthBuffer()
{
	return iDepthBuffer >= 0;
}
}   // namespace ns_ImageSpaceTexture_QIsDepthBuffer

// @f4 0x1428cdf10  bsshader/ImageSpaceTexture.h:82
namespace ns_ImageSpaceTexture_QIsStencilBuffer {
// An object with signed 32-bit values at +0x14 and +0x18 (the fields before them are not known here).
class NiTexture;
struct ImageSpaceTexture
{
	void* unk00;
	NiTexture* pTexture;
	int iRenderTarget;
	int iDepthBuffer;   // 14
	int iStencilBuffer;  // 18

	int ImageSpaceTexture_QIsDepthBuffer();
	int ImageSpaceTexture_QIsStencilBuffer();
};

// Is the value at +0x18 zero or more?
int ImageSpaceTexture::ImageSpaceTexture_QIsStencilBuffer()
{
	return iStencilBuffer >= 0;
}
}   // namespace ns_ImageSpaceTexture_QIsStencilBuffer

// @f4 0x1428cdf20  bsshader/ImageSpaceTexture.h:79
namespace ns_ImageSpaceTexture_QIsTexture {
class NiTexture;
struct ImageSpaceTexture
{
    bool ImageSpaceTexture_QIsTexture() const;

    uint8_t unk00[0x8];
    NiTexture* pTexture; // 0x08
};

// Compares the field with zero.
bool ImageSpaceTexture::ImageSpaceTexture_QIsTexture() const
{
    return pTexture != NULL;
}
}   // namespace ns_ImageSpaceTexture_QIsTexture

// @f4 0x1428cdf30  bsgraphics/win32/BSGraphicsRenderer.inl:694
namespace ns_BSGraphics_Renderer_SetCSTextureMode {
struct TextureStageState {
    uint8_t pipelineState[0x20];
    uint32_t dirtySlots;
    uint8_t bindings[0x47c];
    uint32_t colorModes[16];
    uint32_t alphaModes[16];

    void SetModes(uint32_t slot, uint32_t colorMode, uint32_t alphaMode)
    {
        if (colorModes[slot] != colorMode) {
            colorModes[slot] = colorMode;
            dirtySlots |= 1u << slot;
        }
        if (alphaModes[slot] != alphaMode) {
            alphaModes[slot] = alphaMode;
            dirtySlots |= 1u << slot;
        }
    }
};
struct RenderContext {
    uint8_t contextState[0x1b70];
    TextureStageState textureStage;
};
extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

inline TextureStageState& GetTextureStage()
{
    RenderContext* context = BSGraphics_pCurContext;
    if (context)
        return context->textureStage;
    return BSGraphics_pDefaultContext->textureStage;
}

struct Renderer;
void BSGraphics_Renderer_SetCSTextureMode(Renderer*, uint32_t auiStage, uint32_t aeAddrMode, uint32_t aeFilterMode)
{
    GetTextureStage().SetModes(auiStage, aeAddrMode, aeFilterMode);
}
}   // namespace ns_BSGraphics_Renderer_SetCSTextureMode

// @f4 0x1428cdfb0  bsgraphics/win32/BSGraphicsRenderer.inl:718
namespace ns_BSGraphics_Renderer_SetVSTexture {
// The renderer's cached pipeline state (the part for one shader stage).  src: reasoned name
struct RendererState {
    char unknown000[0x4];
    uint32_t dirtyTextures;
    uint32_t dirtyAddressModes;
    char unknown00c[0x154];
    void* textures[16];
    uint32_t addressModes[16];
};

// src: reasoned name
struct RendererContext {
    char unknown000[0x1b70];
    RendererState state;
};

// The thread's renderer context, else the shared one.  src: reasoned name
extern __declspec(thread) RendererContext* BSGraphics_pCurContext;
extern RendererContext* BSGraphics_pDefaultContext;

// src: reasoned name
struct Renderer {
    void BSGraphics_Renderer_SetVSTexture(uint32_t slot, Texture* texture);
};

// Binds a texture to a slot, marking the slot dirty when the resource or address mode changes.
void Renderer::BSGraphics_Renderer_SetVSTexture(uint32_t auiStage, Texture* apTexture)
{
    void* resource = apTexture ? apTexture->resource : nullptr;
    RendererContext* context = BSGraphics_pCurContext;
    RendererState* state = context ? &context->state : &BSGraphics_pDefaultContext->state;
    if (state->textures[auiStage] != resource) {
        state->textures[auiStage] = resource;
        uint32_t bit = 1 << auiStage;
        state->dirtyTextures |= bit;
        if (apTexture) {
            uint32_t mode = apTexture->addressMode;
            if (state->addressModes[auiStage] != mode) {
                state->addressModes[auiStage] = mode;
                state->dirtyAddressModes |= bit;
            }
        }
    }
}
}   // namespace ns_BSGraphics_Renderer_SetVSTexture

// @f4 0x1428ce030  bsgraphics/win32/BSGraphicsRenderer.inl:896
namespace ns_BSGraphics_Renderer_SetVSTextureMode {
// Per-thread renderer shader state (at +0x1B70 of the renderer state block).
struct ShaderState {
    uint32_t unk000;
    uint32_t unk004;
    uint32_t dirtyFlags;      // 0x008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t unk014;
    uint32_t unk018;
    uint32_t unk01C;
    uint32_t unk020;
    uint32_t unk024;
    uint32_t unk028;
    uint32_t unk02C;
    uint32_t unk030;
    uint32_t unk034;
    uint32_t unk038;
    uint32_t unk03C;
    uint32_t unk040;
    uint32_t unk044;
    uint32_t unk048;
    uint32_t unk04C;
    uint32_t unk050;
    uint32_t unk054;
    uint32_t unk058;
    uint32_t unk05C;
    uint32_t unk060;
    uint32_t unk064;
    uint32_t unk068;
    uint32_t unk06C;
    uint32_t unk070;
    uint32_t unk074;
    uint32_t unk078;
    uint32_t unk07C;
    uint32_t unk080;
    uint32_t unk084;
    uint32_t unk088;
    uint32_t unk08C;
    uint32_t unk090;
    uint32_t unk094;
    uint32_t unk098;
    uint32_t unk09C;
    uint32_t unk0A0;
    uint32_t unk0A4;
    uint32_t unk0A8;
    uint32_t unk0AC;
    uint32_t unk0B0;
    uint32_t unk0B4;
    uint32_t unk0B8;
    uint32_t unk0BC;
    uint32_t unk0C0;
    uint32_t unk0C4;
    uint32_t unk0C8;
    uint32_t unk0CC;
    uint32_t unk0D0;
    uint32_t unk0D4;
    uint32_t unk0D8;
    uint32_t addressMode[16]; // 0x0DC
    uint32_t filterMode[16];  // 0x11C
};

extern __declspec(thread) uint8_t* BSGraphics_pCurContext;
extern uint8_t* BSGraphics_pDefaultContext;

// The calling thread's state, or the default one.
inline ShaderState* GetShaderState()
{
    uint8_t* state = BSGraphics_pCurContext;
    if (state)
        return reinterpret_cast<ShaderState*>(state + 0x1B70);
    return reinterpret_cast<ShaderState*>(BSGraphics_pDefaultContext + 0x1B70);
}

struct Renderer {
    void BSGraphics_Renderer_SetVSTextureMode(uint32_t slot, uint32_t address, uint32_t filter);
};

// Sets a sampler slot's two modes, marking the slot dirty when either changes.
void Renderer::BSGraphics_Renderer_SetVSTextureMode(uint32_t auiStage, uint32_t aeAddrMode, uint32_t aeFilterMode)
{
    ShaderState* state = GetShaderState();
    if (state->addressMode[auiStage] != aeAddrMode) {
        state->addressMode[auiStage] = aeAddrMode;
        state->dirtyFlags |= 1 << auiStage;
    }
    if (state->filterMode[auiStage] != aeFilterMode) {
        state->filterMode[auiStage] = aeFilterMode;
        state->dirtyFlags |= 1 << auiStage;
    }
}
}   // namespace ns_BSGraphics_Renderer_SetVSTextureMode
