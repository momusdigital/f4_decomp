// Functions of bsshader/BSEyeCenterExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include "NiExtraData.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <immintrin.h>

// @f4 0x1428a28f0  bsshader/BSEyeCenterExtraData.cpp:26
namespace ns_BSEyeCenterExtraData_CreateClone {
class BSEyeCenterExtraData;

BSEyeCenterExtraData* BSEyeCenterExtraData_CreateClone(BSEyeCenterExtraData* self)
{
    return self;
}
}   // namespace ns_BSEyeCenterExtraData_CreateClone

// @f4 0x1428a2900  bsshader/BSEyeCenterExtraData.cpp:35
void NiFloatsExtraData_CopyMembers();

void BSEyeCenterExtraData_CopyMembers(void)
{
    NiFloatsExtraData_CopyMembers();
    return;
}

// @f4 0x1428a2910  bsshader/BSEyeCenterExtraData.cpp:46
void NiFloatsExtraData_LoadBinary();

void BSEyeCenterExtraData_LoadBinary(void)
{
    NiFloatsExtraData_LoadBinary();
    return;
}

// @f4 0x1428a2920  bsshader/BSEyeCenterExtraData.cpp:51
void NiFloatsExtraData_LinkObject();

void BSEyeCenterExtraData_LinkObject(void)
{
    NiFloatsExtraData_LinkObject();
    return;
}

// @f4 0x1428a2930  bsshader/BSEyeCenterExtraData.cpp:56
void NiFloatsExtraData_RegisterStreamables();

void BSEyeCenterExtraData_RegisterStreamables(void)
{
    NiFloatsExtraData_RegisterStreamables();
    return;
}

// @f4 0x1428a2940  bsshader/BSEyeCenterExtraData.cpp:61
void NiFloatsExtraData_SaveBinary();

void BSEyeCenterExtraData_SaveBinary(void)
{
    NiFloatsExtraData_SaveBinary();
    return;
}

// @f4 0x1428a2950  bsshader/BSEyeCenterExtraData.cpp:66
namespace ns_BSEyeCenterExtraData_IsEqual {
// src: PC_PDB_2019 0x1428a2950
class NiObject;

class NiFloatsExtraData
{
public:
    virtual bool IsEqual(NiObject* pkObject);
};

class BSEyeCenterExtraData : public NiFloatsExtraData
{
public:
    virtual bool IsEqual(NiObject* pkObject) override;
};

// src: PC_PDB_2019 0x1428a2950
bool BSEyeCenterExtraData::IsEqual(NiObject* pkObject)
{
    return NiFloatsExtraData::IsEqual(pkObject);
}
}   // namespace ns_BSEyeCenterExtraData_IsEqual

// @f4 0x1428a2960  bsshader/BSEyeCenterExtraData.cpp:43
namespace ns_BSEyeCenterExtraData_CreateObject {
struct MemoryManager;
struct EyeCenterExtraData;
struct ExtraDataHeader
{
    const void* vtable;
    uint64_t referenceState;
    const char* name;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) int32_t etMemContextS;
extern const void* const BSEyeCenterExtraData_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void NiExtraData_ctor(ExtraDataHeader* extra) throw();

struct EyeCenterExtraData : ExtraDataHeader
{
    uint32_t centerIndex;
    void* centerNode;

    EyeCenterExtraData() throw()
    {
        NiExtraData_ctor(this);
        centerNode = 0;

        vtable = BSEyeCenterExtraData_vftable;
        centerIndex = 0;
    }
};

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

EyeCenterExtraData* BSEyeCenterExtraData_CreateObject()
{
    AllocationContext context;
    context.Enter(0x3b);
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(EyeCenterExtraData), 0, false);
    EyeCenterExtraData* extra = storage ? new (storage) EyeCenterExtraData : 0;
    context.Leave();
    return extra;
}
}   // namespace ns_BSEyeCenterExtraData_CreateObject

// @f4 0x1428a2a20  bsshader/BSEyeCenterExtraData.cpp:71
namespace ns_BSEyeCenterExtraData_ctor_NiPoint3 {
// src: RTTI NiFloatsExtraData
class NiFloatsExtraData : public NiExtraData {
public:
    NiFloatsExtraData() { values = nullptr; size = 0; }

