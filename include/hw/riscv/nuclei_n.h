#ifndef HW_RISCV_NUCLEI_N_H
#define HW_RISCV_NUCLEI_N_H

#include "hw/sysbus.h"
#include "hw/riscv/riscv_hart.h"

// SOC state 定义
#define TYPE_NUCLEI_N_SOC "riscv.nuclei.n.soc"
#define NUCLEI_N_SOC(obj) \
    OBJECT_CHECK(NucLeiNSoCState, (obj), TYPE_NUCLEI_N_SOC)

typedef struct NucLeiNSocState {
    // <private>
    DeviceState parent_obj;

    RISCVHartArrayState cpus;

    // <public>

} NucLeiNSoCState;

// Machine State 定义
#define TYPE_NUCLEI_MCU_FPGA_MACHINE MACHINE_TYPE_NAME("mcu_200t")
#define MCU_FPGA_MACHINE(obj) \
    OBJECT_CHECK(NucLeiNState, (obj), TYPE_NUCLEI_MCU_FPGA_MACHINE)

typedef struct NucLeiNState {
    // <private>
    MachineState parent_obj;

    // <public>
    NucLeiNSoCState soc;
} NucLeiNState;


#if defined (TARGET_RISCV32)
#define NUCLEI_N_CPU TYPE_RISCV_CPU_NUCLEI_N600
#elif defined (TARGET_RISCV64)
#define NUCLEI_N_CPU TYPE_RISCV_CPU_NUCLEI_NX600
#endif // TARGET_RISCV32

#endif // HW_RISCV_NUCLEI_N_H
