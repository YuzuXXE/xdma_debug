//
// Created by xingrui.huang on 2024/7/19.
//

#include <map>
#include "../include/xdma_service.h"
#include "../include/CommonDefine.h"
#include "../include/xdma_device.h"

xdma_service::xdma_service()
{
    m_bNewReadCycleCh0 = true;
    m_bNewReadCycleCh1 = true;
    m_u32TCoordTmp = 0;
    m_u32PMTDataTmp = 0x04000500;
    m_u64PointNum = 0;
    m_u64TotalBytes = 0;
}

xdma_service::~xdma_service(){}

vector<string> xdma_service::get_device_paths(GUID guid)
{
    auto device_info = SetupDiGetClassDevs((LPGUID)&guid, NULL, NULL, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (device_info == INVALID_HANDLE_VALUE) {
        throw runtime_error("GetDevices INVALID_HANDLE_VALUE");
    }

    SP_DEVICE_INTERFACE_DATA device_interface = { 0 };
    device_interface.cbSize = sizeof(SP_DEVICE_INTERFACE_DATA);

    // enumerate through devices

    vector<string> device_paths;

    for (unsigned index = 0;
         SetupDiEnumDeviceInterfaces(device_info, NULL, &guid, index, &device_interface);
         ++index) {

        // get required buffer size
        unsigned long detailLength = 0;
        if (!SetupDiGetDeviceInterfaceDetail(device_info, &device_interface, NULL, 0, &detailLength, NULL) && GetLastError() != ERROR_INSUFFICIENT_BUFFER) {
            throw runtime_error("SetupDiGetDeviceInterfaceDetail - get length failed");
        }

        // allocate space for device interface detail
        auto dev_detail = reinterpret_cast<PSP_DEVICE_INTERFACE_DETAIL_DATA>(new char[detailLength]);
        dev_detail->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA);

        // get device interface detail
        if (!SetupDiGetDeviceInterfaceDetail(device_info, &device_interface, dev_detail, detailLength, NULL, NULL)) {
            delete[] dev_detail;
            throw runtime_error("SetupDiGetDeviceInterfaceDetail - get detail failed");
        }

        device_paths.emplace_back(dev_detail->DevicePath);
        delete[] dev_detail;
    }

    SetupDiDestroyDeviceInfoList(device_info);

    return device_paths;
}

void xdma_service::fnWriteData2File(ofstream& outFile, const uint32_t* pBuffer, size_t size)
{
    outFile.write(reinterpret_cast<const char*>(pBuffer), size);
    if (!outFile) {
        throw std::runtime_error("Failed to write data to file");
    }
}

int xdma_service::fnCmdVerification(string& strCmd, int& s32Mod, int &s32Chan, int& s32BlockSizes, int& s32BlockNums, int &s32BlockPoints)
{
    const string strPerfix = "SET:";
    if (strCmd.substr(0, strPerfix.size()) != strPerfix) {
        cerr << "Invalid command format." << endl;
        return ERROR_RET;
    }

    // 提取参数部分
    string strParameters = strCmd.substr(strPerfix.size());

    // 分割参数
    istringstream iss(strParameters);
    string strMode;
    string strChan;
    string strBlockSizes;
    string strBlockPoints;
    if (!getline(iss, strMode, ',') ||
        !getline(iss, strChan, ',') ||
        !getline(iss, strBlockSizes, ',') ||
        !getline(iss, strBlockPoints, ',')) {
        cerr << "Invalid command format." << std::endl;
        return ERROR_RET;
    }

    // 将参数字符串转化为整数
    try {
        s32Mod = stoi(strMode.c_str());
        s32Chan = stoi(strChan.c_str());
        s32BlockSizes = stoi(strBlockSizes.c_str());
        s32BlockPoints = stoi(strBlockPoints.c_str());
    }
    catch (const exception& ex) {
        cerr << "Error: " << ex.what() << endl;
        return ERROR_RET;
    }
    return SUCCESS_RET;
}

