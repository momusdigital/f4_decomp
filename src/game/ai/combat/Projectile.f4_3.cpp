// Functions of game/ai/combat/Projectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "types/Projectile.h"

// @f4 0x140fd1ee0  game/ai/combat/Projectile.cpp:5269
// src: PC_PDB_2019 0x140fd1ee0
extern __declspec(thread) int etMemContextS;
struct MemoryCategory{int old;MemoryCategory():old(etMemContextS){etMemContextS=0x37;}~MemoryCategory(){etMemContextS=old;}};
union PackedReferenceCount{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;};
class hknpSphereShape{public:virtual void slot0();virtual void slot1();virtual void getClassType();virtual void DeleteThis();PackedReferenceCount count;static hknpSphereShape*createSphereShape(const class hkVector4f&,float);};
inline void Adopt(hknpSphereShape*&dst,hknpSphereShape*value){hknpSphereShape*old=dst;if(old&&old!=value){if(old->count.words.size){long before,after;do{before=old->count.bits;PackedReferenceCount next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&old->count.bits,after,before)!=before);if((unsigned short)after==0)old->DeleteThis();}}dst=value;}
extern const hkVector4f g_vectorfConstants_2_m128_f32_0;extern const float fBS2HkScaleSC_Projectile;extern float Projectile_fMostCommonRadius1S_uValue_str,Projectile_fMostCommonRadius2S_uValue_str,Projectile_fMostCommonRadius3S_uValue_str;extern hknpSphereShape*Projectile_spPreCachedShape1S,*Projectile_spPreCachedShape2S,*Projectile_spPreCachedShape3S;
void Projectile::PreCacheCollisionShapes(){MemoryCategory category;Adopt(Projectile_spPreCachedShape1S,hknpSphereShape::createSphereShape(g_vectorfConstants_2_m128_f32_0,fBS2HkScaleSC_Projectile*Projectile_fMostCommonRadius1S_uValue_str));Adopt(Projectile_spPreCachedShape2S,hknpSphereShape::createSphereShape(g_vectorfConstants_2_m128_f32_0,fBS2HkScaleSC_Projectile*Projectile_fMostCommonRadius2S_uValue_str));Adopt(Projectile_spPreCachedShape3S,hknpSphereShape::createSphereShape(g_vectorfConstants_2_m128_f32_0,fBS2HkScaleSC_Projectile*Projectile_fMostCommonRadius3S_uValue_str));}
