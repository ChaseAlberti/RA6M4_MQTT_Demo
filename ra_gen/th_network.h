/* generated thread header file - do not edit */
#ifndef TH_NETWORK_H_
#define TH_NETWORK_H_
#include "bsp_api.h"
#include "tx_api.h"
#include "hal_data.h"
#ifdef __cplusplus
                extern "C" void th_network_entry(void);
                #else
extern void th_network_entry(void);
#endif
#include "nxd_dhcp_client.h"
#include "nxd_mqtt_client.h"
FSP_HEADER
void g_dhcp_client_quick_setup();
#define G_MQTT_CLIENT_TASK_STACK_SIZE (4096)
#define G_MQTT_CLIENT_CLIENT_PRIORITY (2)
void g_mqtt_client_quick_setup();
FSP_FOOTER
#endif /* TH_NETWORK_H_ */