int xdma_service::fnXdmaMainService()
{
    try {
        const auto device_paths = get_device_paths(GUID_DEVINTERFACE_XDMA);
        if (device_paths.empty()) {
            throw std::runtime_error("No XDMA device driver installed!");
        }

        // 选择第一个设备进行读写
        const auto device_path = device_paths[0];
        xdma_device& xdma_device = xdma_device::Instance();

        // 初始化XDMA设备
        xdma_device.fnDevInit(device_path);

/*        // 接收命令行输入的字符串
        string strScpiCmd = "";
        std::cout << "Enter test command: ";
        getline(cin, strScpiCmd);

        // 解析并获得要设置给FPGA的参数
        int s32Mode = 0;
        int s32Chan = 0;
        int s32BlockSizes = 0;
        int s32BlockNums = 0;
        int s32BlockPoints = 0;
        if (SUCCESS_RET != fnCmdVerification(strScpiCmd, s32Mode, s32Chan, s32BlockSizes, s32BlockNums, s32BlockPoints)) {
            return ERROR_RET;
        }
        std::cout << "Test Mode: " << dec << s32Mode << " Chan: " << dec << s32Chan << " Block Size: "  << dec << s32BlockSizes << " Block Points: " << dec << s32BlockPoints << endl;*/

/*        // reset dma
        if (SUCCESS_RET != fnResetDMA()) {
            cerr << "Reset DMA failed." << endl;
            return ERROR_RET;
        }

        // set dma mode
        if (SUCCESS_RET != fnSetDMAMode(s32Mode)) {
            cerr << "Set DMA mode failed." << endl;
            return ERROR_RET;
        }

        // set block size
        if (SUCCESS_RET != fnSetBlockSize(s32BlockSizes)) {
            cerr << "Set block size failed." << endl;
            return ERROR_RET;
        }

        // set block point
        if (SUCCESS_RET != fnSetBlockPoint(s32Chan, s32BlockPoints)) {
            cerr << "Set block point failed." << endl;
            return ERROR_RET;
        }*/

        // set block num and start dma test
//        if (SUCCESS_RET != fnSetBlockNum(s32Chan, s32BlockNums)) {
//            cerr << "Set block num failed." << endl;
//            return ERROR_RET;
//        }

        // 启动后读XDMA设备数据子线程
/*        thread readDataThread(&xdma_service::fnReadDataWithMM, this, s32Chan);
        readDataThread.detach();*/

    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        system("pause");
        return ERROR_RET;
    }
    return SUCCESS_RET;
}

int xdma_service::fnTestMain()
{
    if (SUCCESS_RET != fnReadFile2Buffer()) {
        return ERROR_RET;
    }

    return SUCCESS_RET;
}

/*******************************FPGA配置相关 start***********************************/
int xdma_service::fnResetDMA()
{
    try {
        // 设置设备操作句柄为user
        xdma_device::Instance().fnSetDevHandle(eUser);
        // 复位寄存器
        xdma_device::Instance().fnWriteRegValue(XDMA_DEVICE_RESET_REG_ADDR, 0x4);
        xdma_device::Instance().fnWriteRegValue(XDMA_DEVICE_RESET_REG_ADDR, 0x0);
        // clear moni counter
        xdma_device::Instance().fnWriteRegValue(XDMA_DEVICE_MONI_COUNTER_REG_ADDR, 0x1);
        xdma_device::Instance().fnWriteRegValue(XDMA_DEVICE_MONI_COUNTER_REG_ADDR, 0x0);
        // stop dma test
        xdma_device::Instance().fnWriteRegValue(0x10010, 0x0);
    }
    catch (const exception& ex) {
        cerr << "Error : " << ex.what() << endl;
        return ERROR_RET;
    }
    return SUCCESS_RET;
}

int xdma_service::fnSetDMAMode(int s32Mode)
{
    try {
        xdma_device::Instance().fnSetDevHandle(eUser);
        // 设置dma工作模式
        xdma_device::Instance().fnWriteRegValue(XDMA_DEVICE_MODE_REG_ADDR, s32Mode);
    }
    catch (exception& ex) {
        cerr << "Error : " << ex.what() << endl;
        return ERROR_RET;
    }
    return SUCCESS_RET;
}

int xdma_service::fnSetBlockSize(int s32BlockSizes)
{
    try {
        // 设置设备操作句柄为user
        xdma_device::Instance().fnSetDevHandle(eUser);
        // 设置Block Size
        xdma_device::Instance().fnWriteRegValue(XDMA_DEVICE_BLOCK_SIZE_REG_ADDR, s32BlockSizes);
        m_s32BlockSize = s32BlockSizes;
    }
    catch (exception& ex) {
        cerr << "Error : " << ex.what() << endl;
        return ERROR_RET;
    }
    return SUCCESS_RET;
}

