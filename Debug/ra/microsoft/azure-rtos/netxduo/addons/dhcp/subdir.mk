################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../ra/microsoft/azure-rtos/netxduo/addons/dhcp/nxd_dhcp_client.c \
../ra/microsoft/azure-rtos/netxduo/addons/dhcp/nxd_dhcp_server.c \
../ra/microsoft/azure-rtos/netxduo/addons/dhcp/nxd_dhcpv6_client.c \
../ra/microsoft/azure-rtos/netxduo/addons/dhcp/nxd_dhcpv6_server.c 

C_DEPS += \
./ra/microsoft/azure-rtos/netxduo/addons/dhcp/nxd_dhcp_client.d \
./ra/microsoft/azure-rtos/netxduo/addons/dhcp/nxd_dhcp_server.d \
./ra/microsoft/azure-rtos/netxduo/addons/dhcp/nxd_dhcpv6_client.d \
./ra/microsoft/azure-rtos/netxduo/addons/dhcp/nxd_dhcpv6_server.d 

OBJS += \
./ra/microsoft/azure-rtos/netxduo/addons/dhcp/nxd_dhcp_client.o \
./ra/microsoft/azure-rtos/netxduo/addons/dhcp/nxd_dhcp_server.o \
./ra/microsoft/azure-rtos/netxduo/addons/dhcp/nxd_dhcpv6_client.o \
./ra/microsoft/azure-rtos/netxduo/addons/dhcp/nxd_dhcpv6_server.o 

SREC += \
RA6M4_MQTT_Demo.srec 

MAP += \
RA6M4_MQTT_Demo.map 


# Each subdirectory must supply rules for building sources it contributes
ra/microsoft/azure-rtos/netxduo/addons/dhcp/%.o: ../ra/microsoft/azure-rtos/netxduo/addons/dhcp/%.c
	$(file > $@.in,-mcpu=cortex-m33 -mthumb -mfloat-abi=hard -mfpu=fpv5-sp-d16 -O2 -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-strict-aliasing -Wunused -Wuninitialized -Wall -Wextra -Wmissing-declarations -Wconversion -Wpointer-arith -Wshadow -Wlogical-op -Waggregate-return -Wfloat-equal -g -D_RENESAS_RA_ -D_RA_CORE=CM33 -D_RA_ORDINAL=1 -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra_gen" -I"." -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra_cfg/fsp_cfg/bsp" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra_cfg/fsp_cfg" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra_cfg/fsp_cfg/azure/tx" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/src" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/fsp/inc" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/fsp/inc/api" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/fsp/inc/instances" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/fsp/src/rm_threadx_port" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/threadx/common/inc" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/arm/CMSIS_6/CMSIS/Core/Include" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra_cfg/fsp_cfg/azure/nxd" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/pop3" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/snmp" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/nat" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/mqtt" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/ftp" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/tftp" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/sntp" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/smtp" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/web" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/auto_ip" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/telnet" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/dns" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/dhcp" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/http" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/common/inc" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/ports/cortex_m4" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/microsoft/azure-rtos/netxduo/addons/cloud" -I"C:/Users/a5122103/Documents/Programming/e2studio_2025_12/RA6M4_MQTT_Demo/ra/fsp/src/rm_netxduo_ether" -std=c99 -Wno-stringop-overflow -Wno-format-truncation -w --param=min-pagesize=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" -x c "$<")
	@echo Building file: $< && arm-none-eabi-gcc @"$@.in"

