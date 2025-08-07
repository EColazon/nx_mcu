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
#include "common.h"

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
void user_shell_debug_cmd (char argc, char *argv)
{
	if (argc > 1)
	{
        uint32_t auiPort[7]  = {GPIOA, GPIOB, GPIOC, GPIOD, GPIOE, GPIOF, GPIOG};
        uint32_t auiPin[16]  = {GPIO_PIN_0, GPIO_PIN_1, GPIO_PIN_2, GPIO_PIN_3, GPIO_PIN_4, GPIO_PIN_5, GPIO_PIN_6, GPIO_PIN_7,
                   GPIO_PIN_8, GPIO_PIN_9, GPIO_PIN_10, GPIO_PIN_11, GPIO_PIN_12, GPIO_PIN_13, GPIO_PIN_14, GPIO_PIN_15};

    
		if (!strcmp("write", &argv[argv[1]]))   /* debug write gpio [port] [pin] [status] */
		{
            if (!strcmp("gpio", &argv[argv[2]])){
                if (argc < 6){
                    shell_printf("Debug need more arguments!\r\n");
                    return;
                }
                
                UCHAR port = &argv[argv[3]] - "A";
                UCHAR pin = atoi(&argv[argv[4]]);
                FlagStatus status = (FlagStatus)atoi(&argv[argv[4]]);
                    
                if (port >= sizeof(auiPort)/sizeof(uint32_t)){
                    shell_printf("Invalid port!\r\n");
                    return;
                }
                if (pin >= sizeof(auiPin)/sizeof(uint32_t)){
                    shell_printf("Invalid pin!\r\n");
                    return;
                }
                gpio_bit_write(auiPort[port], auiPin[pin], status);
                shell_printf ("Write to gpio success, port%d, pin%d, status%d.\r\n", port, pin, status);
                return;
            }
            else
	        {
		        shell_printf("Invalid arguments!\r\n");
	        }
		}
		else if (!strcmp("read", &argv[argv[1]])) /* debug read gpio [port] [pin] */
		{
            if (!strcmp("gpio", &argv[argv[2]])){
                if (argc < 5){
                    shell_printf("Debug need more arguments!\r\n");
                    return;
                }
                
                UCHAR port = &argv[argv[3]] - "A";
                UCHAR pin = atoi(&argv[argv[4]]);
 
                if (port >= sizeof(auiPort)/sizeof(uint32_t)){
                    shell_printf("Invalid port!\r\n");
                    return;
                }
                if (pin >= sizeof(auiPin)/sizeof(uint32_t)){
                    shell_printf("Invalid pin!\r\n");
                    return;
                }
                FlagStatus status = gpio_input_bit_get(port, pin);
                shell_printf ("Read gpio success, port%d, pin%d, status%d.\r\n", port, pin, status);
                return;
            }
		}
		else
        {
            shell_printf ("Invalid arguments!\r\n");
        }
	}
	else
	{
		shell_printf("Debug need more arguments!\r\n");
	}
    return;
}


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
void user_shell_display_cmd (char argc, char *argv)
{
    switch ( argc )
    {
        case 1 :
        {
            shell_printf("debug need more arguments!\r\n");
            break;
        }
        case 2 :
        {
            if (!strcmp("version", &argv[argv[1]]))   /* display version */
            {
                //user_board_display_version ();
            }
            break;
        }
        default:
        {
            shell_printf("command error!\r\n");
            break;
        }
    }
    return;
}


