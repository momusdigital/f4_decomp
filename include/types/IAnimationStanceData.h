// IAnimationStanceData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/BSTPoint2.h"
#include "shared/BSTPointDefaultOps.h"

struct AnimationBoneTransformData;
class BSFixedString;
class NiBinaryStream;

class IAnimationStanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~IAnimationStanceData();
    virtual void AddNodeLocationData(unsigned int, const AnimationBoneTransformData *);
    virtual unsigned int AddFireLocationData(unsigned int, const AnimationBoneTransformData &, const BSTPoint2<char,BSTPointDefaultOps<char> > &, const BSTPoint2<float,BSTPointDefaultOps<float> > &, const BSTPoint2<float,BSTPointDefaultOps<float> > &);
    virtual void AddFireLocationData(unsigned int, const BSTPoint2<char,BSTPointDefaultOps<char> > &, const AnimationBoneTransformData &);
    virtual void GenerateNodeLocationDataArray();
    virtual void GenerateFireLocationDataArray();
    virtual const BSFixedString &GetType() const;
    virtual bool LoadBinary(NiBinaryStream &);
};   // 0x10
