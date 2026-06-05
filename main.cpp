//
// Created by fanshuhua on 2026/6/4.
//

#include "main.h"

#include "CCL/CCL.h"


void cclOnDllLoad()
{
    cclPrintf("dll is Load...");
}

void OnMeasurementPreStart()
{
    cclPrintf("Measurement is about to start...");
}

void OnMeasurementStart()
{
    cclPrintf("Measurement is about to start...");
}