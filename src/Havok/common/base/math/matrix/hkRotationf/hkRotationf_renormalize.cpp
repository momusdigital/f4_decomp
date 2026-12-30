#include "f4_common.h"
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#include "hkPlanarPrelude.h"
#include "havok_base.h"
// src: PC_PDB_2019 0x1416a3a90
void hkRotationf::renormalize(){
 hkQuaternionf q;
 float trace=(*this)(0,0)+(*this)(1,1)+(*this)(2,2);
 if(trace>0.0f){
  float s=hkMath::sqrt(trace+1.0f);
  float inverse=0.5f/s;
  q.m_vec(0)=((*this)(2,1)-(*this)(1,2))*inverse;
  q.m_vec(1)=((*this)(0,2)-(*this)(2,0))*inverse;
  q.m_vec(2)=((*this)(1,0)-(*this)(0,1))*inverse;
  q.m_vec(3)=s*0.5f;
 }else{
  int next[3]={1,2,0};
  int i=0;
  if((*this)(1,1)>(*this)(0,0))i=1;
  if((*this)(2,2)>(*this)(i,i))i=2;
  int j=next[i],k=next[j];
  float s=hkMath::sqrt((*this)(i,i)-((*this)(j,j)+(*this)(k,k))+1.0f);
  float inverse=0.5f/s;
  q.m_vec(i)=s*0.5f;
  q.m_vec(3)=((*this)(k,j)-(*this)(j,k))*inverse;
  q.m_vec(j)=((*this)(j,i)+(*this)(i,j))*inverse;
  q.m_vec(k)=((*this)(k,i)+(*this)(i,k))*inverse;
 }
 q.normalize();
 set(q);
}

