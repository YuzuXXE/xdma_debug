//
// Created by xingrui.huang on 2024/7/19.
//

#ifndef XDMA_TEST_XDMA_SERVICE_H
#define XDMA_TEST_XDMA_SERVICE_H

#include <iomanip>
#include <fstream>
#include <sstream>
#include <vector>
#include <iostream>
#include <string>
#include <cstdint>
#include <Windows.h>
#include <SetupAPI.h>
#include <INITGUID.H>
#include <thread>
#include "xdma_public.h"

#pragma comment(lib, "setupapi.lib")

using namespace std;

class xdma_service {
public:
    static xdma_service& Instance() {
        static xdma_service thisInstance;
        return thisInstance;
    }

    // XDMA服务主程序
    int fnXdmaMainService();

    int fnTestMain();

    // 读寄存器
    int fnReadRegister(uint32_t u32Addr, uint32_t& u32Data);
    // 写寄存器
    int fnWriteRegister(uint32_t u32Addr, uint32_t u32Data);

private:
    xdma_service();
    ~xdma_service();

    // 工具函数，根据指定GUID获取设备的路径
    static vector<string> get_device_paths(GUID guid);
    // 工具函数，输入命令的格式校验和参数提取
    static int fnCmdVerification(string& strCmd, int& s32Mode, int& s32Chan, int& s32BlockSizes, int& s32BlockNums, int& s32BlockPoints);
    // 将数据写入文件
    void fnWriteData2File(ofstream& outFile, const uint32_t* pBuffer, size_t size);
    // MM模式读数据
    void fnReadDataWithMM(int s32Chan);
    // 读对应通道数据
    void fnReadChanData(int s32Chan);
    // 读取DMA设备数据
    void fnReadDMADevData(int s32Chan);
    // 将临时缓冲区的数据放入总的缓冲区
    void fnCopyData2Buffer(size_t data2Copy);
    // 解析缓冲区数据
    void fnSaveOriginData(uint32_t* pBuffer, size_t bufferSize, size_t blockSize, int s32Chan);
    // 解析PMT点数据
    void fnParsePointData(uint8_t* pPointData);

    void fnSaveParseData(uint32_t* pBuffer, size_t bufferSize);

    // 解析PMT点数据并写入文件保存
    void fnParseDataWrite2File(uint8_t* pPointData, ofstream& outFile);

    // 读取原始PMT数据文件
    int fnReadFile2Buffer();

    // 第一次读数据
    size_t fnFirstReadAddress(uint64_t u64ReadAddr, size_t u64ReadSizeFirst, size_t u64BufferOffset, uint32_t *pu32DataBuffer);
    // 第二次读数据
    size_t fnSecondReadAddress(uint64_t u64ReadSize, size_t u64ReadSizeFirst, size_t u64BufferOffset, uint32_t *pu32DataBuffer);
    // 单次读
    size_t fnReadActualBytes(uint64_t u64ReadAddr, uint64_t u64ReadSize, size_t u64BufferOffset, uint32_t *pu32DataBuffer);

    /************测试时的FPGA相关配置 start*************/
    // 初始化复位DMA设备
    static int fnResetDMA();
    // 设置DMA工作模式
    int fnSetDMAMode(int s32Mode);
    // 设置Block Size
    int fnSetBlockSize(int s32BlockSizes);
    // 设置Block Num
    int fnSetBlockNum(int s32Chan, int s32BlockNums);
    // 设置Block Point
    int fnSetBlockPoint(int s32Chan, int s32BlockPoints);
    /*************测试时的FPGA相关配置 end**************/

    // pmt点数据校验
    void fnValidatePointData(uint32_t u32TCoord, uint32_t u32PMTData);

    // 通道0新一轮数据读取的标志位
    bool m_bNewReadCycleCh0;
    // 通道1新一轮数据读取的标志位
    bool m_bNewReadCycleCh1;

    // 读到的总point num数，测试用
    size_t m_u64PointNum;
    // 读到的总字节数，测试用
    size_t m_u64TotalBytes;

    // Block Size
    int m_s32BlockSize = 0;
    // 需要读取的数据总长度
    size_t m_u64DataLenBytes = 0;
    // 实际读取到的DMA缓冲区总长度
    size_t m_u64DmaBufferLen = 0;
    // 缓存DMA数据的堆内存
    uint32_t *m_pu32DataBuffer;
    // 存放读取的所有DMA数据的堆内存
    uint32_t *m_pu32DmaDataBuffer;
    // left寄存器值
    uint32_t m_u32BlockLeft = 0;
    // 记录t值，校验调试用
    uint32_t m_u32TCoordTmp;
    // 记录pmtData校验调试用
    uint32_t m_u32PMTDataTmp;

    string m_strFilePath = "D:\\xdma_data.bin";

    string m_strOriginDataFilePath = "D:\\origin_data.bin";
};


#endif //XDMA_TEST_XDMA_SERVICE_H
