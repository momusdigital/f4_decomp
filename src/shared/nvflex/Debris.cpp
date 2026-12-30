// Functions of shared/nvflex/Debris in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <xutility>
#include "MemoryManager.h"
#include <vector>
#include "BSSpinLock.h"
#include <stdexcept>
#include <string.h>
#include "BSTArray.h"
#include <stdio.h>
#include <ctype.h>
#include <float.h>
#include <new>
#include <windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <string>
#include <iosfwd>
#include <streambuf>
#include <system_error>
#include <xstring>
#include <locale>
#include <cstdio>
#include <intrin.h>
#include "shared/ManagedObject.h"
#include "shared/PolymorphicObject.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "enums/BSVisit.h"

// @f4 0x14025dfc0  shared/nvflex/Debris.cpp:29
int NVFlex_StringToDebrisType(const char* name)
{
    if (strcmp(name, "DT_STONE") == 0)
        return 11;
    if (strcmp(name, "DT_STONE_BRICK") == 0)
        return 12;
    if (strcmp(name, "DT_STONE_CONCRETE") == 0)
        return 13;
    if (strcmp(name, "DT_DIRT") == 0)
        return 3;
    if (strcmp(name, "DT_EGG") == 0)
        return 4;
    if (strcmp(name, "DT_GLASS") == 0)
        return 5;
    if (strcmp(name, "DT_GLASS_CERAMIC") == 0)
        return 6;
    if (strcmp(name, "DT_PLASTIC") == 0)
        return 10;
    if (strcmp(name, "DT_WOOD") == 0)
        return 15;
    if (strcmp(name, "DT_METAL") == 0)
        return 8;
    if (strcmp(name, "DT_BONE") == 0)
        return 0;
    if (strcmp(name, "DT_TIRE") == 0)
        return 14;
    if (strcmp(name, "DT_PAPER") == 0)
        return 9;
    if (strcmp(name, "DT_CLOTH") == 0)
        return 1;
    if (strcmp(name, "DT_DEATHCLAW") == 0)
        return 17;
    if (strcmp(name, "DT_GOO") == 0)
        return 7;
    if (strcmp(name, "DT_CREATURE") == 0)
        return 2;
    if (strcmp(name, "DT_EXTRA_A") == 0)
        return 18;
    if (strcmp(name, "DT_EXTRA_B") == 0)
        return 19;
    if (strcmp(name, "DT_EXTRA_C") == 0)
        return 20;
    if (strcmp(name, "DT_EXTRA_D") == 0)
        return 21;
    if (strcmp(name, "DT_EXTRA_E") == 0)
        return 22;
    if (strcmp(name, "DT_EXTRA_F") == 0)
        return 23;
    if (strcmp(name, "DT_EXPLOSION") == 0)
        return 16;
    return 25;
}

// @f4 0x14025e450  shared/nvflex/Debris.cpp:511
namespace ns_NVFlex_ShutdownDebris {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
void BSTArrayBase_dtor(BSTArrayBase *);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);
struct FlexExtAsset;
extern "C" void flexExtDestroyAsset(FlexExtAsset *);

namespace NVFlex {
inline void Free(void *block) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Instance_cbuffer.Deallocate(block, false);
}

template <class T> struct DebrisArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](size_t index) const { return static_cast<T *>(data)[index]; }
  void clear() {
    if (data) {
      T *item = static_cast<T *>(data);
      const unsigned count = size;
      for (unsigned i = 0; i < count; ++i, ++item)
        item->~T();
      Deallocate();
      size = 0;
    }
  }
  ~DebrisArray() {
    clear();
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
};
struct DebrisTemplate {
  void *geometry;
  FlexExtAsset *asset;
  ~DebrisTemplate() {
    if (asset)
      flexExtDestroyAsset(asset);
    if (geometry)
      Free(geometry);
  }
  static void operator delete(void *block) { Free(block); }
};
struct DebrisMesh {
  void *shape, *data;
  void *buffer;
};
struct DebrisGeometry {
  void *shape, *buffer;
};
extern DebrisArray<DebrisArray<DebrisTemplate *>> NVFlex_debrisTemplates;
extern DebrisArray<DebrisMesh *> NVFlex_explosionTemplates;
extern DebrisArray<DebrisGeometry *> NVFlex_creatureTemplates;

// src: PC_PDB_2019 0x14025e450
void ShutdownDebris() {
  const unsigned groupCount = NVFlex_debrisTemplates.size;
  for (unsigned group = 0; group < groupCount; ++group) {
    const unsigned templateCount = NVFlex_debrisTemplates[group].size;
    for (unsigned i = 0; i < templateCount; ++i)
      delete NVFlex_debrisTemplates[group][i];
  }
  for (unsigned i = 0; i < NVFlex_explosionTemplates.size; ++i)
    Free(NVFlex_explosionTemplates[i]->buffer);
  for (unsigned i = 0; i < NVFlex_creatureTemplates.size; ++i)
    Free(NVFlex_creatureTemplates[i]->buffer);
  NVFlex_debrisTemplates.clear();
  NVFlex_explosionTemplates.clear();
  NVFlex_creatureTemplates.clear();
}
} // namespace NVFlex
}   // namespace ns_NVFlex_ShutdownDebris

// @f4 0x14025e6c0  shared/nvflex/Debris.cpp:83
extern const char* BSstristr_BGSModelMaterialSwap(const char* text, const char* fragment);
extern const char* BSFixedString_QString(const void* material);

int NVFlex_CalculateBaseDebrisType(const char* path, const void* material, const char* model)
{
    int type = 25;
    if (_strnicmp("Explosion", path, 9) == 0)
        return 16;

    if (_strnicmp("Effects\\ImpactBallistic", path, 23) == 0) {
        path += 23;
        if (_strnicmp("Dirt", path, 4) == 0) {
            type = 3;
        } else if (_strnicmp("Glass", path, 5) == 0) {
            type = 5;
            if (BSstristr_BGSModelMaterialSwap(model, "Egg"))
                type = 4;
            else if (BSstristr_BGSModelMaterialSwap(BSFixedString_QString(material), "Ceramic"))
                type = 6;
        } else if (_strnicmp("Metal", path, 5) == 0) {
            type = 8;
        } else if (_strnicmp("Generic", path, 7) == 0) {
            if (BSstristr_BGSModelMaterialSwap(BSFixedString_QString(material), "Plastic"))
                type = 10;
            else if (BSstristr_BGSModelMaterialSwap(BSFixedString_QString(material), "Bone"))
                type = 0;
            else if (BSstristr_BGSModelMaterialSwap(BSFixedString_QString(material), "cloth"))
                type = 1;
            else if (BSstristr_BGSModelMaterialSwap(BSFixedString_QString(material), "Tire"))
                type = 14;
            else if (BSstristr_BGSModelMaterialSwap(BSFixedString_QString(material), "Paper"))
                type = 9;
            else if (BSstristr_BGSModelMaterialSwap(BSFixedString_QString(material), "wood"))
                type = 15;
            else if (BSstristr_BGSModelMaterialSwap(BSFixedString_QString(material), "stone"))
                type = 11;
            else if (BSstristr_BGSModelMaterialSwap(BSFixedString_QString(material), "concrete"))
                type = 13;
            else if (BSstristr_BGSModelMaterialSwap(BSFixedString_QString(material), "brick"))
                type = 12;
            else if (BSstristr_BGSModelMaterialSwap(BSFixedString_QString(material), "Ceramic"))
                type = 6;
            else if (BSstristr_BGSModelMaterialSwap(BSFixedString_QString(material), "metal"))
                type = 8;
        } else if (_strnicmp("Stone", path, 5) == 0) {
            type = 11;
            if (BSstristr_BGSModelMaterialSwap(BSFixedString_QString(material), "Brick"))
                type = 12;
            else if (BSstristr_BGSModelMaterialSwap(BSFixedString_QString(material), "Concrete"))
                type = 13;
        } else if (_strnicmp("Wood", path, 4) == 0) {
            type = 15;
        }
    } else {
        printf("UNKNOWN NIF %s : %s\n", path, BSFixedString_QString(material));
    }
    return type;
}

// @f4 0x14025eca0  shared/nvflex/Debris.cpp:609
namespace ns_NVFlex_GetExplosion {
// src: PC_PDB_2019 0x14025eca0
// Shared/NVFlex/Debris.cpp

namespace NVFlex
{

struct ExplosionTemplate
{
    float strengthMinScale;  // 0x00
    float strengthMaxScale;  // 0x04
    float biasScale;         // 0x08
    float radiusScale;       // 0x0c
    const char* weapon;      // 0x10
    int countMin;            // 0x18
    int countMax;            // 0x1c
    float lifetime;          // 0x20
};

extern "C"
{
    extern unsigned int NVFlex_explosionTemplates_iSize;
    extern ExplosionTemplate** NVFlex_explosionTemplates;
}

ExplosionTemplate* GetExplosion(const char* weaponName)
{
    unsigned int count = NVFlex_explosionTemplates_iSize;
    if (count == 0)
        return 0;

    if (!weaponName)
        return NVFlex_explosionTemplates[0];

    char strippedName[0x400];
    char* pDest = strippedName;
    while ((*pDest++ = *weaponName++) != 0)
        ;

    pDest = strippedName;
    const char* pSrc = strippedName;
    if (*pSrc != 0)
    {
        do
        {
            if (*pSrc == ',' || *pSrc == '=')
            {
                *pDest = ' ';
            }
            else if (!isspace((unsigned char)*pSrc))
            {
                *pDest = *pSrc;
            }
            else
            {
                ++pSrc;
                continue;
            }

            ++pSrc;
            ++pDest;
        } while (*pSrc != 0);
    }
    *pDest = 0;

    for (unsigned int i = 0; i < count; ++i)
    {
        if (_stricmp(NVFlex_explosionTemplates[i]->weapon, strippedName) == 0)
            return NVFlex_explosionTemplates[i];
    }

    return NVFlex_explosionTemplates[0];
}

} // namespace NVFlex
}   // namespace ns_NVFlex_GetExplosion

// @f4 0x14025edb0  shared/nvflex/Debris.cpp:635
namespace ns_NVFlex_GetCreatureTemplate {
// src: PC_PDB_2019 0x14025edb0
// NVFlex::GetCreatureTemplate

namespace NVFlex {

enum DebrisType
{
    DT_None = 0
};

struct CreatureTemplate
{
    float strengthMinScale;     // 0x00
    float strengthMaxScale;     // 0x04
    char* creature;             // 0x08
    int countMin;               // 0x10
    int countMax;               // 0x14
    DebrisType debrisType;      // 0x18
    unsigned int formId;        // 0x1C
};

CreatureTemplate* GetCreatureTemplate(const char* creatureName);

} // namespace NVFlex

extern "C" __declspec(dllimport) int __cdecl isspace(int c);

// The creature templates the debris system knows about.
extern "C" int NVFlex_creatureTemplates_iSize;
extern "C" NVFlex::CreatureTemplate** NVFlex_creatureTemplates;

NVFlex::CreatureTemplate* NVFlex::GetCreatureTemplate(const char* creatureName)
{
    const unsigned int numTemplates = NVFlex_creatureTemplates_iSize;
    if (numTemplates == 0)
        return 0;
    if (!creatureName)
        return 0;

    char strippedName[0x400];
    strcpy(strippedName, creatureName);

    char* q = strippedName;
    char* p = strippedName;
    while (*p)
    {
        if (*p == ',' || *p == '=')
            *q = ' ';
        else if (!isspace(static_cast<unsigned char>(*p)))
            *q = *p;
        else
        {
            ++p;
            continue;
        }
        ++p;
        ++q;
    }
    *q = 0;

    for (unsigned int i = 0; i < numTemplates; ++i)
    {
        if (_stricmp(NVFlex_creatureTemplates[i]->creature, strippedName) == 0)
            return NVFlex_creatureTemplates[i];
    }
    return 0;
}
}   // namespace ns_NVFlex_GetCreatureTemplate

// @f4 0x14025f930  shared/nvflex/Debris.cpp:334
namespace ns_NVFlex_UnloadDebris {
struct DebrisTemplate;

struct DebrisTemplate
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void flexExtDestroyAsset(void*);

void NVFlex_UnloadDebris(DebrisTemplate* t)
{
    if (t != 0)
    {
        if (t->m8 != 0)
        {
            flexExtDestroyAsset(t->m8);
        }
        void* value3 = t->m0;
        if (t->m0 != 0)
        {
            void* value2 = t->m0;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                void* value = t->m0;
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                value2 = value;
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value2, 0);
            value3 = value2;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, t, 0);
    }
}
}   // namespace ns_NVFlex_UnloadDebris

