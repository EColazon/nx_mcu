/******************************************************************************

  Copyright (C), 2001-2011, DCN Co., Ltd.

 ******************************************************************************
  File Name     : basetype.h
  Version       : Initial Draft
  Author        : Hedongxiao
  Created       : 2018/8/6
  Last Modified :
  Description   : 基础定义
  1.Date        : 2018/8/6
    Author      : Hedongxiao
    Modification: Created file

******************************************************************************/

#ifndef __BASE_TYPE_H__
#define __BASE_TYPE_H__

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

typedef void          *HANDLE;
typedef const char    *PSCHAR;
typedef char           CHAR;          //aarch64默认为无符号CHAR类型
typedef int            INT;
typedef long           INT64;
typedef unsigned char  UCHAR;
typedef signed char    SCHAR;
typedef short          SHORT;
typedef unsigned short USHORT;
typedef unsigned int   UINT;
typedef unsigned long  UINT64;
typedef unsigned long  ULONG;
typedef long           LONG;
typedef unsigned long  tNODE;
typedef unsigned char  BOOL_T;
typedef unsigned char  uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int   uint32_t;

#define TRUE  1
#define FALSE 0
#define BOOL_TRUE  1
#define BOOL_FALSE 0
#define true  1
#define false 0

#define FLOAT  float
#define DOUBLE double

#define PUBLIC
#define PRIVATE

#define OUT
#define IN
#define INOUT
#define VOID void

#ifndef NULL
#ifdef __cplusplus
#define NULL (0)
#else
#define NULL ((void *)0)
#endif
#endif

#define INVALID_UCHAR       0xff
#define INVALID_USHORT      0xffff
#define INVAILD_ULONG       0xffffffff

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif

