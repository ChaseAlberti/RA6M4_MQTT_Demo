################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../ra/fsp/src/rm_threadx_port/tx_iar.c \
../ra/fsp/src/rm_threadx_port/tx_initialize_low_level.c \
../ra/fsp/src/rm_threadx_port/tx_isr_end.c \
../ra/fsp/src/rm_threadx_port/tx_isr_start.c \
../ra/fsp/src/rm_threadx_port/tx_port_wait_thread_ready.c \
../ra/fsp/src/rm_threadx_port/tx_thread_interrupt_control.c \
../ra/fsp/src/rm_threadx_port/tx_thread_interrupt_disable.c \
../ra/fsp/src/rm_threadx_port/tx_thread_interrupt_restore.c \
../ra/fsp/src/rm_threadx_port/tx_thread_schedule.c \
../ra/fsp/src/rm_threadx_port/tx_thread_secure_stack_allocate.c \
../ra/fsp/src/rm_threadx_port/tx_thread_secure_stack_free.c \
../ra/fsp/src/rm_threadx_port/tx_thread_stack_build.c \
../ra/fsp/src/rm_threadx_port/tx_thread_system_return.c \
../ra/fsp/src/rm_threadx_port/tx_timer_interrupt.c \
../ra/fsp/src/rm_threadx_port/txe_thread_secure_stack_allocate.c \
../ra/fsp/src/rm_threadx_port/txe_thread_secure_stack_free.c 

C_DEPS += \
./ra/fsp/src/rm_threadx_port/tx_iar.d \
./ra/fsp/src/rm_threadx_port/tx_initialize_low_level.d \
./ra/fsp/src/rm_threadx_port/tx_isr_end.d \
./ra/fsp/src/rm_threadx_port/tx_isr_start.d \
./ra/fsp/src/rm_threadx_port/tx_port_wait_thread_ready.d \
./ra/fsp/src/rm_threadx_port/tx_thread_interrupt_control.d \
./ra/fsp/src/rm_threadx_port/tx_thread_interrupt_disable.d \
./ra/fsp/src/rm_threadx_port/tx_thread_interrupt_restore.d \
./ra/fsp/src/rm_threadx_port/tx_thread_schedule.d \
./ra/fsp/src/rm_threadx_port/tx_thread_secure_stack_allocate.d \
./ra/fsp/src/rm_threadx_port/tx_thread_secure_stack_free.d \
./ra/fsp/src/rm_threadx_port/tx_thread_stack_build.d \
./ra/fsp/src/rm_threadx_port/tx_thread_system_return.d \
./ra/fsp/src/rm_threadx_port/tx_timer_interrupt.d \
./ra/fsp/src/rm_threadx_port/txe_thread_secure_stack_allocate.d \
./ra/fsp/src/rm_threadx_port/txe_thread_secure_stack_free.d 

OBJS += \
./ra/fsp/src/rm_threadx_port/tx_iar.o \
./ra/fsp/src/rm_threadx_port/tx_initialize_low_level.o \
./ra/fsp/src/rm_threadx_port/tx_isr_end.o \
./ra/fsp/src/rm_threadx_port/tx_isr_start.o \
./ra/fsp/src/rm_threadx_port/tx_port_wait_thread_ready.o \
./ra/fsp/src/rm_threadx_port/tx_thread_interrupt_control.o \
./ra/fsp/src/rm_threadx_port/tx_thread_interrupt_disable.o \
./ra/fsp/src/rm_threadx_port/tx_thread_interrupt_restore.o \
./ra/fsp/src/rm_threadx_port/tx_thread_schedule.o \
./ra/fsp/src/rm_threadx_port/tx_thread_secure_stack_allocate.o \
./ra/fsp/src/rm_threadx_port/tx_thread_secure_stack_free.o \
./ra/fsp/src/rm_threadx_port/tx_thread_stack_build.o \
./ra/fsp/src/rm_threadx_port/tx_thread_system_return.o \
./ra/fsp/src/rm_threadx_port/tx_timer_interrupt.o \
./ra/fsp/src/rm_threadx_port/txe_thread_secure_stack_allocate.o \
./ra/fsp/src/rm_threadx_port/txe_thread_secure_stack_free.o 

SREC += \
RA6M4_MQTT_Demo.srec 

MAP += \
RA6M4_MQTT_Demo.map 


# Each subdirectory must supply rules for building sources it contributes
ra/fsp/src/rm_threadx_port/%.o: ../ra/fsp/src/rm_threadx_port/%.c
	$(file > $@.in,-mcpu=cortex-m33 -mthumb -mfloat-abi=hard -mfpu=fpv5-sp-d16 -O2 -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-strict-aliasing -Wunused -Wuninitialized -Wall -Wextra -Wmissing-declarations -Wconversion -Wpointer-arith -Wshadow -Wlogical-op -Waggregate-return -Wfloat-equal -g -D_RENESAS_RA_ -D_RA_CORE=CM33 -D_RA_ORDINAL=1 -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra_gen" -I"." -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra_cfg/fsp_cfg/bsp" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra_cfg/fsp_cfg" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra_cfg/fsp_cfg/azure/tx" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/src" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/fsp/inc" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/fsp/inc/api" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/fsp/inc/instances" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/fsp/src/rm_threadx_port" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/threadx/common/inc" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/arm/CMSIS_6/CMSIS/Core/Include" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra_cfg/fsp_cfg/azure/nxd" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/pop3" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/snmp" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/nat" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/mqtt" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/ftp" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/tftp" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/sntp" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/smtp" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/web" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/auto_ip" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/telnet" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/dns" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/dhcp" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/http" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/common/inc" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/ports/cortex_m4" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/cloud" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/fsp/src/rm_netxduo_ether" -std=c99 -Wno-stringop-overflow -Wno-format-truncation --param=min-pagesize=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" -x c "$<")
	@echo Building file: $< && arm-none-eabi-gcc @"$@.in"

