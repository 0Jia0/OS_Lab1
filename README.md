# RISC-V 最小化操作系统
一个基于 RISC-V 架构的最小化操作系统实现，演示了基本的启动过程和 UART 通信。

## 项目结构

```bash
lab1/
├── include/         # 头文件目录
│   ├── types.h      # 基本数据类型定义
│   └── uart.h       # UART 驱动接口
├── kernel/          # 内核源代码
│   ├── entry.S      # 汇编引导入口点
│   ├── kernel.ld    # 定义内存布局的链接脚本
│   ├── start.c      # 主内核 C 函数
│   └── uart.c       # UART 驱动实现
├── Makefile         # 构建配置
└── README.md        # 本文档
```

## 功能特性

1. **启动过程**: 完整的 RISC-V 启动序列，从汇编到 C 语言
2. **内存管理**: 正确的内存布局与 BSS 段初始化
3. **串行通信**: 用于控制台输出的 UART 驱动
4. **跨平台**: 可在 QEMU RISC-V 虚拟机上运行

## 环境要求

### 必要工具

1. **RISC-V GNU 工具链**
```bash
   # Ubuntu/Debian
   sudo apt install gcc-riscv64-unknown-elf
   
   # 或从源码构建
   git clone https://github.com/riscv/riscv-gnu-toolchain
   cd riscv-gnu-toolchain
   ./configure --prefix=/opt/riscv --with-arch=rv64gc --with-abi=lp64d
   make
```

2. **QEMU RISC-V 模拟器**
```bash
   # Ubuntu/Debian
   sudo apt install qemu-system-riscv64
   
   # macOS
   brew install qemu
```

3. **构建工具**
```bash
   sudo apt install build-essential
```

## 构建方法

### 编译操作系统
```bash
make clean          # 清理之前的构建
make               # 构建 kernel.elf
```

### 构建目标
- `make` or `make all` - 构建内核
- `make clean` - 删除生成的文件
- `make disasm` - 生成反汇编用于调试
- `make qemu` - 构建并在 QEMU 中运行

## 运行方法

### 方法 1: 直接使用 QEMU 执行
```bash
make qemu
```

### 方法 2: 手动 QEMU 命令
```bash
qemu-system-riscv64 \
    -machine virt \
    -bios none \
    -kernel kernel.elf \
    -nographic
```

### 预期输出
```
Hello OS
```

### 退出 QEMU
- 按 Ctrl+A，然后按 X 退出 QEMU
- 或使用 Ctrl+C 强制退出

## 调试方法

### GDB 调试
1. **终端 1** - 启动带 GDB 服务器的 QEMU:
```bash
   qemu-system-riscv64 -machine virt -bios none -kernel kernel.elf -nographic -s -S
```

2. **终端 2** - 连接 GDB:
```bash
   gdb-multiarch kernel.elf
   (gdb) target remote :1234
   (gdb) b _entry
   (gdb) c
   (gdb) layout asm
   (gdb) si
```

### 有用的 GDB 命令
- `si` - 单步执行一条汇编指令
- `ni` - 单步执行一条汇编指令（跳过函数调用）
- `info registers` - 显示寄存器值
- `x/10i $pc` - 显示下 10 条指令
- `x/10x $sp` - 显示栈内容

### 反汇编分析
```bash
make disasm
less kernel.disasm
```

## 架构细节

### 启动序列
1. **硬件复位** - CPU 从 `_entry` 符号开始执行
2. **栈设置** - 初始化栈指针到 `_stack_top`
3. **BSS 清除** - 清零未初始化的全局变量
4. **C 入口** - 跳转到 `start()` 函数
5. **UART 初始化** - 配置串行通信
6. **主循环** - 进入无限内核循环

### UART 配置
- **基地址**: 0x10000000 (QEMU virt 机器)
- **波特率**: 38400
- **数据格式**: 8 数据位, 1 停止位, 无校验
- **模式**: 轮询（无中断）

## 故障排除

### 常见问题

1. **无输出**
   - 检查 QEMU 命令行参数
   - 验证 UART 基地址（virt 机器为 0x10000000）
   - 确保内核加载到正确地址（0x80000000）

2. **构建错误**
   - 验证 RISC-V 工具链安装
   - 检查 PATH 环境变量
   - 确保所有源文件都存在

3. **QEMU 无法启动**
   - 安装 qemu-system-riscv64 包
   - 检查 QEMU 版本兼容性
   - 验证 kernel.elf 文件是否存在

### 调试输出
在汇编代码中添加调试字符:
```asm
li t0, 0x10000000    # UART base
li t1, 'D'           # Debug marker
sb t1, 0(t0)         # Output debug character
```

## 开发说明

### 相对于 xv6 的简化
- 仅支持单核（无 SMP 支持）
- 无虚拟内存管理
- 无进程调度
- 无文件系统
- 仅基于轮询的 I/O
- 最小化错误处理