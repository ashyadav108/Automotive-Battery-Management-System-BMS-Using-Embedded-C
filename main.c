#include <stdio.h>

#include "bms.h"
#include "can.h"

extern int faultFlag;

int main()
{
    CAN_Message batteryData;

    printf("========== BMS START ==========\n\n");

    Monitor_Cell_Voltage();

    Monitor_Temperature();

    Cell_Balancing();

    float totalVoltage = 0;

    for (int i = 0; i < TOTAL_CELLS; i++)
    {
        totalVoltage += cellVoltage[i];
    }

    float avgVoltage = totalVoltage / TOTAL_CELLS;

    float soc = Calculate_SOC(avgVoltage);

    printf("\nBattery SOC = %.2f %%\n", soc);

    batteryData.voltage = totalVoltage;

    batteryData.current = 12.5;

    batteryData.temperature = temperature;

    batteryData.fault = faultFlag;

    CAN_Transmit(batteryData);

    printf("\n========== BMS END ==========\n");

    return 0;
}