// @f4 0x14025f9d0  shared/nvflex/Debris.cpp:352
namespace ns_NVFlex_StripWhiteSpace {
namespace NVFlex {

// src: PDB 1.10.155 - NVFlex::StripWhiteSpace (Debris.obj)
void StripWhiteSpace(char *s)
{
	char *dst = s;
	char *src = s;
	while (*src != 0)
	{
		unsigned char c = *src;
		if (c == ',' || c == '=')
		{
			*dst = ' ';
			++src;
			++dst;
		}
		else if (isspace(c) == 0)
		{
			*dst = *src;
			++src;
			++dst;
		}
		else
		{
			++src;
			continue;
		}
	}
	*dst = 0;
}

}
}   // namespace ns_NVFlex_StripWhiteSpace

// @f4 0x14025fa40  shared/nvflex/Debris.cpp:383
namespace ns_NVFlex_LoadDebrisPrefs {
extern const char str_r[], str_s_s_f_f_f_f_f_f[];
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
struct HeapFunctor { const void *const *vtable; BSTArrayHeapAllocator *allocator; };

extern void *AllocateDefaultAlignedBytes(size_t);
namespace NVFlex {
enum DebrisType { UnknownDebris = 25 };
struct DebrisTemplate {
  void *geometry, *asset;
  float scale, frequency, normalVelocity, randomVelocity, lifetime;
};
struct CreatureDebris {
  float strengthMin, strengthMax;
  char *creatureName;
  int countMin, countMax;
  DebrisType matType;
  int formId;
  CreatureDebris() : creatureName(0) {}
  void *operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
};
struct WeaponDebris {
  float strengthMin, strengthMax, radius, bias;
  char *weapon;
  int countMin, countMax;
  void *form;
  WeaponDebris() : weapon(0) {}
  void *operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
};
template<class T> struct DebrisArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
  void Append(const T &item) {
    unsigned index;
    {
      HeapFunctor functor = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this };
      index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
      functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    }
    if (index != ~0u) new(static_cast<T *>(data) + index) T(item);
  }
};
extern DebrisArray<DebrisArray<DebrisTemplate *> > NVFlex_debrisTemplates;
extern DebrisArray<CreatureDebris *> NVFlex_creatureTemplates;
extern DebrisArray<WeaponDebris *> NVFlex_explosionTemplates;
DebrisTemplate *LoadDebris(const char *path, float scale, float particleSpacingScale);
DebrisType StringToDebrisType(const char *material);

// src: PC_PDB_2019 0x14025fa40
void LoadDebrisPrefs() {
  FILE *file = fopen("nvdebris.txt", str_r);
  if (!file) return;
  while (!feof(file)) {
    char buf[2048], material[256], nif[256];
    fgets(buf, sizeof(buf), file);
    char *out = buf;
    char *ch = buf;
    while (*ch) {
      if (*ch == ',' || *ch == '=') {
        *out = ' ';
        ++ch;
        ++out;
      } else if (!isspace(static_cast<unsigned char>(*ch))) {
        *out = *ch;
        ++ch;
        ++out;
      } else {
        ++ch;
      }
    }
    *out = 0;
    if (!buf[0] || buf[0] == '#') continue;
    float scale, frequency, normalVelocity = 50.0f, randomVelocity = 1.0f, particleSpacingScale = 1.0f, lifetime = FLT_MAX;
    if (sscanf(buf, str_s_s_f_f_f_f_f_f, material, nif, &scale, &frequency, &normalVelocity, &randomVelocity, &particleSpacingScale, &lifetime) <= 0) continue;
    DebrisType type = StringToDebrisType(material);
    if (type != UnknownDebris) {
      DebrisTemplate *debris = LoadDebris(nif, scale, particleSpacingScale);
      if (debris) {
        debris->frequency = frequency;
        debris->normalVelocity = normalVelocity;
        debris->randomVelocity = randomVelocity;
        debris->lifetime = lifetime;
        NVFlex_debrisTemplates[type].Append(debris);
      }
    } else if (!_strnicmp("CREATURE", material, 8)) {
      char creatureName[256], matType[256];
      int formId = 0, countMin = 0, countMax = 0;
      float strengthMin = 1.0f, strengthMax = 1.0f;
      if (sscanf(buf, "%s %s %d %s %f %f %d %d", material, creatureName, &formId, matType, &strengthMin, &strengthMax, &countMin, &countMax) > 1) {
        type = StringToDebrisType(matType);
        if (type == UnknownDebris) continue;
        CreatureDebris *debris = new CreatureDebris;
        debris->creatureName = new char[strlen(creatureName)+1];
        strcpy(debris->creatureName, creatureName);
        debris->formId = formId;
        debris->matType = type;
        debris->strengthMin = strengthMin;
        debris->strengthMax = strengthMax;
        debris->countMin = countMin;
        debris->countMax = countMax;
        NVFlex_creatureTemplates.Append(debris);
      }
    } else {
      char weapon[256];
      int countMin = 0, countMax = 0;
      float strengthMin = 1.0f, strengthMax = 1.0f, bias = 1.0f, radius = 1.0f;
      if (sscanf(buf, "%s %f %f %f %f %d %d", weapon, &strengthMin, &strengthMax, &bias, &radius, &countMin, &countMax) > 1) {
        WeaponDebris *debris = new WeaponDebris;
        debris->weapon = new char[strlen(weapon)+1];
        strcpy(debris->weapon, weapon);
        debris->strengthMin = strengthMin;
        debris->strengthMax = strengthMax;
        debris->radius = bias;
        debris->bias = radius;
        debris->countMin = countMin;
        debris->countMax = countMax;
        NVFlex_explosionTemplates.Append(debris);
      }
    }
  }
  fclose(file);
}
}
}   // namespace ns_NVFlex_LoadDebrisPrefs

// @f4 0x14025ffd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Debris_lambda_6c6a24e9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool Debris_lambda_6c6a24e9_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_Debris_lambda_6c6a24e9_operator_call

// @f4 0x140260050  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Debris_lambda_dac6b0aa_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool Debris_lambda_dac6b0aa_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_Debris_lambda_dac6b0aa_operator_call

// @f4 0x1402600e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Debris_lambda_21c9cc1a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Debris_lambda_21c9cc1a_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_Debris_lambda_21c9cc1a_operator_call

// @f4 0x140260130  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Debris_lambda_21c9cc1a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Debris_lambda_21c9cc1a_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_Debris_lambda_21c9cc1a_helper_func_cdecl

// @f4 0x1402601b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Debris_lambda_dd4abb8e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool Debris_lambda_dd4abb8e_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Debris_lambda_dd4abb8e_operator_call

// @f4 0x1402601d0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool Debris_lambda_dd4abb8e_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140260520  bsmain/bsnodevisitation.h:394
namespace ns_BSVisit_TraverseScenegraphAVObjects_NVFlex_CollectMeshes {
struct TraversalVisitor;

int NVFlex_CollectMeshes_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_NVFlex_CollectMeshes(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = NVFlex_CollectMeshes_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_NVFlex_CollectMeshes(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_NVFlex_CollectMeshes

// @f4 0x1402605f0  VC/xmemory0:22
namespace ns_std_Allocate_char_Debris {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

template <class Element>
Element* AllocateElements(size_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<Element*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * sizeof(Element), 0, false));
}

template <class Element>
Element* AllocateArray(size_t count)
{
    Element* memory = 0;
    if (count)
    {
        if (count > SIZE_MAX / sizeof(Element) || !(memory = AllocateElements<Element>(count)))
            std::_Xbad_alloc();
    }
    return memory;
}

char* std_Allocate_char_Debris(size_t _Count)
{
    return AllocateArray<char>(_Count);
}
}   // namespace ns_std_Allocate_char_Debris

// @f4 0x140260650  VC/fstream:37
bool std_Fgetc_char(uint8_t* out, FILE* stream)
{
    int c = fgetc(stream);
    if (c == -1)
        return false;
    *out = (uint8_t)c;
    return true;
}

// @f4 0x140260680  VC/fstream:82
bool std_Fputc_char(char character, FILE* stream)
{
    return fputc(character, stream) != -1;
}

// @f4 0x1402606a0  VC/fstream:106
bool std_Ungetc_char(const uint8_t& character, FILE* stream)
{
    return ungetc(character, stream) != -1;
}

// @f4 0x140260800  bscore/BSTArray.inl:43
namespace ns_BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_ctor

// @f4 0x140260820  bscore/BSTArray.inl:102
namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_ctor {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

namespace NVFlex {
struct DebrisTemplate;
}

// A BSTArray<NVFlex::DebrisTemplate*> on the heap allocator.  src: PC_PDB_2019 0x140260820
class Unknown {
public:
    // The copy constructor.  src: PC_PDB_2019 0x140260820
    Unknown* BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_ctor(const Unknown& aCopy);

    NVFlex::DebrisTemplate* const* begin() const
    {
        NVFlex::DebrisTemplate* const* first = nullptr;
        if (base.size) {
            first = static_cast<NVFlex::DebrisTemplate* const*>(allocator.data);
        }
        return first;
    }
    NVFlex::DebrisTemplate* const* end() const
    {
        NVFlex::DebrisTemplate* const* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<NVFlex::DebrisTemplate* const*>(allocator.data) + base.size;
        }
        return last;
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(NVFlex::DebrisTemplate*));
    }

    void Add(NVFlex::DebrisTemplate* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(NVFlex::DebrisTemplate*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<NVFlex::DebrisTemplate**>(allocator.data) + index) NVFlex::DebrisTemplate*(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown* Unknown::BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_ctor(const Unknown& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    NVFlex::DebrisTemplate* const* item = aCopy.begin();
    NVFlex::DebrisTemplate* const* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_ctor

// @f4 0x140260910  bscore/BSTArray.inl:43
namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_ctor_2 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_ctor_2

// @f4 0x140260930  bscore/BSTArray.inl:43
namespace ns_BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_ctor

// @f4 0x140260950  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTriShape_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTriShape_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTriShape_BSTArrayHeapAllocator_ctor

// @f4 0x140260970  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_DebrisTemplate {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_DebrisTemplate(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_DebrisTemplate

// @f4 0x1402609e0  VC/fstream:146
namespace ns_std_basic_filebuf_char_std_char_traits_char_ctor {
// src: PC_PDB_2019 0x1402609e0 (declaration types; members are read and written at byte offsets)

extern uint32_t std_basic_filebuf_char_std_char_traits_char_Init_Stinit;
extern uint8_t std_basic_filebuf_char_std_char_traits_char_vftable[];
extern uint8_t* imp_0_basic_streambuf_DU_char_traits_D_std_std_IEAA_XZ;
extern uint8_t* imp_Init_basic_streambuf_DU_char_traits_D_std_std_IEAAXXZ;

uint64_t std_basic_filebuf_char_std_char_traits_char_ctor(uint64_t self, uint64_t _File)
{
    uint64_t v0;
    uint32_t t0;
    ((void (*)())imp_0_basic_streambuf_DU_char_traits_D_std_std_IEAA_XZ)();
    *(uint8_t*)((uint8_t*)(uint8_t*)self + 0x88) = (uint8_t)0x0;
    *(uint64_t*)((uint8_t*)(uint8_t*)self) = (uint64_t)std_basic_filebuf_char_std_char_traits_char_vftable;
    *(uint8_t*)((uint8_t*)(uint8_t*)self + 0x81) = (uint8_t)0x0;
    ((void (*)(uint64_t))imp_Init_basic_streambuf_DU_char_traits_D_std_std_IEAAXXZ)(self);
    if ((_File != (uint64_t)0)) {
        *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x38) = _File;
        *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x40) = _File;
        *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x18) = (_File + (uint64_t)0x10);
        *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x20) = (_File + (uint64_t)0x10);
        *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x50) = (_File + (uint64_t)8);
        *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x58) = (_File + (uint64_t)8);
        v0 = _File;
    } else {
        v0 = (uint64_t)0;
    }
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x90) = v0;
    t0 = std_basic_filebuf_char_std_char_traits_char_Init_Stinit;
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x78) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)(uint8_t*)self + 0x84) = t0;
    return self;
}
}   // namespace ns_std_basic_filebuf_char_std_char_traits_char_ctor

