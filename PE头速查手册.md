# PE 头（Portable Executable Header）速查手册

> 适用场景：通过读取 Windows 可执行文件（.exe / .dll / .sys）的前几百字节，快速判断编译器版本、位数、依赖库等元信息。
> 以下以 `vtkCommonCore-9.3.dll` 为例进行说明。

---

## 一、PE 文件布局概览

```
┌─────────────┐
│  DOS 头     │  ← 最开头，兼容老 MS-DOS
├─────────────┤
│ PE 头签名   │  ← "PE\0\0"
├─────────────┤
│ COFF 头     │  ← 机器类型、区段数、可选头大小
├─────────────┤
│ 可选头      │  ← 链接器版本、入口点、基址、子系统等  ★ MSVC 版本藏在这里
├─────────────┤
│ 区段表      │
├─────────────┤
│ 各区段数据  │
└─────────────┘
```

**关键字段位置**：可选头（Optional Header）开头两个字节
- `MajorLinkerVersion`：主版本号
- `MinorLinkerVersion`：次版本号

---

## 二、Python 读取示例（零依赖）

```python
import struct

path = 'D:/env/VTK-9.3.0/install-full/bin/vtkCommonCore-9.3.dll'

with open(path, 'rb') as f:
    data = f.read(1024)  # 前 1KB 足够解析

# 1. 找 PE 头偏移：存储在 0x3C 处
pe_offset = struct.unpack_from('<I', data, 0x3C)[0]

# 2. 跳过 "PE\0\0" 签名（4 字节），进入 COFF 头
coff_offset = pe_offset + 4

# 3. COFF 头固定 20 字节，之后即为可选头
optional_offset = coff_offset + 20

# 4. 读取链接器版本
major = data[optional_offset + 2]
minor = data[optional_offset + 3]

print(f'Linker version: {major}.{minor}')
# 输出：Linker version: 14.29
```

---

## 三、Linker 版本 ↔ Visual Studio 对照表

| Linker 版本 | Visual Studio | 工具集 | 备注 |
|:-----------:|:-------------:|:------:|:-----|
| 14.00 | VS 2015 | v140 | — |
| 14.1x | VS 2017 | v141 | — |
| **14.2x** | **VS 2019** | **v142** | **VTK-9.3.0 实测 14.29，落在此区间** |
| 14.3x+ | VS 2022 | v143 | — |

> **结论**：`vtkCommonCore-9.3.dll` 的 Linker 版本为 14.29，对应 **VS 2019 / v142** 工具集。

---

## 四、常用分析工具

| 工具 | 命令 / 用法 | 特点 |
|:-----|:------------|:-----|
| **dumpbin** | `dumpbin /headers xxx.dll` | VS 自带，最权威 |
| **objdump** | `objdump -p xxx.dll` | MinGW / MSYS2 环境可用 |
| **CFF Explorer** | 图形化界面 | 功能全面，查看 PE 结构首选 |
| **PE-bear** | 图形化界面 | 开源轻量，跨平台 |
| **Dependencies** | 图形化界面 | 专注查看 DLL 依赖链及版本信息 |

---

## 五、一句话总结

> **PE 头是 Windows 二进制文件的"身份证"**。只需读取文件前几个字节，即可拿到编译器版本、位数、依赖库等关键信息，无需反编译或安装额外软件。
