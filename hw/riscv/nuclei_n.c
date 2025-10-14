#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qemu/error-report.h"
#include "qapi/error.h"
#include "hw/boards.h"
#include "hw/loader.h"
#include "hw/sysbus.h"
#include "hw/misc/unimp.h"
#include "target/riscv/cpu.h"
#include "hw/char/riscv_htif.h"
#include "hw/riscv/riscv_hart.h"
#include "hw/riscv/nuclei_n.h"
#include "sysemu/arch_init.h"
#include "sysemu/device_tree.h"
#include "sysemu/qtest.h"
#include "sysemu/sysemu.h"
#include "exec/address-spaces.h"

// 定义设备--->soc设备注册--->machine设备注册--->修改编译文件--->运行

static void nuclei_n_soc_realize(DeviceState *dev, Error **errp)
{
    qemu_log(">> nuclei_n_soc_realize \n");
}

static void nuclei_n_soc_class_init(ObjectClass *oc, void *data)
{
    qemu_log(">> nuclei_n_soc_class_init \n");
    DeviceClass *dc = DEVICE_CLASS(oc);
    dc->realize = nuclei_n_soc_realize;
    dc->user_creatable = false;
}

static void nuclei_n_soc_instance_init(Object *obj)
{
    qemu_log(">> nuclei_n_soc_instance_init \n");
}

static const TypeInfo nuclei_n_soc_type_info = {
    .name = TYPE_NUCLEI_N_SOC,
    .parent = TYPE_DEVICE,

    .instance_size = sizeof(NucLeiNSocState),
    .instance_init = nuclei_n_soc_instance_init,

    .class_init = nuclei_n_soc_class_init,
};

static void nuclei_n_soc_register_types(void)
{
    type_register_static(&nuclei_n_soc_type_info);
}

type_init(nuclei_n_soc_register_types)


static void nuclei_mcu_machine_init(MachineState *machine)
{
    NucLeiNState *s = MCU_FPGA_MACHINE(machine);
    qemu_log(">> nuclei_mcu_machine_init \n");

    /* Initialize SOC */
    object_initialize_child(OBJECT(machine), "soc", &s->soc, TYPE_NUCLEI_N_SOC);
    qdev_realize(DEVICE(&s->soc), NULL, &error_abort);
}

static void nuclei_mcu_machine_class_init(ObjectClass *oc, void *data)
{
    qemu_log(">> nuclei_mcu_machine_class_init \n");
    MachineClass *mc = MACHINE_CLASS(oc);
    mc->desc = "Nuclei MCU 200T FPGA Evaluation Kit";
    mc->init = nuclei_mcu_machine_init;
}

static void nuclei_mcu_machine_instance_init(Object *obj)
{
    qemu_log(">> nuclei_mcu_machine_instance_init \n");
}

// TypeInfo : qom/object.h
static const TypeInfo nuclei_mcu_machine_typeinfo = {
    .name = TYPE_NUCLEI_MCU_FPGA_MACHINE,
    .parent = TYPE_MACHINE,

    .instance_size = sizeof(NucLeiNState),
    .instance_init = nuclei_mcu_machine_instance_init,

    .class_init = nuclei_mcu_machine_class_init,
};

static void nuclei_mcu_machine_register_types(void)
{
    type_register_static(&nuclei_mcu_machine_typeinfo);
}

type_init(nuclei_mcu_machine_register_types);

