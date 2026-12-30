#include "f4_common.h"

// src: PDB 1.10.155 - PCRE 8.21 find_firstassertedchar

#define OP_CHAR        29
#define OP_CHARI       30
#define OP_PLUS        35
#define OP_MINPLUS     36
#define OP_EXACT       41
#define OP_POSPLUS     43
#define OP_PLUSI       48
#define OP_MINPLUSI    49
#define OP_EXACTI      54
#define OP_POSPLUSI    56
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
#define OP_ALT        113
#define REQ_CASELESS  0x0100

#define LINK_SIZE 2
#define GET(p,o) (((p)[(o)] << 8) | (p)[(o)+1])

typedef unsigned char uschar;
typedef int BOOL;

const uschar *first_significant_code(const uschar *code, BOOL skipassert);

int find_firstassertedchar(const uschar *code, BOOL inassert)
{
register int c = -1;
do {
   int d;
   int xl = (*code == OP_CBRA || *code == OP_SCBRA ||
             *code == OP_CBRAPOS || *code == OP_SCBRAPOS)? 2:0;
   const uschar *scode = first_significant_code(code + 1+LINK_SIZE + xl, 1);
   register int op = *scode;

   switch(op)
     {
     default:
     return -1;

     case OP_BRA:
     case OP_BRAPOS:
     case OP_CBRA:
     case OP_SCBRA:
     case OP_CBRAPOS:
     case OP_SCBRAPOS:
     case OP_ASSERT:
     case OP_ONCE:
     case OP_ONCE_NC:
     case OP_COND:
     if ((d = find_firstassertedchar(scode, op == OP_ASSERT)) < 0)
       return -1;
     if (c < 0) c = d; else if (c != d) return -1;
     break;

     case OP_EXACT:
     scode += 2;
     /* Fall through */

     case OP_CHAR:
     case OP_PLUS:
     case OP_MINPLUS:
     case OP_POSPLUS:
     if (!inassert) return -1;
     if (c < 0) c = scode[1];
       else if (c != scode[1]) return -1;
     break;

     case OP_EXACTI:
     scode += 2;
     /* Fall through */

     case OP_CHARI:
     case OP_PLUSI:
     case OP_MINPLUSI:
     case OP_POSPLUSI:
     if (!inassert) return -1;
     if (c < 0) c = scode[1] | REQ_CASELESS;
       else if (c != scode[1]) return -1;
     break;
     }

   code += GET(code, 1);
   }
while (*code == OP_ALT);
return c;
}