    uint32_t size;
    float* values;
};

// src: RTTI BSEyeCenterExtraData (a float-array extra data holding two eye centers)
class BSEyeCenterExtraData : public NiFloatsExtraData {
public:
    virtual ~BSEyeCenterExtraData();
};

void NiExtraData_ctor(BSEyeCenterExtraData* data);                                // NiExtraData constructor
void NiFloatsExtraData_SetArray(BSEyeCenterExtraData* data, uint32_t size, float* values);  // copies the float array

// src: RTTI (BSEyeCenterExtraData constructor from the left and right eye centers)
BSEyeCenterExtraData* BSEyeCenterExtraData_Construct(BSEyeCenterExtraData* data, const NiPoint3& apCenter0, const NiPoint3& apCenter1)
{
    NiExtraData_ctor(data);
    data->BSEyeCenterExtraData::BSEyeCenterExtraData();
    float pfdata[6] = {apCenter0.x, apCenter0.y, apCenter0.z, apCenter1.x, apCenter1.y, apCenter1.z};
    NiFloatsExtraData_SetArray(data, 6, pfdata);
    return data;
}
}   // namespace ns_BSEyeCenterExtraData_ctor_NiPoint3

// @f4 0x1428a2ac0  bsshader/BSEyeCenterExtraData.cpp:43
namespace ns_CreateNS_BSEyeCenterExtraData_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSEyeCenterExtraData_CreateObject();

void CreateNS_BSEyeCenterExtraData_Create(void)
{
    BSEyeCenterExtraData_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSEyeCenterExtraData_Create

// @f4 0x1428a2ad0  bsshader/BSEyeCenterExtraData.h:35
namespace ns_BSEyeCenterExtraData_ctor {
struct BSEyeCenterExtraData
{
	void** pVtable;
	char pad08[0x10];
	unsigned int m_uiSize;
	char pad1c[0x4];
	unsigned __int64 m_pfValue;
};
void NiExtraData_ctor(BSEyeCenterExtraData* apThis);
extern void* BSEyeCenterExtraData_vftable[];

BSEyeCenterExtraData* BSEyeCenterExtraData_ctor(BSEyeCenterExtraData* apThis)
{
	NiExtraData_ctor(apThis);
	apThis->m_pfValue = 0;
	apThis->m_uiSize = 0;
	apThis->pVtable = BSEyeCenterExtraData_vftable;
	return apThis;
}
}   // namespace ns_BSEyeCenterExtraData_ctor

// @f4 0x1428a2b00
uint64_t NiFree_NiMemoryDefines(uint64_t);
uint64_t NiExtraData_dtor(uint64_t);

extern unsigned char NiFloatsExtraData_vftable[];

uint64_t BSEyeCenterExtraData_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiFloatsExtraData_vftable);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    NiFree_NiMemoryDefines(value2);
    *reinterpret_cast<uint64_t*>(self + 0x20) = 0;
    return NiExtraData_dtor(self);
}

