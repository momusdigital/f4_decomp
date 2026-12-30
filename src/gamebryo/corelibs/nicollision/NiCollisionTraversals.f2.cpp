// Functions of gamebryo/corelibs/nicollision/NiCollisionTraversals in the original source (src: PDB 1.10.155).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include <math.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "types/NiRTTI.h"

// @f4 0x141bdc900  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:1275
// Reference: FNV nicollisiontraversals.cpp; target dispatch and point-picking fallback.
struct Vector {float x,y,z;Vector(){}Vector(const Vector& a):x(a.x),y(a.y),z(a.z){}Vector(float a,float b,float c):x(a),y(b),z(c){}Vector operator-(const Vector& b)const{return Vector(x-b.x,y-b.y,z-b.z);}Vector operator+(const Vector& b)const{return Vector(x+b.x,y+b.y,z+b.z);}Vector operator*(float s)const{Vector value(*this);value.x*=s;value.y*=s;value.z*=s;return value;}float Dot(const Vector& b)const{return x*b.x+y*b.y+z*b.z;}Vector& operator=(const Vector& b){x=b.x;y=b.y;z=b.z;return *this;}};
struct Type {const char* name;const Type* base;};extern const Type NiParticles_ms_RTTI;extern bool NiCollisionTraversals_sbPickParticles;
struct Node {virtual void slot0();virtual void DeleteThis();virtual const Type* GetType()const;virtual void slot3();virtual Node* GetReference();virtual void IsSwitchNode();virtual void IsFadeNode();virtual void* GetFallback();virtual void* GetShape();
unsigned int m_uiRefCount;
unsigned int fieldc;
unsigned int field10;
unsigned int field14;
unsigned int field18;
unsigned int field1c;
unsigned int field20;
unsigned int field24;
unsigned int field28;
unsigned int field2c;
unsigned int field30;
unsigned int field34;
unsigned int field38;
unsigned int field3c;
unsigned int field40;
unsigned int field44;
unsigned int field48;
unsigned int field4c;
unsigned int field50;
unsigned int field54;
unsigned int field58;
unsigned int field5c;
unsigned int field60;
unsigned int field64;
unsigned int field68;
unsigned int field6c;
unsigned int field70;
unsigned int field74;
unsigned int field78;
unsigned int field7c;
unsigned int field80;
unsigned int field84;
unsigned int field88;
unsigned int field8c;
unsigned int field90;
unsigned int field94;
unsigned int field98;
unsigned int field9c;
Vector position;
unsigned int fieldac;
unsigned int fieldb0;
unsigned int fieldb4;
unsigned int fieldb8;
unsigned int fieldbc;
unsigned int fieldc0;
unsigned int fieldc4;
unsigned int fieldc8;
unsigned int fieldcc;
unsigned int fieldd0;
unsigned int fieldd4;
unsigned int fieldd8;
unsigned int fielddc;
unsigned int fielde0;
unsigned int fielde4;
unsigned int fielde8;
unsigned int fieldec;
unsigned int fieldf0;
unsigned int fieldf4;
unsigned int fieldf8;
unsigned int fieldfc;
unsigned int field100;
unsigned int field104;
unsigned __int64 flags;bool IsKindOf(const Type* want)const{for(const Type* t=GetType();t;t=t->base){if(t==want)return true;}return false;}};
struct Entry {void* field0;Vector position,normal;float distance;};
struct List {Entry* NiPick_Results_AddNew(Node*);};
struct Context {void* field0;unsigned int mode,fieldc;bool field10,ignoreHidden;unsigned short field12;unsigned int field14;void* field18;List list;};
bool NiCollisionUtils_FindBoundIntersect(Node*,const Vector*,const Vector*);
bool NiCollisionTraversals_FindIntersectionsNode(const Vector*,const Vector*,Context*,Node*);
bool NiCollisionTraversals_FindIntersectionsTriBasedGeom(const Vector*,const Vector*,Context*,Node*);
bool NiCollisionTraversals_FindIntersections(const Vector* kOrigin,const Vector* kDir,Context* kPick,Node* pkRoot){
 if(!pkRoot)return false;
 if(kPick->ignoreHidden&&(pkRoot->flags&1))return false;
 Node* ref=pkRoot->GetReference();if(ref&&(unsigned char)(ref->flags>>44)&1)return false;
 if(!NiCollisionUtils_FindBoundIntersect(pkRoot,kOrigin,kDir)&&(!ref||(!((unsigned char)(ref->flags>>13)&1)&&!ref->GetFallback())))return false;
 if(ref)return NiCollisionTraversals_FindIntersectionsNode(kOrigin,kDir,kPick,pkRoot);
 if(pkRoot->GetShape())return NiCollisionTraversals_FindIntersectionsTriBasedGeom(kOrigin,kDir,kPick,pkRoot);
 if(NiCollisionTraversals_sbPickParticles){if(pkRoot->IsKindOf(&NiParticles_ms_RTTI)){Vector delta=pkRoot->position-*kOrigin;if(kDir->Dot(delta)<0.0f)return false;
 Entry* entry=kPick->list.NiPick_Results_AddNew(pkRoot);float length=(float)sqrt(delta.Dot(delta));entry->distance=length;
 if(kPick->mode==1)entry->position=*kOrigin+*kDir*length;
 }}
 return false;
}

