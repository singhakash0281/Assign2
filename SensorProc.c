#include "SensorProc.h"
#include <stdio.h>

#define MAX_PULSE_COUNT 200
#define MAX_ACCELERATOR 100
#define CONST_PULSE_LIMIT 200

static SensorProc_Interface_t SensorProc_Data;


static uint8_t prevPulse_FR = 0;
static uint8_t prevPulse_FL = 0;
static uint8_t prevPulse_RR = 0;
static uint8_t prevPulse_RL = 0;

static uint16_t pulseConstCounter = 0;



static bool ValidatePulseCount(int value)
{
    return (value >= 0 && value <= MAX_PULSE_COUNT);
}

/* Helper function for accelerator validation */
static bool ValidateAccelerator(int value)
{
    return (value >= 0 && value <= MAX_ACCELERATOR);
}

/* Helper function for brake validation */
static bool ValidateBrake(int value)
{
    return (value == 0 || value == 1);
}

/* Read inputs from user */
void SensorProc_ReadInputs(void)
{
    int inputValue;

    printf("\nEnter Pulse Count FR: ");
    scanf("%d", &inputValue);
    SensorProc_Data.PulseCnt_FR_valid = ValidatePulseCount(inputValue);
    if (SensorProc_Data.PulseCnt_FR_valid)
    {
        SensorProc_Data.PulseCnt_FR = (uint8_t)inputValue;
    }

    printf("Enter Pulse Count FL: ");
    scanf("%d", &inputValue);
    SensorProc_Data.PulseCnt_FL_valid = ValidatePulseCount(inputValue);
    if (SensorProc_Data.PulseCnt_FL_valid)
    {
        SensorProc_Data.PulseCnt_FL = (uint8_t)inputValue;
    }

    printf("Enter Pulse Count RR: ");
    scanf("%d", &inputValue);
    SensorProc_Data.PulseCnt_RR_valid = ValidatePulseCount(inputValue);
    if (SensorProc_Data.PulseCnt_RR_valid)
    {
        SensorProc_Data.PulseCnt_RR = (uint8_t)inputValue;
    }

    printf("Enter Pulse Count RL: ");
    scanf("%d", &inputValue);
    SensorProc_Data.PulseCnt_RL_valid = ValidatePulseCount(inputValue);
    if (SensorProc_Data.PulseCnt_RL_valid)
    {
        SensorProc_Data.PulseCnt_RL = (uint8_t)inputValue;
    }

    printf("Enter Accelerator (0-100): ");
    scanf("%d", &inputValue);
    SensorProc_Data.AccPedalStatus_valid = ValidateAccelerator(inputValue);
    if (SensorProc_Data.AccPedalStatus_valid)
    {
        SensorProc_Data.AccPedalStatus = (uint8_t)inputValue;
    }

    printf("Enter Brake (0=RELEASED, 1=PRESSED): ");
    scanf("%d", &inputValue);
    SensorProc_Data.BrkPedalStatus_valid = ValidateBrake(inputValue);
    if (SensorProc_Data.BrkPedalStatus_valid)
    {
        SensorProc_Data.BrkPedalStatus = (BrkPedalStatus_t)inputValue;
    }
}


void SensorProc_Init(void)
{
    pulseConstCounter = 0;
}


void SensorProc_Run(void)
{
    

    if (SensorProc_Data.AccPedalStatus > 0)
    {
        if (SensorProc_Data.PulseCnt_FR == prevPulse_FR &&
            SensorProc_Data.PulseCnt_FL == prevPulse_FL &&
            SensorProc_Data.PulseCnt_RR == prevPulse_RR &&
            SensorProc_Data.PulseCnt_RL == prevPulse_RL)
        {
            pulseConstCounter++;

            if (pulseConstCounter >= CONST_PULSE_LIMIT)
            {
                SensorProc_Data.AccPedalStatus_valid = false;
            }
        }
        else
        {
            pulseConstCounter = 0;
        }
    }
    else
    {
        pulseConstCounter = 0;
    }

    prevPulse_FR = SensorProc_Data.PulseCnt_FR;
    prevPulse_FL = SensorProc_Data.PulseCnt_FL;
    prevPulse_RR = SensorProc_Data.PulseCnt_RR;
    prevPulse_RL = SensorProc_Data.PulseCnt_RL;
}


/* -------- Getter Functions -------- */

uint8_t SensorProc_Get_PulseCnt_FR(void)
{
    return SensorProc_Data.PulseCnt_FR;
}

bool SensorProc_Get_PulseCnt_FR_valid(void)
{
    return SensorProc_Data.PulseCnt_FR_valid;
}

uint8_t SensorProc_Get_PulseCnt_FL(void)
{
    return SensorProc_Data.PulseCnt_FL;
}

bool SensorProc_Get_PulseCnt_FL_valid(void)
{
    return SensorProc_Data.PulseCnt_FL_valid;
}

uint8_t SensorProc_Get_PulseCnt_RR(void)
{
    return SensorProc_Data.PulseCnt_RR;
}

bool SensorProc_Get_PulseCnt_RR_valid(void)
{
    return SensorProc_Data.PulseCnt_RR_valid;
}

uint8_t SensorProc_Get_PulseCnt_RL(void)
{
    return SensorProc_Data.PulseCnt_RL;
}

bool SensorProc_Get_PulseCnt_RL_valid(void)
{
    return SensorProc_Data.PulseCnt_RL_valid;
}

uint8_t SensorProc_Get_AccPedalStatus(void)
{
    return SensorProc_Data.AccPedalStatus;
}

bool SensorProc_Get_AccPedalStatus_valid(void)
{
    return SensorProc_Data.AccPedalStatus_valid;
}

BrkPedalStatus_t SensorProc_Get_BrkPedalStatus(void)
{
    return SensorProc_Data.BrkPedalStatus;
}

bool SensorProc_Get_BrkPedalStatus_valid(void)
{
    return SensorProc_Data.BrkPedalStatus_valid;
}