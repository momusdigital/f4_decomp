#include "f4_common.h"

// src: PDB 1.10.155 - PCRE 8.21 is_startline

#define OP_CIRC        25
#define OP_CIRCM       26
#define OP_ANY         12
#define OP_CHAR        29
#define OP_TYPESTAR    85
#define OP_TYPEMINSTAR 86
#define OP_TYPEPOSSTAR 94
#define OP_CALLOUT    112
#define OP_ALT        113
#define OP_ASSERT     119
#define OP_ONCE       123
#define OP_ONCE_NC    124
#define OP_BRA        125
#define OP_BRAPOS     126
#define OP_CBRA       127
#define OP_CBRAPOS    128
#define OP_COND       129
#define OP_SBRA       130
#define OP_SBRAPOS    131
#define OP_SCBRA      132
#define OP_SCBRAPOS   133
#define OP_CREF       135
#define OP_NCREF      136
#define OP_RREF       137
#define OP_NRREF      138
#define OP_DEF        139

#define LINK_SIZE 2
#define GET(p,o)  (((p)[(o)] << 8) | (p)[(o)+1])
#define GET2(p,o) (((p)[(o)] << 8) | (p)[(o)+1])

typedef unsigned char uschar;
typedef int BOOL;

const uschar *first_significant_code(const uschar *code, BOOL skipassert);
extern const unsigned char pcre_OP_lengths[];   /* _pcre_OP_lengths */
extern const unsigned char pcre_OP_lengths_callout[];   /* _pcre_OP_lengths[OP_CALLOUT] */

BOOL is_startline(const uschar *code, unsigned int bracket_map,
  unsigned int backref_map)
{
do {
   const uschar *scode = first_significant_code(code + pcre_OP_lengths[*code], 0);
   register int op = *scode;

   if (op == OP_COND)
     {
     scode += 1 + LINK_SIZE;
     if (*scode == OP_CALLOUT) scode += pcre_OP_lengths_callout[0];
     switch (*scode)
       {
       case OP_CREF:
       case OP_NCREF:
       case OP_RREF:
       case OP_NRREF:
       case OP_DEF:
       return 0;

       default:
       if (!is_startline(scode, bracket_map, backref_map)) return 0;
       do scode += GET(scode, 1); while (*scode == OP_ALT);
       scode += 1 + LINK_SIZE;
       break;
       }
     scode = first_significant_code(scode, 0);
     op = *scode;
     }

   if (op == OP_BRA  || op == OP_BRAPOS ||
       op == OP_SBRA || op == OP_SBRAPOS)
     {
     if (!is_startline(scode, bracket_map, backref_map)) return 0;
     }

   else if (op == OP_CBRA  || op == OP_CBRAPOS ||
            op == OP_SCBRA || op == OP_SCBRAPOS)
     {
     int n = GET2(scode, 1+LINK_SIZE);
     int new_map = (int)(bracket_map | ((n < 32)? (1 << n) : 1));
     if (!is_startline(scode, (unsigned int)new_map, backref_map)) return 0;
     }

   else if (op == OP_ASSERT || op == OP_ONCE || op == OP_ONCE_NC)
     {
     if (!is_startline(scode, bracket_map, backref_map)) return 0;
     }

   else if (op == OP_TYPESTAR || op == OP_TYPEMINSTAR ||
            op == OP_TYPEPOSSTAR)
     {
     if (scode[1] != OP_ANY || (bracket_map & backref_map) != 0) return 0;
     }

   else if (op != OP_CIRC && op != OP_CIRCM) return 0;

   code += GET(code, 1);
   }
while (*code == OP_ALT);
return 1;
}
