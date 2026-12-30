#include "f4_common.h"

#include <new>

namespace Scaleform {

struct AllocInfo {
    unsigned StatId;
};

class SysAllocPaged;

class MemoryHeap {
public:
    struct HeapDesc;
    struct LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, SysAllocPaged* alloc);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void* Realloc(void* address, size_t size);
    virtual void Free(void* address);
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
    virtual void* AllocAutoHeap(const void* owner, size_t size, size_t alignment, const AllocInfo* info);
};

}  // namespace Scaleform

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

double SFstrtod(const char* string, char** end);

template <class T, int Stat>
struct AllocatorLH;

struct ArrayDefaultPolicy;

template <class T, class Allocator, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t Capacity;

    ArrayDataBase() : Data(NULL), Size(0), Capacity(0) {}

    void Reserve(const void* owner, size_t capacity);

    void Clear()
    {
        if (Size > 0 && Capacity / 2 > 0) {
            if (Data) {
                Scaleform_Memory_pGlobalHeap->Free(Data);
                Data = NULL;
            }
            Capacity = 0;
        }
        Size = 0;
    }
};

namespace Render {

template <class T>
class Point {
public:
    T x;
    T y;

    Point(T x, T y) : x(x), y(y) {}
};

struct Color {
    struct Components {
        uint8_t Blue;
        uint8_t Green;
        uint8_t Red;
        uint8_t Alpha;
    };
    union {
        Components Channels;
        uint32_t Raw;
    };
};

class TreeNode {};

class TreeText : public TreeNode {
public:
    void NotifyLayoutChanged();
};

namespace Text {

struct TextFilter {
    enum { ShadowEnabled = 1 };

    uint8_t leadingFilterFields[0x38];
    Color ShadowColor;
    uint8_t interveningShadowFilterFields[4];
    uint32_t ShadowFlags;
};

class DocView {
public:
    uint8_t leadingDocumentFields[0xe0];
    TextFilter Filter;
};

}  // namespace Text
}  // namespace Render

namespace GFx {

struct ASStringNode {
    const char* Data;
    uint8_t nodeLinks[0x10];
    int32_t RefCount;

    void ReleaseNode();

    void AddRef() { ++RefCount; }

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString {
public:
    explicit ASString(ASStringNode* node) : Node(node) { Node->AddRef(); }

    ~ASString() { Node->Release(); }

    ASString& operator=(const ASString& rhs)
    {
        rhs.Node->AddRef();
        Node->Release();
        Node = rhs.Node;
        return *this;
    }

    const char* ToCStr() const { return Node->Data; }

private:
    ASStringNode* Node;
};

class ASStringManager {
public:
    ASStringNode* CreateStringNode(const char* string);

    uint8_t leadingManagerFields[0x40];
    ASStringNode EmptyStringNode;
};

class DisplayObjectBase {
public:
    Render::TreeNode* GetRenderNode() const;
};

class InteractiveObject : public DisplayObjectBase {
public:
    ASStringManager* GetStringManager() const;

protected:
    uint8_t leadingDisplayFields[0xe0];
};

class TextField : public InteractiveObject {
public:
    bool SetShadowStyle(const char* style);

private:
    typedef Render::Point<float> ShadowPoint;
    typedef ArrayDataBase<ShadowPoint, AllocatorLH<ShadowPoint, 2>, ArrayDefaultPolicy> ShadowPoints;

    struct ShadowParams {
        Render::Color ShadowColor;
        ASString Style;
        ShadowPoints Shadow;
        ShadowPoints Text;

        explicit ShadowParams(ASStringManager* manager) : Style(&manager->EmptyStringNode)
        {
            Render::Color black;
            black.Channels.Red = 0;
            black.Channels.Green = 0;
            black.Channels.Blue = 0;
            black.Channels.Alpha = 255;
            ShadowColor.Raw = black.Raw;
        }
    };

    Render::Text::DocView* pDocument;
    uint8_t shadowPrecedingFields[0x30];
    ShadowParams* pShadowParams;
};

// src: PC_PDB_2019 0x142299390
bool TextField::SetShadowStyle(const char* pstr)
{
    if (!pShadowParams) {
        const AllocInfo info = { 323 };
        void* memory = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(ShadowParams), &info);
        pShadowParams = memory ? new (memory) ShadowParams(GetStringManager()) : NULL;
        if (!pShadowParams)
            return false;
    }

    uint32_t rgb = pDocument->Filter.ShadowColor.Raw & 0xffffff;
    pShadowParams->ShadowColor.Channels.Blue = static_cast<uint8_t>(rgb);
    pShadowParams->ShadowColor.Channels.Green = static_cast<uint8_t>(rgb >> 8);
    pShadowParams->ShadowColor.Channels.Red = static_cast<uint8_t>(rgb >> 16);
    pDocument->Filter.ShadowFlags |= Render::Text::TextFilter::ShadowEnabled;

    char pn[24];
    for (;;) {
        pShadowParams->Shadow.Clear();
        pShadowParams->Text.Clear();

        const char* cursor = pstr;
        ShadowPoints* points = NULL;
        for (;;) {
            const char token = *cursor;
            if (!token)
                goto parsed;

            if (token == 'S' || token == 's') {
                points = &pShadowParams->Shadow;
                ++cursor;
            } else if (token == 'T' || token == 't') {
                points = &pShadowParams->Text;
                ++cursor;
            } else if (token == '{' && points) {
                ++cursor;
                const char* end = cursor;
                while (*end && *end != ',')
                    ++end;
                if (!*end)
                    break;

                ptrdiff_t length = end - cursor;
                if (length > 23)
                    break;
                memcpy(pn, cursor, length);
                pn[length] = '\0';
                const float x = static_cast<float>(SFstrtod(pn, NULL) * 20.0);

                const char* yStart = ++end;
                while (*end && *end != '}')
                    ++end;
                if (!*end)
                    break;

                length = end - yStart;
                if (length > 23)
                    break;
                memcpy(pn, yStart, length);
                pn[length] = '\0';
                cursor = end + 1;
                const float y = static_cast<float>(SFstrtod(pn, NULL) * 20.0);

                const size_t newSize = points->Size + 1;
                if (newSize < points->Size) {
                    if (newSize < points->Capacity / 2)
                        points->Reserve(points, newSize);
                } else if (newSize > points->Capacity) {
                    points->Reserve(points, newSize + newSize / 4);
                }
                points->Size = newSize;
                new (points->Data + (newSize - 1)) ShadowPoint(x, y);
            } else {
                break;
            }
        }
        pstr = pShadowParams->Style.ToCStr();
    }

parsed:
    if (*pstr)
        pShadowParams->Style = ASString(GetStringManager()->CreateStringNode(pstr));

    static_cast<Render::TreeText*>(GetRenderNode())->NotifyLayoutChanged();
    return true;
}

}  // namespace GFx
}  // namespace Scaleform
