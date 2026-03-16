#ifndef VEHCALC_H
#define VEHCALC_H

#include <stdint.h>
#include <stdbool.h>


typedef enum
{
    VEH_DIR_STOP = 0,
    VEH_DIR_MOVING
    //VEH_DIR_REVERSE

} VehicleDir_t;



typedef struct
{
    uint16_t VehicleSpeed;      
    bool     VehicleSpeed_valid;

    VehicleDir_t VehicleDir;
    bool         VehicleDir_valid;

} VehCalc_Interface_t;


void VehCalc_Init(void);
void VehCalc_Run(void);


uint16_t      VehCalc_Get_VehicleSpeed(void);
bool          VehCalc_Get_VehicleSpeed_valid(void);

VehicleDir_t  VehCalc_Get_VehicleDir(void);
bool          VehCalc_Get_VehicleDir_valid(void);

#endif 