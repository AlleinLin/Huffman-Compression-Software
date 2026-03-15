# Huffman 文件压缩工具

基于哈夫曼编码的文件压缩与解压工具，包含命令行核心程序与Qt图形界面。

## 项目结构

```
Huffman/
├── src/                    # 核心压缩/解压库（命令行工具）
│   ├── include/
│   │   ├── COMMON.h        # 公共数据结构定义
│   │   ├── Encode.h        # 压缩模块头文件
│   │   └── Decode.h        # 解压模块头文件
│   ├── src/
│   │   ├── Encode.cpp      # 压缩实现
│   │   └── Decode.cpp      # 解压实现
│   └── main.cpp            # 命令行入口
│
└── GUI/                    # Qt图形界面
    ├── main.cpp            # Qt程序入口
    ├── mainwindow.h/cpp    # 主窗口实现
    ├── mainwindow.ui       # UI布局文件
    └── img/                # 图标资源
```

## 功能特性

- 基于哈夫曼编码的无损压缩算法
- 支持任意类型文件的压缩与解压
- 压缩后文件扩展名：`.yz`
- 实时显示压缩率统计信息
- 提供命令行与图形界面两种使用方式

## 核心算法

### 数据结构

```cpp
typedef struct FILE_HEAD {
    unsigned char flag[3];           // 文件标识
    int _charKind;                   // 字符种类数
    unsigned char lastValidBit;      // 最后一个字节的有效位数
    unsigned char unused[8];         // 保留空间
} FILE_HEAD;

typedef struct CHAR_FREQ {
    unsigned char _char;             // 字符
    int freq;                        // 出现频率
} CHAR_FREQ;

typedef struct HF_TABLE {
    CHAR_FREQ _charFreq;
    int left;
    int right;
    bool visited;
    char *code;
} HF_TAB;
```

### 压缩流程

1. 统计源文件中各字符出现频率
2. 构建哈夫曼树
3. 生成哈夫曼编码
4. 将编码写入目标文件

### 解压流程

1. 读取压缩文件头信息
2. 重建哈夫曼树
3. 根据编码还原原始数据

## 使用方法

### 命令行方式

```bash
# 压缩文件
src.exe -e <源文件路径> <目标文件路径>

# 解压文件
src.exe -d <源文件路径> <目标文件路径>
```

**示例：**
```bash
src.exe -e test.txt test.txt.yz    # 压缩
src.exe -d test.txt.yz test.txt    # 解压
```

### 图形界面方式

1. 将编译好的 `src.exe` 放置在 GUI 程序同一目录下
2. 运行 GUI 程序
3. 点击「压缩」或「解压」按钮选择源文件
4. 可修改目标文件路径
5. 点击「开始」执行操作

## 编译说明

### 命令行工具

需要支持 C++11 的编译器：

```bash
cd src
g++ -o src.exe main.cpp src/Encode.cpp src/Decode.cpp -I./include
```

### GUI 程序

需要 Qt 5.x 开发环境：

1. 使用 Qt Creator 打开 `GUI/GUI.pro`
2. 配置项目构建目录
3. 构建项目

## 运行要求

- **命令行工具**：独立运行，无外部依赖
- **GUI 程序**：需要 `src.exe` 与程序在同一目录

## 技术细节

- 使用 1 字节内存对齐确保文件头结构正确读写
- 压缩文件包含完整的哈夫曼树信息，支持独立解压
- 位操作宏定义实现高效字节处理：

```cpp
#define GET_BYTE(vbyte, index) (((vbyte) & (1 << ((index) ^ 7))) != 0)
#define SET_BYTE(vbyte, index) ((vbyte) |= (1 << ((index) ^ 7)))
#define CLR_BYTE(vbyte, index) ((vbyte) &= (~(1 << ((index) ^ 7))))
```

## 许可证

本项目仅供学习交流使用。
