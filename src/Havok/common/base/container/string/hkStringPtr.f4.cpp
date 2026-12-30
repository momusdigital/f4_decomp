// Functions of Havok/common/base/container/string/hkStringPtr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdarg.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x1414b0260  Havok/common/base/container/string/hkStringPtr.cpp:114
// src: FNV hkStringPtr inplace formatting reference; target255-byte buffer, required+1 growth, helper bindings and two assignments recovered from FO4.
struct hkMemoryAllocator{virtual void v0();virtual void blockAlloc();virtual void blockFree();virtual void bufAlloc();virtual void Free(void*,int);};extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;struct Array;struct Result{int value;Result(int v):value(v){}};Result hkArrayUtil_reserve(hkMemoryAllocator*,Array*,int,int);
struct Array{char* data;int count;unsigned capacity;int Capacity()const{return capacity&0x3fffffff;}Result Reserve(int n){int cap=Capacity();if(cap<n){if(n<cap*2)n=cap*2;return hkArrayUtil_reserve(&hkContainerHeapAllocator_s_alloc,this,n,1);}else return Result(0);}void Clear(hkMemoryAllocator& a){count=0;if((int)capacity>=0)a.Free(data,Capacity());data=0;capacity=0x80000000u;}~Array(){Clear(hkContainerHeapAllocator_s_alloc);}};
struct Inplace:Array{char storage[255];Inplace(){data=storage;count=0;capacity=0x800000ff;}};int hkString_vsnprintf(char*,int,const char*,va_list);
struct hkStringPtr{const char* value;void hkStringPtr_operator_assign_char(const char*);void hkStringPtr_printf(const char*,...);};void hkStringPtr::hkStringPtr_printf(const char* fmt,...){Inplace buf;va_list args;va_start(args,fmt);for(;;){int capacity=buf.Capacity();int n=hkString_vsnprintf(buf.data,capacity,fmt,args);if(n>=0&&n<capacity)break;else if(n<0)buf.Reserve(buf.Capacity()*2);else buf.Reserve(n+1);}hkStringPtr_operator_assign_char(buf.data);hkStringPtr_operator_assign_char(buf.data);va_end(args);}
