#include <stdio.h>
#include "can.h"

void CAN_Transmit(CAN_Message msg)
{
    printf("\n========== CAN DATA ==========\n");

    printf("Voltage     : %.2f V\n", msg.voltage);
    printf("Current     : %.2f A\n", msg.current);
    printf("Temperature : %.2f C\n", msg.temperature);
    printf("Fault       : %d\n", msg.fault);

    printf("==============================\n");
}