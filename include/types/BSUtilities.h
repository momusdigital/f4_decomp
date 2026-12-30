// BSUtilities: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSTPoint2.h"
#include "shared/BSTPointDefaultOps.h"

class BSFixedString;
class BSFlattenedBoneTree;
class NiAVObject;
class NiControllerSequence;
class NiMatrix3;
class NiObjectNET;
class NiPoint3;
class NiPoint3A;
class NiTransform;
class ScrapHeap;
struct _D3DMATRIX;

class NiCamera;
class NiPlane;
class NiTexture;
class BSUtilities
{
public:
    static NiAVObject *GetObjectByName(NiAVObject *, const BSFixedString &);
    static NiAVObject *GetObjectByName(NiAVObject *, const BSFixedString &, bool, bool);
    static void ProcessSelectiveUpdate(NiAVObject *);
    static void GetRotationZToVector(const NiPoint3A &, NiMatrix3 &);
    static void GetRotationZToVectorTranspose(const NiPoint3A &, NiMatrix3 &);
    static const char *GetSequenceFileName(NiControllerSequence *);
    static bool HasMorpherController(NiObjectNET *);
    static bool HasParticleSystem(NiObjectNET *);
    static void RotateVector(const NiPoint3 &, float, NiPoint3 &, unsigned int);
    static void RotateVector(NiPoint3 &, float, unsigned int);
    static void GenerateConvexHull2D(ScrapHeap *, unsigned int, const BSTPoint2<int,BSTPointDefaultOps<int> > *, unsigned int &, unsigned int *);
    static void GetInverseWorldMatrix(const NiTransform &, bool, _D3DMATRIX &);
    static BSFlattenedBoneTree *GetFlattenedBoneTree(NiAVObject *);
    static void NonUniformScaleAVObject(NiMatrix3 &, float, float, float);
    static void ApplyTransformToVerticesAndNormals(const NiTransform &, unsigned int, NiPoint3 *, NiPoint3 *, NiPoint3 *, NiPoint3 *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void SetAlwaysDraw(NiAVObject *);
    static const char *GetTextureName(NiTexture *);
    static void SetSequenceFileName(NiControllerSequence *, const char *);
    static void ReflectCameraAboutArbitraryPlane(NiCamera *, NiPlane *, NiCamera *);
    static unsigned short ConvertFloatToHalf(float);
    static float ConvertHalfToFloat(unsigned short);
    static const char *GetPersonalPath();
    static void SetLocalAppDataPath(const char *);
    static void SetPersonalPath(const char *);
};   // 0x1
