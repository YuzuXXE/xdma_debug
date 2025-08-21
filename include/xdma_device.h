//
// Created by xingrui.huang on 2024/7/19.
//

#ifndef XDMA_TEST_XDMA_DEVICE_H
#define XDMA_TEST_XDMA_DEVICE_H

#include <iostream>
#include <string>
#include <cstdint>
#include "xdma_public.h"
#include <system_error>

#pragma comment(lib, "setupapi.lib")

using namespace std;

class xdma_device {
public:
    static xdma_device& Instance() {
        static xdma_device thisInstance;
        return thisInstance;
    }

    // XDMA设备初始化
    void fnDevInit(const string& strDevPath);

    // 读写寄存器
    uint32_t fnReadRegValue(long addr);
    void fnWriteRegValue(long addr, uint32_t value);

    // 块内存读写
    void fnReadBlock(long addr, size_t size, void* buffer);
    void fnReadBlockC2H(long addr, size_t size, void* buffer);
    void fnWriteBlock(long addr, size_t size, const void* buffer);

    DWORD fnReadBlockRetByte(uint64_t u64Addr, size_t size, void* buffer);

    // 循环根据指定块大小读数据
    int fnReadWithSize(void* buffer, long address, size_t size, size_t block_size);

    // 设置要操作的设备句柄
    void fnSetDevHandle(int s32Num);

    template <typename T>
    T read(long address)
    {
        if (INVALID_SET_FILE_POINTER == SetFilePointer(m_hHandle, address, NULL, FILE_BEGIN)) {
            throw std::runtime_error("SetFilePointer failed!");
        }
        T buffer;
        unsigned long num_bytes_read;
        if (!ReadFile(m_hHandle, &buffer, sizeof(T), &num_bytes_read, NULL)) {
            throw std::runtime_error("Failed to read from stream! ");
        }
        else if (num_bytes_read != sizeof(T)) {
            throw std::runtime_error("Failed to read all bytes!");
        }
        return buffer;
    }

private:
    xdma_device();
    ~xdma_device();

    HANDLE m_hHandle;
    HANDLE m_hC2H;
    HANDLE m_hUser;
    HANDLE m_hEvent;
};


#endif //XDMA_TEST_XDMA_DEVICE_H
