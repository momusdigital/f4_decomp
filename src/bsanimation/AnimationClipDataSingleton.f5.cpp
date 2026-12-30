// Functions of bsanimation/AnimationClipDataSingleton in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <new>
#include <stdlib.h>
#include <string.h>
#include "shared/NiBinaryStream.h"

// @f4 0x141611860  bsanimation/AnimationClipDataSingleton.cpp:1102
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_ReadBoundAnimDataBinary {
// src: PC_PDB_2019 0x141611860
// Reworked from F4Decomp packet nm_9effaf74d08e462e9e43.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
extern const float NiPoint3_ZERO_y,NiPoint3_ZERO_z;

class NiBinaryStream {
public:
    virtual void unknown00()=0;
    virtual void unknown08()=0;
    virtual void Seek()=0;
    virtual void GetPosition()=0;
    virtual void GetBufferInfo()=0;
    virtual size_t DoRead(void*,size_t)=0;
    size_t m_uiAbsoluteCurrentPos;
    template<class T> void Read(T& field) {
        m_uiAbsoluteCurrentPos += DoRead(&field,sizeof(T));
    }
};
namespace BSResource { class Stream; }
class BSResourceNiBinaryStream : public NiBinaryStream {
    struct BufferType;
    BSResource::Stream* spStream;
    BufferType* pBuffer;
    size_t uiStreamPos;
    unsigned eLastError;
};
static_assert(sizeof(BSResourceNiBinaryStream)==48,"stream");

class NiQuaternion {
public:
    float m_fW,m_fX,m_fY,m_fZ;
    NiQuaternion(float w,float x,float y,float z) : m_fW(w),m_fX(x),m_fY(y),m_fZ(z) {}
    NiQuaternion(const NiQuaternion& q) :
        m_fW(q.m_fW),m_fX(q.m_fX),m_fY(q.m_fY),m_fZ(q.m_fZ) {}
};
extern const float NiQuaternion_IDENTITY,NiQuaternion_IDENTITY_m_fX,NiQuaternion_IDENTITY_m_fY,NiQuaternion_IDENTITY_m_fZ;
void SaveLoadBinaryHelpers_LoadFixedString(NiBinaryStream&,BSFixedString&);

template<class A,class B> struct BSTTuple {
    A First;
    B Second;
    BSTTuple(A a,const B& b):First(a),Second(b) {}
};

template<> struct BSTTuple<float,NiQuaternion> {
    float First;
    NiQuaternion Second;
    BSTTuple(float a,const NiQuaternion& b):First(a),Second(b) {}
    BSTTuple(const BSTTuple& t):Second(t.Second) { First=t.First; }
};

template<class T,class A> class BSTArray : public A, public BSTArrayBase {
public:
    BSTArray(unsigned count) {
        BSTArrayAllocatorFunctor<A> allocator(this);
        InitialReserve(allocator,count,sizeof(T));
    }
    void Clear() {
        T* p=static_cast<T*>(this->data);
        if (p) {
            unsigned count=size;
            if (count) {
                size_t n=count;
                do { p->~T(); ++p; } while (--n);
            }
            this->Deallocate();
            size=0;
        }
    }
    ~BSTArray() { Clear(); }
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    unsigned Append() {
        BSTArrayAllocatorFunctor<A> allocator(this);
        return AddUninitialized(allocator,this->capacity,sizeof(T));
    }
    template<class V> void Add(float time,const V& value) {
        T item(time,value);
        unsigned i=Append();
        new (static_cast<T*>(this->data)+i) T(item);
    }
    void AddEvent(float time,const BSFixedString& event) {
        unsigned i=Append();
        if (i!=unsigned(-1))
            new (static_cast<T*>(this->data)+i) T(time,event);
    }
    void AllocateSufficient(unsigned count) {
        unsigned desired=size+count;
        if (desired>this->capacity) {
            BSTArrayAllocatorFunctor<A> allocator(this);
            SetAllocSize(allocator,this->capacity,desired,sizeof(T));
        }
    }
};
template<> void BSTArray<BSTTuple<float,BSFixedString>,BSScrapArrayAllocator>::Clear() {
    typedef BSTTuple<float,BSFixedString> T;
    T* p=static_cast<T*>(this->data);
    if (p) {
        unsigned count=size;
        if (count) {
            uintptr_t str=reinterpret_cast<uintptr_t>(&p->Second);
            size_t n=count;
            do { reinterpret_cast<BSFixedString*>(str)->~BSFixedString(); str+=sizeof(T); } while (--n);
        }
        this->Deallocate();
        size=0;
    }
}
template<class T> class BSScrapArray : public BSTArray<T,BSScrapArrayAllocator> {
public:
    BSScrapArray(unsigned count):BSTArray<T,BSScrapArrayAllocator>(count) {}
};
typedef BSScrapArray<BSTTuple<float,NiPoint3> > Translations;
typedef BSScrapArray<BSTTuple<float,NiQuaternion> > Rotations;
typedef BSScrapArray<BSTTuple<float,BSFixedString> > Events;
struct AnimBoundDataTemp {
    BSFixedString animationName;
    float animLength;
    Translations translationArray;
    Rotations quaternionArray;
    Events eventA;
};
typedef BSScrapArray<AnimBoundDataTemp> Animations;
static_assert(sizeof(AnimBoundDataTemp)==112 && sizeof(Animations)==32,"animation");
static_assert(sizeof(BSTTuple<float,NiPoint3>)==16 && sizeof(BSTTuple<float,NiQuaternion>)==20 && sizeof(BSTTuple<float,BSFixedString>)==16,"keys");
void BSTArray_ConstructItems_AnimBoundDataTemp(Animations*,unsigned,unsigned,const char*,float,Translations&,Rotations&,Events&);

// src: PC_PDB_2019 0x141611860
void ReadBoundAnimDataBinary(unsigned,BSResourceNiBinaryStream& arAnimDataFile,Animations& arBoundAnimationDataA)
{
    unsigned uinumAnimOffsets=0;
    arAnimDataFile.Read(uinumAnimOffsets);
    arBoundAnimationDataA.AllocateSufficient(uinumAnimOffsets);
    for (unsigned i=0;i<uinumAnimOffsets;++i) {
        BSFixedString animationName;
        SaveLoadBinaryHelpers_LoadFixedString(arAnimDataFile,animationName);
        float animLength=0.0f;
        arAnimDataFile.Read(animLength);
        int numTranslations=0;
        arAnimDataFile.Read(numTranslations);
        Translations translationArray(numTranslations);
        for (int t=0;t<numTranslations;++t) {
            NiPoint3 vtrans(NiPoint3::ZERO.x,NiPoint3_ZERO_y,NiPoint3_ZERO_z);
            float time=0.0f;
            arAnimDataFile.Read(time);
            arAnimDataFile.Read(vtrans.x);
            arAnimDataFile.Read(vtrans.y);
            arAnimDataFile.Read(vtrans.z);
            translationArray.Add(time,vtrans);
        }
        int numQuaternions=0;
        arAnimDataFile.Read(numQuaternions);
        Rotations quaternionArray(numQuaternions);
        for (int q=0;q<numQuaternions;++q) {
            NiQuaternion currentquat(NiQuaternion_IDENTITY,NiQuaternion_IDENTITY_m_fX,NiQuaternion_IDENTITY_m_fY,NiQuaternion_IDENTITY_m_fZ);
            float time=0.0f;
            arAnimDataFile.Read(time);
            arAnimDataFile.Read(currentquat.m_fX);
            arAnimDataFile.Read(currentquat.m_fY);
            arAnimDataFile.Read(currentquat.m_fZ);
            arAnimDataFile.Read(currentquat.m_fW);
            quaternionArray.Add(time,currentquat);
        }
        int numEvents=0;
        arAnimDataFile.Read(numEvents);
        Events eventA(numEvents);
        for (int e=0;e<numEvents;++e) {
            BSFixedString event;
            float time;
            arAnimDataFile.Read(time);
            SaveLoadBinaryHelpers_LoadFixedString(arAnimDataFile,event);
            eventA.AddEvent(time,event);
        }
        const float length=animLength;
        if (translationArray.size==1) {
            const NiPoint3& v=translationArray[0].Second;
            if (v.x==NiPoint3::ZERO.x && v.y==NiPoint3_ZERO_y && v.z==NiPoint3_ZERO_z)
                translationArray.Clear();
        }
        if (quaternionArray.size==1) {
            const NiQuaternion& q=quaternionArray[0].Second;
            if (q.m_fW==NiQuaternion_IDENTITY && q.m_fX==NiQuaternion_IDENTITY_m_fX &&
                q.m_fY==NiQuaternion_IDENTITY_m_fY && q.m_fZ==NiQuaternion_IDENTITY_m_fZ)
                quaternionArray.Clear();
        }
        const char* name=animationName.QString();
        unsigned index=arBoundAnimationDataA.Append();
        if (index!=unsigned(-1))
            BSTArray_ConstructItems_AnimBoundDataTemp(&arBoundAnimationDataA,index,1,name,length,translationArray,quaternionArray,eventA);
    }
}
}   // namespace ns_ReadBoundAnimDataBinary
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141611fc0  bsanimation/AnimationClipDataSingleton.cpp:1167
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_ReadBoundAnimDataPlainText {
// src: PC_PDB_2019 0x141611fc0
// Parsing adapted from F4Decomp nm_0b1be363918f4fa996d9. Shared logic from binary reader.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
extern const float NiPoint3_ZERO_y,NiPoint3_ZERO_z;
namespace BSStringUtilities { char* Rstrip(char*); }

namespace BSResource { class Stream; }
class BSResourceNiBinaryStream : public NiBinaryStream {
    struct BufferType;
    BSResource::Stream* spStream;
    BufferType* pBuffer;
    size_t uiStreamPos;
    unsigned eLastError;
public:
    unsigned GetLine(char*,unsigned,int);
};
static_assert(sizeof(BSResourceNiBinaryStream)==48,"stream");

class NiQuaternion {
public:
    float m_fW,m_fX,m_fY,m_fZ;
    NiQuaternion(float w,float x,float y,float z) : m_fW(w),m_fX(x),m_fY(y),m_fZ(z) {}

};
extern const NiQuaternion NiQuaternion_IDENTITY;
extern const float NiQuaternion_IDENTITY_m_fX,NiQuaternion_IDENTITY_m_fY,NiQuaternion_IDENTITY_m_fZ;


template<class A,class B> struct BSTTuple {
    A First;
    B Second;
    BSTTuple(A a,const B& b):First(a),Second(b) {}
};

template<> struct BSTTuple<float,NiQuaternion> {
    float First;
    NiQuaternion Second;
    BSTTuple(float a,const NiQuaternion& b):First(a),Second(b) {}
    BSTTuple(const BSTTuple& t):Second(t.Second) { First=t.First; }
};

template<class T,class A> class BSTArray : public A, public BSTArrayBase {
public:
    BSTArray(unsigned count) {
        BSTArrayAllocatorFunctor<A> allocator(this);
        InitialReserve(allocator,count,sizeof(T));
    }
    void Clear() {
        T* p=static_cast<T*>(this->data);
        if (p) {
            unsigned count=size;
            if (count) {
                size_t n=count;
                do { p->~T(); ++p; } while (--n);
            }
            this->Deallocate();
            size=0;
        }
    }
    ~BSTArray() { Clear(); }
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    unsigned Append() {
        BSTArrayAllocatorFunctor<A> allocator(this);
        return AddUninitialized(allocator,this->capacity,sizeof(T));
    }
    template<class V> void Add(float time,const V& value) {
        T item(time,value);
        unsigned i=Append();
        new (static_cast<T*>(this->data)+i) T(item);
    }
    void AddEvent(float time,const BSFixedString& event) {
        unsigned i=Append();
        if (i!=unsigned(-1)) {
            T* item=static_cast<T*>(this->data)+i;
            if (item) new (item) T(time,event);
        }
    }
    void AllocateSufficient(unsigned count) {
        unsigned desired=size+count;
        if (desired>this->capacity) {
            BSTArrayAllocatorFunctor<A> allocator(this);
            SetAllocSize(allocator,this->capacity,desired,sizeof(T));
        }
    }
};
template<> void BSTArray<BSTTuple<float,BSFixedString>,BSScrapArrayAllocator>::Clear() {
    typedef BSTTuple<float,BSFixedString> T;
    T* p=static_cast<T*>(this->data);
    if (p) {
        unsigned count=size;
        if (count) {
            uintptr_t str=reinterpret_cast<uintptr_t>(&p->Second);
            size_t n=count;
            do { reinterpret_cast<BSFixedString*>(str)->~BSFixedString(); str+=sizeof(T); } while (--n);
        }
        this->Deallocate();
        size=0;
    }
}
template<class T> class BSScrapArray : public BSTArray<T,BSScrapArrayAllocator> {
public:
    BSScrapArray(unsigned count):BSTArray<T,BSScrapArrayAllocator>(count) {}
};
typedef BSScrapArray<BSTTuple<float,NiPoint3> > Translations;
typedef BSScrapArray<BSTTuple<float,NiQuaternion> > Rotations;
typedef BSScrapArray<BSTTuple<float,BSFixedString> > Events;
struct AnimBoundDataTemp {
    BSFixedString animationName;
    float animLength;
    Translations translationArray;
    Rotations quaternionArray;
    Events eventA;
};
typedef BSScrapArray<AnimBoundDataTemp> Animations;
static_assert(sizeof(AnimBoundDataTemp)==112 && sizeof(Animations)==32,"animation");
static_assert(sizeof(BSTTuple<float,NiPoint3>)==16 && sizeof(BSTTuple<float,NiQuaternion>)==20 && sizeof(BSTTuple<float,BSFixedString>)==16,"keys");
void BSTArray_ConstructItems_AnimBoundDataTemp(Animations*,unsigned,unsigned,const char*,float,Translations&,Rotations&,Events&);

static __forceinline void addAnimation(const BSFixedString& animName,Animations& output,float length,Translations& translationArray,Rotations& quaternionArray,Events& eventA) {
    if (translationArray.size==1) {
      const NiPoint3& v=translationArray[0].Second;
      if (v.x==NiPoint3::ZERO.x && v.y==NiPoint3_ZERO_y && v.z==NiPoint3_ZERO_z)
        translationArray.Clear();
    }
    if (quaternionArray.size==1) {
      const NiQuaternion& q=quaternionArray[0].Second;
      if (q.m_fW==NiQuaternion_IDENTITY.m_fW && q.m_fX==NiQuaternion_IDENTITY_m_fX &&
        q.m_fY==NiQuaternion_IDENTITY_m_fY && q.m_fZ==NiQuaternion_IDENTITY_m_fZ)
        quaternionArray.Clear();
    }
    const char* name=animName.QString();
    unsigned index=output.Append();
    if (index!=unsigned(-1))
      BSTArray_ConstructItems_AnimBoundDataTemp(&output,index,1,name,length,translationArray,quaternionArray,eventA);
}

// src: PC_PDB_2019 0x141611fc0
void ReadBoundAnimDataPlainText(unsigned aVersion, BSResourceNiBinaryStream& arAnimDataFile, Animations& arBoundAnimationDataA)
{
    char readData[1024],animationName[1024];
    arAnimDataFile.GetLine(readData,1024,'\n');
    unsigned count=atoi(readData);
    arBoundAnimationDataA.AllocateSufficient(count);
    for (unsigned i=0;i<count;++i) {
        arAnimDataFile.GetLine(animationName,1024,'\n');
        BSStringUtilities::Rstrip(animationName);
        arAnimDataFile.GetLine(readData,1024,'\n');
        float length=(float)atof(readData);
        arAnimDataFile.GetLine(readData,1024,'\n');
        int numTranslations=atoi(readData);
        Translations translationArray(numTranslations);
        for (int t=0;t<numTranslations;++t) {
            arAnimDataFile.GetLine(readData,1024,'\n');
            float time=(float)atof(readData);
            char* space=strchr(readData,' ');
            float x=(float)atof(space);
            space=strchr(space+1,' ');
            float y=(float)atof(space);
            space=strrchr(space,' ');
            float z=(float)atof(space);
            translationArray.Add(time,NiPoint3(x,y,z));
        }
        arAnimDataFile.GetLine(readData,1024,'\n');
        int numQuaternions=atoi(readData);
        Rotations quaternionArray(numQuaternions);
        for (int q=0;q<numQuaternions;++q) {
            NiQuaternion currentquat=NiQuaternion_IDENTITY;
            arAnimDataFile.GetLine(readData,1024,'\n');
            float time=(float)atof(readData);
            char* space=strchr(readData,' ');
            currentquat.m_fX=(float)atof(space);
            space=strchr(space+1,' ');
            currentquat.m_fY=(float)atof(space);
            space=strchr(space+1,' ');
            currentquat.m_fZ=(float)atof(space);
            space=strrchr(space,' ');
            currentquat.m_fW=(float)atof(space);
            quaternionArray.Add(time,currentquat);
        }
        int numEvents=0;
        if (aVersion>1) {
            arAnimDataFile.GetLine(readData,1024,'\n');
            numEvents=atoi(readData);
        }
        Events eventA(numEvents);
        for (int e=0;e<numEvents;++e) {
            arAnimDataFile.GetLine(readData,1024,'\n');
            BSStringUtilities::Rstrip(readData);
            float time=(float)atof(readData);
            char* space=strchr(readData,' ');
            BSFixedString event(space+1);
            eventA.AddEvent(time,event);
        }
        addAnimation(BSFixedString(animationName),arBoundAnimationDataA,length,translationArray,quaternionArray,eventA);
    }
}
}   // namespace ns_ReadBoundAnimDataPlainText
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
