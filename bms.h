#ifndef BMS_H
#define BMS_H

#define TOTAL_CELLS 4

#define MAX_CELL_VOLTAGE 4.2
#define MIN_CELL_VOLTAGE 3.0

#define MAX_TEMPERATURE 60.0

#define BALANCE_THRESHOLD 0.05

extern float cellVoltage[TOTAL_CELLS];
extern float temperature;

void Monitor_Cell_Voltage();
void Monitor_Temperature();
void Cell_Balancing();
float Calculate_SOC(float avgVoltage);

#endif