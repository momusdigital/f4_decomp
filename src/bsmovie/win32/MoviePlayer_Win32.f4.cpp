// Functions of bsmovie/win32/MoviePlayer_Win32 in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include <new>
#include "MemoryManager.h"
#include "types/BSTriShape.h"
#include "types/MoviePlayer.h"
#include "enums/BSGraphics.h"

// @f4 0x142485a80  bsmovie/win32/MoviePlayer_Win32.cpp:176
namespace ns_Create_texture {
// Temporary heap buffer released when it goes out of scope.
struct TempBuffer
{
	TempBuffer(uint32_t a_size, uint32_t a_alignment) { MemoryManager_AutoScrapBuffer_ctor_uint64(a_size, a_alignment); }
	~TempBuffer() { MemoryManager_AutoScrapBuffer_dtor(); }

	void MemoryManager_AutoScrapBuffer_ctor_uint64(uint32_t a_size, uint32_t a_alignment);
	void MemoryManager_AutoScrapBuffer_dtor();

	void*    data;  // 00
	uint64_t unk08; // 08
};

struct Texture;

struct Renderer
{
	Texture* CreateTextureFromBuffer(uint32_t a_width, uint32_t a_height, void* a_data, bool a_arg4, bool a_arg5,
	                       uint32_t a_mipLevels, uint32_t a_format, bool a_arg8);
};

extern Renderer BSGraphics_gRenderer;

// src: reasoned - creates a width x height texture (format 0x1C) whose pixels start zeroed.
Texture* Create_texture(void* a_unused, uint32_t pixel_size, uint32_t width, uint32_t height)
{
	TempBuffer buffer(pixel_size * width * height, 8);
	memset(buffer.data, 0, pixel_size * width * height);
	return BSGraphics_gRenderer.CreateTextureFromBuffer(width, height, buffer.data, false, false, BSGraphics::USAGE_DYNAMIC, BSGraphics::FORMAT_R8G8B8A8_UNORM, false);
}
}   // namespace ns_Create_texture

// @f4 0x142485b20  bsmovie/win32/MoviePlayer_Win32.cpp:197
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Open_RAD_3D_image_pow2 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSGraphics {
class Texture;
enum Usage { USAGE_DEFAULT, USAGE_IMMUTABLE, USAGE_DYNAMIC };
enum Format { FORMAT_R8G8B8A8_UNORM = 0x1c };
class Renderer {
public:
  Texture *CreateTextureFromBuffer(unsigned int auiWidth, unsigned int auiHeight, char *apData, bool abSRGB,
                                   bool abSupportUnorderedAccess, Usage aeUsage, Format aeFormat, bool abMipMaps);
  void DecRef(Texture *apTexture);
};
extern Renderer gRenderer;
} // namespace BSGraphics


template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  template <class U>
  void Add(const U &aItem) {
    unsigned int index = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), QAllocSize(), sizeof(T));
    if (index != 0xffffffff)
      new (static_cast<T *>(QBuffer()) + index) T(aItem);
  }
};

struct BINKTEXTURESET {
  unsigned int pixel_size;
  unsigned int width;
  unsigned int height;
  unsigned int texture_count;
  int lin_texture;
  unsigned int pitch;
  unsigned int total_textures;
  unsigned int textures_across;
  unsigned int textures_down;
  unsigned int remnant_width;
  unsigned int remnant_height;
  unsigned int remnant_input_width;
  unsigned int remnant_input_height;
  unsigned int maximum_texture_size;
  BSGraphics::Texture **d3d_textures;
  BSTArray<NiPointer<BSTriShape> > ShapesA;
  BSGraphics::Texture *texture;
};

extern MoviePlayer *pMoviePlayer;

static inline unsigned int RoundUpToBucketSize(unsigned int value)
{
  if (value > 0x10) {
    if (value > 0x40) {
      if (value > 0x80) {
        if (value > 0x100)
          return value > 0x200 ? 0x400 : 0x200;
        return 0x100;
      }
      return 0x80;
    }
    return value > 0x20 ? 0x40 : 0x20;
  }
  if (value == 0) return 0;
  if (value == 1) return 1;
  if (value == 2) return 2;
  if (value == 3) return 4;
  if (value == 4) return 4;
  if (value == 5) return 8;
  if (value == 6) return 8;
  if (value == 7) return 8;
  if (value == 8) return 8;
  if (value == 9) return 0x10;
  if (value == 10) return 0x10;
  return 0x10;
}

static inline BSGraphics::Texture *CreateClearedTexture(unsigned int pixel_size, unsigned int height, unsigned int width) {
  unsigned int size = pixel_size * width * height;
  MemoryManager::AutoScrapBuffer buffer(size, 8);
  memset(buffer.pPtr, 0, size);
  return BSGraphics::gRenderer.CreateTextureFromBuffer(width, height, static_cast<char *>(buffer.pPtr), false, false, BSGraphics::USAGE_DYNAMIC, BSGraphics::FORMAT_R8G8B8A8_UNORM, false);
}

BSGraphics::Texture *Create_texture(unsigned int pitch, unsigned int pixel_size, unsigned int width, unsigned int height);

namespace {
BSTriShape *CreateScreenQuadShape(float afX, float afY, float afWidth, float afHeight);
}