int xdma_service::fnSetBlockNum(int s32Chan, int s32BlockNums)
{
    try {
        // 设置设备操作句柄为user
        xdma_device::Instance().fnSetDevHandle(eUser);
        uint32_t u32WriteValue = 0x0;
        // 根据通道设置Block Num
        if (eCH0 == s32Chan) {
            u32WriteValue = (static_cast<uint32_t>(s32BlockNums) & 0x00FFFFFF) | 0x40000000;
        }
        else if (eCH1 == s32Chan) {
            u32WriteValue = (static_cast<uint32_t>(s32BlockNums) & 0x00FFFFFF) | 0x80000000;
        }
        xdma_device::Instance().fnWriteRegValue(XDMA_DEVICE_BLOCK_NUM_REG_ADDR, u32WriteValue);
        uint32_t u32ReadValue = xdma_device::Instance().fnReadRegValue(XDMA_DEVICE_BLOCK_NUM_REG_ADDR);
        cout << "Read Value = " << "0x" << hex << u32ReadValue << endl;
    }
    catch (exception& ex) {
        cerr << "Error : " << ex.what() << endl;
        return ERROR_RET;
    }
    return SUCCESS_RET;
}

int xdma_service::fnSetBlockPoint(int s32Chan, int s32BlockPoints)
{
    long s32Addr = 0;
    if (eCH0 == s32Chan) {
        s32Addr = XDMA_DEVICE_CH0_BLOCK_POINT_REG_ADDR;
    } else if (eCH1 == s32Chan) {
        s32Addr = XDMA_DEVICE_CH1_BLOCK_POINT_REG_ADDR;
    } else {
        return ERROR_RET;
    }

    try {
        // 设置设备操作句柄为user
        xdma_device::Instance().fnSetDevHandle(eUser);
        // 设置Block Point
        xdma_device::Instance().fnWriteRegValue(s32Addr, s32BlockPoints);
    }
    catch (exception& ex) {
        cerr << "Error : " << ex.what() << endl;
        return ERROR_RET;
    }
    return SUCCESS_RET;
}
/********************************FPGA配置相关 end************************************/

void xdma_service::fnReadDataWithMM(int s32Chan)
{
    // XDMA传输缓冲区，8M
    size_t u64BufferfSize = static_cast<size_t>(XDMA_REC_BUFFER_MAX_LEN);

    // 分配缓冲区内存 uint32_t类型
    m_pu32DataBuffer = static_cast<uint32_t*>(_aligned_malloc(u64BufferfSize, 128)); // 128 字节对齐
    if (m_pu32DataBuffer == nullptr) {
        cerr << "Failed to allocate buffer." << endl;
        return;
    }

    while (true)
    {
        fnReadChanData(s32Chan);

//            xdma_device::Instance().fnWriteRegValue(0x1000C, 0x1);
//            xdma_device::Instance().fnWriteRegValue(0x1000C, 0x0);

        // 延时100毫秒
        this_thread::sleep_for(chrono::milliseconds(100));
    }
    // 释放缓冲区内存
    _aligned_free(m_pu32DataBuffer);
}

void xdma_service::fnReadChanData(int s32Chan)
{
    if (eCH0 == s32Chan) {
        m_u32BlockLeft = xdma_device::Instance().fnReadRegValue(XDMA_DEVICE_CH0_BLOCK_LEFT_REG_ADDR);
    } else {
        m_u32BlockLeft = xdma_device::Instance().fnReadRegValue(XDMA_DEVICE_CH1_BLOCK_LEFT_REG_ADDR);
    }

    if (m_u32BlockLeft > 0) {
        cout << "CH0 Block Left Value = " << "0x" << hex << m_u32BlockLeft << endl;
        // 要读取的数据总长度
        m_u64DataLenBytes = static_cast<size_t>(m_u32BlockLeft) * static_cast<size_t>(m_s32BlockSize);
        // 申请堆内存，存放读取的所有DMA数据
        m_pu32DmaDataBuffer = static_cast<uint32_t*>(_aligned_malloc(m_u64DataLenBytes, 128));
        if (m_pu32DmaDataBuffer == nullptr) {
            cerr << "Failed to allocate buffer." << endl;
        }
        // 读取DMA数据
        fnReadDMADevData(s32Chan);
        if (m_pu32DmaDataBuffer != nullptr) {
            _aligned_free(m_pu32DmaDataBuffer);
        }
    } else {
        if (eCH0 == s32Chan) {
            m_bNewReadCycleCh0 = true;
        } else {
            m_bNewReadCycleCh1 = true;
        }
    }
}

