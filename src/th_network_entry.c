#include <th_network.h>

#define MQTT_MESSAGE_RECIEVED_EVENT     1
#define MQTT_KEEP_ALIVE_TIMER           300     /* Define the MQTT keep alive timer for 5 minutes */
#define MQTT_QOS0                       0
#define MQTT_QOS1                       1
#define MQTT_NO_RETAIN                  0
#define MQTT_RETAIN                     1

#define MQTT_BROKER                     IP_ADDRESS( 192, 168, 8, 2 )
#define MQTT_PORT                       NXD_MQTT_PORT
#define MQTT_USERNAME                   "renesas"
#define MQTT_PASSWORD                   "admin"

#define MQTT_TOPIC_UPTIME               "plc/uptime"
#define MQTT_TOPIC_TEMPERATURE          "plc/temp"
#define MQTT_TOPIC_LED_BLUE             "plc/ledb"

NX_PACKET_POOL g_packet_pool;
NX_IP g_ipv4;
NX_DHCP g_dhcp_client;
NXD_MQTT_CLIENT g_mqtt_client;

uint8_t g_packet_pool_pool_memory[ G_PACKET_POOL_PACKET_NUM * ( G_PACKET_POOL_PACKET_SIZE + sizeof( NX_PACKET ) ) ] BSP_ALIGN_VARIABLE( 4 ) ETHER_BUFFER_PLACE_IN_SECTION;
uint8_t g_ipv4_stack_memory[ G_IPV4_TASK_STACK_SIZE ] BSP_PLACE_IN_SECTION( BSP_UNINIT_SECTION_PREFIX ".stack.g_ipv4" ) BSP_ALIGN_VARIABLE( BSP_STACK_ALIGNMENT );
uint8_t g_ipv4_arp_cache_memory[ G_IPV4_ARP_CACHE_SIZE ] BSP_ALIGN_VARIABLE( 4 );
uint8_t g_mqtt_client_stack_memory[ G_MQTT_CLIENT_TASK_STACK_SIZE ] BSP_PLACE_IN_SECTION( BSP_UNINIT_SECTION_PREFIX ".stack.g_mqtt_client" ) BSP_ALIGN_VARIABLE( BSP_STACK_ALIGNMENT );

UCHAR g_topic_buffer[ NXD_MQTT_MAX_TOPIC_NAME_LENGTH ];
UCHAR g_message_buffer[ NXD_MQTT_MAX_MESSAGE_LENGTH ];
UINT g_topic_length;
UINT g_message_length;

UINT network_initialize( NX_PACKET_POOL * p_packet_pool, uint8_t * packet_pool_memory, NX_IP * p_ip, uint8_t * ip_stack_memory, uint8_t * ip_arp_cache_memory );
UINT wait_for_link( NX_IP * p_ip );
UINT network_dhcp( NX_PACKET_POOL * p_packet_pool, NX_IP * p_ip, NX_DHCP * p_dhcp_client );
UINT wait_for_address_resolution( NX_IP * p_ip );
UINT mqtt_initialize( NX_PACKET_POOL * p_packet_pool, NX_IP * p_ip, NXD_MQTT_CLIENT * p_mqtt_client, uint8_t * mqtt_client_stack_memory );
UINT mqtt_publish_uptime( NXD_MQTT_CLIENT * p_mqtt_client );
UINT mqtt_publish_temperature( NXD_MQTT_CLIENT * p_mqtt_client, int32_t temperature );
UINT mqtt_update_led( NXD_MQTT_CLIENT * p_mqtt_client );
void mqtt_notify( NXD_MQTT_CLIENT * p_mqtt_client, UINT message_count );


void th_network_entry( void ) {
    UINT status = NX_SUCCESS;
    ULONG mqtt_event = 0;
    int32_t temperature = 0;

    status = network_initialize( &g_packet_pool, g_packet_pool_pool_memory, &g_ipv4, g_ipv4_stack_memory, g_ipv4_arp_cache_memory );
    assert( status == NX_SUCCESS );

    status = wait_for_link( &g_ipv4 );
    assert( status == NX_SUCCESS );

    status = network_dhcp( &g_packet_pool, &g_ipv4, &g_dhcp_client );
    assert( status == NX_SUCCESS );

    status = wait_for_address_resolution( &g_ipv4 );
    assert( status == NX_SUCCESS );

    status = mqtt_initialize( &g_packet_pool, &g_ipv4, &g_mqtt_client, g_mqtt_client_stack_memory );
    assert( status == NX_SUCCESS );

    R_IOPORT_PinWrite( &g_ioport_ctrl, LED2, BSP_IO_LEVEL_HIGH );

    while ( true ) {
        status = mqtt_publish_uptime( &g_mqtt_client );
        assert( status == NX_SUCCESS );

        status = tx_queue_receive( &g_temperature_queue, &temperature, TX_NO_WAIT );
        if ( status == TX_SUCCESS  ) {
            status = mqtt_publish_temperature( &g_mqtt_client, temperature );
            assert( status == NX_SUCCESS );
        }

        tx_event_flags_get( &g_mqtt_event, 0x01, TX_OR_CLEAR, &mqtt_event, TX_NO_WAIT );
        if ( mqtt_event == MQTT_MESSAGE_RECIEVED_EVENT ) {
            status = mqtt_update_led( &g_mqtt_client );
            assert( status == NX_SUCCESS );
        }

        tx_thread_sleep( 1000 );
    }
}