// @f4 0x140260b90  VC/xstring:791
namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_Debris {
struct StrRep {
    union { char buf[16]; char* ptr; };
    uint64_t size;
    uint64_t cap;
};

void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(void* self, const char* s, uint64_t n);

StrRep* std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_Debris(StrRep* self, const char* _Ptr)
{
    self->cap = 15;
    self->size = 0;
    self->buf[0] = 0;
    uint64_t n;
    if (!*_Ptr) n = 0; else n = strlen(_Ptr);
    std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(self, _Ptr, n);
    return self;
}
}   // namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_Debris

// @f4 0x140260bf0  VC/xstring:805
namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_uint64_Debris {
struct Object
{
	volatile unsigned char u0;
	char pad01[0xf];
	volatile unsigned __int64 u10;
	volatile unsigned __int64 u18;
};
void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris_2(Object* apThis);

Object* std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_uint64_Debris(Object* apThis)
{
	apThis->u18 = 0xf;
	apThis->u10 = 0;
	apThis->u0 = 0;
	std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris_2(apThis);
	return apThis;
}
}   // namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_uint64_Debris

// @f4 0x140260c50
namespace ns_NVFlex_CollectMeshes_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct CollectMeshes { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
CollectMeshes* NVFlex_CollectMeshes_ctor(CollectMeshes* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_NVFlex_CollectMeshes_ctor

// @f4 0x140260cc0  VC/ostream:103
namespace ns_std_basic_ostream_Sentry_base_ctor {
// src: PC_PDB_2019 0x140260cc0 (declaration types; members are read and written at byte offsets)

extern uint8_t* imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ;

uint64_t std_basic_ostream_Sentry_base_ctor(uint8_t* self, uint8_t* _Ostr)
{
    uint64_t t0;
    int32_t t1;
    uint64_t r2;
    uint64_t t3;
    uint64_t t4;
    int32_t t5;
    uint64_t r6;
    *(uint64_t*)(self) = (uint64_t)_Ostr;
    t0 = *(uint64_t*)(_Ostr);
    t1 = *(int32_t*)((uint8_t*)(uint8_t*)t0 + 0x4);
    r2 = ((uint64_t (*)(uint64_t))imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ)(((uint64_t)(int64_t)t1 + (uint64_t)_Ostr));
    if ((r2 != (uint64_t)0)) {
        t3 = *(uint64_t*)(self);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        t5 = *(int32_t*)((uint8_t*)(uint8_t*)t4 + 0x4);
        r6 = ((uint64_t (*)(uint64_t, uint64_t))imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ)(((uint64_t)(int64_t)t5 + t3), t3);
        ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)r6) + 0x8))(r6);
    }
    return (uint64_t)self;
}
}   // namespace ns_std_basic_ostream_Sentry_base_ctor

// @f4 0x140260d30  VC/ostream:126
namespace ns_std_basic_ostream_sentry_ctor {
struct StreamBuf {
    virtual void unk00();
    virtual void _Lock();
};

struct VTable {
    uint32_t unk00;
    int32_t unk04;
};

struct Stream {
    VTable* vtable;
};

struct Result {
    Stream* stream;
    uint8_t good;
};

extern StreamBuf* (*imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ)(void* stream);
extern bool (*imp_good_ios_base_std_QEBA_NXZ)(void* stream);
extern void* (*imp_tie_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_ostream_DU_char_traits_D_std_2_XZ)(void* stream);
extern void* (*imp_flush_basic_ostream_DU_char_traits_D_std_std_QEAAAEAV12_XZ)(void* stream);

static inline void* getIos(Stream* stream)
{
    return reinterpret_cast<char*>(stream) + stream->vtable->unk04;
}

Result* std_basic_ostream_sentry_ctor(Result* out, Stream* _Ostr)
{
    out->stream = _Ostr;

    if (imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ(getIos(_Ostr)))
        imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ(getIos(out->stream))->_Lock();

    if (imp_good_ios_base_std_QEBA_NXZ(getIos(_Ostr))) {
        if (imp_tie_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_ostream_DU_char_traits_D_std_2_XZ(getIos(_Ostr)))
            imp_flush_basic_ostream_DU_char_traits_D_std_std_QEAAAEAV12_XZ(imp_tie_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_ostream_DU_char_traits_D_std_2_XZ(getIos(_Ostr)));
    }

    out->good = imp_good_ios_base_std_QEBA_NXZ(getIos(_Ostr));
    return out;
}
}   // namespace ns_std_basic_ostream_sentry_ctor

// @f4 0x140260de0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_dtor {
struct NVFlex_CreatureTemplate;  // NVFlex::CreatureTemplate
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::CreatureTemplate*, BSTArrayHeapAllocator>
struct NVFlex_CreatureTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_CreatureTemplatePtrArray::BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_dtor

