typedef unsigned char uschar;
typedef int BOOL;
#define FALSE 0
#define TRUE 1
enum { ESC_A = 1, ESC_G, ESC_K, ESC_B, ESC_b, ESC_D, ESC_d, ESC_S, ESC_s,
       ESC_W, ESC_w, ESC_N, ESC_dum, ESC_C, ESC_P, ESC_p, ESC_R, ESC_H,
       ESC_h, ESC_V, ESC_v, ESC_X, ESC_Z, ESC_z,
       ESC_E, ESC_Q, ESC_g, ESC_k,
       ESC_DU, ESC_du, ESC_SU, ESC_su, ESC_WU, ESC_wu,
       ESC_REF };
enum { ERR0, ERR1, ERR2, ERR3, ERR4, ERR5, ERR6, ERR7, ERR8, ERR9,
       ERR10, ERR11, ERR12, ERR13, ERR14, ERR15, ERR16, ERR17, ERR18, ERR19,
       ERR20, ERR21, ERR22, ERR23, ERR24, ERR25, ERR26, ERR27, ERR28, ERR29,
       ERR30, ERR31, ERR32, ERR33, ERR34, ERR35, ERR36, ERR37, ERR38, ERR39,
       ERR40, ERR41, ERR42, ERR43, ERR44, ERR45, ERR46, ERR47, ERR48, ERR49,
       ERR50, ERR51, ERR52, ERR53, ERR54, ERR55, ERR56, ERR57, ERR58, ERR59,
       ERR60, ERR61, ERR62, ERR63, ERR64, ERR65, ERR66, ERR67, ERR68, ERR69,
       ERR70, ERR71, ERR72, ERRCOUNT };
extern const short pcre_escapes[];
extern const unsigned char pcre_digitab[];
static BOOL
is_counted_repeat(const uschar *p)
{
if ((pcre_digitab[*p++] & 0x04) == 0) return 0;
while ((pcre_digitab[*p] & 0x04) != 0) p++;
if (*p == '\175') return 1;

if (*p++ != '\054') return 0;
if (*p == '\175') return 1;

if ((pcre_digitab[*p++] & 0x04) == 0) return 0;
while ((pcre_digitab[*p] & 0x04) != 0) p++;

return (*p == '\175');
}


int
check_escape(const uschar **ptrptr, int *errorcodeptr, int bracount,
  int options, BOOL isclass)
{
BOOL utf8 = (options & 0x00000800) != 0;
const uschar *ptr = *ptrptr + 1;
int c, i;

c = *ptr++; if (utf8 && c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (*ptr++ & 0x3f); else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((*ptr & 0x3f) << 6) | (ptr[1] & 0x3f); ptr += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((*ptr & 0x3f) << 12) | ((ptr[1] & 0x3f) << 6) | (ptr[2] & 0x3f); ptr += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((*ptr & 0x3f) << 18) | ((ptr[1] & 0x3f) << 12) | ((ptr[2] & 0x3f) << 6) | (ptr[3] & 0x3f); ptr += 4; } else { c = ((c & 0x01) << 30) | ((*ptr & 0x3f) << 24) | ((ptr[1] & 0x3f) << 18) | ((ptr[2] & 0x3f) << 12) | ((ptr[3] & 0x3f) << 6) | (ptr[4] & 0x3f); ptr += 5; } };;           
ptr--;                            



if (c == 0) *errorcodeptr = ERR1;






else if (c < '\060' || c > '\172') {}                     
else if ((i = pcre_escapes[c - '\060']) != 0) c = i;







