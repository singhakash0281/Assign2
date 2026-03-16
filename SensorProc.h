#ifndef SENSORPROC_H
#define SENSORPROC_H

#include <stdint.h>
#include <stdbool.h>



typedef enum
{
    RELEASED = 0,
    PRESSED  = 1

} BrkPedalStatus_t;



typedef struct
{
    uint8_t PulseCnt_FR;          
    bool    PulseCnt_FR_valid;

    uint8_t PulseCnt_FL;          
    bool    PulseCnt_FL_valid;

    uint8_t PulseCnt_RR;        
    bool    PulseCnt_RR_valid;

    uint8_t PulseCnt_RL;          
    bool    PulseCnt_RL_valid;

    BrkPedalStatus_t BrkPedalStatus;
    bool             BrkPedalStatus_valid;

   
    uint8_t AccPedalStatus;     
    bool    AccPedalStatus_valid;

} SensorProc_Interface_t;



void SensorProc_Init(void);


void SensorProc_Run(void);
void SensorProc_ReadInputs(void);



uint8_t SensorProc_Get_PulseCnt_FR(void);
bool    SensorProc_Get_PulseCnt_FR_valid(void);

uint8_t SensorProc_Get_PulseCnt_FL(void);
bool    SensorProc_Get_PulseCnt_FL_valid(void);


uint8_t SensorProc_Get_PulseCnt_RR(void);
bool    SensorProc_Get_PulseCnt_RR_valid(void);


uint8_t SensorProc_Get_PulseCnt_RL(void);
bool    SensorProc_Get_PulseCnt_RL_valid(void);


BrkPedalStatus_t SensorProc_Get_BrkPedalStatus(void);
bool             SensorProc_Get_BrkPedalStatus_valid(void);


uint8_t SensorProc_Get_AccPedalStatus(void);
bool    SensorProc_Get_AccPedalStatus_valid(void);



#endif