// @f4 0x140260e20  bscore/BSTArray.inl:155
namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_dtor {
struct NVFlex_DebrisTemplate;  // NVFlex::DebrisTemplate
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::DebrisTemplate*, BSTArrayHeapAllocator>
struct NVFlex_DebrisTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_DebrisTemplatePtrArray::BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_dtor

// @f4 0x140260e60  bscore/BSTArray.inl:155
namespace ns_BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_dtor {
struct NVFlex_ExplosionTemplate;  // NVFlex::ExplosionTemplate
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::ExplosionTemplate*, BSTArrayHeapAllocator>
struct NVFlex_ExplosionTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_ExplosionTemplatePtrArray::BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_dtor

// @f4 0x140260ea0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTriShape_BSTArrayHeapAllocator_dtor {
struct BSTriShape;  // BSTriShape
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTriShape*, BSTArrayHeapAllocator>
struct BSTriShapePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTriShape_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTriShapePtrArray::BSTArray_BSTriShape_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTriShape_BSTArrayHeapAllocator_dtor

// @f4 0x140260ee0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_DebrisTemplate {
// One BSTArray as laid out in memory: the heap block, then the element count.
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys an array whose elements are themselves arrays.
void BSTArray_dtor_DebrisTemplate(ArrayStorage* array)
{
    ArrayStorage* items = static_cast<ArrayStorage*>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        for (uint32_t i = 0; i < count; ++i) {
            ArrayStorage* item = &items[i];
            if (item->allocator.data) {
                item->allocator.Deallocate();
                item->base.size = 0;
            }
            BSTArrayBase_dtor(&item->base);
            BSTArrayHeapAllocator_dtor(&item->allocator);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_dtor_DebrisTemplate

// @f4 0x140260f80  VC/fstream:151
namespace ns_std_basic_filebuf_char_std_char_traits_char_dtor {
extern "C" {
    extern uint8_t std_basic_filebuf_char_std_char_traits_char_vftable;
    extern char* (*imp_eback_basic_streambuf_DU_char_traits_D_std_std_IEBAPEADXZ)(void* obj);
    extern void (*imp_setg_basic_streambuf_DU_char_traits_D_std_std_IEAAXPEAD00_Z)(void* obj, char* first, char* second, char* third);
    extern void (*imp_1_basic_streambuf_DU_char_traits_D_std_std_UEAA_XZ)(void* obj);
}

struct FileBuf
{
    void* vptr;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    char* getStart;
    char* getEnd;
    void* unk78;
    char unk80;
    char unk81;
    char unk82;
    char unk83;
    char unk84;
    char unk85;
    char unk86;
    char unk87;
    bool flag88;
    uint8_t unk89;
    uint8_t unk8a;
    uint8_t unk8b;
    uint8_t unk8c;
    uint8_t unk8d;
    uint8_t unk8e;
    uint8_t unk8f;
    void* field90;
};

void std_basic_filebuf_char_std_char_traits_char_close(void* obj);

void std_basic_filebuf_char_std_char_traits_char_dtor(FileBuf* obj)
{
    bool hasField = obj->field90 != 0;
    obj->vptr = &std_basic_filebuf_char_std_char_traits_char_vftable;
    if (hasField)
    {
        char* current = imp_eback_basic_streambuf_DU_char_traits_D_std_std_IEBAPEADXZ(obj);
        if (current == &obj->unk80)
        {
            imp_setg_basic_streambuf_DU_char_traits_D_std_std_IEAAXPEAD00_Z(obj, obj->getStart, obj->getEnd, obj->getEnd);
        }
    }
    if (obj->flag88)
    {
        std_basic_filebuf_char_std_char_traits_char_close(obj);
    }
    imp_1_basic_streambuf_DU_char_traits_D_std_std_UEAA_XZ(obj);
}
}   // namespace ns_std_basic_filebuf_char_std_char_traits_char_dtor

// @f4 0x140260ff0  VC/fstream:1080
namespace ns_std_basic_ofstream_char_std_char_traits_char_dtor {
typedef __int64 (*Callback)(__int64, __int64, int);
typedef void (*Callback2)(__int64, __int64, __int64, __int64);
typedef void (*Callback3)(__int64);
extern __int64 imp_1_basic_streambuf_DU_char_traits_D_std_std_UEAA_XZ;
extern __int64 imp_eback_basic_streambuf_DU_char_traits_D_std_std_IEBAPEADXZ;
extern __int64 imp_setg_basic_streambuf_DU_char_traits_D_std_std_IEAAXPEAD00_Z;
extern __int64 imp_1_basic_ostream_DU_char_traits_D_std_std_UEAA_XZ;
extern unsigned char std_basic_filebuf_char_std_char_traits_char_vftable[];
extern unsigned char std_basic_ofstream_char_std_char_traits_char_vftable[];
void std_basic_filebuf_char_std_char_traits_char_close(__int64);

void std_basic_ofstream_char_std_char_traits_char_dtor(__int64 obj)
{
    __int64 value2;
    __int64 ptr = *(__int64*)(obj - 0xa8);
    __int64 ptr2 = obj + -160;
    *(__int64*)((char*)(__int64)*(int*)(ptr + 4) + obj - 168) = (__int64)std_basic_ofstream_char_std_char_traits_char_vftable;
    __int64 ptr3 = *(int*)((char*)*(__int64*)(obj - 0xa8) + 4);
    unsigned int value = (unsigned int)ptr3 + -168;
    *(int*)(ptr3 + obj - 172) = value;
    *(__int64*)ptr2 = (__int64)std_basic_filebuf_char_std_char_traits_char_vftable;
    if (*(__int64*)(ptr2 + 0x90) != 0) {
        if (((Callback)imp_eback_basic_streambuf_DU_char_traits_D_std_std_IEBAPEADXZ)(ptr2, ptr3, (int)value) == ptr2 + 128) {
            value2 = *(__int64*)(ptr2 + 0x70);
            ((Callback2)imp_setg_basic_streambuf_DU_char_traits_D_std_std_IEAAXPEAD00_Z)(ptr2, *(__int64*)(ptr2 + 0x68), value2, value2);
        }
    }
    if (*(unsigned char*)(ptr2 + 0x88) != 0) {
        std_basic_filebuf_char_std_char_traits_char_close(ptr2);
    }
    ((Callback3)imp_1_basic_streambuf_DU_char_traits_D_std_std_UEAA_XZ)(ptr2);
    ((Callback3)imp_1_basic_ostream_DU_char_traits_D_std_std_UEAA_XZ)(obj + -152);
}
}   // namespace ns_std_basic_ofstream_char_std_char_traits_char_dtor

// @f4 0x1402610b0
namespace ns_NVFlex_CollectMeshes_dtor {
struct CollectMeshes : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(CollectMeshes* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void NVFlex_CollectMeshes_dtor(CollectMeshes* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_NVFlex_CollectMeshes_dtor

// @f4 0x140261110  VC/ostream:109
namespace ns_std_basic_ostream_Sentry_base_dtor {
namespace std
{
    template<class Char>
    struct char_traits;

    template<class Char, class Traits>
    class basic_streambuf
    {
    public:
        virtual ~basic_streambuf();
        virtual void _Lock();
        virtual void _Unlock();
    };

    template<class Char, class Traits>
    class basic_ios
    {
    public:
        __declspec(dllimport) basic_streambuf<Char, Traits>* rdbuf() const;
    };

    template<class Char, class Traits>
    class basic_ostream : virtual public basic_ios<Char, Traits> {};
}

typedef std::basic_ostream<char, std::char_traits<char> > OutputStream;

struct StreamBufferLock
{
    OutputStream* stream;

    void std_basic_ostream_Sentry_base_dtor();
};

void StreamBufferLock::std_basic_ostream_Sentry_base_dtor()
{
    if (stream->rdbuf())
        stream->rdbuf()->_Unlock();
}
}   // namespace ns_std_basic_ostream_Sentry_base_dtor

// @f4 0x140261170  VC/xlocale:421
struct ObjectB;

struct ObjectA
{
    virtual void unknown000();
    virtual void unknown008();
    virtual ObjectB* unknown010();
};

struct ObjectB
{
    virtual void unknown000(int value);
};

void std_locale_dtor(ObjectA** objectPtr)
{
    ObjectA* object = *objectPtr;
    if (object != NULL)
    {
        ObjectB* result = object->unknown010();
        if (result != NULL)
            result->unknown000(1);
    }
}

// @f4 0x1402611a0  VC/ostream:133
namespace ns_std_basic_ostream_sentry_dtor {
struct BasicOstreamVtable
{
    uint8_t pad00[4];
    int32_t offset04;
};

struct BasicOstream
{
    BasicOstreamVtable* vtable;
};

struct BasicStreambuf;
struct BasicStreambufVtable
{
    uint8_t pad00[0x10];
    void (*Unknown10)(BasicStreambuf*);
};

struct BasicStreambuf
{
    BasicStreambufVtable* vtable;
};

extern "C" __declspec(dllimport) void imp_Osfx_basic_ostream_DU_char_traits_D_std_std_QEAAXXZ(void* stream);
extern "C" __declspec(dllimport) BasicStreambuf* imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ(const void* ios);

// src: PC_PDB_2019 0x1402611a0
void std_basic_ostream_sentry_dtor(void* self)
{
    imp_Osfx_basic_ostream_DU_char_traits_D_std_std_QEAAXXZ(*(void**)self);
    BasicOstreamVtable* vtable = (*(BasicOstream**)self)->vtable;
    BasicOstream* ios = (BasicOstream*)((uint8_t*)(*(BasicOstream**)self) + vtable->offset04);
    BasicStreambuf* streambuf = imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ(ios);
    if (streambuf)
    {
        vtable = (*(BasicOstream**)self)->vtable;
        ios = (BasicOstream*)((uint8_t*)(*(BasicOstream**)self) + vtable->offset04);
        streambuf = imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ(ios);
        BasicStreambufVtable* streambufVtable = streambuf->vtable;
        streambufVtable->Unknown10(streambuf);
    }
}
}   // namespace ns_std_basic_ostream_sentry_dtor

// @f4 0x140261300  shared/nvflex/Debris.cpp:145
namespace ns_NVFlex_CollectMeshes_operator_call {
class NiObject
{
public:
    virtual void v0(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void v3();
    virtual void v4(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips();
    virtual void* Clone();      // 0x50
};

class PointerArray_140261300 : public BSTArrayHeapAllocator
{
public:
    uint32_t NVFlex_CollectMeshes_operator_call(NiObject* source);

    BSTArrayBase base;      // 0x10
    void** items() { return (void**)data; }
};

uint32_t PointerArray_140261300::NVFlex_CollectMeshes_operator_call(NiObject* apAVObject)
{
    void* clone = apAVObject->Clone();
    if (clone)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t capacity = this->capacity;
        uint32_t index = base.AddUninitialized(functor, capacity, 8);
        if (index != 0xffffffff)
        {
            void** item = items() + index;
            if (item)
                *item = clone;
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_NVFlex_CollectMeshes_operator_call

// @f4 0x140261380
namespace ns_std_basic_ofstream_char_std_char_traits_char_vbase_destructor {
// The stream base this object embeds at +0xa8.  src: CRT (iostream)
namespace std {

template<class _Elem>
struct char_traits;

class ios_base {
};

template<class _Elem, class _Traits>
class basic_ios : public ios_base {
public:
    __declspec(dllimport) virtual ~basic_ios();
};

}

// The object being torn down; its stream base lives at +0xa8.
struct Self
{
    unsigned char padA8[0xa8];
    std::basic_ios<char, std::char_traits<char> > ios;   // 0xa8
};

extern "C" void std_basic_ofstream_char_std_char_traits_char_dtor(void* sub);

// Tears down the embedded stream base.
extern "C" void std_basic_ofstream_char_std_char_traits_char_vbase_destructor(Self* self)
{
    std_basic_ofstream_char_std_char_traits_char_dtor(&self->ios);
    self->ios.std::basic_ios<char, std::char_traits<char> >::~basic_ios();
}
}   // namespace ns_std_basic_ofstream_char_std_char_traits_char_vbase_destructor

// @f4 0x1402613a4
void std_basic_ofstream_char_std_char_traits_char_scalar_deleting_dtor(void* p);

void std_basic_ofstream_char_std_char_traits_char_vector_deleting_dtor(void* p)
{
    int offset = *(int*)((uint8_t*)p - 4);
    std_basic_ofstream_char_std_char_traits_char_scalar_deleting_dtor((uint8_t*)p - offset);
}

// @f4 0x1402613b0
namespace ns_BSTArray_scalar_deleting_dtor_NVFlex {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_dtor_NVFlex(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_scalar_deleting_dtor_NVFlex

// @f4 0x140261430
namespace ns_std_basic_filebuf_char_std_char_traits_char_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140261430
// std::basic_filebuf<char,std::char_traits<char> >::`scalar deleting destructor'

extern "C" {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void* const PTR_142c17608;  // __imp_?eback@?$basic_streambuf@...@std@@IEBAPEADXZ
extern void* const PTR_142c17628;  // __imp_?setg@?$basic_streambuf@...@std@@IEAAXPEAD00@Z
extern void* const PTR_142c175e8;  // __imp_??1?$basic_streambuf@...@std@@UEAA@XZ
}

void std_basic_filebuf_char_std_char_traits_char_close(void* self);                      // std::basic_filebuf<...>::close
void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);  // MemoryManager::UpdateInitState
void MemoryManager_Deallocate(char* mgr, void* p, bool align);  // MemoryManager::Deallocate

extern "C" char std_basic_filebuf_char_std_char_traits_char_vftable[];  // ??_7?$basic_filebuf@DU?$char_traits@D@std@@@std@@6B@

struct BasicFilebuf
{
    void* vftable;     // 0x00
    char pad1[0x60];   // 0x08..0x67
    char* _Set_eback;  // 0x68
    char* _Set_egptr;  // 0x70
    char pad2[0x10];   // 0x78..0x87
    bool _Closef;      // 0x88
    char pad3[7];      // 0x89..0x8f
    void* _Myfile;     // 0x90
    ~BasicFilebuf() {}
    void operator delete(void* p)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
    }
};

void* std_basic_filebuf_char_std_char_traits_char_scalar_deleting_dtor(void* p, unsigned int flags)
{
    BasicFilebuf* self = (BasicFilebuf*)p;
    self->vftable = std_basic_filebuf_char_std_char_traits_char_vftable;
    if (self->_Myfile != 0)
    {
        char* eback = ((char* (__stdcall*)(void*))PTR_142c17608)(self);
        if (eback == (char*)self + 0x80)
            ((void (__stdcall*)(void*, char*, char*, char*))PTR_142c17628)(self, self->_Set_eback, self->_Set_egptr, self->_Set_egptr);
    }
    if (self->_Closef)
        std_basic_filebuf_char_std_char_traits_char_close(self);
    ((void (__stdcall*)(void*))PTR_142c175e8)(self);
    if (flags & 1)
        delete self;
    return p;
}
}   // namespace ns_std_basic_filebuf_char_std_char_traits_char_scalar_deleting_dtor

// @f4 0x1402614e0
namespace ns_std_basic_ofstream_char_std_char_traits_char_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1402614e0
// std::basic_ofstream<char,std::char_traits<char> >::`scalar deleting destructor'

extern "C" {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void std_basic_ofstream_char_std_char_traits_char_dtor(void*);
// __imp_??1?$basic_ios@DU?$char_traits@D@std@@@std@@UEAA@XZ at 0x142c17650
extern void* const PTR_142c17650;
}
void MemoryManager_UpdateInitState(char*, int*);

typedef struct {
    void Deallocate(void*, bool);
} MemoryManager;

void* __stdcall std_basic_ofstream_char_std_char_traits_char_scalar_deleting_dtor(void* self, unsigned int flags)
{
    char* base = (char*)self - 0xa8;
    std_basic_ofstream_char_std_char_traits_char_dtor(base + 0xa8);
    ((void (__stdcall*)(void*))PTR_142c17650)(base + 0xa8);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(base, false);
    }
    return base;
}
}   // namespace ns_std_basic_ofstream_char_std_char_traits_char_scalar_deleting_dtor

// @f4 0x140261560
namespace ns_std_Generic_error_category_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_error_category_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Generic_error_category_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_error_category_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_std_Generic_error_category_scalar_deleting_dtor

// @f4 0x1402615b0
namespace ns_std_Iostream_error_category_scalar_deleting_dtor {
struct MemoryManager;

struct _Iostream_error_category
{
    const void* const* vtable;
};

extern const void* const std_error_category_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

_Iostream_error_category* std_Iostream_error_category_scalar_deleting_dtor(_Iostream_error_category* category, uint32_t deletionFlags)
{
    category->vtable = std_error_category_vftable;
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, category, false);
    }
    return category;
}
}   // namespace ns_std_Iostream_error_category_scalar_deleting_dtor

// @f4 0x140261600
namespace ns_std_error_category_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_error_category_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_error_category_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_error_category_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_std_error_category_scalar_deleting_dtor

// @f4 0x140261650  bscore/BSTArray.inl:584
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}

// @f4 0x1402616b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_Add {
struct NVFlex_DebrisTemplate;  // NVFlex::DebrisTemplate

// BSTArray<NVFlex::DebrisTemplate*, BSTArrayHeapAllocator>
struct NVFlex_DebrisTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_Add(NVFlex_DebrisTemplate* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t NVFlex_DebrisTemplatePtrArray::BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_Add(NVFlex_DebrisTemplate* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(NVFlex_DebrisTemplate*));
    if (index != (uint32_t)-1) {
        new (&static_cast<NVFlex_DebrisTemplate**>(data)[index]) NVFlex_DebrisTemplate*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_Add

// @f4 0x140261710  bscore/BSTArray.inl:584
namespace ns_BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_Add {
struct NVFlex_ExplosionTemplate;  // NVFlex::ExplosionTemplate

// BSTArray<NVFlex::ExplosionTemplate*, BSTArrayHeapAllocator>
struct NVFlex_ExplosionTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_Add(NVFlex_ExplosionTemplate* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t NVFlex_ExplosionTemplatePtrArray::BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_Add(NVFlex_ExplosionTemplate* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(NVFlex_ExplosionTemplate*));
    if (index != (uint32_t)-1) {
        new (&static_cast<NVFlex_ExplosionTemplate**>(data)[index]) NVFlex_ExplosionTemplate*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_Add

// @f4 0x140261770  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTriShape_BSTArrayHeapAllocator_Add {
struct BSTriShape;  // BSTriShape

// BSTArray<BSTriShape*, BSTArrayHeapAllocator>
struct BSTriShapePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTriShape_BSTArrayHeapAllocator_Add(BSTriShape* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTriShapePtrArray::BSTArray_BSTriShape_BSTArrayHeapAllocator_Add(BSTriShape* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTriShape*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTriShape**>(data)[index]) BSTriShape*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTriShape_BSTArrayHeapAllocator_Add

// @f4 0x1402617d0  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_DebrisTemplate {
struct ArrayItem_1402617d0
{
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct ItemContainer_1402617d0
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

struct Functor_1402617d0
{
    void** unk00;
    BSTArrayHeapAllocator* unk08;
};

extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[4];
extern void* BSTArrayBase_IAllocatorFunctor_vftable[4];

void BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_ctor(ArrayItem_1402617d0* item, void* source, uint64_t wordIndex);

uint32_t BSTArray_Add_DebrisTemplate(ItemContainer_1402617d0* array, void* amValue)
{
    const uint32_t capacity = array->storage.capacity;
    Functor_1402617d0 functor;
    functor.unk00 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.unk08 = &array->storage;
    const uint32_t index = array->base.AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), capacity, 0x18);
    functor.unk00 = BSTArrayBase_IAllocatorFunctor_vftable;
    const uint64_t wordIndex = static_cast<uint64_t>(index) * 3;
    ArrayItem_1402617d0* item = reinterpret_cast<ArrayItem_1402617d0*>(static_cast<uint64_t*>(array->storage.data) + wordIndex);
    if (item)
        BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_ctor(item, amValue, wordIndex);
    return index;
}
}   // namespace ns_BSTArray_Add_DebrisTemplate

// @f4 0x140261850  bscore/BSTArray.inl:602
namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_Add_Debris {

// BSTArray<NiPoint3, BSTArrayHeapAllocator>
struct NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(NiPoint3&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t NiPoint3Array::Add(NiPoint3&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPoint3));
    new (&static_cast<NiPoint3*>(data)[index]) NiPoint3(amValue);
    return index;
}
}   // namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_Add_Debris

// @f4 0x1402618c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_AddUninitialized {
struct NVFlex_CreatureTemplate;  // NVFlex::CreatureTemplate

// BSTArray<NVFlex::CreatureTemplate*, BSTArrayHeapAllocator>
struct NVFlex_CreatureTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_CreatureTemplatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NVFlex_CreatureTemplate*));
}
}   // namespace ns_BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140261900  bscore/BSTArray.inl:731
namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_AddUninitialized {
struct NVFlex_DebrisTemplate;  // NVFlex::DebrisTemplate

// BSTArray<NVFlex::DebrisTemplate*, BSTArrayHeapAllocator>
struct NVFlex_DebrisTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_DebrisTemplatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NVFlex_DebrisTemplate*));
}
}   // namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140261940  bscore/BSTArray.inl:731
namespace ns_BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_AddUninitialized {
struct NVFlex_ExplosionTemplate;  // NVFlex::ExplosionTemplate

// BSTArray<NVFlex::ExplosionTemplate*, BSTArrayHeapAllocator>
struct NVFlex_ExplosionTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_ExplosionTemplatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NVFlex_ExplosionTemplate*));
}
}   // namespace ns_BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140261980  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSTriShape_BSTArrayHeapAllocator_AddUninitialized {
struct BSTriShape;  // BSTriShape

