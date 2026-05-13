#include <stdio.h>
#include "bms.h"
#include "adc.h"

float cellVoltage[TOTAL_CELLS];

float temperature;

int faultFlag = 0;

void Monitor_Cell_Voltage()
{
    for (int i = 0; i < TOTAL_CELLS; i++)
    {
        cellVoltage[i] = Read_ADC(i);

        printf("Cell %d Voltage = %.2f V\n", i + 1, cellVoltage[i]);

        if (cellVoltage[i] > MAX_CELL_VOLTAGE)
        {
            printf("Over Voltage Fault at Cell %d\n", i + 1);

            faultFlag = 1;
        }

        if (cellVoltage[i] < MIN_CELL_VOLTAGE)
        {
            printf("Under Voltage Fault at Cell %d\n", i + 1);

            faultFlag = 1;
        }
    }
}

void Monitor_Temperature()
{
    temperature = Read_ADC(4);

    printf("\nTemperature = %.2f C\n", temperature);

    if (temperature > MAX_TEMPERATURE)
    {
        printf("Over Temperature Fault\n");

        faultFlag = 1;
    }
}

void Cell_Balancing()
{
    float highest = cellVoltage[0];

    float lowest = cellVoltage[0];

    for (int i = 1; i < TOTAL_CELLS; i++)
    {
        if (cellVoltage[i] > highest)
        {
            highest = cellVoltage[i];
        }

        if (cellVoltage[i] < lowest)
        {
            lowest = cellVoltage[i];
        }
    }

    if ((highest - lowest) > BALANCE_THRESHOLD)
    {
        printf("\nBalancing Activated\n");

        for (int i = 0; i < TOTAL_CELLS; i++)
        {
            if (cellVoltage[i] == highest)
            {
                printf("Discharging Cell %d\n", i + 1);
            }
        }
    }
}

float Calculate_SOC(float avgVoltage)
{
    float soc;

    soc = ((avgVoltage - 3.0) / (4.2 - 3.0)) * 100;

    if (soc > 100)
    {
        soc = 100;
    }

    if (soc < 0)
    {
        soc = 0;
    }

    return soc;
}