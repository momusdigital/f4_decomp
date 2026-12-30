// Functions of Scaleform/render/text/Text_DocView in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x1422888d0  Scaleform/render/text/Text_DocView.cpp:3212
namespace ns_Scaleform_Render_Text_DocView_GetCharBoundaries {
namespace Scaleform {
class RefCountNTSImpl {
public:
  void Release() const;
};
class RefCountVImpl {
public:
  void Release();
};
template <class T> struct Ptr {
  T *pObject;
  Ptr() : pObject(0) {}
  ~Ptr() {
    if (pObject)
      pObject->Release();
  }
};
namespace Render {
template <class T> class Rect {
public:
  T x1, y1, x2, y2;
  void SetRect(T x, T y, T w, T h) {
    x1 = x;
    y1 = y;
    x2 = x + w;
    y2 = y + h;
  }
  void Offset(T x, T y) {
    x1 += x;
    x2 += x;
    y1 += y;
    y2 += y;
  }
};
namespace Text {
class StyledText {
public:
  size_t GetLength() const;
};
struct HighlightDesc {
  size_t StartPos, Length;
  __int64 Offset;
  size_t AdjStartPos, GlyphNum;
  unsigned Id;
  struct Info {
    unsigned BackgroundColor, TextColor, UnderlineColor;
    unsigned char Flags;
  } info;
  HighlightDesc()
      : StartPos(-1), Length(0), Offset(-1), AdjStartPos(0), GlyphNum(0),
        Id(0) {
    info.BackgroundColor = info.TextColor = info.UnderlineColor = 0;
    info.Flags = 0;
  }
};
struct HighlighterPosIterator {
  void *pManager;
  size_t CurAdjStartPos, NumGlyphs;
  HighlightDesc CurDesc;
  HighlighterPosIterator() {
    NumGlyphs = 0;
    CurAdjStartPos = 0;
  }
};
class LineBuffer {
public:
  class GlyphEntry {
  public:
    unsigned short Index, Advance, LenAndFontSize, Flags;
    int advance() const {
      return (static_cast<unsigned char>(Flags >> 6) & 1) ? -int(Advance)
                                                          : int(Advance);
    }
  };
  union FormatDataEntry;
  struct LineData32 {
    unsigned GlyphsCount, TextPos;
    int OffsetX, OffsetY, Width, Height;
    char paragraph[14];
    unsigned char glyphs[1];
  };
  struct LineData8 {
    unsigned ParagraphId, TextPosAndLength;
    int OffsetX, OffsetY;
    unsigned short Width, Height, ParagraphModId, BaseLineOffset;
    unsigned char GlyphsCount, Leading, glyphs[1];
  };
  class Line {
  public:
    unsigned long MemSize;
    union {
      LineData32 Data32;
      LineData8 Data8;
    };
    FormatDataEntry *GetFormatData() const;
    bool small() const { return static_cast<unsigned char>(MemSize >> 31) & 1; }
    unsigned textPos() const {
      if (small()) {
        unsigned p = Data8.TextPosAndLength & 0xffffff;
        return p == 0xffffff ? ~0u : p;
      }
      return Data32.TextPos;
    }
    int offsetY() const { return small() ? Data8.OffsetY : Data32.OffsetY; }
  };
  class GlyphIterator {
  public:
    GlyphEntry *pGlyphs, *pEndGlyphs;
    FormatDataEntry *pNextFormatData;
    HighlighterPosIterator HighlighterIter;
    unsigned ColorV, OrigColor, UnderlineColor, SelectionColor;
    Ptr<RefCountVImpl> pFontHandle;
    Ptr<RefCountNTSImpl> pImage;
    unsigned UnderlineStyle, Delta;

  private:
    void UpdateDesc();

