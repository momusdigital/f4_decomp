#include "f4_common.h"
#include <string.h>
#include <math.h>
extern const char *Scaleform_GFx_AS3_Instances_fl_Date_DayNames[];
extern const char *Scaleform_GFx_AS3_Instances_fl_Date_MonthNames[];
namespace Scaleform {
class MsgFormat {
public:
  class Sink {
  public:
    int Type;
    char *Buf;
    size_t Size;
    Sink(char *b, size_t n) {
      Type = 2;
      Buf = b;
      Size = n;
    }
    struct Buffer {
      char *ptr;
      size_t len;
      Buffer(char *p, size_t l) : ptr(p), len(l) {}
    };
    Sink(const Buffer &str) {
      Type = 2;
      Buf = str.ptr;
      Size = str.len;
    }
  };
  virtual ~MsgFormat();
  unsigned char EscapeChar, FirstArgNum;
  unsigned short NonPosParamNum, UnboundFmtrInd;
  size_t StrSize;
  __int64 DataInd;
  void *pLocaleProvider;
  Sink Result;
  char Data[416];
  char MemPool[536];
  MsgFormat(const Sink &);
  void Parse(const char *);
  template <class T> void FormatD1(const T &);
  void FinishFormatD();
};
template <class A0>
inline size_t Format(const MsgFormat::Sink &sink, const char *fmt,
                     const A0 &a0) {
  MsgFormat msg(sink);
  msg.Parse(fmt);
  msg.FormatD1(a0);
  msg.FinishFormatD();
  return msg.StrSize;
}
template <class A0, class A1, class A2, class A3, class A4>
inline size_t Format(const MsgFormat::Sink &sink, const char *fmt, const A0 &a0,
                     const A1 &a1, const A2 &a2, const A3 &a3, const A4 &a4) {
  MsgFormat msg(sink);
  msg.Parse(fmt);
  msg.FormatD1(a0);
  msg.FormatD1(a1);
  msg.FormatD1(a2);
  msg.FormatD1(a3);
  msg.FormatD1(a4);
  msg.FinishFormatD();
  return msg.StrSize;
}
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Date {
public:
  struct DateHolder {
    double Entries[3], TimeInDay, Day;
    DateHolder(double, double);
  };
  struct TimeHolder {
    double Entries[4], Day, TimeInDay;
    TimeHolder(double, double);
  };
  static size_t formatDateTimeString(char *, size_t, double, int, bool, bool,
                                     bool);
};
// src: PC_PDB_2019 0x1421a4ea0
size_t Date::formatDateTimeString(char *buffer, size_t bufferSize, double t,
                                  int tza, bool needDate, bool needTime,
                                  bool utc) {
  union {
    double Number;
    unsigned __int64 Bits;
  } n;
  n.Number = t;
  if ((n.Bits & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL &&
      (n.Bits & 0xfffffffffffffULL)) {
    strcpy(buffer, "Invalid Date");
    return 12;
  }
  if (!utc)
    t += tza;
  size_t length = 0;
  DateHolder dh(t, 0);
  if (needDate) {
    int day = int(fmod(floor(t / 86400000.) + 4., 7.));
    if (day < 0)
      day += 7;
    int date = int(dh.Entries[2]);
    MsgFormat fmt(MsgFormat::Sink(buffer, bufferSize));
    fmt.Parse("{0} {1} {2} ");
    fmt.FormatD1(Scaleform_GFx_AS3_Instances_fl_Date_DayNames[day]);
    fmt.FormatD1(Scaleform_GFx_AS3_Instances_fl_Date_MonthNames[int(dh.Entries[1])]);
    fmt.FormatD1(date);
    fmt.FinishFormatD();
    length = fmt.StrSize;
  }
  if (needTime) {
    int hour, min, sec, tzaDelta;
    const char *gmtString;
    const char *format;
    {
      TimeHolder th(t, 0);
      int mins = tza / 60000;
      tzaDelta = mins + 40 * (mins / 60);
      gmtString = "GMT+";
      format = "{0:02}:{1:02}:{2:02}";
      if (!utc) {
        format = "{0:02}:{1:02}:{2:02} {3}{4:04}";
        if (tzaDelta < 0) {
          gmtString = "GMT-";
          tzaDelta = -tzaDelta;
        }
      }
      sec = int(th.Entries[2]);
      min = int(th.Entries[1]);
      hour = int(th.Entries[0]);
    }
    length +=
        Format(MsgFormat::Sink::Buffer(buffer + length, bufferSize - length),
               format, hour, min, sec, gmtString, tzaDelta);
  }
  if (needDate) {
    length += Format(MsgFormat::Sink(buffer + length, bufferSize - length),
                     needTime ? " {0}" : "{0}", int(dh.Entries[0]));
  }
  if (needTime && utc) {
    strcpy(buffer + length, " UTC");
    length += 4;
  }
  return length;
}
} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