// BSTArray<BSTriShape*, BSTArrayHeapAllocator>
struct BSTriShapePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTriShapePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTriShape*));
}
}   // namespace ns_BSTArray_BSTriShape_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1402619c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_DebrisTemplate {
struct BSTArrayNVFlex_DebrisTemplateBSTArrayHeapAllocator;  // BSTArray<NVFlex::DebrisTemplate*,BSTArrayHeapAllocator>

// BSTArray<BSTArray<NVFlex::DebrisTemplate*,BSTArrayHeapAllocator>, BSTArrayHeapAllocator>
struct BSTArrayNVFlex_DebrisTemplateBSTArrayHeapAllocatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArrayNVFlex_DebrisTemplateBSTArrayHeapAllocatorArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSTArray<NVFlex::DebrisTemplate*,BSTArrayHeapAllocator>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_DebrisTemplate

// @f4 0x140261a00  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_AddUninitialized {

// BSTArray<NiPoint3, BSTArrayHeapAllocator>
struct NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPoint3Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(NiPoint3) */);
}
}   // namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140261a40  gamebryo/corelibs/nimain/BSGeometry.h:184
// src: tests corresponding flags in two groups whose starting bits are 44 and 54.
int ArePairedFlagsEqual(uint64_t flags, unsigned int index)
{
    uint64_t mask = (uint64_t(1) << (44 + index)) |
                    (uint64_t(1) << (54 + index));
    uint64_t selected = flags & mask;
    return selected == mask || selected == 0;
}

// @f4 0x140261a80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_Clear {
struct NVFlex_CreatureTemplate;  // NVFlex::CreatureTemplate

// BSTArray<NVFlex::CreatureTemplate*, BSTArrayHeapAllocator>
struct NVFlex_CreatureTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_CreatureTemplatePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_Clear

// @f4 0x140261ab0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_Clear {
struct NVFlex_DebrisTemplate;  // NVFlex::DebrisTemplate

// BSTArray<NVFlex::DebrisTemplate*, BSTArrayHeapAllocator>
struct NVFlex_DebrisTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_DebrisTemplatePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_Clear

// @f4 0x140261ae0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_Clear {
struct NVFlex_ExplosionTemplate;  // NVFlex::ExplosionTemplate

// BSTArray<NVFlex::ExplosionTemplate*, BSTArrayHeapAllocator>
struct NVFlex_ExplosionTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_ExplosionTemplatePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_Clear

// @f4 0x140261b10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTriShape_BSTArrayHeapAllocator_Clear {
struct BSTriShape;  // BSTriShape

// BSTArray<BSTriShape*, BSTArrayHeapAllocator>
struct BSTriShapePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTriShapePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTriShape_BSTArrayHeapAllocator_Clear

// @f4 0x140261b40  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_DebrisTemplate {
// BSTArray element/allocator helpers arrive as placeholders until the template lands.
void BSTArrayBase_dtor(void* p);
void BSTArrayHeapAllocator_dtor(void* p);

// A dynamic array node: its allocator lives at offset 0 and the element count at 0x10.
struct ArrayNode {
    BSTArrayHeapAllocator alloc;
    uint32_t size;
};

// Clears the owned nodes, optionally releasing the outer node's own block.
void BSTArray_Clear_DebrisTemplate(ArrayNode* self, bool abFreeMemory)
{
    ArrayNode* p = (ArrayNode*)self->alloc.data;
    if (p) {
        uint32_t n = self->size;
        if (n) {
            size_t i = n;
            do {
                if (p->alloc.data) {
                    p->alloc.Deallocate();
                    p->size = 0;
                }
                BSTArrayBase_dtor(&p->size);
                BSTArrayHeapAllocator_dtor(p);
                p = (ArrayNode*)((char*)p + sizeof(ArrayNode));
                --i;
            } while (i);
        }
        if (abFreeMemory)
            self->alloc.Deallocate();
        self->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_DebrisTemplate

// @f4 0x140261bd0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_DestructItems

// @f4 0x140261be0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x140261bf0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_DestructItems

// @f4 0x140261c00  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BSTriShape_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x140261c10  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_DebrisTemplate {
namespace NVFlex { struct DebrisTemplate; }

extern void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            BSTArrayHeapAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

private:
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTArray<NVFlex::DebrisTemplate*, BSTArrayHeapAllocator> DebrisTemplates;

template <>
// src: PC_PDB_2019 0x140261c10
void BSTArray<DebrisTemplates, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    DebrisTemplates* next = static_cast<DebrisTemplates*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~DebrisTemplates();
}
}   // namespace ns_BSTArray_DestructItems_DebrisTemplate

// @f4 0x140261c80  bscore/BSTArray.inl:1486
namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_InitialReserve {
// BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_140261c80 {
    void BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_140261c80::BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_InitialReserve

// @f4 0x140261cc0  WindowsKits/8.0/include/um/directxpackedvector.inl:29
namespace DirectX { namespace PackedVector {
typedef uint16_t HALF;
float XMConvertHalfToFloat(HALF Value);
}}

// src: PC_PDB_2019 0x140261cc0
float DirectX::PackedVector::XMConvertHalfToFloat(HALF Value) {
    uint32_t Mantissa = (uint32_t)(Value & 0x03FF);
    uint32_t Exponent;
    if ((Value & 0x7C00) != 0) {
        Exponent = (uint32_t)((Value >> 10) & 0x1F);
    } else if (Mantissa != 0) {
        Exponent = 1;
        do {
            Exponent--;
            Mantissa <<= 1;
        } while ((Mantissa & 0x0400) == 0);
        Mantissa &= 0x03FF;
    } else {
        Exponent = (uint32_t)-112;
    }
    uint32_t Result = ((Value & 0x8000) << 16) | ((Exponent + 112) << 23) | (Mantissa << 13);
    return reinterpret_cast<float*>(&Result)[0];
}

// @f4 0x140261d30  WindowsKits/8.0/include/um/directxmathconvert.inl:705
__m128 DirectX_XMLoadFloat4(const float* values)
{
    return _mm_loadu_ps(values);
}

// @f4 0x140261d40  WindowsKits/8.0/include/um/directxpackedvector.inl:703
float DirectX_PackedVector_XMConvertHalfToFloat(uint32_t);

__m128 DirectX_PackedVector_XMLoadHalf4(uint64_t pSource)
{
    __m128 vectorValue1;
    const uint16_t value91 = *reinterpret_cast<const uint16_t*>(pSource);
    const float callResult121 = DirectX_PackedVector_XMConvertHalfToFloat(static_cast<uint32_t>(value91));
    const uint16_t value171 = *reinterpret_cast<const uint16_t*>(pSource + 0x2);
    *reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(&vectorValue1)) = callResult121;
    const float callResult271 = DirectX_PackedVector_XMConvertHalfToFloat(static_cast<uint32_t>(value171));
    const uint16_t value321 = *reinterpret_cast<const uint16_t*>(pSource + 0x4);
    *reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(&vectorValue1) + 4) = callResult271;
    const float callResult421 = DirectX_PackedVector_XMConvertHalfToFloat(static_cast<uint32_t>(value321));
    const uint16_t value471 = *reinterpret_cast<const uint16_t*>(pSource + 0x6);
    *reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(&vectorValue1) + 8) = callResult421;
    const float callResult571 = DirectX_PackedVector_XMConvertHalfToFloat(static_cast<uint32_t>(value471));
    *reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(&vectorValue1) + 12) = callResult571;
    const __m128 value681 = _mm_load_ps(reinterpret_cast<const float*>(reinterpret_cast<uintptr_t>(&vectorValue1)));
    return value681;
}

// @f4 0x140261db0  VC/xstring:2174
namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_Chassign {
namespace std
{
    struct char_traits_char;
    template<class _Ty>
    struct allocator;
}

namespace std
{
    template<class _Elem, class _Traits, class _Alloc>
    class basic_string
    {
    public:
        void _Chassign(unsigned __int64 _Off, unsigned __int64 _Count, char _Ch);
    };
}

extern "C" void* memset(void*, int, size_t);

// src: PC_PDB_2019 0x140261db0
void std::basic_string<char, std::char_traits_char, std::allocator<char> >::_Chassign(unsigned __int64 _Off, unsigned __int64 _Count, char _Ch)
{
    unsigned __int64 off = _Off;
    if (_Count == 1)
    {
        char* data = reinterpret_cast<char*>(this);
        if (*reinterpret_cast<unsigned __int64*>(reinterpret_cast<uint8_t*>(this) + 0x18) >= 0x10)
            data = *reinterpret_cast<char**>(this);
        data[off] = _Ch;
        return;
    }

    char* data = reinterpret_cast<char*>(this);
    if (*reinterpret_cast<unsigned __int64*>(reinterpret_cast<uint8_t*>(this) + 0x18) >= 0x10)
        data = *reinterpret_cast<char**>(this);
    memset(data + off, static_cast<int>(static_cast<signed char>(_Ch)), static_cast<size_t>(_Count));
}
}   // namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_Chassign

// @f4 0x1402621d0  VC/xstring:2223
namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_Grow {
// src: PC_PDB_2019 0x1402621d0
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::_Grow(unsigned __int64, bool)

typedef unsigned __int64 size_type;

typedef struct {
    union {
        char _Buf[0x10];
        char* _Ptr;
    } _Bx;                  // +0x00
    size_type _Mysize;      // +0x10
    size_type _Myres;       // +0x18
} MyString;

namespace std { void __declspec(dllimport) _Xlength_error(char const*); }

extern "C" {
    void std_basic_string_char_std_char_traits_char_std_allocator_char_Tidy(MyString*, bool, size_type);       // _Tidy
    void std_basic_string_char_std_char_traits_char_std_allocator_char_Copy(MyString*, size_type, size_type);  // _Copy
}

// src: PC_PDB_2019 0x1402621d0
bool _Grow(MyString* this_, size_type _Newsize, bool _Trim)
{
    if (_Newsize > (size_type)-2) {
        std::_Xlength_error("string too long");
        __assume(0);
    }
    size_type _Oldres = this_->_Myres;
    size_type zero = 0;
    if (_Oldres < _Newsize) {
        std_basic_string_char_std_char_traits_char_std_allocator_char_Copy(this_, _Newsize, this_->_Mysize);
    } else if (_Trim && _Newsize < 0x10) {
        size_type n = _Newsize < this_->_Mysize ? _Newsize : this_->_Mysize;
        std_basic_string_char_std_char_traits_char_std_allocator_char_Tidy(this_, true, n);
    } else if (_Newsize == 0) {
        this_->_Mysize = zero;
        char* p = _Oldres >= 0x10 ? this_->_Bx._Ptr : this_->_Bx._Buf;
        *p = (char)zero;
    }
    return 0 < _Newsize;
}
}   // namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_Grow

