
#ifndef ENCODE_H
#define ENCODE_H


#pragma pack(push)
#pragma pack(1)		//内存对其改为1个字节对齐模式

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "COMMON.h"



class Encode {
public:
    Encode();//构造函数
    virtual ~Encode();//析构函数
    void initData();//数据对象初始化
    bool isFileExist(char *path);//路径判空
    void setSrcFilePath(char *path);//设置源文件路径
    void setDesFilePath(char *path);//设置目标文件路径
    void getCharFreq();//获取字符频度
    void initHuffmanTab();//初始化哈夫曼表
    void creatHuffmanTree();////创建哈夫曼树
    void makeHuffmanCode(int ,int );//构造哈夫曼编码
    void dispHuffmanTab();//输出哈夫曼表
    void huffmanEncoding();//压缩文件
    void Main(char *src,char *des);//主方法，执行

//私有方法
private:
    int getMinFreq(int );//获取最小freq的字符
    int getlastValidBit();//获取文件的末尾有效位
//数据对象
private:
    char srcFilePath[256] = {0};//
    char desFilePath[256] = {0};
    CHAR_FREQ *_charFreq = NULL;//统计字符及频度的数组
    int _charKind = 0;			// 字符种类
    HF_TABLE *hfTable = NULL;	//哈夫曼表
    char *code = NULL;			//存储字符的哈夫曼编码
    int hufIndex[256] = {0};	//下标为字符的ASCII码，其值为该字符在哈夫曼表中的下标，形成键值对

};


#endif // ENCODE_H
