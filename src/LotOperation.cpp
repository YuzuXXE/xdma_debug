//
// Created by xingrui.huang on 2024/11/13.
//

#include "../include/LotOperation.h"
#include <iostream>

LotOperation::LotOperation() {}

LotOperation::~LotOperation()
=default;

void LotOperation::GetLotInfo(LotInfo *pLotInfo)
{
    m_lotInfo = pLotInfo;
    int index = m_lotInfo->index;
    int loopTimes = m_lotInfo->loopTimes;
    int loopType = m_lotInfo->loopType;
    std::cout << "index = " << index << std::endl;
    std::cout << "loopTimes = " << loopTimes << std::endl;
    std::cout << "loopType = " << loopType << std::endl;
}

void LotOperation::GetE1DataInfo(E1DataInfo &e1DataInfo)
{
    e1DataInfo.dataLenBytes[0] = 123456;
    e1DataInfo.dataLenBytes[1] = 654321;
    e1DataInfo.blockNum[0] = 123;
    e1DataInfo.blockNum[1] = 456;
}