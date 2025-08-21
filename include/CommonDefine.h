//
// Created by xingrui.huang on 2024/7/19.
//

#ifndef XDMA_TEST_COMMONDEFINE_H
#define XDMA_TEST_COMMONDEFINE_H

#include <cstdint>

// 函数返回值定义
constexpr int SUCCESS_RET = 0;
constexpr int ERROR_RET = -1;

/***********寄存器相关地址定义 start****************/
// 开始读XDMA设备数据的起始地址
constexpr long XDMA_DEVICE_READ_START_ADDR = 0x0;
// DMA工作模式寄存器地址
constexpr long XDMA_DEVICE_MODE_REG_ADDR = 0x10000;
// DMA设备Block Size寄存器地址
constexpr long XDMA_DEVICE_BLOCK_SIZE_REG_ADDR = 0x10004;
// DMA设备Block Num寄存器地址
constexpr long XDMA_DEVICE_BLOCK_NUM_REG_ADDR = 0x10010;
// DMA设备复位寄存器地址
constexpr long XDMA_DEVICE_RESET_REG_ADDR = 0x00004;
// DMA设备Moni Counter寄存器地址
constexpr long XDMA_DEVICE_MONI_COUNTER_REG_ADDR = 0x0000C;

/**********************CH0通道**********************/
// DMA设备CH0通道BLOCKPOINT寄存器地址
constexpr long XDMA_DEVICE_CH0_BLOCK_POINT_REG_ADDR = 0x10014;
// DMA设备CH0通道BLOCKLEFT寄存器地址
constexpr long XDMA_DEVICE_CH0_BLOCK_LEFT_REG_ADDR = 0x10020;
// DMA设备CH0通道BLOCKADDR寄存器地址
constexpr long XDMA_DEVICE_CH0_BLOCK_ADDR_REG_ADDR = 0x10024;
// DMA设备CH0通道BLOCKack寄存器地址
constexpr long XDMA_DEVICE_CH0_BLOCK_ACK_REG_ADDR = 0x10028;

/**********************CH1通道**********************/
// DMA设备CH1通道BLOCKPOINT寄存器地址
constexpr long XDMA_DEVICE_CH1_BLOCK_POINT_REG_ADDR = 0x10018;
// DMA设备CH1通道BLOCKLEFT寄存器地址
constexpr long XDMA_DEVICE_CH1_BLOCK_LEFT_REG_ADDR = 0x10030;
// DMA设备CH1通道BLOCKADDR寄存器地址
constexpr long XDMA_DEVICE_CH1_BLOCK_ADDR_REG_ADDR = 0x10034;
// DMA设备CH1通道BLOCKACK寄存器地址
constexpr long XDMA_DEVICE_CH1_BLOCK_ACK_REG_ADDR = 0x10038;
/***********寄存器相关地址定义 end******************/

// XDMA设备数据接收缓冲区长度，8M
constexpr size_t XDMA_REC_BUFFER_MAX_LEN = 8U * 1024U * 1024U;
// XDMA设备单次读数据长度，1M
constexpr size_t XDMA_SINGLE_READ_LEN = 1024U * 1024U;
// 每个通道的大小，4G
constexpr size_t XDMA_DEVICE_CHANNEL_SIZE = 0x100000000;
// FPGA的BLOCK数量最大值
constexpr size_t XDMA_DEVICE_BLOCK_MAX_NUM = 32768;
// XDMA设备DDR通道数
constexpr int CHANNEL_COUNT = 2;

enum E_DEVICE_HANDLE {
    eUser = 0,
    eC2H,
    eH2C,
    eEvent,
};

enum E_CHANNEL_NUM {
    eCH0 = 0,
    eCH1,
};

enum E_POINT_TYPE {
    eInvalid = 0,    // 无效
    eMerge = 1,      // 合并
    eOriginal = 2,   // 原始
};

// 定义Block头结构
typedef struct _block_header_info_
{
    uint64_t timeStamp;
    uint8_t pointType;
    uint8_t pointLength[3];
    uint32_t pointCount;
    uint64_t waferID;
    uint64_t blockID;
    uint8_t reserved[32]; // 保留
}BLOCK_HEADER_INFO_STRU;

// 定义PMT点数据结构
typedef struct _pmt_point_data_info_
{
    uint16_t attr;
    uint16_t reserved;
    uint16_t pmtValueCh0;
    uint16_t pmtValueCh1;
    uint32_t tCoord;
    uint32_t xCoord;
}PMT_POINT_DATA_STRU;

// 定义PMT点数据结构
//typedef struct _pmt_point_data_info_
//{
//    uint32_t attr;
//    uint32_t pmtData;
//    uint32_t tCoord;
//    uint32_t xCoord;
//}PMT_POINT_DATA_STRU;

typedef struct {
    int index;
    int loopTimes;
    int loopType;
} LotInfo;

typedef struct {
    size_t dataLenBytes[2];
    uint32_t blockNum[2];
} E1DataInfo;

// 定义新的PMT点数据结构
typedef struct _pmt_point_data_info_new_
{
    uint16_t attr;
    uint16_t reserved;
    uint16_t pmtValueCh0;
    uint16_t pmtValueCh1;
    uint32_t tCoord;
    uint32_t xCoord;
    uint16_t vueCh1;
    uint16_t vueCh2;
    uint16_t vueCh3;
    uint16_t vueCh4;
    uint16_t vueCh5;
    uint16_t vueCh6;
    uint16_t vueCh7;
    uint16_t vueCh8;
    uint16_t vueCh9;
    uint16_t vueCh10;
    uint16_t vueCh11;
    uint16_t vueCh12;
    uint16_t vueCh13;
    uint16_t vueCh14;
    uint16_t vueCh15;
    uint16_t vueCh16;
    uint16_t vueCh17;
    uint16_t vueCh18;
    uint16_t vueCh19;
    uint16_t vueCh20;
    uint16_t vueCh21;
    uint16_t vueCh22;
    uint16_t vueCh23;
    uint16_t vueCh24;
    uint16_t vueCh25;
    uint16_t vueCh26;
    uint16_t vueCh27;
    uint16_t vueCh28;
    uint16_t vueCh29;
    uint16_t vueCh30;
    uint16_t vueCh31;
    uint16_t vueCh32;
} NEW_PMT_POINT_DATA_STRU;

#endif //XDMA_TEST_COMMONDEFINE_H
