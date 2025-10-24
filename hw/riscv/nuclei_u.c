#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qemu/error-report.h"
#include "qapi/error.h"
#include "hw/boards.h"
#include "hw/loader.h"
#include "hw/sysbus.h"
#include "hw/misc/unimp.h"
#include "qom/object.h"
#include "target/riscv/cpu.h"
#include "hw/char/riscv_htif.h"
#include "hw/riscv/riscv_hart.h"
#include "hw/riscv/nuclei_u.h"
#include "sysemu/arch_init.h"
#include "sysemu/device_tree.h"
#include "sysemu/qtest.h"
#include "sysemu/sysemu.h"
#include "exec/address-spaces.h"

// 定义设备--->soc设备注册--->machine设备注册--->修改编译文件--->运行

static void nuclei_u_soc_realize(DeviceState *dev, Error **errp)
{
    qemu_log(">> nuclei_u_soc_realize \n");

    MachineState *ms = MACHINE(qdev_get_machine());
    NucLeiUSocState *s = NUCLEI_U_SOC(dev);

    object_property_set_str(OBJECT(&s->cpus), "cpu-type", ms->cpu_type, &error_abort);
    object_property_set_int(OBJECT(&s->cpus), "num-harts", ms->smp.cpus, &error_abort);
    object_property_set_int(OBJECT(&s->cpus), "resetvec", 0x1004, &error_abort);

    sysbus_realize(SYS_BUS_DEVICE(&s->cpus), &error_abort);
}

static void nuclei_u_soc_class_init(ObjectClass *oc, void *data)
{
    qemu_log(">> nuclei_u_soc_class_init \n");
    DeviceClass *dc = DEVICE_CLASS(oc);
    dc->realize = nuclei_u_soc_realize;
}

static void nuclei_u_soc_instance_init(Object *obj)
{
    qemu_log(">> nuclei_u_soc_instance_init \n");
    NucLeiUSocState *s = NUCLEI_U_SOC(obj);
    object_initialize_child(obj, "cpus", &s->cpus, TYPE_RISCV_HART_ARRAY);
}

static const TypeInfo nuclei_u_soc_type_info = {
    .name = TYPE_NUCLEI_U_SOC,
    .parent = TYPE_DEVICE,

    .instance_size = sizeof(NucLeiUSocState),
    .instance_init = nuclei_u_soc_instance_init,

    .class_init = nuclei_u_soc_class_init,
};

static void nuclei_u_soc_register_types(void)
{
    qemu_log(">> nuclei_u_soc_register_types \n");
    type_register_static(&nuclei_u_soc_type_info);
}

type_init(nuclei_u_soc_register_types)

static void nuclei_ddr_machine_init(MachineState *machine)
{
    NucLeiUState *s = DDR_FPGA_MACHINE(machine);

    // Initialize the SOC device
    object_initialize_child(OBJECT(machine), "soc", &s->soc, TYPE_NUCLEI_U_SOC);
    qdev_realize(DEVICE(&s->soc), NULL, &error_abort);
}

static void nuclei_ddr_machine_class_init(ObjectClass *oc, void *data)
{
    qemu_log(">> nuclei_ddr_machine_class_init \n");
    MachineClass *mc = MACHINE_CLASS(oc);

    mc->desc = "Nuclei DDR 200T FPGA Evaluation Kit";
    mc->init = nuclei_ddr_machine_init;
    mc->max_cpus = 1;
    mc->default_cpu_type = NUCLEI_U_CPU; 
}

static void nuclei_ddr_machine_instance_init(Object *obj)
{
    qemu_log(">> nuclei_ddr_machine_instance_init \n");
}

static const TypeInfo nuclei_ddr_machine_typeinfo = {
    .name = TYPE_NUCLEI_DDR_FPGA_MACHINE,
    .parent = TYPE_MACHINE,

    .instance_init = nuclei_ddr_machine_instance_init,
    .instance_size = sizeof(NucLeiUState),

    .class_init = nuclei_ddr_machine_class_init,
};

static void nuclei_u_machine_init_register_types(void)
{
    qemu_log(">> nuclei_u_machine_init_register_types \n");
    type_register_static(&nuclei_ddr_machine_typeinfo);
}

type_init(nuclei_u_machine_init_register_types)
