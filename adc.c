#include "adc.h"

float Read_ADC(int channel)
{
    switch (channel)
    {
    case 0:
        return 4.10;
    case 1:
        return 4.18;
    case 2:
        return 4.05;
    case 3:
        return 4.20;
    case 4:
        return 35.5;

    default:
        return 0;
    }
}