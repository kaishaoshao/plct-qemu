#ifndef HW_NUCLEI_U_H
#define HW_NUCLEI_U_H

#include "hw/sysbus.h"

#define TYPE_NUCLEI_U_SOC "riscv.nuclei.u.soc"
#define NUCLEI_U_SOC(obj) \ 
    OBJECT_CHECK(NucLeiUSocState, (obj), TYPE_NUCLEI_U_SOC)

typedef struct NucLeiUSocState {
    // <private>
    DeviceState parent_obj;

    // <public>

} NucLeiUSocState;

#define TYPE_NUCLEI_DDR_FPGA_MACHINE MACHINE_TYPE_NAME("ddr_200t")
#define DDR_FPGA_MACHINE(obj) \
    OBJECT_CHECK(NucLeiUState, (obj), TYPE_NUCLEI_DDR_FPGA_MACHINE)

typedef struct NucLeiUState {
    // <private>
    MachineState parent_obj;

    // <public>
    NucLeiUSocState soc;
} NucLeiUState;

#endif // HW_NUCLEI_U_H