UINT network_initialize( NX_PACKET_POOL * p_packet_pool, uint8_t * packet_pool_memory, NX_IP * p_ip, uint8_t * ip_stack_memory, uint8_t * ip_arp_cache_memory ) {
    UINT status = NX_SUCCESS;

    nx_system_initialize();

    status = nx_packet_pool_create(
        p_packet_pool,
        "Packet Pool",
        G_PACKET_POOL_PACKET_SIZE,
        packet_pool_memory,
        G_PACKET_POOL_PACKET_NUM * ( G_PACKET_POOL_PACKET_SIZE + sizeof( NX_PACKET ) )
    );
    if ( status != NX_SUCCESS ) return status;

    status = nx_ip_create(
        p_ip,
        "IP Instance",
        G_IPV4_ADDRESS,
        G_IPV4_SUBNET_MASK,
        p_packet_pool,
        G_IPV4_NETWORK_DRIVER,
        ip_stack_memory,
        G_IPV4_TASK_STACK_SIZE,
        G_IPV4_TASK_PRIORITY
    );
    if ( status != NX_SUCCESS ) return status;

    if( G_IPV4_GATEWAY_ADDRESS != IP_ADDRESS( 0, 0, 0, 0 ) ) {
        status = nx_ip_gateway_address_set( p_ip, G_IPV4_GATEWAY_ADDRESS );
        if ( status != NX_SUCCESS ) return status;
    }

    status = nx_arp_enable( p_ip, ip_arp_cache_memory, G_IPV4_ARP_CACHE_SIZE );
    if ( status != NX_SUCCESS ) return status;

    status = nx_tcp_enable( p_ip );
    if ( status != NX_SUCCESS ) return status;

    status = nx_udp_enable( p_ip );
    if ( status != NX_SUCCESS ) return status;

    status = nx_icmp_enable( p_ip );
    if ( status != NX_SUCCESS ) return status;

    status = nx_ip_fragment_enable( p_ip );
    if ( status != NX_SUCCESS ) return status;

    status = nx_igmp_enable( p_ip );
    if ( status != NX_SUCCESS ) return status;

    return NX_SUCCESS;
}

UINT wait_for_link( NX_IP * p_ip ) {
    UINT status = NX_SUCCESS;
    ULONG current_state = 0;

    do {
        status = nx_ip_status_check( p_ip, NX_IP_LINK_ENABLED, &current_state, 1000U );
        tx_thread_sleep( 100 );
    } while( status != NX_SUCCESS );

    return NX_SUCCESS;
}

UINT network_dhcp( NX_PACKET_POOL * p_packet_pool, NX_IP * p_ip, NX_DHCP * p_dhcp_client ) {
    UINT status = NX_SUCCESS;

    status = nx_dhcp_create(
        p_dhcp_client,
        p_ip,
        "DHCP Client"
    );
    if ( status != NX_SUCCESS ) return status;

    status = nx_dhcp_packet_pool_set( p_dhcp_client, p_packet_pool );
    if ( status != NX_SUCCESS ) return status;

    status = nx_dhcp_start( p_dhcp_client );
    if ( status != NX_SUCCESS ) return status;

    return NX_SUCCESS;
}

UINT wait_for_address_resolution( NX_IP * p_ip ) {
    UINT status = NX_SUCCESS;
    ULONG current_state = 0;

    do {
        status = nx_ip_status_check( p_ip, NX_IP_ADDRESS_RESOLVED, &current_state, 1000U );
        tx_thread_sleep( 100 );
    } while( status != NX_SUCCESS );

    return NX_SUCCESS;
}

