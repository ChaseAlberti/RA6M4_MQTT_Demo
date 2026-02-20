/* generated common source file - do not edit */
#include "common_data.h"

const ether_phy_lsi_cfg_t g_ether_phy_lsi =
{ .address = 0, .type = ETHER_PHY_LSI_TYPE_KIT_COMPONENT, };
ether_phy_instance_ctrl_t g_ether_phy_ctrl;
#define RA_NOT_DEFINED (1)
const ether_phy_extended_cfg_t g_ether_phy_extended_cfg =
{ .p_target_init = NULL, .p_target_link_partner_ability_get = NULL, .p_phy_lsi_cfg_list =
{
#if (RA_NOT_DEFINED != g_ether_phy_lsi)
  &g_ether_phy_lsi,
#else
    	NULL,
#endif
          }, };
#undef RA_NOT_DEFINED
const ether_phy_cfg_t g_ether_phy_cfg =
{

.channel = 0,
  .phy_lsi_address = 0, .phy_reset_wait_time = 0x00020000, .mii_bit_access_wait_time = 8, .phy_lsi_type =
          ETHER_PHY_LSI_TYPE_KIT_COMPONENT,
  .flow_control = ETHER_PHY_FLOW_CONTROL_DISABLE, .mii_type = ETHER_PHY_MII_TYPE_RMII, .p_context = NULL, .p_extend =
          &g_ether_phy_extended_cfg,

};
/* Instance structure to use this module. */
const ether_phy_instance_t g_ether_phy =
{ .p_ctrl = &g_ether_phy_ctrl, .p_cfg = &g_ether_phy_cfg, .p_api = &g_ether_phy_on_ether_phy };
ether_instance_ctrl_t g_ether_ctrl;

uint8_t g_ether_mac_address[6] =
{ 0x00, 0x11, 0x22, 0x33, 0x44, 0x55 };

__attribute__((__aligned__(16))) ether_instance_descriptor_t g_ether_tx_descriptors[1] ETHER_BUFFER_PLACE_IN_SECTION;
__attribute__((__aligned__(16))) ether_instance_descriptor_t g_ether_rx_descriptors[1] ETHER_BUFFER_PLACE_IN_SECTION;

const ether_extended_cfg_t g_ether_extended_cfg_t =
{ .p_rx_descriptors = g_ether_rx_descriptors, .p_tx_descriptors = g_ether_tx_descriptors, .eesr_event_filter =
          (ETHER_EESR_EVENT_MASK_RFOF | ETHER_EESR_EVENT_MASK_RDE | ETHER_EESR_EVENT_MASK_FR
                  | ETHER_EESR_EVENT_MASK_TFUF | ETHER_EESR_EVENT_MASK_TDE | ETHER_EESR_EVENT_MASK_TC | 0U),
  .ecsr_event_filter = (0U), };

const ether_cfg_t g_ether_cfg =
{ .channel = 0, .zerocopy = ETHER_ZEROCOPY_ENABLE, .multicast = ETHER_MULTICAST_ENABLE, .promiscuous =
          ETHER_PROMISCUOUS_DISABLE,
  .flow_control = ETHER_FLOW_CONTROL_DISABLE, .padding = ETHER_PADDING_2BYTE, .padding_offset = 14, .broadcast_filter =
          0,
  .p_mac_address = g_ether_mac_address,

  .num_tx_descriptors = 1,
  .num_rx_descriptors = 1,

  .pp_ether_buffers = NULL,

  .ether_buffer_size = 1536,

#if defined(VECTOR_NUMBER_EDMAC0_EINT)
                .irq                = VECTOR_NUMBER_EDMAC0_EINT,
#else
  .irq = FSP_INVALID_VECTOR,
#endif

  .interrupt_priority = (12),

  .p_callback = rm_netxduo_ether_callback,
  .p_ether_phy_instance = &g_ether_phy, .p_context = &g_netxduo_instance, .p_extend = &g_ether_extended_cfg_t, };

/* Instance structure to use this module. */
const ether_instance_t g_ether =
{ .p_ctrl = &g_ether_ctrl, .p_cfg = &g_ether_cfg, .p_api = &g_ether_on_ether };
static NX_PACKET *g_netxduo_tx_packets[1];
static NX_PACKET *g_netxduo_rx_packets[1];

static rm_netxduo_ether_ctrl_t g_netxduo_ctrl;
static rm_netxduo_ether_cfg_t g_netxduo_cfg =
        { .p_ether_instance = &g_ether, .mtu = 1500, .p_tx_packets = g_netxduo_tx_packets, .p_rx_packets =
                  g_netxduo_rx_packets };

rm_netxduo_ether_instance_t g_netxduo_instance =
{ .p_ctrl = &g_netxduo_ctrl, .p_cfg = &g_netxduo_cfg };

/*
 * NetX Duo Driver: g_netxduo
 * Passes rm_netxduo_ether instance and driver request into the rm_netxduo_ether driver.
 */
void g_netxduo(NX_IP_DRIVER *driver_req_ptr)
{
    rm_netxduo_ether (driver_req_ptr, &g_netxduo_instance);
}
#ifndef NX_DISABLE_IPV6
NXD_ADDRESS g_ipv4_ipv6_global_address =
{ .nxd_ip_version = NX_IP_VERSION_V6, .nxd_ip_address.v6 =
{ ((0x2001 << 16) | 0x0), ((0x0 << 16) | 0x0), ((0x0 << 16) | 0x0), ((0x0 << 16) | 0x1) } };

NXD_ADDRESS g_ipv4_ipv6_link_local_address =
{ .nxd_ip_version = NX_IP_VERSION_V6, .nxd_ip_address.v6 =
{ ((0x0 << 16) | 0x0), ((0x0 << 16) | 0x0), ((0x0 << 16) | 0x0), ((0x0 << 16) | 0x0) } };

#endif
ioport_instance_ctrl_t g_ioport_ctrl;
const ioport_instance_t g_ioport =
{ .p_api = &g_ioport_on_ioport, .p_ctrl = &g_ioport_ctrl, .p_cfg = &g_bsp_pin_cfg, };
TX_QUEUE g_temperature_queue;
static uint8_t queue_memory_g_temperature_queue[32];
void tx_startup_err_callback(void *p_instance, void *p_data);
TX_EVENT_FLAGS_GROUP g_mqtt_event;
void tx_startup_err_callback(void *p_instance, void *p_data);
void g_common_init(void)
{
    UINT err_g_temperature_queue;
    err_g_temperature_queue = tx_queue_create (&g_temperature_queue, (CHAR*) "Temperature Queue", 1,
                                               &queue_memory_g_temperature_queue,
                                               sizeof(queue_memory_g_temperature_queue));
    if (TX_SUCCESS != err_g_temperature_queue)
    {
        tx_startup_err_callback (&g_temperature_queue, 0);
    }
    UINT err_g_mqtt_event;
    err_g_mqtt_event = tx_event_flags_create (&g_mqtt_event, (CHAR*) "New Event Flags");
    if (TX_SUCCESS != err_g_mqtt_event)
    {
        tx_startup_err_callback (&g_mqtt_event, 0);
    }
}