void xdma_service::fnReadDMADevData(int s32Chan)
{
    // 第一个Block的地址,32位
    uint32_t u32BlockAddr = 0;
    // 第一个Block的地址，64位
    uint64_t u64BlockAddr = 0ULL;
    // 根据通道计算地址的最大值
    uint64_t u64AddrMax = 0ULL;
    // 要读取的数据总长度
    size_t u64Bytes2Read = m_u64DataLenBytes;
    // 已读取的数据的长度
    size_t u64BytesRead = 0ULL;
    // 缓冲区偏移量
    size_t u64BufferOffset = 0ULL;
    // ACK寄存器地址
    long s32AckRegAddr = 0;

    if (eCH0 == s32Chan) {
        // 取第一个block的地址
        u32BlockAddr = xdma_device::Instance().fnReadRegValue(XDMA_DEVICE_CH0_BLOCK_ADDR_REG_ADDR);
        // 将地址扩展为64位,最高位为0
        u64BlockAddr = static_cast<uint64_t>(u32BlockAddr);
        u64AddrMax = XDMA_DEVICE_BLOCK_MAX_NUM * static_cast<uint64_t>(m_s32BlockSize);
        s32AckRegAddr = XDMA_DEVICE_CH0_BLOCK_ACK_REG_ADDR;
    } else {
        // 取第一个block的地址
        u32BlockAddr = xdma_device::Instance().fnReadRegValue(XDMA_DEVICE_CH1_BLOCK_ADDR_REG_ADDR);
        // 将地址扩展为64位,最高位为1
        u64BlockAddr = static_cast<uint64_t>(u32BlockAddr) | (1ULL << 32);
        u64AddrMax = (XDMA_DEVICE_BLOCK_MAX_NUM * static_cast<uint64_t>(m_s32BlockSize)) | (1ULL << 32);
        s32AckRegAddr = XDMA_DEVICE_CH1_BLOCK_ACK_REG_ADDR;
    }

    try {
        while (u64Bytes2Read > 0) {
            // 单次读取的数据长度
            size_t u64ReadSize = std::min(u64Bytes2Read, XDMA_SINGLE_READ_LEN);
            // 读数据的地址
            uint64_t u64ReadAddr = u64BlockAddr + u64BytesRead;
            // 实际读取数据的长度
            size_t u64ActualRead = 0;
            if ((u64ReadAddr + u64ReadSize) > u64AddrMax) {
                // 如果数据从BLOCK N绕回了BLOCK 1，分两次读取
                size_t u64ReadSizeFirst = u64AddrMax - u64ReadAddr;
                size_t u64ActualReadFirst = fnFirstReadAddress(u64ReadAddr, u64ReadSizeFirst, u64BufferOffset, m_pu32DataBuffer);
                u64ActualRead += u64ActualReadFirst;
                size_t u64ActualReadSecond = fnSecondReadAddress(u64ReadSize, u64ReadSizeFirst, u64BufferOffset, m_pu32DataBuffer);
                u64ActualRead += u64ActualReadSecond;
                // 更新u64BlockAddr为0，并重置u64BytesRead为第二次实际读取的大小，以便下一次从BLOCK 1开始读取
                u64BlockAddr = XDMA_DEVICE_READ_START_ADDR;
                u64BytesRead = u64ActualReadSecond;
                // 更新缓冲区偏移量
                u64BufferOffset += u64ReadSizeFirst + u64ActualReadSecond;
            } else {
                u64ActualRead = fnReadActualBytes(u64ReadAddr, u64ReadSize, u64BufferOffset, m_pu32DataBuffer);
                // 更新已读取的数据长度
                u64BytesRead += u64ActualRead;
                // 更新缓冲区偏移量
                u64BufferOffset += u64ActualRead;
            }
            // 更新剩余要读取的字节数
            u64Bytes2Read -= u64ActualRead;
            // 如果缓冲区已满，重置缓冲区偏移量并解析缓冲区内的数据
            if (u64BufferOffset >= XDMA_REC_BUFFER_MAX_LEN) {
                size_t dataToCopy = std::min(u64BufferOffset, XDMA_REC_BUFFER_MAX_LEN); // 拷贝的字节数
                fnCopyData2Buffer(dataToCopy);
                u64BufferOffset = 0;
            }
        }
        // 处理未装满缓冲区的数据
        if (u64BufferOffset > 0) {
            size_t dataToCopy = std::min(u64BufferOffset, m_u64DataLenBytes - m_u64DmaBufferLen); // 拷贝的字节数
            fnCopyData2Buffer(dataToCopy);
        }
        // 通知FPGA已取走对应数量的BLOCK
        uint32_t u32ModifiedBlockLeft = m_u32BlockLeft | (0x8 << 28);
        xdma_device::Instance().fnWriteRegValue(s32AckRegAddr, u32ModifiedBlockLeft);
    } catch (const exception &ex) {
        cerr << "Error: " << ex.what() << endl;
    }
}

