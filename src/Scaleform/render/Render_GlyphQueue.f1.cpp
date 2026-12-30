// Functions of Scaleform/render/Render_GlyphQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142474cd0  Scaleform/render/Render_GlyphQueue.cpp:959
// src: PC_PDB_2019 0x142474cd0
// Scaleform::Render::GlyphQueue::VisitGlyphs,
// from Scaleform/Render/Render_GlyphQueue.cpp.

namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;
typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef short SInt16;
typedef unsigned int UInt32;

namespace Render {

class GlyphEvictNotifier;
class TextMeshProvider;
class FontCacheHandle;
class Fence;

template<class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

template<class T, class B = T>
class List
{
public:
    const T* GetFirst() const { return Root.pNext; }
          T* GetFirst()       { return Root.pNext; }
    bool IsNull(const T* p) const { return p == (const T*)(const B*)&Root; }

private:
    ListNode<B> Root;
};

// Intrusive list whose root is a whole element; only the layout matters here.
template<class T, class Accessor>
class List2
{
private:
    T Root;
};

template<class T>
struct Point
{
    T x;
    T y;
};

struct GlyphRect
{
    UInt16 x;
    UInt16 y;
    UInt16 w;
    UInt16 h;
};

struct GlyphParam
{
    FontCacheHandle* pFont;
    UInt16           GlyphIndex;
    UInt16           FontSize;
    UInt16           Flags;
    UInt16           BlurX;
    UInt16           BlurY;
    UInt16           BlurStrength;
};

class RectFData
{
public:
    __declspec(align(16)) float x1;
    float y1;
    float x2;
    float y2;
};

class RectF : public RectFData
{
public:
    RectF() { x1 = 0; y1 = 0; x2 = 0; y2 = 0; }
};

struct GlyphSlot;
struct GlyphBand;
struct GlyphNode;

template<class T, int PageSize, int SID>
class ListAllocLH_POD
{
    void*    FirstPage;
    void*    LastPage;
    unsigned NumElementsInPage;
    void*    FirstEmptySlot;
    void*    pHeapOrPtr;
};

template<class T, int SID>
class ArrayUnsafeLH_POD
{
    T*    Data;
    UPInt Size;
    UPInt Capacity;
};

struct TextNotifier : ListNode<TextNotifier>
{
    TextMeshProvider* pText;
    GlyphSlot*        pSlot;
};

struct GlyphSlot : ListNode<GlyphSlot>
{
    enum
    {
        FullFlag = 0x8000U,
        Mask     = 0x8000U
    };

    GlyphNode*          pRoot;
    GlyphSlot*          pPrevInBand;
    GlyphSlot*          pNextInBand;
    GlyphSlot*          pPrevActive;
    GlyphSlot*          pNextActive;
    GlyphBand*          pBand;
    UInt16              TextureId;
    UInt16              x,w;
    UInt16              Failures;
    unsigned            PinCount;
    List<TextNotifier>  TextFields;
    Fence*              SlotFence;
};

struct GlyphNode
{
    GlyphParam     Param;
    GlyphSlot*     pSlot;
    GlyphNode*     pNext;
    GlyphNode*     pNex2;
    GlyphRect      mRect;
    Point<SInt16>  Origin;
    float          Scale;
};

struct GlyphSlot_Band
{
    static GlyphSlot* GetPrev(GlyphSlot* self) { return self->pPrevInBand; }
    static GlyphSlot* GetNext(GlyphSlot* self) { return self->pNextInBand; }
};

struct GlyphBand
{
    UInt16 TextureId;
    UInt16 y,h;
    UInt16 RightSpace;
    List2<GlyphSlot, GlyphSlot_Band> Slots;
};

struct GlyphParamHash
{
    const GlyphParam* Param;

    GlyphParamHash() : Param(0) {}
    GlyphParamHash(const GlyphParam* p) : Param(p) {}
};

// Glyph cache hash table: cached-hash entries of (param, node) pairs.
class CachedGlyphsType
{
public:
    struct Table
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    struct Entry
    {
        SPInt           NextInChain;
        UPInt           HashValue;
        GlyphParamHash  First;
        GlyphNode*      Second;

        bool IsEmpty() const { return NextInChain == -2; }
    };

    struct ConstIterator
    {
        const CachedGlyphsType* pHash;
        SPInt                   Index;

        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const CachedGlyphsType* h, SPInt index) : pHash(h), Index(index) {}

