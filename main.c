/**
 * @file      main.c
 * @brief     程序入口文件
 * @author    huenrong (sgyhy1028@outlook.com)
 * @date      2026-02-01 15:52:52
 *
 * @copyright Copyright (c) 2026 huenrong
 *
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "hs_convert.h"

/**
 * @brief 程序入口
 *
 * @param[in] argc: 参数个数
 * @param[in] argv: 参数列表
 *
 * @return 成功: 0
 * @return 失败: 其它
 */
int main(int argc, char *argv[])
{
    const char ch_base[] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A',
                            'B', 'C', 'D', 'E', 'F', 'a', 'b', 'c', 'd', 'e', 'f'};

    const uint8_t u8_base[] = {0,  1,  2,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13,
                               14, 15, 10, 11, 12, 13, 14, 15, 10, 11, 12, 13, 14, 15};

    printf("convert hex char to u8\n");
    for (int i = 0; i < sizeof(ch_base); i++)
    {
        uint8_t u8 = hs_convert_hex_char_to_u8(ch_base[i]);
        printf("convert hex char %c to u8 %d\n", ch_base[i], u8);
    }

    printf("\nconvert u8 to hex char\n");
    for (int i = 0; i < sizeof(u8_base); i++)
    {
        char ch = hs_convert_u8_to_hex_char(u8_base[i]);
        printf("convert u8 %d to hex char %c\n", u8_base[i], ch);
    }

    uint16_t u16_base = 0x1234;
    uint16_t u16 = hs_convert_byte_swap_16(u16_base);
    printf("\nswap 0x%04X to 0x%04X\n", u16_base, u16);

    uint32_t u32_base = 0x12345678;
    uint32_t u32 = hs_convert_byte_swap_32(u32_base);
    printf("\nswap 0x%08X to 0x%08X\n", u32_base, u32);

    uint8_t bcd_base[] = {0x00, 0x01, 0x09, 0x10, 0x12, 0x25, 0x59, 0x99};
    uint8_t dec_base[] = {0, 1, 9, 10, 12, 25, 59, 99};

    printf("\n");
    for (int i = 0; i < sizeof(bcd_base); i++)
    {
        printf("convert bcd 0x%02X to dec %2d\n", bcd_base[i], hs_convert_bcd_to_dec(bcd_base[i]));
    }

    printf("\n");
    for (int i = 0; i < sizeof(dec_base); i++)
    {
        printf("convert dec %2d to bcd 0x%02X\n", dec_base[i], hs_convert_dec_to_bcd(dec_base[i]));
    }

    const char *hex_str1 = "12345678";
    uint32_t u32_data = 0;
    int ret = hs_convert_hex_str_to_u32(hex_str1, sizeof(hex_str1), &u32_data);
    if (ret != 0)
    {
        printf("\nconvert hex str %s to u32 failed. ret: %d\n", hex_str1, ret);
    }
    else
    {
        printf("\nconvert hex str %s to u32 0x%08X\n", hex_str1, u32_data);
    }

    const char *hex_str2 = "1234567890ABCDEF";
    u32_data = 0;
    ret = hs_convert_hex_str_to_u32(hex_str2, sizeof(hex_str2), &u32_data);
    if (ret != 0)
    {
        printf("convert hex str %s to u32 failed. ret: %d\n", hex_str2, ret);
    }
    else
    {
        printf("convert hex str %s to u32 0x%08X\n", hex_str2, u32_data);
    }

    const uint8_t byte_array[] = {0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
                                  0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
    char *str = hs_convert_byte_array_to_str(byte_array, sizeof(byte_array));
    if (str == NULL)
    {
        printf("\nconvert byte array to str failed\n");
    }
    else
    {
        printf("\nconvert byte array ");
        for (int i = 0; i < sizeof(byte_array); i++)
        {
            printf("0x%02X ", byte_array[i]);
        }
        printf("\nto str %s\n", str);

        free(str);
    }

    return 0;
}