// @f4 0x140262270  VC/fstream:602
namespace ns_std_basic_filebuf_char_std_char_traits_char_Init {
// src: PC_PDB_2019 0x140262270 (declaration types; members are read and written at byte offsets)

extern uint32_t std_basic_filebuf_char_std_char_traits_char_Init_Stinit;
extern uint8_t* imp_Init_basic_streambuf_DU_char_traits_D_std_std_IEAAXXZ;

void std_basic_filebuf_char_std_char_traits_char_Init(uint8_t* self, uint8_t* _File, int32_t _Which)
{
    uint8_t* v0;
    uint32_t t0;
    *(uint8_t*)(self + 0x81) = (uint8_t)0x0;
    *(uint8_t*)(self + 0x88) = (uint8_t)((uint32_t)_Which == 1);
    ((void (*)())imp_Init_basic_streambuf_DU_char_traits_D_std_std_IEAAXXZ)();
    if (((uint64_t)_File != (uint64_t)0)) {
        *(uint64_t*)(self + 0x38) = (uint64_t)_File;
        *(uint64_t*)(self + 0x40) = (uint64_t)_File;
        *(uint64_t*)(self + 0x18) = (uint64_t)(_File + 0x10);
        *(uint64_t*)(self + 0x20) = (uint64_t)(_File + 0x10);
        *(uint64_t*)(self + 0x50) = (uint64_t)(_File + 0x8);
        *(uint64_t*)(self + 0x58) = (uint64_t)(_File + 0x8);
        v0 = _File;
    } else {
        v0 = 0;
    }
    *(uint64_t*)(self + 0x90) = (uint64_t)v0;
    t0 = std_basic_filebuf_char_std_char_traits_char_Init_Stinit;
    *(uint64_t*)(self + 0x78) = (uint64_t)0;
    *(uint32_t*)(self + 0x84) = t0;
}
}   // namespace ns_std_basic_filebuf_char_std_char_traits_char_Init

// @f4 0x1402622f0  VC/fstream:675
namespace ns_std_basic_filebuf_char_std_char_traits_char_Initcvt {
namespace std {
template <class C> struct char_traits;
template <class C, class T> struct basic_streambuf {
protected:
    __declspec(dllimport) void _Init();
};
struct codecvt_base {
    __declspec(dllimport) bool always_noconv() const;
};
}

typedef std::basic_streambuf<char, std::char_traits<char> > mysb_t;
typedef std::codecvt_base cvt_t;

struct FBX : mysb_t {
    void DoInit() { _Init(); }
};

// std::basic_filebuf<char>::_Initcvt  // src: PDB 1.10.155
void std_basic_filebuf_char_std_char_traits_char_Initcvt(FBX* pthis, const cvt_t* _Newpcvt)
{
    if (_Newpcvt->always_noconv())
        *(const cvt_t**)(pthis + 0x78) = 0;
    else {
        *(const cvt_t**)(pthis + 0x78) = _Newpcvt;
        pthis->DoInit();
    }
}
}   // namespace ns_std_basic_filebuf_char_std_char_traits_char_Initcvt

// @f4 0x140262380  VC/fstream:355
struct FileHolder
{
    uint8_t unk00[0x90];
    FILE* file;
};

void std_basic_filebuf_char_std_char_traits_char_Lock(FileHolder* holder)
{
    FILE* file = holder->file;
    if (file != 0)
        _lock_file(file);
}

// @f4 0x1402623a0  VC/xstring:521
uint64_t std_String_val_std_Simple_types_char_Myptr(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    if (!(value1 < 16)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
        return value2;
    }
    return self;
}

// @f4 0x1402623b0  VC/fstream:687
namespace ns_std_basic_filebuf_char_std_char_traits_char_Reset_back {
// The CRT stream base.  src: CRT (iostream)
namespace std {

template<class _Elem>
struct char_traits;

template<class _Elem, class _Traits>
class basic_streambuf {
protected:
    __declspec(dllimport) _Elem* eback() const;
    __declspec(dllimport) void setg(_Elem*, _Elem*, _Elem*);
};

}

// The buffer that owns the read area.  src: reasoned name
struct StreamBuffer : std::basic_streambuf<char, std::char_traits<char> > {
    uint8_t m_pad000[0x68];
    char* m_pField68;         // +0x68
    char* m_pField70;         // +0x70
    uint8_t m_pad078[0x08];
    char m_buffer[0x100];     // +0x80

    void std_basic_filebuf_char_std_char_traits_char_Reset_back();
};

// Resets the read area when it has been fully consumed.  src: reasoned name
void StreamBuffer::std_basic_filebuf_char_std_char_traits_char_Reset_back()
{
    if (eback() == m_buffer)
        setg(m_pField68, m_pField70, m_pField70);
}
}   // namespace ns_std_basic_filebuf_char_std_char_traits_char_Reset_back

// @f4 0x1402623f0  VC/fstream:693
namespace ns_std_basic_filebuf_char_std_char_traits_char_Set_back {
namespace std
{
    template<class Char> struct char_traits;
    class locale;

    template<class Char, class Traits>
    class basic_streambuf
    {
        const void* dispatch;
        Char* readBegin;
        Char* writeBegin;
        Char** readBeginSlot;
        Char** writeBeginSlot;
        Char* readCursor;
        Char* writeCursor;
        Char** readCursorSlot;
        Char** writeCursorSlot;
        int readCount;
        int writeCount;
        int* readCountSlot;
        int* writeCountSlot;
        locale* imbuedLocale;

    protected:
        __declspec(dllimport) Char* eback() const;
        __declspec(dllimport) Char* egptr() const;
        __declspec(dllimport) void setg(Char* begin, Char* cursor, Char* end);
    };
}

class FilePutbackBuffer : public std::basic_streambuf<char, std::char_traits<char> >
{
    char* savedBegin;
    char* savedEnd;
    const void* conversion;
    char putback;

public:
    void std_basic_filebuf_char_std_char_traits_char_Set_back();
};

void FilePutbackBuffer::std_basic_filebuf_char_std_char_traits_char_Set_back()
{
    if (eback() != &putback)
    {
        savedBegin = eback();
        savedEnd = egptr();
    }
    setg(&putback, &putback, &putback + 1);
}
}   // namespace ns_std_basic_filebuf_char_std_char_traits_char_Set_back

// @f4 0x140262450  VC/fstream:361
namespace ns_std_basic_filebuf_char_std_char_traits_char_Unlock {
struct Object
{
    uint8_t unknown000[0x90];
    FILE* file;
};

void std_basic_filebuf_char_std_char_traits_char_Unlock(Object* object)
{
    FILE* file = object->file;
    if (file != nullptr)
        _unlock_file(file);
}
}   // namespace ns_std_basic_filebuf_char_std_char_traits_char_Unlock

// @f4 0x140262470  VC/xstring:2270
// src: the executable passes "string too long" to the Visual C++ runtime.
void ReportStringLengthError()
{
    std::_Xlength_error("string too long");
}

// @f4 0x140262490  VC/xstring:2275
// src: the executable passes "invalid string position" to the Visual C++ runtime.
void ReportInvalidStringPosition()
{
    std::_Xout_of_range("invalid string position");
}

// @f4 0x1402624b0  VC/xmemory0:875
namespace ns_std_Wrap_alloc_std_allocator_char_allocate_Debris {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();

    template <class T>
    struct allocator
    {
    };

    template <class Allocator>
    struct _Wrap_alloc;

    template <>
    struct _Wrap_alloc<allocator<char> > : allocator<char>
    {
        char* allocate(size_t _Count);
    };
}

// src: PC_PDB_2019 0x1402624b0
char* std::_Wrap_alloc<std::allocator<char> >::allocate(size_t _Count)
{
    char* result = 0;
    if (_Count != 0)
    {
        if (_Count <= (size_t)-1)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            result = (char*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count, 0, false);
        }
        if (!result)
            std::_Xbad_alloc();
    }
    return result;
}
}   // namespace ns_std_Wrap_alloc_std_allocator_char_allocate_Debris

// @f4 0x140262510  VC/xmemory0:590
namespace ns_std_allocator_char_allocate_Debris {
extern "C" void* MemoryManager_Allocate(void* manager, unsigned __int64 size, unsigned int flags, bool clear);
extern "C" void MemoryManager_UpdateInitState(char* buffer, unsigned int* fence);

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

namespace std {
    __declspec(noreturn) void __declspec(dllimport) _Xbad_alloc(void);

    template <class T>
    class allocator {
    public:
        T* allocate(unsigned __int64 count);
    };
}

// src: PC_PDB_2019 0x140262510
char* std::allocator<char>::allocate(unsigned __int64 _Count)
{
    char* block = 0;
    if (_Count != 0) {
        if (_Count <= (unsigned __int64)-1) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            block = static_cast<char*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, _Count, 0, false));
        }
        if (block == 0)
            std::_Xbad_alloc();
    }
    return block;
}
}   // namespace ns_std_allocator_char_allocate_Debris

// @f4 0x140262570  VC/xstring:1066
namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_append_Debris {
// A narrow string with a 16-byte inline buffer: the heap pointer and the buffer share the first 16 bytes.
struct String {
    enum { BUFFER_SIZE = 16 };

    union {
        char buffer[BUFFER_SIZE];
        char* pointer;
    } storage;
    size_t length;
    size_t reserved;

    char* Data() { return BUFFER_SIZE <= reserved ? storage.pointer : storage.buffer; }

    // Terminates the string at the given length.
    void SetEnd(size_t newLength)
    {
        length = newLength;
        Data()[newLength] = 0;
    }

    void std_basic_string_char_std_char_traits_char_std_allocator_char_Copy(size_t newLength, size_t oldLength);
    String& Append(size_t count, char ch);
};

// Appends count copies of ch.  src: reasoned name (the same steps as std::string::append(count, ch))
String& String::Append(size_t _Count, char _Ch)
{
    if ((size_t)-1 - length <= _Count)
        std::_Xlength_error("string too long");
    if (0 < _Count) {
        size_t newLength = length + _Count;
        if ((size_t)-2 < newLength)
            std::_Xlength_error("string too long");
        if (reserved < newLength)
            std_basic_string_char_std_char_traits_char_std_allocator_char_Copy(newLength, length);
        else if (newLength == 0)
            SetEnd(0);
        if (0 < newLength) {
            size_t end = length;
            if (_Count == 1)
                Data()[end] = _Ch;
            else
                memset(Data() + end, _Ch, _Count);
            SetEnd(newLength);
        }
    }
    return *this;
}
}   // namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_append_Debris

// @f4 0x140262900  VC/xstring:1148
namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris_2 {
struct SmallString
{
    union
    {
        char buffer[16];
        char* allocation;
    };
    size_t length;
    size_t capacity;

    char* Data()
    {
        return sizeof(buffer) <= capacity ? std::addressof(*allocation) : buffer;
    }

    void EndAt(size_t count)
    {
        length = count;
        char* destination;
        if (capacity >= sizeof(buffer))
        {
            destination = allocation;
        }
        else
        {
            destination = buffer;
        }
        destination[count] = char();
    }

    void Fill(size_t offset, size_t count, char value)
    {
        if (count == 1)
        {
            std::char_traits<char>::assign(*(Data() + offset), value);
        }
        else
        {
            char* destination;
            if (capacity >= sizeof(buffer))
            {
                destination = allocation;
            }
            else
            {
                destination = buffer;
            }
            std::char_traits<char>::assign(destination + offset, count, value);
        }
    }

    bool Grow(size_t count);
};

void std_basic_string_char_std_char_traits_char_std_allocator_char_Copy(SmallString* string, size_t requestedCapacity, size_t oldLength);

__forceinline bool SmallString::Grow(size_t count)
{
    if (count > SIZE_MAX - 1)
    {
        std::_Xlength_error("string too long");
    }
    if (capacity < count)
    {
        std_basic_string_char_std_char_traits_char_std_allocator_char_Copy(this, count, length);
    }
    else if (count == 0)
    {
        std::char_traits<char>::assign(Data()[length = count], char());
    }
    return 0 < count;
}

SmallString* std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris_2(SmallString* string, size_t _Count, char _Ch)
{
    if (_Count == SIZE_MAX)
    {
        std::_Xlength_error("string too long");
    }
    if (string->Grow(_Count))
    {
        string->Fill(0, _Count, _Ch);
        string->EndAt(_Count);
    }
    return string;
}
}   // namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris_2

