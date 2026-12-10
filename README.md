# 实验 2A：Linux 栈溢出与 ROP

本项目用五个靶程序演示栈溢出和 ROP：ret2text、ret2shellcode、ret2syscall、两阶段 ret2libc，以及 ret2csu/level5 三阶段利用。靶程序仅在本机 Docker 容器中运行。

## 环境

- Ubuntu 16.04 amd64 容器，glibc 2.23，GCC 5.4
- 宿主机为 Apple Silicon 时由 Docker Desktop 运行 `linux/amd64` 镜像
- 容器内 ASLR 参数 `randomize_va_space=2`
- 可执行文件以 `-fno-stack-protector -fno-pie -no-pie` 编译；ret2shellcode 单独开启可执行栈

## 编译与复现

在此目录执行：

```sh
docker build --platform linux/amd64 -t local/ex2a-lab .
docker run --rm --platform linux/amd64 -v "$PWD:/lab" -w /lab local/ex2a-lab bash -lc '
  make clean all
  python3 exploit/ret2text.py
  python3 exploit/ret2shellcode.py
  python3 exploit/ret2syscall.py
  python3 exploit/ret2libc.py
  python3 exploit/ret2csu.py
'
```

运行输出保存在 `logs/`。报告中记录的地址来自一次实际运行；脚本会读取 ELF/libc 符号，并用当次泄露值计算地址。

## 源码与版本历史

`src/` 保存靶程序，`exploit/` 保存利用脚本，`Dockerfile` 和 `Makefile` 记录环境与构建步骤。GitHub 源码仓库见 [Huangguanyao/ex2a-rop-lab](https://github.com/Huangguanyao/ex2a-rop-lab)。

本仓库只包含源码、利用脚本和运行日志；实验报告与演示视频单独放在课程提交包中。

## 安全范围

靶程序故意关闭部分编译保护，并包含 `gets`、可执行映射和栈溢出，不应部署为网络服务。