// @f4 0x1428a2b40
namespace ns_BSEyeCenterExtraData_scalar_deleting_dtor {
struct BSEyeCenterExtraData;

struct BSEyeCenterExtraData
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m_pfValue; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiFloatsExtraData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiFree_NiMemoryDefines(void*, int);
void* NiExtraData_dtor(void*);

void* BSEyeCenterExtraData_scalar_deleting_dtor(BSEyeCenterExtraData* apArg1, int apArg2)
{
    apArg1->m0 = NiFloatsExtraData_vftable;
    NiFree_NiMemoryDefines(apArg1->m_pfValue, apArg2);
    apArg1->m_pfValue = 0;
    NiExtraData_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSEyeCenterExtraData_scalar_deleting_dtor

// @f4 0x1428a2bc0  bsshader/BSEyeCenterExtraData.h:31
namespace ns_BSEyeCenterExtraData_GetRTTI {
class NiRTTI;
class BSEyeCenterExtraData;
extern const NiRTTI BSEyeCenterExtraData_ms_RTTI;

// src: RTTI identifies the receiver of BSEyeCenterExtraData_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSEyeCenterExtraData_GetRTTI(const BSEyeCenterExtraData*)
{
    return &BSEyeCenterExtraData_ms_RTTI;
}
}   // namespace ns_BSEyeCenterExtraData_GetRTTI

// @f4 0x1428a2bd0  bsshader/BSEyeCenterExtraData.h:42
class BSEyeCenterExtraData;

bool BSEyeCenterExtraData_KeepForExport(const BSEyeCenterExtraData*)
{
    return true;
}

// @f4 0x1428a2be0
// Rounds the pointer up to 8 bytes; null stays null.
void* AlignPointer8(char* pointer)
{
    if (!pointer) {
        return 0;
    }
    return reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
}

// @f4 0x1428a2c00
extern "C" uintptr_t AlignAddress8(void* self)
{
    if (self == nullptr)
    {
        return 0;
    }

    uintptr_t addr = reinterpret_cast<uintptr_t>(self) + 7;
    addr &= ~0x7;

    return addr;
}

// @f4 0x1428a2d50
// Returns the one of the two with the smaller value (the first on a tie).
const int32_t* MinIntRef(const int32_t* a, const int32_t* b)
{
    return *a <= *b ? a : b;
}

// @f4 0x1428a34b0
// Always false (a trivial override).
bool ReturnFalse()
{
    return false;
}

// @f4 0x1428a34c0
struct SearchArray
{
    int* data;
    unsigned int offset;
};

// src: reasoned 0x1428a34c0
unsigned int FindLastNotGreater(SearchArray* array, int key, int first, int last)
{
    int lo = first;
    int hi = last;
    int remaining = hi - lo;
    while (remaining > 0)
    {
        int mid = (lo + 1 + hi) / 2;
        if (key >= *(const int*)((uint8_t*)array->data + 4 * mid + array->offset))
            lo = mid;
        else
            hi = mid - 1;
        remaining = hi - lo;
    }
    return (unsigned int)lo;
}

// @f4 0x1428a3b80
namespace f4m_1428a3b80 {
namespace Umbra
{
static inline uint32_t* upgradeLegacyTome(uint32_t* buffer)
{
    if (buffer)
    {
        uint32_t header = buffer[0];
        if ((header & 0xFFFF0000u) == 0xD6000000u)
        {
            uint32_t version = header & 0xFFFFu;
            if (version < 0x12u)
            {
                // Q14: legacy version dispatch branches keep the unsigned version compare un-narrowed (matches out-of-line copy at 0x1428a56f0)
                if (version == 0x11u)
                    return 0;
                if (version == 0x10u)
                    return 0;
                return 0;
            }
        }
    }
    return buffer;
}

// src: reasoned (Umbra TomeLoader endian-swap, size check and legacy upgrade helper called by loadFromStream at 0x1428a5140, ordered before freeTome at 0x1428a3c60)
uint32_t* fixupTome(uint32_t* buffer, size_t size, void* allocator)
{
    (void)allocator;

    if (buffer)
    {
        uint32_t header = buffer[0];
        if ((header & 0xFFFF0000u) != 0xD6000000u &&
            (((header & 0xFFu) << 8) | ((header >> 8) & 0xFFu)) == 0xD600u)
        {
            uint32_t* words = buffer;
            for (size_t count = size >> 2; count != 0; --count)
            {
                uint32_t highBytes = (words[0] >> 16) | (words[0] & 0xFF0000u);
                uint32_t lowBytes = (words[0] << 16) | (words[0] & 0xFF00u);
                *words++ = (highBytes >> 8) | (lowBytes << 8);
            }
        }
    }

    uint32_t header = buffer[0];
    if (header != 0xBAADC0DEu && static_cast<int>(header & 0xFFFFu) > 1 && buffer[2] > size)
        return 0;

    uint32_t* upgraded = upgradeLegacyTome(buffer);
    return upgraded ? upgraded : buffer;
}
}
}   // namespace f4m_1428a3b80

// @f4 0x1428a6340
struct PlaneList
{
    int count;
    int indices[22];
    unsigned char active;
};

struct __declspec(align(16)) ClipPlanes
{
    __m128 unk000[30];
    __m128 normals[22];
    __m128 selectMasks[22];
    int unk4A0[3];
    int planeCount;
    int unk4B0[8];
    PlaneList allPlanes;
    __m128 lowerBound;
    __m128 upperBound;
    __m128 unk550[4];
};

struct ClipWorld
{
    char unk0000[0x86C0];
    int clipCount;
    ClipPlanes clips[1];
};

struct MaskArray
{
    unsigned int* data;
    int capacity;
    int size;
};

bool BoxIntersectsClipPlanes(const ClipPlanes& clip, const PlaneList* planes, const __m128& boxMax, const __m128& boxMin);

inline __m128 PlaneDistance(const ClipPlanes& clip, int plane, __m128 boxMin, __m128 boxMax)
{
    __m128 mask = clip.selectMasks[plane];
    __m128 corner = _mm_or_ps(_mm_and_ps(mask, boxMin), _mm_andnot_ps(mask, boxMax));
    __m128 product = _mm_mul_ps(corner, clip.normals[plane]);
    __m128 sum = _mm_add_ps(_mm_shuffle_ps(product, product, 0x55), _mm_shuffle_ps(product, product, 0x00));
    sum = _mm_add_ps(sum, _mm_shuffle_ps(product, product, 0xAA));
    return _mm_add_ps(sum, _mm_shuffle_ps(product, product, 0xFF));
}

// Q14: forced inline; the game has this test inside the loop.
__forceinline bool BoxOverlapsPlanes(const ClipPlanes& clip, const PlaneList* planes, __m128 boxMax, __m128 boxMin)
{
    int count = clip.planeCount;
    const int* index = clip.allPlanes.indices;
    if (planes) {
        count = planes->count;
        index = planes->indices;
    }

    if (count) {
        __m128 outside = _mm_or_ps(_mm_cmpgt_ps(boxMax, clip.upperBound), _mm_cmplt_ps(boxMin, clip.lowerBound));  // Q14: cmpgt and operand order fix register choice
        __m128 zero = _mm_setzero_ps();
        __m128 nearest = zero;

        if (count >= 4) {
            // Q14: 64-bit group counter
            unsigned __int64 groups = static_cast<unsigned int>(count) >> 2;
            count -= static_cast<int>(groups) * 4;
            do {
                int p0 = index[0];  // Q14: all four indices are read before any plane
                int p1 = index[1];
                int p2 = index[2];
                int p3 = index[3];
                index += 4;
                __m128 d0 = PlaneDistance(clip, p0, boxMin, boxMax);
                __m128 d1 = PlaneDistance(clip, p1, boxMin, boxMax);
                __m128 d2 = PlaneDistance(clip, p2, boxMin, boxMax);
                __m128 d3 = PlaneDistance(clip, p3, boxMin, boxMax);
                nearest = _mm_min_ps(nearest, _mm_min_ps(_mm_min_ps(d0, d1), _mm_min_ps(d2, d3)));
            } while (--groups);
        }

        switch (count) {
        case 3: {
            int plane = *index++;
            nearest = _mm_min_ps(nearest, PlaneDistance(clip, plane, boxMin, boxMax));
        }
        case 2: {
            int plane = *index++;
            nearest = _mm_min_ps(nearest, PlaneDistance(clip, plane, boxMin, boxMax));
        }
        case 1: {
            int plane = *index++;
            nearest = _mm_min_ps(nearest, PlaneDistance(clip, plane, boxMin, boxMax));
        }
        }

        if (_mm_movemask_ps(_mm_or_ps(_mm_cmplt_ps(nearest, zero), outside)))
            return false;
    }
    return true;
}

// Q14: by-value forwarder; the game copies both corners to the stack at the call.
inline bool TestClip(const ClipPlanes& clip, const PlaneList* planes, __m128 boxMax, __m128 boxMin)
{
    return BoxIntersectsClipPlanes(clip, planes, boxMax, boxMin);
}

// Records which clip volumes the box passes; stops at the first one that BoxIntersectsClipPlanes accepts.
bool Umbra_Transformer_frustumTestBoundsFully_caller(const ClipWorld* world, const __m128& boxMax, const __m128& boxMin, const PlaneList* planeLists, void* resultStorage)
{
    unsigned int mask = 0;

    for (int i = 0; i < world->clipCount; ++i) {
        if (planeLists[i].active && BoxOverlapsPlanes(world->clips[i], &planeLists[i], boxMax, boxMin)) {
            mask |= 1 << i;
            if (TestClip(world->clips[i], &planeLists[i], boxMax, boxMin))
                break;
        }
    }

    if (!mask)
        return false;

    MaskArray* result = resultStorage ? reinterpret_cast<MaskArray*>((reinterpret_cast<unsigned __int64>(resultStorage) + 7) & ~7ui64) : 0;
    if (result->size < result->capacity)
        result->data[result->size] = mask;
    ++result->size;
    return true;
}

// @f4 0x1428a67b0
struct PlaneSelection {
  int count;
  int indices[22];
  bool enabled;
};

struct CullingVolume {
  float transforms[2][16];
  float planeCoefficients[22][4];
  __m128 equations[22];
  __m128 positiveCornerMasks[22];
  int planeData[3];
  int activeCount;
  int selectionData[9];
  int activePlanes[22];
  __m128 boundsMin, boundsMax;
  unsigned char volumeParameters[64];

  __m128 sampleProduct(int id, const __m128 &lo, const __m128 &hi) const {
    __m128 mask = positiveCornerMasks[id];
    __m128 corner = _mm_or_ps(_mm_andnot_ps(mask, lo), _mm_and_ps(mask, hi));
    return _mm_mul_ps(corner, equations[id]);
  }
  struct PlaneGroup {
    __m128 a, b, c, d;
  };
  static __m128 sum(__m128 product) {
    const __m128 x = _mm_shuffle_ps(product, product, 0);
    const __m128 y = _mm_shuffle_ps(product, product, 0x55);
    const __m128 z = _mm_shuffle_ps(product, product, 0xaa);
    const __m128 w = _mm_shuffle_ps(product, product, 0xff);
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(y, x), z), w);
  }
};

