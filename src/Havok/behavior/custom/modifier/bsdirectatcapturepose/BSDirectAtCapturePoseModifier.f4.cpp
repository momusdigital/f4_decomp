// Functions of Havok/behavior/custom/modifier/bsdirectatcapturepose/BSDirectAtCapturePoseModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141f65340  Havok/behavior/custom/modifier/bsdirectatcapturepose/BSDirectAtCapturePoseModifier.cpp:99
struct hkReferencedObject { virtual void Delete(unsigned);virtual void slot1();virtual void getClassType();virtual void Release();
 union {long refs;struct {unsigned short count,flags;};};unsigned unk0c;
 void Add(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old+1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);}}
 void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}
};
struct RefPtr { hkReferencedObject* ptr;RefPtr(hkReferencedObject* p=0):ptr(p){if(ptr)ptr->Add();}RefPtr(const RefPtr& p){if(p.ptr)p.ptr->Add();ptr=p.ptr;}~RefPtr(){if(ptr)ptr->Drop();} };
struct Lifo {unsigned long long unk00,unk08;int slabSize;unsigned unk14;char* current;char* end;char* firstNonLifoEnd;
 void* hkLifoAllocator_allocateFromNewSlab(int);void hkLifoAllocator_slowBlockFree(void*,int);
 void* alloc(int size){size=(size+127)&~127;char* result=current;char* next=result+size;if(size>slabSize||next>end)return hkLifoAllocator_allocateFromNewSlab(size);current=next;return result;}
 void free(void* data,int size){size=(size+127)&~127;int aligned=(size+15)&~15;if(size<=slabSize&&(char*)data+aligned==current&&firstNonLifoEnd!=data)current=(char*)data;else hkLifoAllocator_slowBlockFree(data,aligned);}
};
extern unsigned hkMemoryRouter_s_memoryRouter;extern void* (__stdcall* imp_TlsGetValue)(unsigned);

struct Transform {__m128 translation,rotation,scale;};
struct Skeleton:hkReferencedObject {unsigned long long unk10,unk18,unk20,unk28;int boneCount;unsigned unk34;unsigned long long unk38,unk40,unk48,unk50,unk58;int floatCount;};
struct Setup{unsigned long long unk00,unk08,unk10,unk18;RefPtr skeleton;RefPtr GetSkeleton(){return skeleton;}};
struct hkbCharacter{unsigned long long unk00;unsigned long long unk08;unsigned long long unk10;unsigned long long unk18;unsigned long long unk20;unsigned long long unk28;unsigned long long unk30;unsigned long long unk38;unsigned long long unk40;unsigned long long unk48;unsigned long long unk50;unsigned long long unk58;unsigned long long unk60;unsigned long long unk68;unsigned long long unk70; Setup* setup;};struct hkbContext{hkbCharacter* character;};
struct Tracks{unsigned unk00;int type;unsigned long long unk08,unk10,unk18,unk20,unk28;short unk30,count,offset,unk36;unsigned unk38;unsigned char flags;unsigned char unk3d,unk3e,unk3f;unsigned long long unk40,unk48;unsigned unk50;short modelOffset,unk56;float weight;
 int size()const{return type>2&&!(flags&0x10)?count:0;}
 bool valid()const{return type>2&&!(flags&0x10);}
 Transform* local(){return reinterpret_cast<Transform*>(reinterpret_cast<char*>(this)+offset);}
 Transform* model(){return reinterpret_cast<Transform*>(reinterpret_cast<char*>(this)+modelOffset);}
};
struct hkbGeneratorOutput{Tracks* tracks;void hkbLodUtils_initPoseFromPartialPoseLocal(Skeleton*,float*,Transform*,int);};
template<class T>struct Array{T* data;int size,capacity;};
struct Pose {Skeleton* skeleton;Array<Transform> local,model;Array<unsigned> flags;bool localValid,modelValid;unsigned short unk3a;unsigned unk3c;Array<float> floats;Array<Transform>& hkaPose_accessUnsyncedPoseLocalSpace();Transform* hkaPose_calculateBoneModelSpace(int);void hkaPose_dtor();};
// src: PC_PDB_2019 0x141f65340
struct BSDirectAtCapturePoseModifier {unsigned long long unk00,unk08,unk10,unk18,unk20,unk28,unk30,unk38,unk40,unk48,unk50;int m_capturePoseEventId;bool m_capturePoseOnActivate,m_capturePose;void modify(const hkbContext&,hkbGeneratorOutput&);};
__declspec(nothrow) void BSDirectAtCapturePoseModifier::modify(const hkbContext& context,hkbGeneratorOutput& inOut){
 if(!m_capturePose)return;Skeleton* skeleton=(Skeleton*)(context.character&&context.character->setup?context.character->setup->GetSkeleton():RefPtr()).ptr;
 if(skeleton&&inOut.tracks->valid()){
 // Q14: byte offset of the model pose declared with the buffer locals.
 long long boneBytes=0;int bytes=(((skeleton->boneCount+3)&~3)*25+((skeleton->floatCount+3)&~3))*4;bytes=(bytes+15)&~15;Lifo* alloc=(Lifo*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);bytes=(bytes+127)&~127;char* buffer=alloc->current;char* next=buffer+bytes;if(bytes>alloc->slabSize||next>alloc->end)buffer=(char*)alloc->hkLifoAllocator_allocateFromNewSlab(bytes);else alloc->current=next;
 int bones=skeleton->boneCount;Pose pose;pose.skeleton=skeleton;pose.local.data=(Transform*)buffer;pose.local.size=bones;pose.local.capacity=bones|0x80000000;boneBytes=bones*(long long)sizeof(Transform);pose.model.data=(Transform*)(buffer+boneBytes);pose.model.size=bones;pose.model.capacity=bones|0x80000000;pose.flags.data=(unsigned*)((char*)pose.model.data+boneBytes);pose.flags.size=bones;pose.flags.capacity=bones|0x80000000;pose.localValid=false;pose.modelValid=false;pose.floats.data=(float*)(pose.flags.data+bones);pose.floats.size=skeleton->floatCount;pose.floats.capacity=((pose.floats.size+3)&~3)|0x80000000;
 Transform* local=pose.hkaPose_accessUnsyncedPoseLocalSpace().data;Tracks* tracks=inOut.tracks;Transform* trackLocal=tracks->local();int extra=tracks->valid()?tracks->count+1:0;float* weights=(float*)(trackLocal+tracks->count)+((extra+3)&~3);inOut.hkbLodUtils_initPoseFromPartialPoseLocal(skeleton,weights,local,bones);
 Tracks* captured=inOut.tracks;Transform* dest=captured->model();for(int i=0;i<inOut.tracks->size();++i){Transform* transform=!(pose.flags.data[i]&2)?pose.model.data+i:pose.hkaPose_calculateBoneModelSpace(i);dest[i].translation=transform->translation;dest[i].rotation=transform->rotation;dest[i].scale=transform->scale;}captured->weight=1.0f;pose.hkaPose_dtor();
 alloc=(Lifo*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);int aligned=(bytes+15)&~15;if(bytes<=alloc->slabSize&&buffer+aligned==alloc->current&&alloc->firstNonLifoEnd!=buffer)alloc->current=buffer;else alloc->hkLifoAllocator_slowBlockFree(buffer,aligned);
 }m_capturePose=false;
}