  public:
    void operator++();
    GlyphIterator()
        : ColorV(0), OrigColor(0), UnderlineColor(0), SelectionColor(0),
          UnderlineStyle(0), Delta(0) {}
    void init(GlyphEntry *glyphs, unsigned count, FormatDataEntry *data) {
      pGlyphs = glyphs;
      pEndGlyphs = glyphs + count;
      pNextFormatData = data;
      UpdateDesc();
    }
  };
  Line **lines;
  size_t size;
  class Iterator {
  public:
    LineBuffer *pLineBuffer;
    void *pHighlight;
    unsigned CurrentPos;
    float YOffset;
    bool StaticText;
  };
  Iterator FindLineByTextPos(size_t);
};
class DocView {
  char reference[16];
  StyledText *pDocument;
  char selection[56];
  LineBuffer mLineBuffer;
  char viewData[235];
  unsigned char RTFlags;

public:
  void Format();
  bool GetCharBoundaries(Rect<float> *, size_t);
};
// src: PC_PDB_2019 0x1422888d0
bool DocView::GetCharBoundaries(Rect<float> *pCharRect, size_t indexOfChar) {
  if (!pCharRect || indexOfChar >= pDocument->GetLength())
    return false;
  if (RTFlags & 3) {
    Format();
    RTFlags &= ~3;
  }
  LineBuffer::Iterator it = mLineBuffer.FindLineByTextPos(indexOfChar);
  bool found = false;
  if (it.pLineBuffer && it.CurrentPos < it.pLineBuffer->size &&
      int(it.CurrentPos) >= 0) {
    LineBuffer::Line *line = it.pLineBuffer->lines[it.CurrentPos];
    indexOfChar -= line->textPos();
    unsigned count =
        line->small() ? line->Data8.GlyphsCount : line->Data32.GlyphsCount;
    LineBuffer::GlyphEntry *glyphs = reinterpret_cast<LineBuffer::GlyphEntry *>(
        line->small() ? line->Data8.glyphs : line->Data32.glyphs);
    LineBuffer::FormatDataEntry *data = line->GetFormatData();
    LineBuffer::GlyphIterator git;
    git.init(glyphs, count, data);
    int x = 0;
    for (unsigned i = 0; git.pGlyphs ? git.pGlyphs < git.pEndGlyphs : false;
         ++git, ++i) {
      if (i == indexOfChar) {
        if (!(static_cast<unsigned char>(git.pGlyphs->Flags >> 8) & 1)) {
          found = true;
          pCharRect->SetRect(0, 0, 0, 0);
          pCharRect->x2 += float(git.pGlyphs->advance());
          pCharRect->y1 = 40.0f;
          pCharRect->y2 =
              float(line->small() ? line->Data8.Height : line->Data32.Height);
          pCharRect->Offset(float(x) + 40.0f, float(line->offsetY()));
        }
        break;
      }
      x += git.pGlyphs->advance();
    }
  }
  return found;
}
} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_DocView_GetCharBoundaries

// @f4 0x142288bb0  Scaleform/render/text/Text_DocView.cpp:2900
namespace ns_Scaleform_Render_Text_DocView_GetCharIndexAtPoint {
namespace Scaleform {
class RefCountNTSImpl {
public:
  void Release() const;
};
class RefCountVImpl {
public:
  void Release();
};
template <class T> struct Ptr {
  T *pObject;
  Ptr() : pObject(0) {}
  ~Ptr() {
    if (pObject)
      pObject->Release();
  }
};
namespace Render {
template <class T> class Rect {
public:
  T x1, y1, x2, y2;
  void SetRect(T x, T y, T w, T h) {
    x1 = x;
    y1 = y;
    x2 = x + w;
    y2 = y + h;
  }
  void Offset(T x, T y) {
    x1 += x;
    x2 += x;
    y1 += y;
    y2 += y;
  }
};
namespace Text {
class StyledText {
public:
  size_t GetLength() const;
};
struct HighlightDesc {
  size_t StartPos, Length;
  __int64 Offset;
  size_t AdjStartPos, GlyphNum;
  unsigned Id;
  struct Info {
    unsigned BackgroundColor, TextColor, UnderlineColor;
    unsigned char Flags;
  } info;
  HighlightDesc()
      : StartPos(-1), Length(0), Offset(-1), AdjStartPos(0), GlyphNum(0),
        Id(0) {
    info.BackgroundColor = info.TextColor = info.UnderlineColor = 0;
    info.Flags = 0;
  }
};
struct HighlighterPosIterator {
  void *pManager;
  size_t CurAdjStartPos, NumGlyphs;
  HighlightDesc CurDesc;
  HighlighterPosIterator() {
    NumGlyphs = 0;
    CurAdjStartPos = 0;
  }
};
class LineBuffer {
public:
  class GlyphEntry {
  public:
    unsigned short Index, Advance, LenAndFontSize, Flags;
    int advance() const {
      return (static_cast<unsigned char>(Flags >> 6) & 1) ? -int(Advance)
                                                          : int(Advance);
    }
  };
  union FormatDataEntry;
  struct LineData32 {
    unsigned GlyphsCount, TextPos;
    int OffsetX, OffsetY, Width, Height;
    char paragraph[14];
    unsigned char glyphs[1];
  };
  struct LineData8 {
    unsigned ParagraphId, TextPosAndLength;
    int OffsetX, OffsetY;
    unsigned short Width, Height, ParagraphModId, BaseLineOffset;
    unsigned char GlyphsCount, Leading, glyphs[1];
  };
  class Line {
  public:
    unsigned long MemSize;
    union {
      LineData32 Data32;
      LineData8 Data8;
    };
    FormatDataEntry *GetFormatData() const;
    bool small() const { return static_cast<unsigned char>(MemSize >> 31) & 1; }
    unsigned textPos() const {
      if (small()) {
        unsigned p = Data8.TextPosAndLength & 0xffffff;
        return p == 0xffffff ? ~0u : p;
      }
      return Data32.TextPos;
    }
    int offsetY() const { return small() ? Data8.OffsetY : Data32.OffsetY; }
  };
  class GlyphIterator {
  public:
    GlyphEntry *pGlyphs, *pEndGlyphs;
    FormatDataEntry *pNextFormatData;
    HighlighterPosIterator HighlighterIter;
    unsigned ColorV, OrigColor, UnderlineColor, SelectionColor;
    Ptr<RefCountVImpl> pFontHandle;
    Ptr<RefCountNTSImpl> pImage;
    unsigned UnderlineStyle, Delta;