size_t xdma_service::fnFirstReadAddress(uint64_t u64ReadAddr, size_t u64ReadSizeFirst, size_t u64BufferOffset,
                                        uint32_t *pu32DataBuffer)
{
    auto u64ActualReadFirst = static_cast<size_t>(xdma_device::Instance().fnReadBlockRetByte(u64ReadAddr,
                                                                                               u64ReadSizeFirst,
                                                                                               pu32DataBuffer + u64BufferOffset / sizeof(uint32_t)));
    return u64ActualReadFirst;
}

size_t xdma_service::fnSecondReadAddress(uint64_t u64ReadSize, size_t u64ReadSizeFirst, size_t u64BufferOffset,
                                         uint32_t *pu32DataBuffer)
{
    auto u64ActualReadSecond = static_cast<size_t>(xdma_device::Instance().fnReadBlockRetByte(XDMA_DEVICE_READ_START_ADDR,
                                                                                                u64ReadSize - u64ReadSizeFirst,
                                                                                                pu32DataBuffer + (u64BufferOffset + u64ReadSizeFirst) / sizeof(uint32_t)));
    return u64ActualReadSecond;
}

size_t xdma_service::fnReadActualBytes(uint64_t u64ReadAddr, uint64_t u64ReadSize, size_t u64BufferOffset,
                                       uint32_t *pu32DataBuffer)
{
    auto u64ActualRead = static_cast<size_t>(xdma_device::Instance().fnReadBlockRetByte(u64ReadAddr,
                                                                                           u64ReadSize,
                                                                                           pu32DataBuffer + u64BufferOffset / sizeof(uint32_t)));
    return u64ActualRead;
}

void xdma_service::fnCopyData2Buffer(size_t data2Copy)
{
    errno_t err = memcpy_s(reinterpret_cast<uint8_t*>(m_pu32DmaDataBuffer) + m_u64DmaBufferLen,  // 目标地址
                           m_u64DataLenBytes - m_u64DmaBufferLen,  // 剩余缓冲区大小
                           m_pu32DataBuffer,  // 源地·址
                           data2Copy);  // 拷贝的字节数
    if (err != 0) {
        cerr << "memcpy to dma all data buffer failed.";
    }

    // 刷新长度
    m_u64DmaBufferLen += data2Copy;
}