struct ViewMaskList {
  unsigned *masks;
  int capacity, size;
  void append(unsigned mask) {
    if (size < capacity)
      masks[size] = mask;
    ++size;
  }
};
struct Views {
  unsigned char occlusionState[0x86c0];
  int count;
  CullingVolume volumes[1];
};

bool TestBoundsAgainstActivePlanes(const Views *views, const __m128 &lowArg,
                   const __m128 &highArg, const PlaneSelection *active,
                   void *listStorage) {
  unsigned mask = 0, bit = 1;
  const int n = views->count;
  if (n <= 0)
    return false;
  for (unsigned i = 0; i < static_cast<unsigned>(n);
       ++i, bit = (bit << 1) | (bit >> 31)) {
    const PlaneSelection *selection = active + i;
    if (active[i].enabled) {
      const CullingVolume &volume = views->volumes[i];
      __m128 low = _mm_setzero_ps();
      const __m128 high = highArg;
      low = lowArg;
      int count;
      const int *indices;
      count = volume.activeCount;
      indices = volume.activePlanes;
      if (selection) {
        count = selection->count;
        indices = selection->indices;
      }
      if (count) {

        const __m128 lo = _mm_cmpgt_ps(volume.boundsMin, high);
        const __m128 hi = _mm_cmpgt_ps(low, volume.boundsMax);
        const __m128 outside = _mm_or_ps(hi, lo);
        __m128 minimum = _mm_setzero_ps();
        while (count >= 4) {
          const int aIndex = indices[0];
          const int bIndex = indices[1];
          const int cIndex = indices[2];
          const int dIndex = indices[3];
          indices += 4;
          CullingVolume::PlaneGroup group;
          group.a = volume.sampleProduct(aIndex, low, high);
          group.b = volume.sampleProduct(bIndex, low, high);
          group.c = volume.sampleProduct(cIndex, low, high);
          group.d = volume.sampleProduct(dIndex, low, high);
          const __m128 a = volume.sum(group.a);
          const __m128 b = volume.sum(group.b);
          const __m128 c = volume.sum(group.c);
          const __m128 d = volume.sum(group.d);
          minimum = _mm_min_ps(minimum,
                               _mm_min_ps(_mm_min_ps(a, b), _mm_min_ps(c, d)));
          count -= 4;
        }
        switch (count) {
        case 3: {
          const int index = *indices;
          ++indices;
          const __m128 sign = volume.positiveCornerMasks[index];
          const __m128 corner =
              _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
          const __m128 product = _mm_mul_ps(corner, volume.equations[index]);
          minimum = _mm_min_ps(minimum, volume.sum(product));
        }
        case 2: {
          const int index = *indices;
          ++indices;
          const __m128 sign = volume.positiveCornerMasks[index];
          const __m128 corner =
              _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
          const __m128 product = _mm_mul_ps(corner, volume.equations[index]);
          minimum = _mm_min_ps(minimum, volume.sum(product));
        }
        case 1: {
          const int index = *indices;
          const __m128 sign = volume.positiveCornerMasks[index];
          const __m128 corner =
              _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
          const __m128 product = _mm_mul_ps(corner, volume.equations[index]);
          minimum = _mm_min_ps(minimum, volume.sum(product));
        }
        }
        if (_mm_movemask_ps(
                _mm_or_ps(_mm_cmplt_ps(minimum, _mm_setzero_ps()), outside)))
          continue;
      }
      mask |= bit;
    }
  }
  if (!mask)
    return false;
  ViewMaskList *output =
      listStorage
          ? reinterpret_cast<ViewMaskList *>(
                (reinterpret_cast<uintptr_t>(listStorage) + 7) & ~uintptr_t(7))
          : 0;
  output->append(mask);
  return true;
}

