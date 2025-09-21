#ifndef HW_RISCV_NUCLEI_N_H
#define HW_RISCV_NUCLEI_N_H

#include "hw/sysbus.h"

// SOC state 定义
#define TYPE_NUCLEI_N_SOC "riscv.nuclei.n.soc"
#define NUCLEI_N_SOC(obj) \
    OBJECT_CHECK(NucLeiNSoCState, (obj), TYPE_NUCLEI_N_SOC)

typedef struct NucLeiNSocState {
    // <private>
    DeviceState parent_obj;

    // <public>

} NucLeiNSocState;

// Machine State 定义
#define TYPE_NUCLEI_MCU_FPGA_MACHINE MACHINE_TYPE_NAME("mcu_200t")
#define MCU_FPGA_MACHINE(obj) \
    OBJECT_CHECK(NucLeiNState, (obj), TYPE_NUCLEI_MCU_FPGA_MACHINE)

typedef struct NucLeiNState {
    // <private>
    MachineState parent_obj;

    // <public>
    NucLeiNSocState soc;
} NucLeiNState;


#endif // HW_RISCV_NUCLEI_N_H
