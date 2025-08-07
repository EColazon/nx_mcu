/*******************************************************************************
*                                                                              *
*                Copyright 2013, H3C Technologies Co. Ltd.                     *
*                           ALL RIGHTS RESERVED                                *
*                                                                              *
*------------------------------------------------------------------------------*
*                                                                              *
*                             strings.c                                        *
*                                                                              *
*  Project Code: TD90PFTM                                                      *
*   Module Name:                                                               *
*  Date Created: 2012-11-14                                                    *
*        Author: weishunfeng08547                                              *
*   Description: 主要字符串处理函数                                            *
*                                                                              *
*------------------------------------------------------------------------------*
*  Modification History                                                        *
*  DATE        NAME             DESCRIPTION                                    *
*  --------------------------------------------------------------------------  *
*  2012-11-14                                                                  *
*******************************************************************************/
#include "common.h"

/******************************************************************************
** 函数名称 ：STR_strlen
** 函数功能 ：获取字符串长度
** 入口参数 ：str: 字符串指针
** 出口参数 ：ucLen: 字符串长度
*******************************************************************************/
UCHAR STR_strlen (CHAR *str)
{
    USHORT ucLen = 0;

    while (* (str + ucLen) != '\0')
    {
        ucLen++;
    }
    return ucLen;
}

/******************************************************************************
** 函数名称 ：STR_strspn
** 函数功能 ：获取目的字符串中与源字符串不相同的第一个字符首地址
** 入口参数 ：pSrcStr: 源字符串; pDesStr: 目的字符串
** 出口参数 ：ptr: 指针
*******************************************************************************/
CHAR *STR_strspn (CHAR *pSrcStr, CHAR *pDesStr)
{
    CHAR *ptr = pDesStr;

    while (*pSrcStr++ == *pDesStr++)
    {
        ptr++;
    }
    return ptr;
}

/******************************************************************************
** 函数名称 ：STR_CheckIntData
** 函数功能 ：比对字符串，是否都是0~9之间
** 入口参数 ：str: 需要比对的字符指针
** 出口参数 ：成功返回1，失败返回0
*******************************************************************************/
UCHAR STR_CheckIntData (CHAR *str)
{
    UCHAR i, ucCheck = 0, ucLength;
    CHAR *ptr;

    ptr = str;
    ucLength = STR_strlen (ptr);

    for (i = 0; i < ucLength; i++)
    {
        if (ptr != 0)/*指针必须有值*/
        {
            if (*ptr >= '0' && *ptr <= '9')
            {
                ptr++;
            }
            else
            {
                break;
            }
        }
        else
        {
            break;
        }
    }

    if (ucLength == i) /*8个字符满足要求*/
    {
        ucCheck = 1;
    }

    return ucCheck;
}

/******************************************************************************
** 函数名称 ：LTrim
** 函数功能 ：去除字符串左边的空格
** 入口参数 ：str: 待处理的字符串指针
** 出口参数 ：ptr: 处理完毕的字符串指针
*******************************************************************************/
CHAR *LTrim (CHAR *str)
{
    USHORT i;
    USHORT usLen = 0;
    CHAR *ptr = str;

    usLen = STR_strlen (ptr);
    if (usLen > 0)
    {
        for (i = 0; i < usLen; i++)
        {
            if (*ptr != ' ')
            {
                return ptr;
            }
            ptr++;
        }
    }

    return ptr;
}

/******************************************************************************
** 函数名称 ：RTrim
** 函数功能 ：去除字符串右边的空格
** 入口参数 ：str: 待处理的字符串指针
** 出口参数 ：ptr: 处理完毕的字符串指针
*******************************************************************************/
CHAR *RTrim (CHAR *str)
{
    USHORT i;
    USHORT usLen = 0;
    CHAR *ptr = str;

    usLen = STR_strlen (ptr);
    if (usLen > 0)
    {
        for (i = 0; i < usLen; i++)
        {
            if (* (ptr + usLen - 1 - i) == ' ')
            {
                * (ptr + usLen - 1 - i) = 0;
            }
            else
            {
                return ptr;
            }
        }
    }

    return ptr;
}

/******************************************************************************
** 函数名称 ：STR_GetWord
** 函数功能 ：获得指定字符的开始处
** 入口参数 ：index: 词的序号; str: 字符串指针
** 出口参数 ：ptr:处理完毕的字符串指针
*******************************************************************************/
CHAR *STR_GetWord (CHAR *str, UCHAR index)
{
    USHORT i, in, space;
    USHORT usLen = 0;
    CHAR *ptr = str;

    space = 1;
    ptr = RTrim (ptr);
    ptr = LTrim (ptr);
    usLen = STR_strlen (ptr);
    if (usLen > 0)
    {
        in = 0;
        for (i = 0; i < usLen; i++)
        {
            if (*ptr != ' ')
            {
                if (space == 1)
                {
                    in++;
                    space = 0;
                    if (in == index)
                    {
                        break;
                    }
                }
            }
            else
            {
                space = 1;
            }
            ptr++;
        }
    }
    else
    {
        ptr = NULL;
    }

    return ptr;
}