// src: PC_PDB_2019 0x142485b20
BINKTEXTURESET *Open_RAD_3D_image_pow2(unsigned int width, unsigned int height, unsigned int pixel_size,
                                       unsigned int maximum_texture_size, float afScale, float fXOffset,
                                       float fYOffset) {
  unsigned int pitch = (width * pixel_size + 15) & ~15;
  unsigned int remnant_width = RoundUpToBucketSize(width % maximum_texture_size);
  unsigned int remnant_height = height % maximum_texture_size;
  unsigned int total_textures = ((width + (maximum_texture_size - 1)) / maximum_texture_size) *
                                ((height + (maximum_texture_size - 1)) / maximum_texture_size);

  BINKTEXTURESET *rad_image = static_cast<BINKTEXTURESET *>(MemoryManager::Instance().Allocate(
      sizeof(BINKTEXTURESET) + total_textures * sizeof(BSGraphics::Texture *), 0, false));
  if (!rad_image)
    return 0;
  memset(rad_image, 0, sizeof(BINKTEXTURESET));
  BSGraphics::Texture **textures = reinterpret_cast<BSGraphics::Texture **>(rad_image + 1);

  rad_image->total_textures = total_textures;
  rad_image->pitch = pitch;
  rad_image->width = width;
  rad_image->height = height;
  rad_image->pixel_size = pixel_size;
  rad_image->textures_across = width / maximum_texture_size;
  rad_image->textures_down = height / maximum_texture_size;
  rad_image->remnant_width = remnant_width;
  rad_image->remnant_height = remnant_height;
  rad_image->remnant_input_width = width % maximum_texture_size;
  rad_image->remnant_input_height = height % maximum_texture_size;
  rad_image->maximum_texture_size = maximum_texture_size;
  rad_image->d3d_textures = textures;

  float fTileWidth = static_cast<float>(maximum_texture_size) / static_cast<float>(pMoviePlayer->GetScreenWidth()) * afScale;
  float fTileHeight = static_cast<float>(rad_image->maximum_texture_size) / static_cast<float>(pMoviePlayer->GetScreenHeight()) * afScale;
  float fRemnantWidth = static_cast<float>(rad_image->remnant_width) / static_cast<float>(pMoviePlayer->GetScreenWidth()) * afScale;
  float fRemnantHeight = static_cast<float>(rad_image->remnant_height) / static_cast<float>(pMoviePlayer->GetScreenHeight()) * afScale;
  float fXStep = afScale / static_cast<float>(pMoviePlayer->GetScreenWidth());
  float fYStep = afScale / static_cast<float>(pMoviePlayer->GetScreenHeight());
  float fXStart = fXStep * fXOffset;
  float fX = fXStart;
  float fY = fYOffset / static_cast<float>(pMoviePlayer->GetScreenHeight());

  unsigned int x, y;
  for (y = 0; y < rad_image->textures_down; y++) {
    for (x = 0; x < rad_image->textures_across; x++) {
      *textures++ = CreateClearedTexture(rad_image->pixel_size, rad_image->maximum_texture_size, rad_image->maximum_texture_size);
      rad_image->ShapesA.Add(CreateScreenQuadShape(fX, fY, fTileWidth, fTileHeight));
      fX += static_cast<float>(rad_image->maximum_texture_size) * fXStep;
    }
    if (rad_image->remnant_width) {
      *textures++ = CreateClearedTexture(rad_image->pixel_size, rad_image->maximum_texture_size, rad_image->remnant_width);
      rad_image->ShapesA.Add(CreateScreenQuadShape(fX, fY, fRemnantWidth, fTileHeight));
    }
    fX = fXStart;
    fY += static_cast<float>(rad_image->maximum_texture_size) * fYStep;
  }

  if (rad_image->remnant_height) {
    for (x = 0; x < rad_image->textures_across; x++) {
      *textures++ = CreateClearedTexture(rad_image->pixel_size, rad_image->remnant_height, rad_image->maximum_texture_size);
      rad_image->ShapesA.Add(CreateScreenQuadShape(fX, fY, fTileWidth, fRemnantHeight));
      fX += static_cast<float>(rad_image->maximum_texture_size) * fXStep;
    }
    if (rad_image->remnant_width) {
      *textures = Create_texture(rad_image->pitch, rad_image->pixel_size, rad_image->remnant_width,
                                 rad_image->remnant_height);
      rad_image->ShapesA.Add(CreateScreenQuadShape(fX, fY, fRemnantWidth, fRemnantHeight));
    }
  }

  unsigned int i;
  for (i = 0; i < rad_image->total_textures; i++) {
    if (rad_image->d3d_textures[i] == 0) {
      for (i = 0; i < rad_image->total_textures; i++) {
        if (rad_image->d3d_textures[i]) {
          BSGraphics::gRenderer.DecRef(rad_image->d3d_textures[i]);
          rad_image->d3d_textures[i] = 0;
        }
      }
      MemoryManager::Instance().Deallocate(rad_image, false);
      return 0;
    }
  }

  rad_image->lin_texture = 0;
  return rad_image;
}
}   // namespace ns_Open_RAD_3D_image_pow2
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
