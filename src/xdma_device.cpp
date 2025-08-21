//
// Created by xingrui.huang on 2024/7/19.
//

#include "../include/xdma_device.h"
#include "../include/CommonDefine.h"

xdma_device::xdma_device()
{
    m_hHandle = INVALID_HANDLE_VALUE;
    m_hUser = INVALID_HANDLE_VALUE;
    m_hC2H = INVALID_HANDLE_VALUE;
    //m_hH2C = INVALID_HANDLE_VALUE;
    m_hEvent = INVALID_HANDLE_VALUE;
}

xdma_device::~xdma_device()
{
    if (m_hUser != INVALID_HANDLE_VALUE) {
        CloseHandle(m_hUser);
    }

    if (m_hC2H != INVALID_HANDLE_VALUE) {
        CloseHandle(m_hC2H);
    }

    //if (m_hH2C != INVALID_HANDLE_VALUE) {
    //	CloseHandle(m_hH2C);
    //}

    if (m_hEvent != INVALID_HANDLE_VALUE) {
        CloseHandle(m_hEvent);
    }
}
// 初始化XDMA设备
void xdma_device::fnDevInit(const string& strDevPath)
{
    using namespace std::string_literals;
    string strUserPath = strDevPath + "\\user";
    string strC2HPath = strDevPath + "\\c2h_0";
    string strH2CPath = strDevPath + "\\h2c_0";
    string strEventPath = strDevPath + "\\event_0";

    // user
    m_hUser = CreateFile(strUserPath.c_str(), GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (m_hUser == INVALID_HANDLE_VALUE) {
        cout << "user failed" << endl;
        throw runtime_error("CreateFile failed: " + to_string(GetLastError()));
    }

    // c2h通道
    m_hC2H = CreateFile(strC2HPath.c_str(), GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (m_hC2H == INVALID_HANDLE_VALUE) {
        cout << "c2h failed." << endl;
        throw runtime_error("CreateFile failed: " + to_string(GetLastError()));
    }

    // h2c通道
    //m_hH2C = CreateFile(strH2CPath.c_str(), GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    //if (m_hH2C == INVALID_HANDLE_VALUE) {
    //	throw runtime_error("CreateFile failed: " + to_string(GetLastError()));
    //}

    // event_0通道
    m_hEvent = CreateFile(strEventPath.c_str(), GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (m_hEvent == INVALID_HANDLE_VALUE) {
        throw runtime_error("CreateFile failed: " + to_string(GetLastError()));
    }

}

// 读寄存器
uint32_t xdma_device::fnReadRegValue(long addr)
{
    uint32_t value = 0;
    DWORD num_bytes_read;
    if (INVALID_SET_FILE_POINTER == SetFilePointer(m_hHandle, addr, NULL, FILE_BEGIN)) {
        throw runtime_error("SetFilePointer failed: " + std::to_string(GetLastError()));
    }
    if (!ReadFile(m_hHandle, (LPVOID)&value, 4, (LPDWORD)&num_bytes_read, NULL)) {
        throw runtime_error("ReadFile failed:" + std::to_string(GetLastError()));
    }
    if (num_bytes_read != sizeof(value)) {
        throw std::runtime_error("ReadFile read incorrect number of bytes");
    }
    return value;
}

// 写寄存器
void xdma_device::fnWriteRegValue(long addr, uint32_t value)
{
    try {
        cout << "Address = " << "0x" << hex << addr << " Value = " << "0x" << hex << value << endl;
        DWORD num_bytes_write;
        if (INVALID_SET_FILE_POINTER == SetFilePointer(m_hHandle, addr, NULL, FILE_BEGIN)) {
            throw runtime_error("SetFilePointer failed: " + to_string(GetLastError()));
        }
        if (!WriteFile(m_hHandle, (LPCVOID)&value, 4, (LPDWORD)&num_bytes_write, NULL)) {
            throw runtime_error("WriteFile failed: " + to_string(GetLastError()));
        }
        // 检查是否写入了期望的字节数
        if (num_bytes_write != sizeof(value)) {
            throw std::runtime_error("WriteFile wrote incorrect number of bytes");
        }
        //Sleep(1);
    }
    catch (const std::exception& ex) {
        cerr << "Error in fnWriteRegValue: " << ex.what() << endl;
    }
}

// 读块内存
void xdma_device::fnReadBlock(long addr, size_t size, void* buffer)
{
    DWORD num_bytes_read = 0;
    if (INVALID_SET_FILE_POINTER == SetFilePointer(m_hHandle, addr, NULL, FILE_BEGIN)) {
        throw runtime_error("SetFilePointer failed: " + std::to_string(GetLastError()));
    }
    if (!ReadFile(m_hHandle, buffer, (DWORD)size, &num_bytes_read, NULL)) {
        throw runtime_error("ReadFile failed:" + to_string(GetLastError()));
    }
    if (num_bytes_read != size) {
        throw std::runtime_error("ReadFile did not read the expected number of bytes.");
    }
}

// 读C2H块内存
void xdma_device::fnReadBlockC2H(long addr, size_t size, void* buffer)
{
    DWORD num_bytes_read = 0;
    if (INVALID_SET_FILE_POINTER == SetFilePointer(m_hC2H, addr, NULL, FILE_BEGIN)) {
        throw runtime_error("SetFilePointer failed: " + std::to_string(GetLastError()));
    }
    if (!ReadFile(m_hC2H, buffer, (DWORD)size, &num_bytes_read, NULL)) {
        throw runtime_error("ReadFile failed:" + to_string(GetLastError()));
    }
    if (num_bytes_read < size) {
        // 说明设备中的数据已经读完，可以正常返回
        std::cerr << "Expected to read " << size << " bytes, but only read " << num_bytes_read << " bytes." << std::endl;
    }
}

// 读C2H的块内存，返回实际读取的字节数
DWORD xdma_device::fnReadBlockRetByte(uint64_t u64Addr, size_t size, void* buffer)
{
    DWORD num_bytes_read = 0;
    LARGE_INTEGER li = { 0 };

    li.QuadPart = u64Addr;

    if (INVALID_SET_FILE_POINTER == SetFilePointer(m_hC2H, li.LowPart, &li.HighPart, FILE_BEGIN)) {
        DWORD error_code = GetLastError();
        std::cerr << "SetFilePointer failed: " << error_code << std::endl;
        if (error_code == ERROR_INVALID_MINALLOCSIZE) {
            std::cerr << "ERROR_INVALID_MINALLOCSIZE: Address out of range" << std::endl;
        }
        throw std::runtime_error("SetFilePointer failed with error code: " + std::to_string(error_code));
    }
    if (!ReadFile(m_hC2H, buffer, (DWORD)size, &num_bytes_read, NULL)) {
        DWORD error_code = GetLastError();
        std::cerr << "ReadFile failed: " << error_code << std::endl;
        throw std::runtime_error("ReadFile failed with error code: " + std::to_string(error_code));
    }
    if (num_bytes_read < size) {
        std::cerr << "Expected to read " << size << " bytes, but only read " << num_bytes_read << " bytes." << std::endl;
        // 说明设备中的数据已经读完，可以正常返回，不再抛出异常
    }
    return num_bytes_read;
}

// 写块内存
void xdma_device::fnWriteBlock(long addr, size_t size, const void* buffer)
{
    cout << "Write block addr = " << "0x" << hex << addr << endl;

    DWORD num_bytes_written = 0;
    if (INVALID_SET_FILE_POINTER == SetFilePointer(m_hHandle, addr, NULL, FILE_BEGIN)) {
        throw runtime_error("SetFilePointer failed: " + to_string(GetLastError()));
    }
    if (!WriteFile(m_hHandle, buffer, (DWORD)size, &num_bytes_written, NULL)) {
        throw runtime_error("WriteFile failed: " + to_string(GetLastError()));
    }
    if (num_bytes_written != size) {
        throw runtime_error("WriteFile did not write the expected number of bytes. Expected: " + to_string(size) + ", Written: " + to_string(num_bytes_written));
    }
}

// 循环根据指定块大小读数据
int xdma_device::fnReadWithSize(void* buffer, long address, size_t size, size_t block_size)
{
    size_t bytes_remaining = size;
    unsigned long num_bytes_read;

    cout << "Run in fnReadWithSize." << endl;
    cout << "address = " << address << " " << "bufferSize = " << size << " " << "block_size = " << block_size << endl;

    if (INVALID_SET_FILE_POINTER == SetFilePointer(m_hHandle, address, NULL, FILE_BEGIN)) {
        cout << "SetFilePointer failed: " + std::to_string(GetLastError()) << endl;
        return -1;
    }
    cout << "Set file point successfully." << endl;
    cout << "Read data from devoce start." << endl;

    try
    {
        while (bytes_remaining > 0) {
            cout << "Read data from device." << endl;
            const size_t offset = size - bytes_remaining;
            const size_t bytes_to_read = bytes_remaining < block_size ? bytes_remaining : block_size;
            if (!ReadFile(m_hC2H, reinterpret_cast<char*>(buffer) + offset, static_cast<DWORD>(bytes_to_read), &num_bytes_read, NULL)) {
                throw runtime_error("Failed to read from device with block size: " + to_string(GetLastError()));
            }

            // 检查是否成功读取数据
            if (num_bytes_read <= 0) {
                cout << "num_bytes_read is zero or less." << endl;
                throw runtime_error("Failed to read from file: bytes_read is zero");
            }

            cout << "Read " << num_bytes_read << " bytes from device." << endl;
            bytes_remaining -= num_bytes_read;
        }
    }
    catch (const std::exception& e)
    {
        cout << e.what() << endl;
        return -1;
    }

    cout << "Read data from device end." << endl;

    return 0;
}

void xdma_device::fnSetDevHandle(int s32Num)
{
    switch (s32Num)
    {
        case eUser:
            m_hHandle = m_hUser;
            break;
        case eC2H:
            m_hHandle = m_hC2H;
            break;
        case eEvent:
            m_hHandle = m_hEvent;
            break;
        default:
            cout << "Handle num invalid" << endl;
            break;
    }
}