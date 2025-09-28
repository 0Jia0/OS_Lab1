/**
 * UART 驱动头文件
 * 串口通信功能声明
 */

#ifndef UART_H
#define UART_H

/**
 * 初始化 UART 硬件
 * 在使用其他 UART 功能前必须调用此函数
 */
void uart_init(void);

/**
 * 通过 UART 发送单个字符
 * @param c 要发送的字符
 */
void uart_putc(char c);

/**
 * 通过 UART 发送以空字符结尾的字符串
 * @param s 指向要发送字符串的指针
 */
void uart_puts(char *s);

#endif /* UART_H */
