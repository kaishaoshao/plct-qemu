# 添加Nuclei-sdk后端

## 知识点

### QOM机制

OOP IN C （设计方法/设计思想 而不是 编程语言) -----> 封装 继承 多态

```C++
class Myclass{
public:
  int a;
  void set_A(int a)'
}
```

等效于

```c
struct MyClass {
  int a;
  void (*set_A)(MyClass *this, int a);
};
```

### QEMU Object Model(QOM)

TypeInfo --------> type_init -------> ModuleEntry ------> ModuleTypeList

QOM之类型

```c
的struct TypeInfo
{
    const char *name;      // 类型名称
    const char *parent;    // 父类型名称

    size_t instance_size;  //对象实例大小
    size_t instance_align; //
    void (*instance_init)(Object *obj);      // 对象实例的init的函数
    void (*instance_post_init)(Object *obj); // 对象实例的post_init函数，在init执行后完成
    void (*instance_finalize)(Object *obj);  // 对象实例销毁时执行，释放动态资源

    bool abstract;      // 如果true则是抽象的类型， 不能直接实例
    size_t class_size;  

    void (*class_init)(ObjectClass *klass, void *data);
    // 类对象实例的init函数，初始化自己的方法指针，也可以覆盖父类的方法指针 
    void (*class_base_init)(ObjectClass *klass, void *data);
    // 在父类的class_init执行完， 自己的class_init执行之前执行，做一些清理工作
    void *class_data;

    InterfaceInfo *interfaces;  // 类型定义的接口信息名称数组
};
```


QOM之注册

```c
/ DEFINE_TYPES(my_device_info)

// 上面展开为下面
#define DEFINE_TYPES(type_array)                                            \
static void do_qemu_init_ ## type_array(void)                               \
{                                                                           \
    type_register_static_array(type_array, ARRAY_SIZE(type_array));         \
}                                                                           \
type_init(do_qemu_init_ ## type_array)

// type_init 展开
#define type_init(function) module_init(function, MODULE_INIT_QOM) 

//  module_int 展开
#define module_init(function, type)                                         \
static void __attribute__((constructor)) do_qemu_init_ ## function(void)    \
{                                                                           \
    register_module_init(function, type);                                   \
}

// register_module_init 展开
void register_module_init(void (*fn)(void), module_init_type type)
{
    ModuleEntry *e;
    ModuleTypeList *l;

    e = g_malloc0(sizeof(*e));

    QTAILQ_INSERT_TAIL(l, e, node); // 类似将一个节点插入队列
}

// 全局变量
static ModuleTypeList init_type_list[MODULE_INIT_MAX];

```


QOM之调用注册



QOM之类型基础


QOM之类对象


QOM之实例对象


QOM之TYPE/NAME


QOM主要结构体


## 初始化Machine

### 1. 定义设备

### 2. soc设备注册

### 3. Machine设备注册

### 4. 修改编译文件

### 5.运行
