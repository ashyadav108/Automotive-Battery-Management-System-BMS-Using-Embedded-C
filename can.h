#ifndef CAN_H
#define CAN_H

typedef struct
{
    float voltage;
    float current;
    float temperature;
    int fault;

} CAN_Message;

void CAN_Transmit(CAN_Message msg);

#endif