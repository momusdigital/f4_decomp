// hkDataObject_Value: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct _hkDataObject_MemberHandle;
class hkDataArray;
struct hkDataClass_MemberInfo;
class hkDataObject;
class hkDataObjectImpl;
class hkMatrix3f;
class hkMatrix4f;
class hkQsTransformf;
class hkQuaternionf;
class hkRotationf;
class hkTransformf;
class hkVector4f;

class hkDataObject_Value
{
public:
    void setNull();
    int asInt() const;
    __int64 asInt64() const;
    float asReal() const;
    const char *asString() const;
    hkDataArray asArray() const;
    hkDataObject asObject() const;
    const float *asVec(int) const;
    unsigned int isSet() const;
    unsigned int isValid() const;
    void *getType() const;
    void getMemberInfo(hkDataClass_MemberInfo &) const;
    void setVec(const float *, int);
    const hkVector4f &asVector4() const;
    const hkQuaternionf &asQuaternion() const;
    const hkMatrix3f &asMatrix3() const;
    const hkRotationf &asRotation() const;
    const hkQsTransformf &asQsTransform() const;
    const hkMatrix4f &asMatrix4() const;
    const hkTransformf &asTransform() const;

    hkDataObjectImpl *m_impl;   // 0x0
    const _hkDataObject_MemberHandle *m_handle;   // 0x8
};   // 0x10