// @f4 0x141bddd10  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:1439
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI *GetRTTI() const;
    bool IsKindOf(const NiRTTI *type) const {
        for (const NiRTTI *base = GetRTTI(); base; base = base->m_pkBaseRTTI)
            if (base == type)
                return true;
        return false;
    }
};
class NiAVObject : public NiObject {
public:
    char objectNetAndParent[0x20];
    NiTransform m_kLocal, m_kWorld;
    NiBound m_kWorldBound;
    char collisionAndFlags[0x60];
};
namespace BSSkin { class Instance; }
class BSGeometry : public NiAVObject {
public:
    NiBound kModelBound;
    void *spProperties[2];
    BSSkin::Instance *spSkinInstance;
};
class BSTriShape : public BSGeometry {};
extern const NiRTTI BSTriShape_ms_RTTI;
class NiPick {
public:
    class Record {
    public:
        NiAVObject *m_spObject;
        NiPoint3 m_intersect, m_normal;
        float m_fDistance;
    };
    class Results {
    public:
        Record *AddNew(NiAVObject *);
    };
    enum IntersectType { BOUND_INTERSECT, TRIANGLE_INTERSECT };
    int m_ePickType, m_eSortType;
    IntersectType m_eIntersectType;
    int m_eCoordinateType;
    bool m_bFrontOnly, m_bObserveAppCullFlag;
    NiAVObject *m_spRoot;
    Results m_pickResults;
};
class BSShaderResourceManager {
public:
    struct Dispatch {
        void *resourceOperations[46];
        bool (*FindIntersectionsTriShapeFastPath)(BSShaderResourceManager *, const NiPoint3 &, const NiPoint3 &, NiPick &, BSTriShape *);
    };
    const Dispatch *methods;
};
extern BSShaderResourceManager *IRendererResourceManager_pInstance;

namespace NiCollisionTraversals {
// src: PC_PDB_2019 0x141bddd10
bool FindIntersectionsTriBasedGeom(const NiPoint3 &kOrigin, const NiPoint3 &kDir,
                                   NiPick &kPick, BSGeometry *pkTBG) {
    if (kPick.m_eIntersectType != NiPick::BOUND_INTERSECT && !pkTBG->spSkinInstance) {
        if (pkTBG->IsKindOf(&BSTriShape_ms_RTTI))
            return IRendererResourceManager_pInstance->methods->FindIntersectionsTriShapeFastPath(
                IRendererResourceManager_pInstance, kOrigin, kDir, kPick, static_cast<BSTriShape *>(pkTBG));
        return false;
    }
    NiPoint3 diff = pkTBG->m_kWorldBound.m_kCenter - kOrigin;
    if (diff.Dot(kDir) < 0.0f)
        return false;
    NiPick::Record *record = kPick.m_pickResults.AddNew(pkTBG);
    record->m_fDistance = diff.Length();
    if (kPick.m_eIntersectType == NiPick::TRIANGLE_INTERSECT) {
        NiPoint3 hit(kDir);
        hit *= record->m_fDistance;
        hit += kOrigin;
        record->m_intersect = hit;
    }
    return true;
}
}
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