// @f4 0x1428ac030
// The maximum of the x and y components of two vectors, in the low lane.
__m128 MaxLanesOfTwo(const __m128* a, const __m128* b)
{
    __m128 v = _mm_max_ps(_mm_unpacklo_ps(*a, *b), _mm_unpackhi_ps(*a, *b));
    return _mm_max_ps(v, _mm_movehl_ps(v, v));
}

// @f4 0x1428ac050
// The minimum of the x and y components of two vectors, in the low lane.
__m128 MinLanesOfTwo(const __m128* a, const __m128* b)
{
    __m128 v = _mm_min_ps(_mm_unpacklo_ps(*a, *b), _mm_unpackhi_ps(*a, *b));
    return _mm_min_ps(v, _mm_movehl_ps(v, v));
}

// @f4 0x1428ac070
namespace f4m_1428ac070 {
__m128 CalcFourVectorPairExtrema(const __m128* a, const __m128* b, const __m128* c, const __m128* d) // src: reasoned
{
    __m128 minCD = _mm_min_ps(c[0], d[0]);
    __m128 minAB = _mm_min_ps(a[0], b[0]);
    __m128 limits = _mm_min_ps(_mm_unpacklo_ps(minAB, minCD), _mm_unpackhi_ps(minAB, minCD));
    limits = _mm_min_ps(limits, _mm_movehl_ps(limits, limits));

    __m128 maxAB = _mm_max_ps(a[0], b[0]);
    __m128 maxCD = _mm_max_ps(c[0], d[0]);
    __m128 extents = _mm_max_ps(_mm_unpacklo_ps(maxAB, maxCD), _mm_unpackhi_ps(maxAB, maxCD));
    extents = _mm_max_ps(extents, _mm_movehl_ps(extents, extents));

    return _mm_movelh_ps(limits, extents);
}
}   // namespace f4m_1428ac070

