#include "SensorProc.h"
#include "VehCalc.h"
#include <stdio.h>
#include <unistd.h>

int main(void)
{
    SensorProc_Init();
    VehCalc_Init();

    while (1)
    {
        SensorProc_ReadInputs();

        SensorProc_Run();
        VehCalc_Run();

        printf("\n Sensor Data \n");

        if (SensorProc_Get_PulseCnt_FR_valid())
            printf("FR Pulse: %u\n", SensorProc_Get_PulseCnt_FR());
        else
            printf("FR Pulse: INVALID\n");

        if (SensorProc_Get_PulseCnt_FL_valid())
            printf("FL Pulse: %u\n", SensorProc_Get_PulseCnt_FL());
        else
            printf("FL Pulse: INVALID\n");

        if (SensorProc_Get_PulseCnt_RR_valid())
            printf("RR Pulse: %u\n", SensorProc_Get_PulseCnt_RR());
        else
            printf("RR Pulse: INVALID\n");

        if (SensorProc_Get_PulseCnt_RL_valid())
            printf("RL Pulse: %u\n", SensorProc_Get_PulseCnt_RL());
        else
            printf("RL Pulse: INVALID\n");

        if (SensorProc_Get_AccPedalStatus_valid())
            printf("Accelerator: %u\n", SensorProc_Get_AccPedalStatus());
        else
            printf("Accelerator: INVALID\n");


        /* Vehicle Speed Output */
        if (VehCalc_Get_VehicleSpeed_valid())
            printf("Vehicle Speed: %u km/h\n", VehCalc_Get_VehicleSpeed());
        else
            printf("Vehicle Speed: INVALID\n");


        /* Vehicle Direction Output */
        if (VehCalc_Get_VehicleDir_valid())
        {
            if (VehCalc_Get_VehicleDir() == VEH_DIR_STOP)
                printf("Vehicle Direction: STOP\n");
            else if (VehCalc_Get_VehicleDir() == VEH_DIR_MOVING)
                printf("Vehicle Direction: MOVING\n");
        }
        else
        {
            printf("Vehicle Direction: INVALID\n");
        }

        printf("\n");

        /* 10 ms cycle */
        sleep(10);
    }

    return 0;
}