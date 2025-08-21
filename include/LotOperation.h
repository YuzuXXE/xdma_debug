//
// Created by xingrui.huang on 2024/11/13.
//

#ifndef XDMA_TEST_LOTOPERATION_H
#define XDMA_TEST_LOTOPERATION_H


#include "CommonDefine.h"

class LotOperation
{
public:
    static LotOperation &Instance() {
        static LotOperation thisInstance;
        return thisInstance;
    }

    void GetLotInfo(LotInfo *pLotInfo);
    void GetE1DataInfo(E1DataInfo &e1DataInfo);

private:
    LotOperation();
    ~LotOperation();

    LotInfo *m_lotInfo;

};

#endif //XDMA_TEST_LOTOPERATION_H