// @f4 0x142b4f660  bsshader/BSEyeCenterExtraData.cpp:76
namespace ns_init_BSEyeCenterExtraData_Key {
class BSFixedString;

extern BSFixedString BSEyeCenterExtraData_Key;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSEyeCenterExtraData_Key();

// src: The initializer's string literal supplies the name.
void InitializeECEDFixedString()
{
    BSFixedString_ctor_char(&BSEyeCenterExtraData_Key, "ECED");
    atexit_atonexit(atexit_BSEyeCenterExtraData_Key);
}
}   // namespace ns_init_BSEyeCenterExtraData_Key

// @f4 0x142b4f690  bsshader/BSEyeCenterExtraData.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSEyeCenterExtraData_ms_RTTI;
extern TypeInfo NiFloatsExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSEyeCenterExtraData type by name.  src: STRING "BSEyeCenterExtraData"
void init_BSEyeCenterExtraData_ms_RTTI()
{
    NiRTTI_ctor(&BSEyeCenterExtraData_ms_RTTI, "BSEyeCenterExtraData", &NiFloatsExtraData_ms_RTTI);
}

// @f4 0x142c0b6d0
namespace ns_atexit_BSEyeCenterExtraData_Key {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSEyeCenterExtraData_Key;
void BSFixedString_dtor(void *object);

void atexit_BSEyeCenterExtraData_Key() { BSFixedString_dtor(&BSEyeCenterExtraData_Key); }
}   // namespace ns_atexit_BSEyeCenterExtraData_Key