void xdma_service::fnSaveOriginData(uint32_t* pBuffer, size_t bufferSize, size_t blockSize, int s32Chan)
{
    // 打开文件，根据通道的轮次标志选择是覆盖写入还是追加写入
    ofstream outFile;
    // 新一轮数据读取的标识位
    bool bNewReadCycle = false;

    if (eCH0 == s32Chan) {
        bNewReadCycle = m_bNewReadCycleCh0;
    }
    else {
        bNewReadCycle = m_bNewReadCycleCh1;
    }

    if (bNewReadCycle) {
        // 新一轮读取，覆盖写入
        outFile.open(m_strFilePath.c_str(), ios::out | ios::binary | ios::trunc);
        if (!outFile) {
            cerr << "Error: Failed to open output file for writing." << endl;
            return;
        }
        // 刷新对应通道的标志位
        if (eCH0 == s32Chan) {
            m_bNewReadCycleCh0 = false;
        }
        else {
            m_bNewReadCycleCh1 = false;
        }
    }
    else {
        // 同一轮读取，追加模式写入
        outFile.open(m_strFilePath, ios::out | ios::binary | ios::app);
        if (!outFile) {
            cerr << "Error: Failed to open output file for appending." << endl;
            return;
        }
    }

    // 块偏移
    size_t u64BlockOffset = 0;

    BLOCK_HEADER_INFO_STRU *stBlockHeaderInfo;

    while (u64BlockOffset < bufferSize) {
        // 解析Block头
        stBlockHeaderInfo = reinterpret_cast<BLOCK_HEADER_INFO_STRU*>(reinterpret_cast<uint8_t*>(pBuffer) + u64BlockOffset);

        // 获取点类型
        int s32PointType = static_cast<int>(stBlockHeaderInfo->pointType);

        // 计算点的长度
//        int s32PointLength = stBlockHeaderInfo->pointLength[0] | (stBlockHeaderInfo->pointLength[1] << 8) | (stBlockHeaderInfo->pointLength[2] << 16);
        int s32PointLength = 16;

        // 输出Block信息
        cout << "Time Stamp: " << stBlockHeaderInfo->timeStamp << endl;
        cout << "Point Type: " << static_cast<int>(stBlockHeaderInfo->pointType) << endl;
        cout << "Point Length: " << s32PointLength << endl;
        cout << "Point Count: " << stBlockHeaderInfo->pointCount << endl;
        cout << "Wafer ID: " << stBlockHeaderInfo->waferID << endl;
        cout << "Block ID: " << stBlockHeaderInfo->blockID << endl;

        // 解析wafer点数据
        // 跳过块头
        size_t u64PointDataOffset = u64BlockOffset + sizeof(BLOCK_HEADER_INFO_STRU);

        for (uint32_t i = 0; i < stBlockHeaderInfo->pointCount; ++i) {
//            fnParsePointData(reinterpret_cast<uint8_t*>(pBuffer) + u64PointDataOffset);
            fnParseDataWrite2File(reinterpret_cast<uint8_t*>(pBuffer) + u64PointDataOffset, outFile);
            u64PointDataOffset += s32PointLength;
        }

        // Block Num成员变量赋值
        m_u64PointNum += stBlockHeaderInfo->pointCount;
        // 跳到下一个Block
        u64BlockOffset += blockSize;
    }
    // 关闭文件
    outFile.close();
}

// 解析每个PMT点的数据
void xdma_service::fnParsePointData(uint8_t* pPointData)
{
    // 解析PMT点数据
    PMT_POINT_DATA_STRU* stPMTPointData = reinterpret_cast<PMT_POINT_DATA_STRU*>(pPointData);

//    // 提取PMT点数据
//    uint32_t u32XCoord = stPMTPointData->xCoord;
//    uint32_t u32TCoord = stPMTPointData->tCoord;
//    uint32_t u32PmtData = stPMTPointData->pmtData;
//    uint32_t u32Attr = stPMTPointData->attr;
//
//    fnValidatePointData(u32TCoord, u32PmtData);
//    // 刷新暂存值
//    m_u32TCoordTmp = u32TCoord;
//    m_u32PMTDataTmp = u32PmtData;
}

void xdma_service::fnValidatePointData(uint32_t u32TCoord, uint32_t u32PMTData)
{
    // 校验TCoord是否递增
    if (u32TCoord <= m_u32TCoordTmp) {
        cerr << "T Coord Error!" << " Front t coord = " << dec << m_u32TCoordTmp << ", back t coord = " << dec << u32TCoord << endl;
    }

    // 校验pmtData的结构和数据
    uint32_t u32LastXX = (m_u32PMTDataTmp & 0x00FF0000) >> 16;
    uint32_t u32CurrentXX = (u32PMTData & 0x00FF0000) >> 16;
    if ((u32PMTData & 0xFF00FF00) != 0x04000500) {
        cerr << "PMT Data formatting error! Data:" << "0x" << hex << u32PMTData << endl;
    }
    if (u32CurrentXX <= u32LastXX) {
        cerr << "PMT Data Error!" << " Front pmt data = " << "0x" << hex << m_u32PMTDataTmp <<", back pmt data = " << "0x" << hex << u32PMTData << endl;
    }
}