  private:
    void UpdateDesc();

  public:
    void operator++();
    GlyphIterator()
        : ColorV(0), OrigColor(0), UnderlineColor(0), SelectionColor(0),
          UnderlineStyle(0), Delta(0) {}
    void init(GlyphEntry *glyphs, unsigned count, FormatDataEntry *data) {
      pGlyphs = glyphs;
      pEndGlyphs = glyphs + count;
      pNextFormatData = data;
      UpdateDesc();
    }
  };
  Line **lines;
  size_t size;
  class Iterator {
  public:
    LineBuffer *pLineBuffer;
    void *pHighlight;
    unsigned CurrentPos;
    float YOffset;
    bool StaticText;
  };
  Iterator FindLineAtYOffset(float);
  unsigned GetVScrollOffsetInFixp() const;
  char geometry[32];
  Rect<float> VisibleRect;
  char scrollState[32];
};
class DocView {
  char reference[16];
  StyledText *pDocument;
  char selection[56];
  LineBuffer mLineBuffer;
  Rect<float> ViewRect;
  char viewData[139];
  unsigned char RTFlags;

public:
  void Format();
  size_t GetCharIndexAtPoint(float x, float y);
};

// src: PC_PDB_2019 0x142288bb0
size_t DocView::GetCharIndexAtPoint(float x, float y) {
  if (RTFlags & 3) {
    Format();
    RTFlags &= ~3;
  }
  x -= mLineBuffer.VisibleRect.x1 - ViewRect.x1;
  y -= mLineBuffer.VisibleRect.y1 - ViewRect.y1;
  LineBuffer::Iterator it =
      mLineBuffer.FindLineAtYOffset(y + mLineBuffer.GetVScrollOffsetInFixp());
  if (it.pLineBuffer && it.CurrentPos < it.pLineBuffer->size &&
      int(it.CurrentPos) >= 0) {
    LineBuffer::Line *line = it.pLineBuffer->lines[it.CurrentPos];
    float left =
        float(line->small() ? line->Data8.OffsetX : line->Data32.OffsetX);
    if (x >= left && x <= left + float(line->small() ? int(line->Data8.Width)
                                                     : line->Data32.Width)) {
      int advance = 0;
      x -= left;
      unsigned count =
          line->small() ? line->Data8.GlyphsCount : line->Data32.GlyphsCount;
      LineBuffer::GlyphEntry *glyphs =
          reinterpret_cast<LineBuffer::GlyphEntry *>(
              line->small() ? line->Data8.glyphs : line->Data32.glyphs);
      LineBuffer::FormatDataEntry *data = line->GetFormatData();
      LineBuffer::GlyphIterator git;
      git.init(glyphs, count, data);
      unsigned index = 0;
      while (git.pGlyphs ? git.pGlyphs < git.pEndGlyphs : false) {
        advance += git.pGlyphs->advance();
        if (float(advance) > x)
          break;
        index += git.pGlyphs->LenAndFontSize >> 12;
        ++git;
      }
      return index + line->textPos();
    }
  }
  return size_t(-1);
}
} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_DocView_GetCharIndexAtPoint
