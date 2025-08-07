/*******************************************************************************
*                                                                              *
*                Copyright 2013, H3C Technologies Co. Ltd.                     *
*                           ALL RIGHTS RESERVED                                *
*                                                                              *
*------------------------------------------------------------------------------*
*                                                                              *
*                             strings.h                                        *
*                                                                              *
*  Project Code: TD90PFTM                                                      *
*   Module Name:                                                               *
*  Date Created: 2012-11-14                                                    *
*        Author: weishunfeng08547                                              *
*   Description: 关于字符串中的定义和函数声明                                  *
*                                                                              *
*------------------------------------------------------------------------------*
*  Modification History                                                        *
*  DATE        NAME             DESCRIPTION                                    *
*  --------------------------------------------------------------------------  *
*  2012-11-14                                                                  *                                                                          *
*******************************************************************************/
#ifndef _STRINGS_H
#define _STRINGS_H

#include "common.h"

#define RET "\r\n"  /*回车字符*/

UCHAR STR_strlen (CHAR *str);
CHAR *STR_strspn (CHAR *pSrcStr, CHAR *pDesStr);
UCHAR STR_CheckIntData (CHAR *str);
CHAR *LTrim (CHAR *str);
CHAR *RTrim (CHAR *str);
CHAR *STR_GetWord (CHAR *str, UCHAR index);
UCHAR STR_strcmp (CHAR *str, CHAR *word);
ULONG STR_StrToHex (CHAR *str);
ULONG STR_StrToInt (CHAR *str);
uint32_t string_getValueByKey (IN PSCHAR szBuf, IN PSCHAR szKey, OUT CHAR szValue[32]);

#endif
/*****************************************************************************
***                            End Of File                                 ***
******************************************************************************/
