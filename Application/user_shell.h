/******************************************************************************
        Copyright (C), 20240130, yunjian.
 ------------------------------------------------------------------------------
 File Name     : user_shell.c
 Author        : zhangxin
 Date Created  : 2024/2/27
 Description   : 处理命令行文件
   
 ------------------------------------------------------------------------------
 Modification History:
 DATE         NAME            DESCRIPTION
 2024/2/27     zhangxin       add new
 ------------------------------------------------------------------------------
******************************************************************************/
#ifndef __CMD_FUN_H
#define __CMD_FUN_H

#define DEAL_OK             1
#define DEAL_ERROR          4

#define DEVICENAME          0
#define BOARDCODE           1
#define MANUDATE            2

#define CMD_PARAM_NUM_ONE   (1)
#define CMD_PARAM_NUM_TWO   (2)
#define CMD_PARAM_LENGTH    (10)

#define CMD_PARAM_ONE       (0)
#define CMD_PARAM_TWO       (1)

/* 调试需求 */
/*****************************************************************************
  Func Name    : user_shell_debug_cmd
  Date Created : 2024/2/19
  Author       : zhangxin
  Description  : 调试命令行
  Input        : char argc   
                 char *argv  
  Return       : void
  Caution      : 
*****************************************************************************/
void user_shell_debug_cmd (char argc, char *argv);

/*****************************************************************************
  Func Name    : user_shell_display_cmd
  Date Created : 2024/2/19
  Author       : zhangxin
  Description  : 显示命令行
  Input        : char argc   
                 char *argv  
  Return       : void
  Caution      : 
*****************************************************************************/
void user_shell_display_cmd (char argc, char *argv);
#endif /* end __CMD_FUN_H */

/*****************************************************************************
***                            End Of File                                 ***
******************************************************************************/