// @f4 0x140262a00  VC/iosfwd:558
// src: fills count characters with one value and returns the destination.
char* AssignRepeatedCharacter(char* destination, size_t count, char value)
{
    return std::char_traits<char>::assign(destination, count, value);
}

// @f4 0x140262a90  VC/fstream:339
namespace ns_std_basic_filebuf_char_std_char_traits_char_close {
extern int std_basic_filebuf_char_std_char_traits_char_Init_Stinit;

// Stand-in for the standard file stream buffer (closes the C stream).
class FileBuffer : public std::basic_streambuf<char> {
public:
    bool std_basic_filebuf_char_std_char_traits_char_Endwrite();
    FileBuffer* std_basic_filebuf_char_std_char_traits_char_close();

    void* unk68;
    void* unk70;
    void* converter;
    char putBackChar;
    bool wroteSome;
    int state;
    bool closeFile;
    FILE* file;
};

FileBuffer* FileBuffer::std_basic_filebuf_char_std_char_traits_char_close()
{
    FileBuffer* result = this;
    if (file == 0)
        result = 0;
    else {
        if (!std_basic_filebuf_char_std_char_traits_char_Endwrite())
            result = 0;
        if (fclose(file) != 0)
            result = 0;
    }
    closeFile = false;
    wroteSome = false;
    _Init();
    file = 0;
    state = std_basic_filebuf_char_std_char_traits_char_Init_Stinit;
    converter = 0;
    return result;
}
}   // namespace ns_std_basic_filebuf_char_std_char_traits_char_close

// @f4 0x140262b20  VC/system_error:401
namespace ns_std_error_category_default_error_condition {
struct error_category : std::error_category
{
    std::error_condition std_error_category_default_error_condition(int value) const;
};

std::error_condition error_category::std_error_category_default_error_condition(int _Errval) const
{
    return std::error_condition(_Errval, *this);
}
}   // namespace ns_std_error_category_default_error_condition

// @f4 0x140262b30  bscore/BSTArray.inl:297
// Private stand-ins (Q5 debt): the table root pointer lives at +0x00 and its
// element index at +0x10; the addressed cell (not its value) is written out.
struct RootObj {
    unsigned long long base;       // 0x00 — qword array pointer
    unsigned long long f08;        // 0x08
    unsigned int index;            // 0x10
};

unsigned long long* BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_end(RootObj* src, unsigned long long* dst)
{
    if (src->index == 0) {
        *dst = 0;
        return dst;
    }
    unsigned long long* cells = reinterpret_cast<unsigned long long*>(src->base);
    *dst = reinterpret_cast<unsigned long long>(cells + src->index);
    return dst;
}

// @f4 0x140262b60  VC/iosfwd:604
int std_char_traits_char_eof()
{
    return -1;
}

// @f4 0x140262b70  VC/iosfwd:593
// Compares the 32-bit values the two pointers refer to.
bool std_char_traits_char_eq_int_type(const int *first, const int *second)
{
    return *first == *second;
}

// @f4 0x140262b80  VC/system_error:415
// A lookup key: an owning object and an id.
struct QueryKey {
    uint32_t id;
    const void* owner;
};

// Tells whether the key belongs to `owner` and carries `id`.
bool std_error_category_equivalent_error_code(const void* owner, const QueryKey* key, uint32_t id)
{
    return owner == key->owner && key->id == id;
}

// @f4 0x140262ba0  VC/system_error:408
namespace ns_std_error_category_equivalent_error_condition {
// src: RTTI and the VC2012 error_category::equivalent overload for error_condition.
bool std_error_category_equivalent_error_condition(const std::error_category& category, int _Errval, const std::error_condition& _Cond)
{
    return category.std::error_category::equivalent(_Errval, _Cond);
}
}   // namespace ns_std_error_category_equivalent_error_condition

// @f4 0x140262cb0  VC/xstring:1309
namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_erase_Debris_2 {
// src: the bounds check, trailing null and returned string identify the suffix erase overload.
std::string& EraseStringSuffix(std::string& text, std::string::size_type _Off)
{
    return text.erase(_Off);
}
}   // namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_erase_Debris_2

// @f4 0x140262cf0  VC/fstream:597
namespace ns_std_basic_filebuf_char_std_char_traits_char_imbue {
std::codecvt_base* std_use_facet_std_codecvt_char_char_int(const std::locale& locale);

struct StreamBufferLayout {
    uint8_t unknown000[0x78];
    std::codecvt_base* facet;
};

struct InitAccess : std::basic_streambuf<char> {
    using std::basic_streambuf<char>::_Init;
};

void std_basic_filebuf_char_std_char_traits_char_imbue(StreamBufferLayout* object, const std::locale& _Loc)
{
    std::codecvt_base* facet = std_use_facet_std_codecvt_char_char_int(_Loc);
    if (facet->always_noconv())
        object->facet = 0;
    else {
        object->facet = facet;
        ((InitAccess*)object)->_Init();
    }
}
}   // namespace ns_std_basic_filebuf_char_std_char_traits_char_imbue

// @f4 0x140262da0  VC/system_error:590
namespace ns_std_Generic_error_category_message {
namespace std { __declspec(dllimport) const char* __cdecl _Syserror_map(int); }

struct StrRep {
    union { char buf[16]; char* ptr; };
    uint64_t size;
    uint64_t cap;
};

void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(void* self, const char* s, uint64_t n);

struct _Generic_error_category {
    virtual void v0();
    virtual void name();
    StrRep* message(StrRep* out, int err);
};

StrRep* _Generic_error_category::message(StrRep* out, int _Errcode)
{
    const char* s = std::_Syserror_map(_Errcode);
    if (!s) s = "unknown error";
    out->cap = 15;
    out->size = 0;
    out->buf[0] = 0;
    uint64_t n;
    if (!*s) n = 0; else n = strlen(s);
    std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(out, s, n);
    return out;
}
}   // namespace ns_std_Generic_error_category_message

// @f4 0x140262ea0  VC/system_error:585
namespace ns_std_Generic_error_category_name {
namespace std { class error_category; }

// src: MSVC generic error category RTTI, name virtual slot and returned literal.
const char* GetGenericErrorCategoryName(const std::error_category*)
{
    return "generic";
}
}   // namespace ns_std_Generic_error_category_name

// @f4 0x140262eb0  VC/system_error:606
namespace ns_std_Iostream_error_category_name {
namespace std { class error_category; }

// src: MSVC iostream error category RTTI, name virtual slot and returned literal.
const char* GetIostreamErrorCategoryName(const std::error_category*)
{
    return "iostream";
}
}   // namespace ns_std_Iostream_error_category_name

// @f4 0x140262ec0  VC/iosfwd:599
int std_char_traits_char_not_eof(const int* value)
{
    int result = 0;
    if (*value != -1)
    {
        result = *value;
    }
    return result;
}

// @f4 0x140263410  VC/fstream:537
namespace ns_std_basic_filebuf_char_std_char_traits_char_seekoff {
// Stand-in for the stream buffer base: only the layout and the imported read
// pointer accessor are needed here.  src: RTTI
namespace std {
    template<class _Elem> struct char_traits;

    template<class _Elem, class _Traits>
    class basic_streambuf
    {
    protected:
        __declspec(dllimport) _Elem* gptr() const;

    public:
        void* _vfptr;
        void* _fields[12];
    };

    template<> struct char_traits<char> { };

    extern __declspec(dllimport) const long long _BADOFF;
}

// File position with its conversion state.  src: RTTI
struct StreamPosition
{
    StreamPosition(long long position) : offset(position), fileOffset(0), state(0) {}
    StreamPosition(int conversionState, fpos_t position)
        : offset(0), fileOffset(position), state(conversionState) {}

    long long offset;
    fpos_t fileOffset;
    int state;
    int padding;
};

enum SeekDir { SeekBeg = 0, SeekCur = 1, SeekEnd = 2 };

// Flush step and putback reset of the file buffer, out of line in the executable.
extern "C" bool std_basic_filebuf_char_std_char_traits_char_Endwrite(void* self);
extern "C" void std_basic_filebuf_char_std_char_traits_char_Reset_back(void* self);

// The file buffer members this step touches.  src: RTTI
class FileBuffer : public std::basic_streambuf<char, std::char_traits<char> >
{
public:
    StreamPosition seekoff(long long off, int way);

private:
    char* _Set_eback;
    char* _Set_egptr;
    const void* _Pcvt;
    char _Mychar;
    bool _Wrotesome;
    int _State;
    bool _Closef;
    FILE* _Myfile;
};

// Changes the file position by off in the given direction.  src: RTTI
StreamPosition FileBuffer::seekoff(long long _Off, int _Way)
{
    fpos_t _Fileposition;

    if (gptr() == &_Mychar
        && _Way == SeekCur
        && _Pcvt == 0)
        _Off -= (long long)sizeof(char);

    if (_Myfile == 0 || !std_basic_filebuf_char_std_char_traits_char_Endwrite(this)
        || ((_Off != 0 || _Way != SeekCur)
            && _fseeki64(_Myfile, _Off, _Way) != 0)
        || fgetpos(_Myfile, &_Fileposition) != 0)
        return StreamPosition(std::_BADOFF);

    std_basic_filebuf_char_std_char_traits_char_Reset_back(this);
    return StreamPosition(_State, _Fileposition);
}
}   // namespace ns_std_basic_filebuf_char_std_char_traits_char_seekoff

// @f4 0x1402634f0  VC/fstream:559
namespace ns_std_basic_filebuf_char_std_char_traits_char_seekpos {
namespace std {
__declspec(dllimport) extern const long long _BADOFF;
}

struct StreamPos {
    long long offset;
    fpos_t position;
    int state;

    StreamPos(long long off, fpos_t pos, int st) : offset(off), position(pos), state(st) {}
};

struct FileBuf {
    char pad[0x84];
    int state;
    char pad2[0x90 - 0x88];
    FILE* file;

    StreamPos SeekPos(StreamPos pos);
};

bool std_basic_filebuf_char_std_char_traits_char_Endwrite(FileBuf* buf);
void std_basic_filebuf_char_std_char_traits_char_Reset_back(FileBuf* buf);

// src: reasoned name (standard library file buffer, seek to a stored position)
StreamPos FileBuf::SeekPos(StreamPos _Pos)
{
    fpos_t _Fileposition = _Pos.position;
    long long offset = _Pos.offset;
    if (this->file == 0 || !std_basic_filebuf_char_std_char_traits_char_Endwrite(this)
        || fsetpos(this->file, &_Fileposition) != 0
        || (offset != 0 && _fseeki64(this->file, offset, SEEK_CUR) != 0)
        || fgetpos(this->file, &_Fileposition) != 0) {
        return StreamPos(std::_BADOFF, 0, 0);
    }
    this->state = _Pos.state;
    std_basic_filebuf_char_std_char_traits_char_Reset_back(this);
    return StreamPos(0, _Fileposition, this->state);
}
}   // namespace ns_std_basic_filebuf_char_std_char_traits_char_seekpos

// @f4 0x1402635e0  VC/fstream:577
namespace ns_std_basic_filebuf_char_std_char_traits_char_setbuf {
struct _iobuf {
    char* _ptr;
    int   _cnt;
    char* _base;
    int   _flag;
    int   _file;
    int   _charbuf;
    int   _bufsiz;
    char* _tmpfname;
};
typedef struct _iobuf FILE;

namespace std {
template <class C> struct char_traits;
template <class C, class T> struct basic_streambuf {
    void* __vftable;
    char* _Gfirst;
    char* _Pfirst;
    char** _IGfirst;
    char** _IPfirst;
    char* _Gnext;
    char* _Pnext;
    char** _IGnext;
    char** _IPnext;
    int _Gcount;
    int _Pcount;
    int* _IGcount;
    int* _IPcount;
    void* _Plocale;

protected:
    __declspec(dllimport) void _Init();
};

template <class C, class T> struct basic_filebuf : basic_streambuf<C, T> {
    char* _Set_eback;
    char* _Set_egptr;
    const void* _Pcvt;
    char _Mychar;
    bool _Wrotesome;
    unsigned int _State;
    bool _Closef;
    FILE* _Myfile;

    basic_streambuf<C, T>* setbuf(char* _Buffer, __int64 _Count);
};
}

// Initial state of filebuf conversion. // src: PDB 1.10.155
extern unsigned int std_basic_filebuf_char_std_char_traits_char_Init_Stinit;

extern "C" __declspec(dllimport) int setvbuf(FILE* stream, char* buffer, int mode, size_t size);

// std::basic_filebuf<char,std::char_traits<char> >::setbuf // src: PDB 1.10.155
std::basic_streambuf<char, std::char_traits<char> >*
std::basic_filebuf<char, std::char_traits<char> >::setbuf(char* _Buffer, __int64 _Count)
{
    if (this->_Myfile == nullptr || setvbuf(this->_Myfile, _Buffer,
        _Buffer == nullptr && _Count == 0 ? 4 : 0,
        (size_t)_Count) != 0)
        return nullptr;
    else
    {
        FILE* myfile = this->_Myfile;
        this->_Closef = true;
        this->_Wrotesome = false;
        this->_Init();
        if (myfile != nullptr)
        {
            this->_IGnext = &myfile->_ptr;
            this->_IPnext = &myfile->_ptr;
            this->_IGfirst = &myfile->_base;
            this->_IPfirst = &myfile->_base;
            this->_IGcount = &myfile->_cnt;
            this->_IPcount = &myfile->_cnt;
        }
        this->_Myfile = myfile;
        this->_State = std_basic_filebuf_char_std_char_traits_char_Init_Stinit;
        this->_Pcvt = nullptr;
        return this;
    }
}
}   // namespace ns_std_basic_filebuf_char_std_char_traits_char_setbuf