else
  {
  const uschar *oldptr;
  BOOL braced, negated;

  switch (c)
    {
    


    case '\154':
    case '\114':
    *errorcodeptr = ERR37;
    break;

    case '\165':
    if ((options & 0x02000000) != 0)
      {
      

      if ((pcre_digitab[ptr[1]] & 0x08) != 0 && (pcre_digitab[ptr[2]] & 0x08) != 0
           && (pcre_digitab[ptr[3]] & 0x08) != 0 && (pcre_digitab[ptr[4]] & 0x08) != 0)
        {
        c = 0;
        for (i = 0; i < 4; ++i)
          {
          register int cc = *(++ptr);

          if (cc >= '\141') cc -= 32;               
          c = (c << 4) + cc - ((cc < '\101')? '\060' : ('\101' - 10));



          }
        }
      }
    else
      *errorcodeptr = ERR37;
    break;

    case '\125':
    
    if ((options & 0x02000000) == 0) *errorcodeptr = ERR37;
    break;

    
















    case '\147':
    if (isclass) break;
    if (ptr[1] == '\074' || ptr[1] == '\047')
      {
      c = -ESC_g;
      break;
      }

    

    if (ptr[1] == '\173')
      {
      const uschar *p;
      for (p = ptr+2; *p != 0 && *p != '\175'; p++)
        if (*p != '\055' && (pcre_digitab[*p] & 0x04) == 0) break;
      if (*p != 0 && *p != '\175')
        {
        c = -ESC_k;
        break;
        }
      braced = 1;
      ptr++;
      }
    else braced = 0;

    if (ptr[1] == '\055')
      {
      negated = 1;
      ptr++;
      }
    else negated = 0;

    c = 0;
    while ((pcre_digitab[ptr[1]] & 0x04) != 0)
      c = c * 10 + *(++ptr) - '\060';

    if (c < 0)   
      {
      *errorcodeptr = ERR61;
      break;
      }

    if (braced && *(++ptr) != '\175')
      {
      *errorcodeptr = ERR57;
      break;
      }

    if (c == 0)
      {
      *errorcodeptr = ERR58;
      break;
      }

    if (negated)
      {
      if (c > bracount)
        {
        *errorcodeptr = ERR15;
        break;
        }
      c = bracount - (c - 1);
      }

    c = -(ESC_REF + c);
    break;

    











    case '\061': case '\062': case '\063': case '\064': case '\065':
    case '\066': case '\067': case '\070': case '\071':

    if (!isclass)
      {
      oldptr = ptr;
      c -= '\060';
      while ((pcre_digitab[ptr[1]] & 0x04) != 0)
        c = c * 10 + *(++ptr) - '\060';
      if (c < 0)    
        {
        *errorcodeptr = ERR61;
        break;
        }
      if (c < 10 || c <= bracount)
        {
        c = -(ESC_REF + c);
        break;
        }
      ptr = oldptr;      
      }

    



    if ((c = *ptr) >= '\070')
      {
      ptr--;
      c = 0;
      break;
      }

    





    case '\060':
    c -= '\060';
    while(i++ < 2 && ptr[1] >= '\060' && ptr[1] <= '\067')
        c = c * 8 + *(++ptr) - '\060';
    if (!utf8 && c > 255) *errorcodeptr = ERR51;
    break;

    



    case '\170':
    if ((options & 0x02000000) != 0)
      {
      

      if ((pcre_digitab[ptr[1]] & 0x08) != 0 && (pcre_digitab[ptr[2]] & 0x08) != 0)
        {
        c = 0;
        for (i = 0; i < 2; ++i)
          {
          register int cc = *(++ptr);

          if (cc >= '\141') cc -= 32;               
          c = (c << 4) + cc - ((cc < '\101')? '\060' : ('\101' - 10));



          }
        }
      break;
      }

    if (ptr[1] == '\173')
      {
      const uschar *pt = ptr + 2;
      int count = 0;

      c = 0;
      while ((pcre_digitab[*pt] & 0x08) != 0)
        {
        register int cc = *pt++;
        if (c == 0 && cc == '\060') continue;     
        count++;


        if (cc >= '\141') cc -= 32;               
        c = (c << 4) + cc - ((cc < '\101')? '\060' : ('\101' - 10));



        }

      if (*pt == '\175')
        {
        if (c < 0 || count > (utf8? 8 : 2)) *errorcodeptr = ERR34;
        ptr = pt;
        break;
        }

      

      }

    

    c = 0;
    while (i++ < 2 && (pcre_digitab[ptr[1]] & 0x08) != 0)
      {
      int cc;                                  
      cc = *(++ptr);                           

      if (cc >= '\141') cc -= 32;              
      c = c * 16 + cc - ((cc < '\101')? '\060' : ('\101' - 10));



      }
    break;

    




    case '\143':
    c = *(++ptr);
    if (c == 0)
      {
      *errorcodeptr = ERR2;
      break;
      }

    if (c > 127)  
      {
      *errorcodeptr = ERR68;
      break;
      }
    if (c >= '\141' && c <= '\172') c -= 32;
    c ^= 0x40;



    break;

    





    default:
    if ((options & 0x00000040) != 0) switch(c)
      {
      default:
      *errorcodeptr = ERR3;
      break;
      }
    break;
    }
  }





if (c == -ESC_N && ptr[1] == '\173' &&
     !is_counted_repeat(ptr+2))
  *errorcodeptr = ERR37;



if ((options & 0x20000000) != 0 && c <= -ESC_D && c >= -ESC_w)
  c -= (ESC_DU - ESC_D);



*ptrptr = ptr;
return c;
}
