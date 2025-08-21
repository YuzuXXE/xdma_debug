#include <iostream>
#include "../include/xdma_service.h"
#include "../include/CommonDefine.h"
#include "../include/LotOperation.h"
using namespace std;

int main() {
    std::cout << "Hello, World!" << std::endl;
    // 软件编译时间
    cout << "Software Compilation Time: " << __DATE__ << ", " << __TIME__ << endl;

    xdma_service& service = xdma_service::Instance();
    // 启动XDMA service
    if (SUCCESS_RET != service.fnXdmaMainService()) {
        std::cout << "Start XDMA Service failed." << std::endl;
        return ERROR_RET;
    }

    string strScpiCmd;
    while (true) {
        cout << "Enter command (write addr value / read addr / exit): ";
        if (!getline(cin, strScpiCmd)) {
            break; // EOF 或输入错误
        }

        if (strScpiCmd.empty()) {
            continue; // 空输入忽略
        }

        if (strScpiCmd == "exit") {
            cout << "Exiting program..." << endl;
            break;
        }

        stringstream ss(strScpiCmd);
        string cmd;
        ss >> cmd;

        if (cmd == "write") {
            string addrStr, dataStr;
            ss >> addrStr >> dataStr;
            if (addrStr.empty() || dataStr.empty()) {
                cout << "Invalid write command format. Usage: write 0xADDR 0xVALUE" << endl;
                continue;
            }
            unsigned int addr = stoul(addrStr, nullptr, 16);
            unsigned int data = stoul(dataStr, nullptr, 16);

            if (SUCCESS_RET == service.fnWriteRegister(addr, data)) {
                cout << "Write completed: addr="
                     << "0x" << hex << uppercase << addr
                     << " value=" << "0x" << data << dec << endl;
            } else {
                cout << "Write failed." << endl;
            }
        }
        else if (cmd == "read") {
            string addrStr;
            ss >> addrStr;
            if (addrStr.empty()) {
                cout << "Invalid read command format. Usage: read 0xADDR" << endl;
                continue;
            }
            unsigned int addr = stoul(addrStr, nullptr, 16);
            unsigned int data = 0;

            if (SUCCESS_RET == service.fnReadRegister(addr, data)) {
                cout << "Read completed: addr="
                     << "0x" << hex << uppercase << addr
                     << " value=" << "0x" << data << dec << endl;
            } else {
                cout << "Read failed." << endl;
            }
        }
        else {
            cout << "Unknown command: " << cmd << endl;
        }
    }

    return SUCCESS_RET;

/*    if(SUCCESS_RET != service.fnTestMain()) {
        cerr << "Test main error" << endl;
        return ERROR_RET;
    }*/

//    E1DataInfo e1DataInfo;
//    LotOperation::Instance().GetE1DataInfo(e1DataInfo);
//    cout << e1DataInfo.dataLenBytes[0] << " " << e1DataInfo.dataLenBytes[1]
//    << " " << e1DataInfo.blockNum[0] << " " << e1DataInfo.blockNum[1] << endl;

/*    cout << "size = " << sizeof(NEW_PMT_POINT_DATA_STRU) << endl;*/

}
