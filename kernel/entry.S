# RISC-V OS 引导入口点
# 此文件包含系统启动时运行的初始汇编代码
# 在跳转到 C 代码前设置基本运行时环境

.section .text           # 将代码放置在文本段
.global _entry          # 使 _entry 符号对链接器全局可见
_entry:                 # 引导入口点 - CPU 执行的第一段代码
    
    # 步骤 1: 初始化栈指针
    # 栈指针 (sp) 必须在任何函数调用前设置
    # _stack_top 在 kernel.ld 链接脚本中定义
    la sp, _stack_top   # 将栈顶地址加载到栈指针中

    # 步骤 2: 清零 BSS（由符号开始的块）段
    # BSS 段包含应初始化为零的未初始化全局变量
    # 这确保所有全局变量以可预测的值开始
    la a0, _sbss        # 将 BSS 段的起始地址加载到 a0
    la a1, _ebss        # 将 BSS 段的结束地址加载到 a1
    bgeu a0, a1, zero_bss_done  # 如果 BSS 为空（起始地址 >= 结束地址）则跳过

zero_bss_loop:
    sw zero, (a0)       # 在 a0 中的地址处存储零字
    addi a0, a0, 4      # 移动到下一个字（4 字节）
    bltu a0, a1, zero_bss_loop  # 如果 a0 < a1 则继续循环
zero_bss_done:

    # 步骤 3: 跳转到 C 主函数
    # 所有汇编初始化完成，将控制权转移到 C 代码
    call start          # 调用 start.c 中的 start() 函数

    # 步骤 4: 无限循环（永远不应到达此处）
    # 如果 start() 函数返回，进入无限循环以防止未定义行为
spin:
    j spin              # 跳转到自身 - 无限循环
