#include "VehCalc.h"
#include "SensorProc.h"

static VehCalc_Interface_t VehCalc_Data;

void VehCalc_Init(void)
{
    VehCalc_Data.VehicleSpeed = 0U;
    VehCalc_Data.VehicleSpeed_valid = false;

    VehCalc_Data.VehicleDir = VEH_DIR_STOP;
    VehCalc_Data.VehicleDir_valid = false;
}

void VehCalc_Run(void)
{
    uint8_t fr = SensorProc_Get_PulseCnt_FR();
    uint8_t fl = SensorProc_Get_PulseCnt_FL();
    uint8_t rr = SensorProc_Get_PulseCnt_RR();
    uint8_t rl = SensorProc_Get_PulseCnt_RL();

    bool fr_valid = SensorProc_Get_PulseCnt_FR_valid();
    bool fl_valid = SensorProc_Get_PulseCnt_FL_valid();
    bool rr_valid = SensorProc_Get_PulseCnt_RR_valid();
    bool rl_valid = SensorProc_Get_PulseCnt_RL_valid();

    BrkPedalStatus_t brake = SensorProc_Get_BrkPedalStatus();
    uint8_t accel = SensorProc_Get_AccPedalStatus();
    bool accel_valid = SensorProc_Get_AccPedalStatus_valid();

    /* First, check if all sensor pulses are valid */
    if (fr_valid && fl_valid && rr_valid && rl_valid && accel_valid)
    {
      
        if ((fr == 0U) && (fl == 0U) && (rr == 0U) && (rl == 0U) &&
            (brake == RELEASED) && (accel > 0U))
        {
            VehCalc_Data.VehicleSpeed = 0U;
            VehCalc_Data.VehicleSpeed_valid = false;

            VehCalc_Data.VehicleDir = VEH_DIR_STOP;
            VehCalc_Data.VehicleDir_valid = false;
            return;  
        }

        uint16_t front_max = (fr > fl) ? fr : fl;
        uint16_t rear_max  = (rr > rl) ? rr : rl;
        uint16_t selected_pulse;

        if (front_max > rear_max)
        {
            selected_pulse = (fr < fl) ? fr : fl;  // min of front wheels
        }
        else
        {
            selected_pulse = (rr < rl) ? rr : rl;  // min of rear wheels
        }

        /* Speed calculation */
        VehCalc_Data.VehicleSpeed = (uint16_t)((selected_pulse * 250U) / 200U);
        VehCalc_Data.VehicleSpeed_valid = true;

        /* Direction logic */
        if (VehCalc_Data.VehicleSpeed == 0U)
        {
            VehCalc_Data.VehicleDir = VEH_DIR_STOP;
        }
        else
        {
            VehCalc_Data.VehicleDir = VEH_DIR_MOVING;
        }

        VehCalc_Data.VehicleDir_valid = true;
    }
    else
    {
        /* Sensor invalid → mark outputs invalid */
        VehCalc_Data.VehicleSpeed = 0U;
        VehCalc_Data.VehicleSpeed_valid = false;

        VehCalc_Data.VehicleDir = VEH_DIR_STOP;
        VehCalc_Data.VehicleDir_valid = false;
    }
}

uint16_t VehCalc_Get_VehicleSpeed(void)
{
    return VehCalc_Data.VehicleSpeed;
}

bool VehCalc_Get_VehicleSpeed_valid(void)
{
    return VehCalc_Data.VehicleSpeed_valid;
}

VehicleDir_t VehCalc_Get_VehicleDir(void)
{
    return VehCalc_Data.VehicleDir;
}

bool VehCalc_Get_VehicleDir_valid(void)
{
    return VehCalc_Data.VehicleDir_valid;
}