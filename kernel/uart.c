/**
 * UART（通用异步收发器）驱动
 * 此驱动为操作系统提供串口通信能力
 * 它与 QEMU 中的 16550 兼容 UART 硬件接口
 */

#include "types.h"
#include "uart.h"

// UART 硬件配置
#define UART0 0x10000000        // QEMU virt 机器中 UART0 的基地址

// 访问 UART 寄存器的宏
// 创建易变指针以防止编译器优化
#define Reg(reg) ((volatile uint8 *)(UART0 + (reg)))

// UART 寄存器偏移量（16550 兼容）
#define RHR 0    // 接收保持寄存器（读）
#define THR 0    // 发送保持寄存器（写）- 与 RHR 相同偏移量
#define IER 1    // 中断使能寄存器
#define FCR 2    // FIFO 控制寄存器
#define LCR 3    // 线路控制寄存器
#define LSR 5    // 线路状态寄存器

// 线路控制寄存器位定义
#define LCR_EIGHT_BITS (3 << 0)  // 每字符 8 个数据位
#define LCR_BAUD_LATCH (1 << 7)  // 启用波特率分频器访问

// 线路状态寄存器位定义
#define LSR_TX_IDLE (1 << 5)     // 发送器空闲（准备好发送下一个字符）

/**
 * 初始化 UART 硬件以进行基本通信
 * 设置波特率、数据格式并使能 FIFO
 */
void uart_init() {
    // 步骤 1: 禁用所有 UART 中断
    // 为简单起见，我们使用轮询模式
    *Reg(IER) = 0x00;

    // 步骤 2: 配置波特率为 38400
    // 首先启用波特率分频器锁存器访问
    *Reg(LCR) = LCR_BAUD_LATCH;
    
    // 设置 38400 波特的分频器（假设时钟频率为 1.8432 MHz）
    // 分频器 = 时钟频率 / (16 * 波特率) = 1843200 / (16 * 38400) = 3
    *Reg(0) = 0x03;  // 分频器低字节
    *Reg(1) = 0x00;  // 分频器高字节

    // 步骤 3: 设置数据格式
    // 配置为 8 个数据位，1 个停止位，无奇偶校验
    *Reg(LCR) = LCR_EIGHT_BITS;

    // 步骤 4: 使能 FIFO 以获得更好性能
    // 这启用发送/接收数据的硬件缓冲
    *Reg(FCR) = 0x01;
}

/**
 * 通过 UART 发送单个字符
 * 在发送前等待发送器准备就绪
 * @param c 要发送的字符
 */
void uart_putc(char c) {
    // 等待直到发送器空闲（上一个字符已发送）
    // 这防止覆盖仍在传输的数据
    while ((*Reg(LSR) & LSR_TX_IDLE) == 0) {
        // 忙等待 - 在真实操作系统中，我们可能在此处让出给其他任务
    }
    
    // 发送字符到发送保持寄存器
    *Reg(THR) = c;
}

/**
 * 通过 UART 发送以空字符结尾的字符串
 * 依次发送每个字符直到遇到空终止符
 * @param s 指向以空字符结尾字符串的指针
 */
void uart_puts(char *s) {
    // 遍历字符串直到空终止符
    while (*s) {
        uart_putc(*s++);  // 发送当前字符并前进指针
    }
}