        const Entry* operator -> () const { return &pHash->E(Index); }

        void operator ++ ()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask &&
                       pHash->E(Index).IsEmpty())
                {
                    Index++;
                }
            }
        }

        bool IsEnd() const
        {
            return (pHash == 0) ||
                   (pHash->pTable == 0) ||
                   (Index > (SPInt)pHash->pTable->SizeMask);
        }

        bool operator == (const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
                return true;
            return (pHash == it.pHash) && (Index == it.Index);
        }

        bool operator != (const ConstIterator& it) const
        {
            return !(*this == it);
        }
    };

    struct Iterator : public ConstIterator
    {
        Iterator() : ConstIterator(0, 0) {}
        Iterator(const CachedGlyphsType* h, SPInt index) : ConstIterator(h, index) {}
    };

    Iterator Begin()
    {
        if (pTable == 0)
            return Iterator(0, 0);

        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return Iterator(this, (SPInt)i0);
    }

    Iterator End()
    {
        return Iterator(0, 0);
    }

    ConstIterator Begin() const
    {
        return const_cast<CachedGlyphsType*>(this)->Begin();
    }

    ConstIterator End() const
    {
        return const_cast<CachedGlyphsType*>(this)->End();
    }

private:
    Entry& E(UPInt index)
    {
        return *(((Entry*)(pTable + 1)) + index);
    }

    const Entry& E(UPInt index) const
    {
        return *(((const Entry*)(pTable + 1)) + index);
    }

    Table* pTable;
};

class GlyphQueueVisitor
{
public:
    enum RectType
    {
        Rect_Slot,
        Rect_SlotPinned,
        Rect_Glyph
    };

    virtual ~GlyphQueueVisitor() {}
    virtual void Visit(const GlyphParam* param, const RectF& rect, RectType type) = 0;
};

class GlyphQueue
{
public:
    enum { SID = 75 };

    void VisitGlyphs(GlyphQueueVisitor* visitor) const;

private:
    unsigned                                    MinSlotSpace;
    unsigned                                    FirstTexture;
    unsigned                                    NumTextures;
    unsigned                                    TextureWidth;
    unsigned                                    TextureHeight;
    unsigned                                    MaxSlotHeight;
    unsigned                                    NumBandsInTexture;
    bool                                        FenceWaitOnFullCache;

    ListAllocLH_POD<GlyphSlot, 127, SID>        Slots;
    List<GlyphSlot>                             SlotQueue;
    unsigned                                    SlotQueueSize;
    List2<GlyphSlot, GlyphSlot_Band>            ActiveSlots;
    ListAllocLH_POD<GlyphNode, 127, SID>        Glyphs;
    ArrayUnsafeLH_POD<GlyphBand, SID>           Bands;
    CachedGlyphsType                            GlyphHTable;
    unsigned                                    NumUsedBands;
    ListAllocLH_POD<TextNotifier, 127, SID>     Notifiers;
    GlyphEvictNotifier*                         pEvictNotifier;
};

//------------------------------------------------------------------------
void GlyphQueue::VisitGlyphs(GlyphQueueVisitor* visitor) const
{
    RectF uvRect;
    const GlyphNode* node;

    const GlyphSlot* slot = SlotQueue.GetFirst();
    while(!SlotQueue.IsNull(slot))
    {
        uvRect.x1 = float(slot->x);
        uvRect.y1 = float(slot->pBand->y);
        uvRect.x2 = float(slot->x + slot->w);
        uvRect.y2 = float(slot->pBand->y + slot->pBand->h);
        visitor->Visit(0, uvRect, (slot->PinCount || slot->SlotFence) ? GlyphQueueVisitor::Rect_SlotPinned : GlyphQueueVisitor::Rect_Slot);
        slot = slot->pNext;
    }

    CachedGlyphsType::ConstIterator it = GlyphHTable.Begin();

    for (; it != GlyphHTable.End(); ++it)
    {
        node = it->Second;
        uvRect.x1 = float(node->mRect.x);
        uvRect.y1 = float(node->mRect.y);
        uvRect.x2 = float(node->mRect.x + node->mRect.w);
        uvRect.y2 = float(node->mRect.y + node->mRect.h);
        visitor->Visit(it->First.Param, uvRect, GlyphQueueVisitor::Rect_Glyph);
    }
}

}} // Scaleform::Render