void xdma_service::fnParseDataWrite2File(uint8_t *pPointData, std::ofstream &outFile)
{
    // 解析PMT点数据
    PMT_POINT_DATA_STRU* stPMTPointData = reinterpret_cast<PMT_POINT_DATA_STRU*>(pPointData);

    // 提取PMT点数据
//    uint32_t u32XCoord = stPMTPointData->xCoord;
//    uint32_t u32TCoord = stPMTPointData->tCoord;
//    uint32_t u32PmtData = stPMTPointData->pmtData;
//    uint32_t u32Attr = stPMTPointData->attr;
//
//    // 当前FPGA将两路数据合并在一起，分别提取
//    uint32_t u32Ch0PmtData = u32PmtData & 0xFFFF;
//    uint32_t u32Ch1PmtData = (u32PmtData >> 16) & 0xFFFF;

//    outFile << "attr = " << std::dec << stPMTPointData->attr << ","
//            << "xCoord = " << std::dec << stPMTPointData->xCoord << ", "
//            << "tCoord = " << std::dec << stPMTPointData->tCoord << ", "
//            << "CH0 pmt data = " << std::dec << u32Ch0PmtData << ", "
//            << "CH1 pmt data = " << std::dec << u32Ch1PmtData << endl;

//    fnValidatePointData(u32TCoord, u32PmtData);
//    // 刷新暂存值
//    m_u32TCoordTmp = u32TCoord;
//    m_u32PMTDataTmp = u32PmtData;

    // 数据写入文件，以文本形式
//    outFile << "reserved = " << std::dec << stPMTPointData->reserved << ","
//            << "attr = " << std::dec << stPMTPointData->attr << ","
//            << "xCoord = " << std::dec << stPMTPointData->xCoord << ", "
//            << "tCoord = " << std::dec << stPMTPointData->tCoord << ", "
//            << "CH0 pmt data = " << std::dec << stPMTPointData->pmtValueCh0 << ", "
//            << "CH1 pmt data = " << std::dec << stPMTPointData->pmtValueCh1 << ","
//            << "new ch1 = " << std::dec << stPMTPointData->vueCh1 << ","
//            << "new ch2 = " << std::dec << stPMTPointData->vueCh2 << ","
//            << "new ch3 = " << std::dec << stPMTPointData->vueCh3 << ","
//            << "new ch4 = " << std::dec << stPMTPointData->vueCh4 << ","
//            << "new ch5 = " << std::dec << stPMTPointData->vueCh5 << ","
//            << "new ch6 = " << std::dec << stPMTPointData->vueCh6 << ","
//            << "new ch7 = " << std::dec << stPMTPointData->vueCh7 << ","
//            << "new ch1 = " << std::dec << stPMTPointData->vueCh8 << ","
//            << "new ch1 = " << std::dec << stPMTPointData->vueCh9 << ","
//            << "new ch10 = " << std::dec << stPMTPointData->vueCh10 << ","
//            << "new ch11 = " << std::dec << stPMTPointData->vueCh11 << ","
//            << "new ch12 = " << std::dec << stPMTPointData->vueCh12 << ","
//            << "new ch13 = " << std::dec << stPMTPointData->vueCh13 << ","
//            << "new ch14 = " << std::dec << stPMTPointData->vueCh14 << ","
//            << "new ch15 = " << std::dec << stPMTPointData->vueCh15 << ","
//            << "new ch16 = " << std::dec << stPMTPointData->vueCh16 << ","
//            << "new ch17 = " << std::dec << stPMTPointData->vueCh17 << ","
//            << "new ch18 = " << std::dec << stPMTPointData->vueCh18 << ","
//            << "new ch19 = " << std::dec << stPMTPointData->vueCh19 << ","
//            << "new ch20 = " << std::dec << stPMTPointData->vueCh20 << ","
//            << "new ch21 = " << std::dec << stPMTPointData->vueCh21 << ","
//            << "new ch22 = " << std::dec << stPMTPointData->vueCh22 << ","
//            << "new ch23 = " << std::dec << stPMTPointData->vueCh23 << ","
//            << "new ch24 = " << std::dec << stPMTPointData->vueCh24 << ","
//            << "new ch25 = " << std::dec << stPMTPointData->vueCh25 << ","
//            << "new ch26 = " << std::dec << stPMTPointData->vueCh26 << ","
//            << "new ch27 = " << std::dec << stPMTPointData->vueCh27 << ","
//            << "new ch28 = " << std::dec << stPMTPointData->vueCh28 << ","
//            << "new ch29 = " << std::dec << stPMTPointData->vueCh29 << ","
//            << "new ch30 = " << std::dec << stPMTPointData->vueCh30 << ","
//            << "new ch31 = " << std::dec << stPMTPointData->vueCh31 << ","
//            << "new ch32 = " << std::dec << stPMTPointData->vueCh32 << std::endl;

outFile << "reserved = " << std::dec << stPMTPointData->reserved << ","
            << "attr = " << std::dec << stPMTPointData->attr << ","
            << "xCoord = " << std::dec << stPMTPointData->xCoord << ", "
            << "tCoord = " << std::dec << stPMTPointData->tCoord << ", "
            << "CH0 pmt data = " << std::dec << stPMTPointData->pmtValueCh0 << ", "
            << "CH1 pmt data = " << std::dec << stPMTPointData->pmtValueCh1 << endl;
}

