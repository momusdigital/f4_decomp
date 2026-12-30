#include "f4_common.h"

namespace Scaleform { namespace Render {

template<class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};

template<>
class __declspec(align(16)) RectData<float>
{
public:
    float x1, y1, x2, y2;
};

template<class T>
class Rect : public RectData<T>
{
public:
    Rect() { SetRect(0, 0, 0, 0); }
    void SetRect(T left, T top, T right, T bottom)
    {
        this->x1 = left; this->y1 = top; this->x2 = right; this->y2 = bottom;
    }
};

typedef Rect<float> RectF;

template<class T>
class Matrix2x4Data
{
public:
    T M[2][4];
};

template<>
class Matrix2x4Data<float>
{
public:
    __declspec(align(16)) float M[2][4];
};

template<class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    Matrix2x4() { SetIdentity(); }
    void SetIdentity()
    {
        this->M[0][0] = 1.0f;
        this->M[0][1] = 0.0f;
        this->M[0][2] = 0.0f;
        this->M[0][3] = 0.0f;
        this->M[1][0] = 0.0f;
        this->M[1][1] = 1.0f;
        this->M[1][2] = 0.0f;
        this->M[1][3] = 0.0f;
    }
};

typedef Matrix2x4<float> Matrix2F;

template<class T>
class Matrix3x4Data
{
public:
    __declspec(align(16)) T M[3][4];
};

template<class T>
class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    Matrix3x4() { SetIdentity(); }
    void Clear() { memset(this->M, 0, sizeof(this->M)); }
    void SetIdentity()
    {
        Clear();

        this->M[0][0] = 1;
        this->M[1][1] = 1;
        this->M[2][2] = 1;
    }
};

typedef Matrix3x4<float> Matrix3F;

template<class T>
class Matrix4x4Data
{
public:
    __declspec(align(16)) T M[4][4];
};

template<class T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    Matrix4x4() { SetIdentity(); }
    void Clear() { memset(this->M, 0, sizeof(this->M)); }
    void SetIdentity()
    {
        Clear();

        this->M[0][0] = 1;
        this->M[1][1] = 1;
        this->M[2][2] = 1;
        this->M[3][3] = 1;
    }
};

typedef Matrix4x4<float> Matrix4F;

enum SortKeyType
{
    SortKey_MaskStart = 4
};

enum SortKeyMaskType
{
    SortKeyMask_Push
};

enum MaskEffectState
{
    MES_NoMask,
    MES_Culled,
    MES_Combinable,
    MES_Entry_Count
};

class TreeCacheNode;

struct SortKey
{
    struct Interface
    {
        unsigned Type;
        unsigned Flags;
        virtual ~Interface() { }
        virtual void AddRef(void*) { }
        virtual void Release(void*) { }
    };

    Interface* pImpl;
    void* Data;

    SortKey(SortKeyMaskType);
    void addRef() const { pImpl->AddRef(Data); }
    void release() const { pImpl->Release(Data); }
    ~SortKey() { release(); }
    SortKey& operator=(const SortKey& source)
    {
        source.addRef();
        release();
        pImpl = source.pImpl;
        Data = source.Data;
        return *this;
    }
    SortKeyType GetType() const { return static_cast<SortKeyType>(pImpl->Type); }
};

struct BundleEntry
{
    BundleEntry* pNextPattern;
    BundleEntry* pChain;
    unsigned short ChainHeight;
    unsigned short IndexHint;
    SortKey Key;
    void* pBundle;
    bool Removed;
    TreeCacheNode* pSourceNode;

    void ClearBundle();
};

class MatrixPoolImpl
{
public:
    class HMatrix
    {
        void* pHandle;
    public:
        void SetMatrix2D(const Matrix2F& matrix);
    };
};

class TreeCacheNode
{
public:
    void CalcViewMatrix(Matrix3F* viewMatrix, Matrix4F* viewProjMatrix) const;
    MaskEffectState calcMaskBounds(RectF* maskBounds, Matrix2F* areaMatrix,
                                   const Matrix3F& viewMatrix,
                                   const Matrix4F& viewProjMatrix);
};

class State;

class CacheEffect
{
protected:
    CacheEffect* pNext;
    unsigned Length;
public:
    CacheEffect(CacheEffect* next) : pNext(next), Length(0) { }
    virtual ~CacheEffect() { }
    virtual int GetType() const = 0;
    virtual TreeCacheNode* GetSourceNode() const = 0;
    virtual bool Update(const State*) = 0;
    virtual void ChainNext(void*, void*) = 0;
    virtual void GetRange(void*) = 0;
};

class MaskEffect : public CacheEffect
{
public:
    BundleEntry StartEntry;
    BundleEntry EndEntry;
    BundleEntry PopEntry;
    MaskEffectState MES;
    MatrixPoolImpl::HMatrix BoundsMatrix;

    using CacheEffect::CacheEffect;
    virtual bool Update(const State* stateArg);
};

// src: Scaleform GFx 4.3.28, Src/Render/Render_CacheEffect.cpp, MaskEffect::Update
// src: PC_PDB_2019 0x14244fee0
bool MaskEffect::Update(const State* stateArg)
{
    bool updateParent = false;
    TreeCacheNode* node = StartEntry.pSourceNode;
    if (!node)
        return false;

    RectF maskBounds;
    Matrix2F maskAreaMatrix;
    Matrix3F viewMatrix;
    Matrix4F viewProjMatrix;
    node->CalcViewMatrix(&viewMatrix, &viewProjMatrix);
    MaskEffectState mes = node->calcMaskBounds(&maskBounds, &maskAreaMatrix,
                                               viewMatrix, viewProjMatrix);

    SortKeyType keyType = SortKey_MaskStart;
    SortKeyMaskType keyConstructType = SortKeyMask_Push;
    if (keyType != StartEntry.Key.GetType())
    {
        StartEntry.ClearBundle();
        StartEntry.Key = SortKey(keyConstructType);
        updateParent = true;
    }

    MES = mes;
    BoundsMatrix.SetMatrix2D(maskAreaMatrix);
    return updateParent;
}

}}
