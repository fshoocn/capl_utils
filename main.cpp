//
// Created by fanshuhua on 2026/6/4.
//

#include "main.h"

#include "CCL/CCL.h"
#include "CCL/CCL_Internal.h"
#include "src/utils/event_dispatcher.h"


void cclOnDllLoad()
{
    dispatchEvent(AppEvent::DllLoaded);
    cclSetDllUnloadHandler([] {
        dispatchEvent(AppEvent::DllUnload);
    });
    cclSetMeasurementPreStartHandler(OnMeasurementPreStart);
    cclSetMeasurementStartHandler(OnMeasurementStart);
    // cclSetMeasurementStopHandler();
}

void OnMeasurementPreStart()
{
    dispatchEvent(AppEvent::MeasurementPreStart);
    for (int32_t i = 1; i <= 32; i++) {
        VIACan* vCan = CANalyzerCANoeCLibrary::cclGetCanBus(i);
        if (vCan == nullptr) {
            continue;
        }
        cclCanSetMessageHandler(i,CCL_CAN_ALLMESSAGES,[](cclCanMessage * msg) {
            dispatchEvent(AppEvent::CanMessageReceived, msg);
        });

    }
}

void OnMeasurementStart()
{
    dispatchEvent(AppEvent::MeasurementStart);
}