int xdma_service::fnReadFile2Buffer()
{
    ifstream file(m_strOriginDataFilePath, ios::binary | ios::ate);
    if (!file.is_open()) {
        cerr << "Failed to open file " << m_strOriginDataFilePath << endl;
        return ERROR_RET;
    }

    // 获取文件大小
    streamsize fileSize = file.tellg();
    file.seekg(0, ios::beg);
    size_t bufferSize = fileSize / sizeof(uint32_t);

    // 数据缓冲区
    uint32_t *pBuffer = nullptr;
    pBuffer = new uint32_t[bufferSize];

    if (!file.read(reinterpret_cast<char*>(pBuffer), fileSize)) {
        cerr << "Failed to read file" << endl;
        delete[] pBuffer;
        file.close();
        return ERROR_RET;
    }

//    fnSaveOriginData(pBuffer, bufferSize, 32768, 0);
    fnSaveParseData(pBuffer, bufferSize);

    file.close();
    delete[] pBuffer;

    return SUCCESS_RET;
}

void xdma_service::fnSaveParseData(uint32_t *pBuffer, size_t bufferSize)
{
    ofstream outFile;
    outFile.open(m_strFilePath.c_str(), ios::out | ios::binary | ios::trunc);
    if (!outFile) {
        cerr << "Error: Failed to open output file for writing." << endl;
        return;
    }
    // 块偏移
    size_t u64BlockOffset = 0;
    BLOCK_HEADER_INFO_STRU *stBlockHeaderInfo;
    while (u64BlockOffset < bufferSize) {
        // 解析Block头
        stBlockHeaderInfo = reinterpret_cast<BLOCK_HEADER_INFO_STRU*>(reinterpret_cast<uint8_t*>(pBuffer) + u64BlockOffset);

        // 获取点类型
        int s32PointType = static_cast<int>(stBlockHeaderInfo->pointType);

        // 计算点的长度
        int s32PointLength = 16;

        // 输出Block信息
        cout << "Time Stamp: " << stBlockHeaderInfo->timeStamp << endl;
        cout << "Point Type: " << static_cast<int>(stBlockHeaderInfo->pointType) << endl;
        cout << "Point Length: " << s32PointLength << endl;
        cout << "Point Count: " << stBlockHeaderInfo->pointCount << endl;
        cout << "Wafer ID: " << stBlockHeaderInfo->waferID << endl;
        cout << "Block ID: " << stBlockHeaderInfo->blockID << endl;

        // 解析wafer点数据
        // 跳过块头
        size_t u64PointDataOffset = u64BlockOffset + sizeof(BLOCK_HEADER_INFO_STRU);

        for (uint32_t i = 0; i < stBlockHeaderInfo->pointCount; ++i) {
            fnParseDataWrite2File(reinterpret_cast<uint8_t*>(pBuffer) + u64PointDataOffset, outFile);
            u64PointDataOffset += s32PointLength;
        }

        // 跳到下一个Block
        u64BlockOffset += (4 * 32768);
    }
    // 关闭文件
    outFile.close();
}

int xdma_service::fnReadRegister(uint32_t u32Addr, uint32_t &u32Data)
{
    xdma_device::Instance().fnSetDevHandle(eUser);
    u32Data = xdma_device::Instance().fnReadRegValue(static_cast<long>(u32Addr));
    return 0;
}

int xdma_service::fnWriteRegister(uint32_t u32Addr, uint32_t u32Data)
{
    xdma_device::Instance().fnSetDevHandle(eUser);
    xdma_device::Instance().fnWriteRegValue(static_cast<long>(u32Addr), u32Data);
    return 0;
}