// @f4 0x1402636c0  VC/fstream:590
namespace ns_std_basic_filebuf_char_std_char_traits_char_sync {
// The file stream buffer of the C++ runtime, as far as this function uses it.
struct FileBuffer
{
    virtual void unk00();
    virtual void _Lock();
    virtual void _Unlock();
    virtual int  overflow(int character); // slot 3

    int std_basic_filebuf_char_std_char_traits_char_sync();

    uint8_t unk08[0x88];
    FILE*   file; // 0x90
};

// sync: flushes the put area and the C stream; -1 only when the C stream fails to flush.
int FileBuffer::std_basic_filebuf_char_std_char_traits_char_sync()
{
    return (file == NULL || overflow(EOF) == EOF || 0 <= fflush(file)) ? 0 : -1;
}
}   // namespace ns_std_basic_filebuf_char_std_char_traits_char_sync

// @f4 0x140263a50  VC/fstream:455
namespace ns_std_basic_filebuf_char_std_char_traits_char_underflow {
extern char* (*imp_gptr_basic_streambuf_DU_char_traits_D_std_std_IEBAPEADXZ)(void* streamBuf);
extern char* (*imp_egptr_basic_streambuf_DU_char_traits_D_std_std_IEBAPEADXZ)(void* streamBuf);

struct StreamBuffer {
    virtual void unk00();
    virtual void _Lock();
    virtual void _Unlock();
    virtual void overflow();
    virtual void pbackfail(int value);
    virtual void showmanyc();
    virtual void underflow();
    virtual int uflow();
};

int std_basic_filebuf_char_std_char_traits_char_underflow(StreamBuffer* streamBuf)
{
    if (imp_gptr_basic_streambuf_DU_char_traits_D_std_std_IEBAPEADXZ(streamBuf) != 0) {
        char* end = imp_egptr_basic_streambuf_DU_char_traits_D_std_std_IEBAPEADXZ(streamBuf);
        if (imp_gptr_basic_streambuf_DU_char_traits_D_std_std_IEBAPEADXZ(streamBuf) < end)
            return (unsigned char)*imp_gptr_basic_streambuf_DU_char_traits_D_std_std_IEBAPEADXZ(streamBuf);
    }
    int result = streamBuf->uflow();
    if (result == -1)
        return result;
    streamBuf->pbackfail(result);
    return result;
}
}   // namespace ns_std_basic_filebuf_char_std_char_traits_char_underflow

// @f4 0x1429bd380  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Debris {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Debris;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Debris(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Debris);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Debris

// @f4 0x1429bd390  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Debris {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Debris;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Debris(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Debris);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Debris

// @f4 0x1429bd3a0  bsresource/BSResourceEntryDB.h:534
namespace ns_init_std_Error_objects_int_Iostream_object_Debris {
void atexit_std_Error_objects_int_Iostream_object_Debris();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_Debris);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_Debris

// @f4 0x1429bd3b0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_Debris[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Debris()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Debris, 0);
}

// @f4 0x1429bd3c0  shared/nvflex/Debris.cpp:349
extern unsigned char NVFlex_creatureTemplates[];
extern unsigned char NVFlex_creatureTemplates_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_NVFlex_creatureTemplates();

void init_NVFlex_creatureTemplates()
{
    BSTArrayHeapAllocator_ctor(NVFlex_creatureTemplates);
    BSTArrayBase_ctor(NVFlex_creatureTemplates_iSize);
    atexit_atonexit(atexit_NVFlex_creatureTemplates);
}

// @f4 0x1429bd3f0  shared/nvflex/Debris.cpp:343
namespace ns_init_NVFlex_debrisTemplates {
extern unsigned char NVFlex_debrisTemplates[];
extern unsigned char NVFlex_debrisTemplates_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_NVFlex_debrisTemplates();

void init_NVFlex_debrisTemplates()
{
    BSTArrayHeapAllocator_ctor(NVFlex_debrisTemplates);
    BSTArrayBase_ctor(NVFlex_debrisTemplates_iSize);
    atexit_atonexit(atexit_NVFlex_debrisTemplates);
}
}   // namespace ns_init_NVFlex_debrisTemplates

// @f4 0x1429bd420  shared/nvflex/defaults.h:22
namespace ns_init_NVFlex_default_collisionDistance_Debris {
extern float default_radius_Debris;
extern float real_3f000000;
extern float default_collisionDistance_Debris;

void init_NVFlex_default_collisionDistance_Debris()
{
	default_collisionDistance_Debris = real_3f000000 * default_radius_Debris;
}
}   // namespace ns_init_NVFlex_default_collisionDistance_Debris

// @f4 0x1429bd440  shared/nvflex/defaults.h:37
namespace ns_init_NVFlex_default_gravity_Debris {
extern float fHk2BSScaleSC_Debris;
extern float real_c11cf5c3;
extern float default_gravity_Debris;

void init_NVFlex_default_gravity_Debris()
{
	default_gravity_Debris = real_c11cf5c3 * fHk2BSScaleSC_Debris;
}
}   // namespace ns_init_NVFlex_default_gravity_Debris

// @f4 0x1429bd460  shared/nvflex/defaults.h:28
namespace ns_init_NVFlex_default_maxSpeed_Debris {
extern float fHk2BSScaleSC_Debris;
extern float real_42480000;
extern float default_maxSpeed_Debris;

void init_NVFlex_default_maxSpeed_Debris()
{
	default_maxSpeed_Debris = real_42480000 * fHk2BSScaleSC_Debris;
}
}   // namespace ns_init_NVFlex_default_maxSpeed_Debris

// @f4 0x1429bd480  shared/nvflex/defaults.h:20
namespace ns_init_NVFlex_default_radius_Debris {
extern float fHk2BSScaleSC_Debris;
extern float real_3d4ccccd;
extern float default_radius_Debris;

void init_NVFlex_default_radius_Debris()
{
	default_radius_Debris = real_3d4ccccd * fHk2BSScaleSC_Debris;
}
}   // namespace ns_init_NVFlex_default_radius_Debris

// @f4 0x1429bd4a0  shared/nvflex/defaults.h:32
namespace ns_init_NVFlex_default_sleepThreshold_Debris {
extern float default_radius_Debris;
extern float real_3e99999a;
extern float default_sleepThreshold_Debris;

void init_NVFlex_default_sleepThreshold_Debris()
{
	default_sleepThreshold_Debris = real_3e99999a * default_radius_Debris;
}
}   // namespace ns_init_NVFlex_default_sleepThreshold_Debris

// @f4 0x1429bd4c0  shared/nvflex/defaults.h:33
namespace ns_init_NVFlex_default_solidRestDistance_Debris {
extern float default_radius_Debris;
extern float default_solidRestDistance_Debris;

void init_NVFlex_default_solidRestDistance_Debris()
{
    default_solidRestDistance_Debris = default_radius_Debris;
}
}   // namespace ns_init_NVFlex_default_solidRestDistance_Debris

// @f4 0x1429bd4e0  shared/nvflex/Debris.cpp:346
extern unsigned char NVFlex_explosionTemplates[];
extern unsigned char NVFlex_explosionTemplates_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_NVFlex_explosionTemplates();

void init_NVFlex_explosionTemplates()
{
    BSTArrayHeapAllocator_ctor(NVFlex_explosionTemplates);
    BSTArrayBase_ctor(NVFlex_explosionTemplates_iSize);
    atexit_atonexit(atexit_NVFlex_explosionTemplates);
}

// @f4 0x1429bd510  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_Debris {
extern float fHk2BSScaleSC_Debris;
extern float fBS2HkScaleSC_Debris;

float init_bhkConvert_fBS2HkScaleSC_Debris()
{
    fBS2HkScaleSC_Debris = 1.0f / fHk2BSScaleSC_Debris;
    return 1.0f / fHk2BSScaleSC_Debris;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Debris

// @f4 0x1429bd530  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_Debris {
extern "C" float fBS2HkScaleSC_Debris;
extern "C" float vBS2HkScaleSC_Debris;
extern "C" float vBS2HkScaleSC_m128_f32_1_Debris;
extern "C" float vBS2HkScaleSC_m128_f32_2_Debris;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_Debris()
{
    float v = fBS2HkScaleSC_Debris;
    vBS2HkScaleSC_Debris = v;
    vBS2HkScaleSC_m128_f32_1_Debris = v;
    vBS2HkScaleSC_m128_f32_2_Debris = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Debris

// @f4 0x1429bd560  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_Debris {
extern "C" float fHk2BSScaleSC_Debris;
extern "C" float vHk2BSScaleSC_Debris;
extern "C" float vHk2BSScaleSC_m128_f32_1_Debris;
extern "C" float vHk2BSScaleSC_m128_f32_2_Debris;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_Debris()
{
    float v = fHk2BSScaleSC_Debris;
    vHk2BSScaleSC_Debris = v;
    vHk2BSScaleSC_m128_f32_1_Debris = v;
    vHk2BSScaleSC_m128_f32_2_Debris = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_Debris

// @f4 0x142b60bd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Debris {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Debris()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Debris

// @f4 0x142b60be0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Debris {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Debris()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Debris

// @f4 0x142b60bf0
namespace ns_atexit_std_Error_objects_int_Iostream_object_Debris {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_Debris()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_Debris

// @f4 0x142b60c00
namespace ns_atexit_NVFlex_creatureTemplates {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray NVFlex_creatureTemplates;
void BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_NVFlex_creatureTemplates()
{
    if (NVFlex_creatureTemplates.heap.data) {
        BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_DestructItems(&NVFlex_creatureTemplates, 0, NVFlex_creatureTemplates.base.size);
        NVFlex_creatureTemplates.heap.Deallocate();
        NVFlex_creatureTemplates.base.size = 0;
    }
    BSTArrayBase_dtor(&NVFlex_creatureTemplates.base);
    BSTArrayHeapAllocator_dtor(&NVFlex_creatureTemplates.heap);
}
}   // namespace ns_atexit_NVFlex_creatureTemplates

// @f4 0x142b60c60
namespace ns_atexit_NVFlex_debrisTemplates {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NVFlex_debrisTemplates;
void BSTArray_dtor_DebrisTemplate(void *object);

void atexit_NVFlex_debrisTemplates() { BSTArray_dtor_DebrisTemplate(&NVFlex_debrisTemplates); }
}   // namespace ns_atexit_NVFlex_debrisTemplates

// @f4 0x142b60c70
namespace ns_atexit_NVFlex_explosionTemplates {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray NVFlex_explosionTemplates;
void BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_NVFlex_explosionTemplates()
{
    if (NVFlex_explosionTemplates.heap.data) {
        BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_DestructItems(&NVFlex_explosionTemplates, 0, NVFlex_explosionTemplates.base.size);
        NVFlex_explosionTemplates.heap.Deallocate();
        NVFlex_explosionTemplates.base.size = 0;
    }
    BSTArrayBase_dtor(&NVFlex_explosionTemplates.base);
    BSTArrayHeapAllocator_dtor(&NVFlex_explosionTemplates.heap);
}
}   // namespace ns_atexit_NVFlex_explosionTemplates
