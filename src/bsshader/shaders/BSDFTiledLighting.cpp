// Functions of bsshader/shaders/BSDFTiledLighting in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x14286dbd0  bsshader/shaders/BSDFTiledLighting.cpp:47
struct Vec3
{
	Vec3& operator=(const Vec3& other)
	{
		x = other.x;
		y = other.y;
		z = other.z;
		return *this;
	}

	float x, y, z;
};

struct Record
{
	uint32_t flags;           // 0x00
	Vec3 a;         // 0x04
	float value;              // 0x10
	Vec3 b;         // 0x14
	Vec3 c;         // 0x20
	uint32_t pad2c;           // 0x2c
};

extern uint32_t BSDFTiledLighting_uiBuffer;                 // current lane
extern uint32_t BSDFTiledLighting_uiNumLights[];               // per-lane record counters
extern Record BSDFTiledLighting_pLightDataList[][0x271];  // records per lane

void BSDFTiledLighting_AddLight(unsigned int uiType, const Vec3* aPosition, float afRadius, const Vec3* aColor,
                   const Vec3* aAttenuation, bool abIgnoreRoughness, bool abIgnoreRim, bool abAttenuationOnly, bool abSpecular)
{
	uint32_t lane = BSDFTiledLighting_uiBuffer;
	uint32_t& count = BSDFTiledLighting_uiNumLights[lane];
	uint32_t index = count;
	Record* r = &BSDFTiledLighting_pLightDataList[lane][index];
	r->flags = uiType == 0;
	r->a = *aPosition;
	r->value = afRadius;
	r->b = *aColor;
	r->c = *aAttenuation;
	r->flags |= (abIgnoreRoughness ? 2 : 0) | (abIgnoreRim ? 4 : 0) | (abAttenuationOnly ? 8 : 0) | (abSpecular ? 0x10 : 0);
	++count;
}

// @f4 0x14286dea0  bsshader/shaders/BSDFTiledLighting.cpp:180
extern void* BSDFTiledLighting_pDFTLCS;
void BSComputeShader_FreeComputeShaders(void*);

void BSDFTiledLighting_ReloadShaders()
{
    BSComputeShader_FreeComputeShaders(BSDFTiledLighting_pDFTLCS);
}

// @f4 0x14286dec0  bsshader/shaders/BSDFTiledLighting.cpp:187
extern void* BSDFTiledLighting_pDFTLCS;
extern void* BSDFTiledLighting_pSBLightData;
extern void* BSDFTiledLighting_pSBLightData_1;
extern void* BSDFTiledLighting_pSBLightIndices;
extern void* BSDFTiledLighting_pSBDepthBound;
extern char BSGraphics_gRenderer;

void BSComputeShader_FreeComputeShaders(void* object);
void BSGraphics_Renderer_DecRef_StructuredBuffer(void* pool, void* entry);

// Shuts down BSDFTiledLighting_pDFTLCS and returns the four cached entries to the pool.
void BSDFTiledLighting_Free()
{
    BSComputeShader_FreeComputeShaders(BSDFTiledLighting_pDFTLCS);
    BSGraphics_Renderer_DecRef_StructuredBuffer(&BSGraphics_gRenderer, BSDFTiledLighting_pSBLightData);
    BSGraphics_Renderer_DecRef_StructuredBuffer(&BSGraphics_gRenderer, BSDFTiledLighting_pSBLightData_1);
    BSGraphics_Renderer_DecRef_StructuredBuffer(&BSGraphics_gRenderer, BSDFTiledLighting_pSBLightIndices);
    BSGraphics_Renderer_DecRef_StructuredBuffer(&BSGraphics_gRenderer, BSDFTiledLighting_pSBDepthBound);
    BSDFTiledLighting_pDFTLCS = 0;
}
