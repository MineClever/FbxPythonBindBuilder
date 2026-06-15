/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_SIPGEN_PARSER_H_INCLUDED
# define YY_YY_SIPGEN_PARSER_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    TK_API = 258,                  /* TK_API  */
    TK_AUTOPYNAME = 259,           /* TK_AUTOPYNAME  */
    TK_DEFDOCSTRFMT = 260,         /* TK_DEFDOCSTRFMT  */
    TK_DEFDOCSTRSIG = 261,         /* TK_DEFDOCSTRSIG  */
    TK_DEFENCODING = 262,          /* TK_DEFENCODING  */
    TK_PLUGIN = 263,               /* TK_PLUGIN  */
    TK_VIRTERRORHANDLER = 264,     /* TK_VIRTERRORHANDLER  */
    TK_EXPTYPEHINTCODE = 265,      /* TK_EXPTYPEHINTCODE  */
    TK_TYPEHINTCODE = 266,         /* TK_TYPEHINTCODE  */
    TK_DOCSTRING = 267,            /* TK_DOCSTRING  */
    TK_DOC = 268,                  /* TK_DOC  */
    TK_EXPORTEDDOC = 269,          /* TK_EXPORTEDDOC  */
    TK_EXTRACT = 270,              /* TK_EXTRACT  */
    TK_MAKEFILE = 271,             /* TK_MAKEFILE  */
    TK_ACCESSCODE = 272,           /* TK_ACCESSCODE  */
    TK_GETCODE = 273,              /* TK_GETCODE  */
    TK_SETCODE = 274,              /* TK_SETCODE  */
    TK_PREINITCODE = 275,          /* TK_PREINITCODE  */
    TK_INITCODE = 276,             /* TK_INITCODE  */
    TK_POSTINITCODE = 277,         /* TK_POSTINITCODE  */
    TK_FINALCODE = 278,            /* TK_FINALCODE  */
    TK_UNITCODE = 279,             /* TK_UNITCODE  */
    TK_UNITPOSTINCLUDECODE = 280,  /* TK_UNITPOSTINCLUDECODE  */
    TK_MODCODE = 281,              /* TK_MODCODE  */
    TK_TYPECODE = 282,             /* TK_TYPECODE  */
    TK_PREPYCODE = 283,            /* TK_PREPYCODE  */
    TK_COPYING = 284,              /* TK_COPYING  */
    TK_MAPPEDTYPE = 285,           /* TK_MAPPEDTYPE  */
    TK_CODELINE = 286,             /* TK_CODELINE  */
    TK_IF = 287,                   /* TK_IF  */
    TK_END = 288,                  /* TK_END  */
    TK_NAME_VALUE = 289,           /* TK_NAME_VALUE  */
    TK_PATH_VALUE = 290,           /* TK_PATH_VALUE  */
    TK_STRING_VALUE = 291,         /* TK_STRING_VALUE  */
    TK_VIRTUALCATCHERCODE = 292,   /* TK_VIRTUALCATCHERCODE  */
    TK_TRAVERSECODE = 293,         /* TK_TRAVERSECODE  */
    TK_CLEARCODE = 294,            /* TK_CLEARCODE  */
    TK_GETBUFFERCODE = 295,        /* TK_GETBUFFERCODE  */
    TK_RELEASEBUFFERCODE = 296,    /* TK_RELEASEBUFFERCODE  */
    TK_READBUFFERCODE = 297,       /* TK_READBUFFERCODE  */
    TK_WRITEBUFFERCODE = 298,      /* TK_WRITEBUFFERCODE  */
    TK_SEGCOUNTCODE = 299,         /* TK_SEGCOUNTCODE  */
    TK_CHARBUFFERCODE = 300,       /* TK_CHARBUFFERCODE  */
    TK_PICKLECODE = 301,           /* TK_PICKLECODE  */
    TK_VIRTUALCALLCODE = 302,      /* TK_VIRTUALCALLCODE  */
    TK_METHODCODE = 303,           /* TK_METHODCODE  */
    TK_PREMETHODCODE = 304,        /* TK_PREMETHODCODE  */
    TK_INSTANCECODE = 305,         /* TK_INSTANCECODE  */
    TK_FROMTYPE = 306,             /* TK_FROMTYPE  */
    TK_TOTYPE = 307,               /* TK_TOTYPE  */
    TK_TOSUBCLASS = 308,           /* TK_TOSUBCLASS  */
    TK_INCLUDE = 309,              /* TK_INCLUDE  */
    TK_OPTINCLUDE = 310,           /* TK_OPTINCLUDE  */
    TK_IMPORT = 311,               /* TK_IMPORT  */
    TK_EXPHEADERCODE = 312,        /* TK_EXPHEADERCODE  */
    TK_MODHEADERCODE = 313,        /* TK_MODHEADERCODE  */
    TK_TYPEHEADERCODE = 314,       /* TK_TYPEHEADERCODE  */
    TK_MODULE = 315,               /* TK_MODULE  */
    TK_CMODULE = 316,              /* TK_CMODULE  */
    TK_CONSMODULE = 317,           /* TK_CONSMODULE  */
    TK_COMPOMODULE = 318,          /* TK_COMPOMODULE  */
    TK_CLASS = 319,                /* TK_CLASS  */
    TK_STRUCT = 320,               /* TK_STRUCT  */
    TK_PUBLIC = 321,               /* TK_PUBLIC  */
    TK_PROTECTED = 322,            /* TK_PROTECTED  */
    TK_PRIVATE = 323,              /* TK_PRIVATE  */
    TK_SIGNALS = 324,              /* TK_SIGNALS  */
    TK_SIGNAL_METHOD = 325,        /* TK_SIGNAL_METHOD  */
    TK_SLOTS = 326,                /* TK_SLOTS  */
    TK_SLOT_METHOD = 327,          /* TK_SLOT_METHOD  */
    TK_BOOL = 328,                 /* TK_BOOL  */
    TK_SHORT = 329,                /* TK_SHORT  */
    TK_INT = 330,                  /* TK_INT  */
    TK_LONG = 331,                 /* TK_LONG  */
    TK_FLOAT = 332,                /* TK_FLOAT  */
    TK_DOUBLE = 333,               /* TK_DOUBLE  */
    TK_CHAR = 334,                 /* TK_CHAR  */
    TK_WCHAR_T = 335,              /* TK_WCHAR_T  */
    TK_VOID = 336,                 /* TK_VOID  */
    TK_PYOBJECT = 337,             /* TK_PYOBJECT  */
    TK_PYTUPLE = 338,              /* TK_PYTUPLE  */
    TK_PYLIST = 339,               /* TK_PYLIST  */
    TK_PYDICT = 340,               /* TK_PYDICT  */
    TK_PYCALLABLE = 341,           /* TK_PYCALLABLE  */
    TK_PYSLICE = 342,              /* TK_PYSLICE  */
    TK_PYTYPE = 343,               /* TK_PYTYPE  */
    TK_PYBUFFER = 344,             /* TK_PYBUFFER  */
    TK_VIRTUAL = 345,              /* TK_VIRTUAL  */
    TK_ENUM = 346,                 /* TK_ENUM  */
    TK_SIGNED = 347,               /* TK_SIGNED  */
    TK_UNSIGNED = 348,             /* TK_UNSIGNED  */
    TK_SCOPE = 349,                /* TK_SCOPE  */
    TK_LOGICAL_OR = 350,           /* TK_LOGICAL_OR  */
    TK_CONST = 351,                /* TK_CONST  */
    TK_STATIC = 352,               /* TK_STATIC  */
    TK_SIPSIGNAL = 353,            /* TK_SIPSIGNAL  */
    TK_SIPSLOT = 354,              /* TK_SIPSLOT  */
    TK_SIPANYSLOT = 355,           /* TK_SIPANYSLOT  */
    TK_SIPRXCON = 356,             /* TK_SIPRXCON  */
    TK_SIPRXDIS = 357,             /* TK_SIPRXDIS  */
    TK_SIPSLOTCON = 358,           /* TK_SIPSLOTCON  */
    TK_SIPSLOTDIS = 359,           /* TK_SIPSLOTDIS  */
    TK_SIPSSIZET = 360,            /* TK_SIPSSIZET  */
    TK_NUMBER_VALUE = 361,         /* TK_NUMBER_VALUE  */
    TK_REAL_VALUE = 362,           /* TK_REAL_VALUE  */
    TK_TYPEDEF = 363,              /* TK_TYPEDEF  */
    TK_NAMESPACE = 364,            /* TK_NAMESPACE  */
    TK_TIMELINE = 365,             /* TK_TIMELINE  */
    TK_PLATFORMS = 366,            /* TK_PLATFORMS  */
    TK_FEATURE = 367,              /* TK_FEATURE  */
    TK_LICENSE = 368,              /* TK_LICENSE  */
    TK_QCHAR_VALUE = 369,          /* TK_QCHAR_VALUE  */
    TK_TRUE_VALUE = 370,           /* TK_TRUE_VALUE  */
    TK_FALSE_VALUE = 371,          /* TK_FALSE_VALUE  */
    TK_NULL_VALUE = 372,           /* TK_NULL_VALUE  */
    TK_OPERATOR = 373,             /* TK_OPERATOR  */
    TK_THROW = 374,                /* TK_THROW  */
    TK_QOBJECT = 375,              /* TK_QOBJECT  */
    TK_EXCEPTION = 376,            /* TK_EXCEPTION  */
    TK_RAISECODE = 377,            /* TK_RAISECODE  */
    TK_VIRTERRORCODE = 378,        /* TK_VIRTERRORCODE  */
    TK_EXPLICIT = 379,             /* TK_EXPLICIT  */
    TK_TEMPLATE = 380,             /* TK_TEMPLATE  */
    TK_FINAL = 381,                /* TK_FINAL  */
    TK_ELLIPSIS = 382,             /* TK_ELLIPSIS  */
    TK_DEFMETATYPE = 383,          /* TK_DEFMETATYPE  */
    TK_DEFSUPERTYPE = 384,         /* TK_DEFSUPERTYPE  */
    TK_PROPERTY = 385,             /* TK_PROPERTY  */
    TK_HIDE_NS = 386,              /* TK_HIDE_NS  */
    TK_FORMAT = 387,               /* TK_FORMAT  */
    TK_GET = 388,                  /* TK_GET  */
    TK_ID = 389,                   /* TK_ID  */
    TK_KWARGS = 390,               /* TK_KWARGS  */
    TK_LANGUAGE = 391,             /* TK_LANGUAGE  */
    TK_LICENSEE = 392,             /* TK_LICENSEE  */
    TK_NAME = 393,                 /* TK_NAME  */
    TK_OPTIONAL = 394,             /* TK_OPTIONAL  */
    TK_ORDER = 395,                /* TK_ORDER  */
    TK_REMOVELEADING = 396,        /* TK_REMOVELEADING  */
    TK_SET = 397,                  /* TK_SET  */
    TK_SIGNATURE = 398,            /* TK_SIGNATURE  */
    TK_TIMESTAMP = 399,            /* TK_TIMESTAMP  */
    TK_TYPE = 400,                 /* TK_TYPE  */
    TK_USEARGNAMES = 401,          /* TK_USEARGNAMES  */
    TK_USELIMITEDAPI = 402,        /* TK_USELIMITEDAPI  */
    TK_ALLRAISEPYEXC = 403,        /* TK_ALLRAISEPYEXC  */
    TK_CALLSUPERINIT = 404,        /* TK_CALLSUPERINIT  */
    TK_DEFERRORHANDLER = 405,      /* TK_DEFERRORHANDLER  */
    TK_VERSION = 406               /* TK_VERSION  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif
/* Token kinds.  */
#define YYEMPTY -2
#define YYEOF 0
#define YYerror 256
#define YYUNDEF 257
#define TK_API 258
#define TK_AUTOPYNAME 259
#define TK_DEFDOCSTRFMT 260
#define TK_DEFDOCSTRSIG 261
#define TK_DEFENCODING 262
#define TK_PLUGIN 263
#define TK_VIRTERRORHANDLER 264
#define TK_EXPTYPEHINTCODE 265
#define TK_TYPEHINTCODE 266
#define TK_DOCSTRING 267
#define TK_DOC 268
#define TK_EXPORTEDDOC 269
#define TK_EXTRACT 270
#define TK_MAKEFILE 271
#define TK_ACCESSCODE 272
#define TK_GETCODE 273
#define TK_SETCODE 274
#define TK_PREINITCODE 275
#define TK_INITCODE 276
#define TK_POSTINITCODE 277
#define TK_FINALCODE 278
#define TK_UNITCODE 279
#define TK_UNITPOSTINCLUDECODE 280
#define TK_MODCODE 281
#define TK_TYPECODE 282
#define TK_PREPYCODE 283
#define TK_COPYING 284
#define TK_MAPPEDTYPE 285
#define TK_CODELINE 286
#define TK_IF 287
#define TK_END 288
#define TK_NAME_VALUE 289
#define TK_PATH_VALUE 290
#define TK_STRING_VALUE 291
#define TK_VIRTUALCATCHERCODE 292
#define TK_TRAVERSECODE 293
#define TK_CLEARCODE 294
#define TK_GETBUFFERCODE 295
#define TK_RELEASEBUFFERCODE 296
#define TK_READBUFFERCODE 297
#define TK_WRITEBUFFERCODE 298
#define TK_SEGCOUNTCODE 299
#define TK_CHARBUFFERCODE 300
#define TK_PICKLECODE 301
#define TK_VIRTUALCALLCODE 302
#define TK_METHODCODE 303
#define TK_PREMETHODCODE 304
#define TK_INSTANCECODE 305
#define TK_FROMTYPE 306
#define TK_TOTYPE 307
#define TK_TOSUBCLASS 308
#define TK_INCLUDE 309
#define TK_OPTINCLUDE 310
#define TK_IMPORT 311
#define TK_EXPHEADERCODE 312
#define TK_MODHEADERCODE 313
#define TK_TYPEHEADERCODE 314
#define TK_MODULE 315
#define TK_CMODULE 316
#define TK_CONSMODULE 317
#define TK_COMPOMODULE 318
#define TK_CLASS 319
#define TK_STRUCT 320
#define TK_PUBLIC 321
#define TK_PROTECTED 322
#define TK_PRIVATE 323
#define TK_SIGNALS 324
#define TK_SIGNAL_METHOD 325
#define TK_SLOTS 326
#define TK_SLOT_METHOD 327
#define TK_BOOL 328
#define TK_SHORT 329
#define TK_INT 330
#define TK_LONG 331
#define TK_FLOAT 332
#define TK_DOUBLE 333
#define TK_CHAR 334
#define TK_WCHAR_T 335
#define TK_VOID 336
#define TK_PYOBJECT 337
#define TK_PYTUPLE 338
#define TK_PYLIST 339
#define TK_PYDICT 340
#define TK_PYCALLABLE 341
#define TK_PYSLICE 342
#define TK_PYTYPE 343
#define TK_PYBUFFER 344
#define TK_VIRTUAL 345
#define TK_ENUM 346
#define TK_SIGNED 347
#define TK_UNSIGNED 348
#define TK_SCOPE 349
#define TK_LOGICAL_OR 350
#define TK_CONST 351
#define TK_STATIC 352
#define TK_SIPSIGNAL 353
#define TK_SIPSLOT 354
#define TK_SIPANYSLOT 355
#define TK_SIPRXCON 356
#define TK_SIPRXDIS 357
#define TK_SIPSLOTCON 358
#define TK_SIPSLOTDIS 359
#define TK_SIPSSIZET 360
#define TK_NUMBER_VALUE 361
#define TK_REAL_VALUE 362
#define TK_TYPEDEF 363
#define TK_NAMESPACE 364
#define TK_TIMELINE 365
#define TK_PLATFORMS 366
#define TK_FEATURE 367
#define TK_LICENSE 368
#define TK_QCHAR_VALUE 369
#define TK_TRUE_VALUE 370
#define TK_FALSE_VALUE 371
#define TK_NULL_VALUE 372
#define TK_OPERATOR 373
#define TK_THROW 374
#define TK_QOBJECT 375
#define TK_EXCEPTION 376
#define TK_RAISECODE 377
#define TK_VIRTERRORCODE 378
#define TK_EXPLICIT 379
#define TK_TEMPLATE 380
#define TK_FINAL 381
#define TK_ELLIPSIS 382
#define TK_DEFMETATYPE 383
#define TK_DEFSUPERTYPE 384
#define TK_PROPERTY 385
#define TK_HIDE_NS 386
#define TK_FORMAT 387
#define TK_GET 388
#define TK_ID 389
#define TK_KWARGS 390
#define TK_LANGUAGE 391
#define TK_LICENSEE 392
#define TK_NAME 393
#define TK_OPTIONAL 394
#define TK_ORDER 395
#define TK_REMOVELEADING 396
#define TK_SET 397
#define TK_SIGNATURE 398
#define TK_TIMESTAMP 399
#define TK_TYPE 400
#define TK_USEARGNAMES 401
#define TK_USELIMITEDAPI 402
#define TK_ALLRAISEPYEXC 403
#define TK_CALLSUPERINIT 404
#define TK_DEFERRORHANDLER 405
#define TK_VERSION 406

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 203 "sipgen\\metasrc\\parser.y"

    char            qchar;
    char            *text;
    long            number;
    double          real;
    argDef          memArg;
    signatureDef    signature;
    signatureDef    *optsignature;
    throwArgs       *throwlist;
    codeBlock       *codeb;
    docstringDef    *docstr;
    valueDef        value;
    valueDef        *valp;
    optFlags        optflags;
    optFlag         flag;
    scopedNameDef   *scpvalp;
    fcallDef        fcall;
    int             boolean;
    exceptionDef    exceptionbase;
    classDef        *klass;
    apiCfg          api;
    autoPyNameCfg   autopyname;
    compModuleCfg   compmodule;
    consModuleCfg   consmodule;
    defDocstringFmtCfg  defdocstringfmt;
    defDocstringSigCfg  defdocstringsig;
    defEncodingCfg  defencoding;
    defMetatypeCfg  defmetatype;
    defSupertypeCfg defsupertype;
    hiddenNsCfg     hiddenns;
    exceptionCfg    exception;
    docstringCfg    docstring;
    extractCfg      extract;
    featureCfg      feature;
    licenseCfg      license;
    importCfg       import;
    includeCfg      include;
    moduleCfg       module;
    pluginCfg       plugin;
    propertyCfg     property;
    variableCfg     variable;
    vehCfg          veh;
    int             token;

#line 414 "sipgen\\parser.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_SIPGEN_PARSER_H_INCLUDED  */