/******************************************************************************
** 函数名称 ：STR_strcmp
** 函数功能 ：比较两个字符串
** 入口参数 ：pSrcStr: 源字符串; pDesStr: 目的字符串
** 出口参数 ：正确或失败标志
*******************************************************************************/
UCHAR STR_strcmp (CHAR *pSrcStr, CHAR *pDesStr)
{
    USHORT i;
    USHORT usSrcLen = 0;
    USHORT usDesLen = 0;

    usSrcLen = STR_strlen (pSrcStr);
    usDesLen = STR_strlen (pDesStr);

    if (usSrcLen > usDesLen)
    {
        return FALSE;
    }

    if (usSrcLen < usDesLen)
    {
        if ((* (pDesStr + usSrcLen) != 0) && (* (pDesStr + usSrcLen) != ' '))
        {
            return FALSE;
        }
    }

    for (i = 0; i < usSrcLen; i++)
    {
        if (* (pSrcStr + i) != * (pDesStr + i))
        {
            return FALSE;
        }
    }

    return TRUE;
}

/******************************************************************************
** 函数名称 ：GetHex
** 函数功能 ：将字符转换成16进制
** 入口参数 ：val: 要转换的字符
** 出口参数 ：处理好的字符
*******************************************************************************/
UCHAR GetHex (CHAR val)
{
    if ((val >= 0x30) && (val <= 0x39))
    {
        return (val - 0x30);
    }

    if ((val >= 0x41) && (val <= 0x46))
    {
        return (val - 0x37);
    }

    if ((val >= 0x61) && (val <= 0x66))
    {
        return (val - 0x57);
    }

    return 0xFF;
}

/******************************************************************************
** 函数名称 ：STR_StrToHex
** 函数功能 ：将字符转换成16进制数
** 入口参数 ：str: 待处理字符串
** 出口参数 ：处理好的16进制数
*******************************************************************************/
ULONG STR_StrToHex (CHAR *str)
{
    USHORT i;
    USHORT usLen, usTemp;
    ULONG ulVal = 0;

    usLen = STR_strlen (str);
    for (i = 0; i < usLen; i++)
    {
        usTemp = GetHex (* (str + i));
        if ((usTemp > 0xF0))
        {
            break;
        }
        if (usTemp < 0xF0)
        {
            ulVal = (ulVal << 4);
            ulVal = ulVal + usTemp;
        }
    }

    return ulVal;
}

/******************************************************************************
** 函数名称 ：STR_StrToInt
** 函数功能 ：将字符串转换成整型数
** 入口参数 ：str: 待处理字符串
** 出口参数 ：处理好的整型数
*******************************************************************************/
ULONG STR_StrToInt (CHAR *str)
{
    USHORT i;
    USHORT usLen, usTemp;
    __int64 value;

    str = LTrim (str);
    value = -1;
    usLen = STR_strlen (str);

    if (usLen > 0)
    {
        value = 0;
        for (i = 0; i < usLen; i++)
        {
            usTemp = GetHex (* (str + i));
            if ((usTemp > 0xF0))
            {
                value = 100;
                break;
            }
            if (usTemp < 0xF0)
            {
                value = value * 10;
                value = value + usTemp;
            }
        }
    }

    if ((value > 0x7fffffff) || (usLen > 10))
    {
        value = 0x7fffffff;
    }

    return value;
}

uint32_t string_getValueByKey (IN PSCHAR szBuf, IN PSCHAR szKey, OUT CHAR szValue[32])
{
#define FLEX_IS_SPCAE(c)    (((c) == ' ') || ((c) == '\t'))
    CHAR szValueTmp[32] = {0};
    INT i = 0;
    CHAR *pcTmp;

    if ((NULL == szBuf) || (NULL == szKey))
    {
        return 1;
    }

    CHAR *pcEnd = (CHAR *)szBuf + strlen (szBuf);
    pcTmp = strstr (szBuf, szKey);
    if (!pcTmp)
    {
        /* 没有KEY错误信息不打印 */
        return 1;
    }
    pcTmp += strlen (szKey);
    pcTmp  = strstr (pcTmp, "=");
    if (!pcTmp)
    {
        return 1;
    }
    pcTmp++;
    while ((pcTmp != pcEnd) && FLEX_IS_SPCAE (*pcTmp))
        pcTmp++;

    while (pcTmp != pcEnd)
    {
        if (FLEX_IS_SPCAE (*pcTmp))
            break;
        szValueTmp[i++] = *pcTmp++;
        if (i >= (32 - 1)) break;
    }
    szValueTmp[i++] = 0;
    strlcpy (szValue, szValueTmp, 32);
    return 0;
}

/******************************************************************************
**                            End Of File
******************************************************************************/

