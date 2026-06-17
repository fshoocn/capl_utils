#pragma once

#include "VIA.h"
#include "VIA_CAN.h"

namespace CANalyzerCANoeCLibrary
{
    // 获取指定通道的 CAN 总线对象
    VIACan* cclGetCanBus(uint8_t channel);

    VIAService* cclGetVIAService();

}