UINT mqtt_initialize( NX_PACKET_POOL * p_packet_pool, NX_IP * p_ip, NXD_MQTT_CLIENT * p_mqtt_client, uint8_t * mqtt_client_stack_memory ) {
    UINT status = NX_SUCCESS;
    static char mqtt_client_client_id[] = "g_mqtt_client";
    NXD_ADDRESS mqtt_broker_address;

    mqtt_broker_address.nxd_ip_version = 4;
    mqtt_broker_address.nxd_ip_address.v4 = MQTT_BROKER;

    status = nxd_mqtt_client_create(
        p_mqtt_client,
        "MQTT Client",
        mqtt_client_client_id,
        strlen( mqtt_client_client_id ),
        p_ip,
        p_packet_pool,
        ( VOID * )( mqtt_client_stack_memory ),
        G_MQTT_CLIENT_TASK_STACK_SIZE,
        G_MQTT_CLIENT_CLIENT_PRIORITY,
        NX_NULL,
        0
    );
    if ( status != NX_SUCCESS ) return status;

    status = nxd_mqtt_client_login_set(
        &g_mqtt_client,
        MQTT_USERNAME, strlen( MQTT_USERNAME ),
        MQTT_PASSWORD, strlen( MQTT_PASSWORD )
    );
    if ( status != NX_SUCCESS ) return status;

    status = nxd_mqtt_client_connect(
        p_mqtt_client,
        &mqtt_broker_address,
        MQTT_PORT,
        MQTT_KEEP_ALIVE_TIMER,
        NX_TRUE,
        NX_WAIT_FOREVER
    );
    if ( status != NX_SUCCESS ) return status;

    status = nxd_mqtt_client_subscribe(
        p_mqtt_client,
        MQTT_TOPIC_LED_BLUE,
        strlen( MQTT_TOPIC_LED_BLUE ),
        MQTT_QOS0
    );
    if ( status != NX_SUCCESS ) return status;

    status = nxd_mqtt_client_receive_notify_set( p_mqtt_client, mqtt_notify );
    if ( status != NX_SUCCESS ) return status;

    return NX_SUCCESS;
}

UINT mqtt_publish_uptime( NXD_MQTT_CLIENT * p_mqtt_client ) {
    UINT status = NX_SUCCESS;
    CHAR message[ NXD_MQTT_MAX_MESSAGE_LENGTH ] = { '\0' };
    static uint32_t uptime = 0;

    memset( message, '\0', sizeof( message ) );
    __itoa( uptime, message, 10 );
    uptime++;

    status = nxd_mqtt_client_publish(
        p_mqtt_client,
        MQTT_TOPIC_UPTIME, strlen( MQTT_TOPIC_UPTIME ),
        message, strlen( message ),
        MQTT_NO_RETAIN,
        MQTT_QOS0,
        NX_WAIT_FOREVER
    );
    if ( status != NX_SUCCESS ) return status;

    return NX_SUCCESS;
}

UINT mqtt_publish_temperature( NXD_MQTT_CLIENT * p_mqtt_client, int32_t temperature ) {
    UINT status = NX_SUCCESS;
    CHAR message[ NXD_MQTT_MAX_MESSAGE_LENGTH ] = { '\0' };

    __itoa( temperature, message, 10 );

    status = nxd_mqtt_client_publish(
        p_mqtt_client,
        MQTT_TOPIC_TEMPERATURE, strlen( MQTT_TOPIC_TEMPERATURE ),
        message, strlen( message ),
        MQTT_NO_RETAIN,
        MQTT_QOS0,
        NX_WAIT_FOREVER
    );
    if ( status != NX_SUCCESS ) return status;

    return NX_SUCCESS;
}

UINT mqtt_update_led( NXD_MQTT_CLIENT * p_mqtt_client ) {
    UINT status = NX_SUCCESS;

    status = nxd_mqtt_client_message_get(
        p_mqtt_client,
        g_topic_buffer, NXD_MQTT_MAX_TOPIC_NAME_LENGTH, &g_topic_length,
        g_message_buffer, NXD_MQTT_MAX_MESSAGE_LENGTH, &g_message_length
    );
    if ( status != NX_SUCCESS ) return status;

    if ( strcmp( ( char * )( g_message_buffer ), "OFF") == 0 ) {
        R_IOPORT_PinWrite( &g_ioport_ctrl, LED1, BSP_IO_LEVEL_LOW );
    }

    if ( strcmp( ( char * )( g_message_buffer ), "ON") == 0 ) {
        R_IOPORT_PinWrite( &g_ioport_ctrl, LED1, BSP_IO_LEVEL_HIGH );
    }

    memset( g_message_buffer, '\0', NXD_MQTT_MAX_MESSAGE_LENGTH );

    return NX_SUCCESS;
}

void mqtt_notify( NXD_MQTT_CLIENT * p_mqtt_client, UINT message_count ) {
    FSP_PARAMETER_NOT_USED( p_mqtt_client );
    FSP_PARAMETER_NOT_USED( message_count );

    tx_event_flags_set( &g_mqtt_event, MQTT_MESSAGE_RECIEVED_EVENT, TX_OR );
}
