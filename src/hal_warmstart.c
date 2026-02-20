#include "hal_data.h"


void R_BSP_WarmStart( bsp_warm_start_event_t event );

void R_BSP_WarmStart( bsp_warm_start_event_t event ) {
    fsp_err_t err = FSP_SUCCESS;

    switch ( event ) {
        case BSP_WARM_START_RESET: {
            #if BSP_FEATURE_FLASH_LP_VERSION != 0
                R_FACI_LP->DFLCTL = 1U;     /* Enable reading from data flash. */
            #endif
            break;
        }

        case BSP_WARM_START_POST_CLOCK: {
            #if BSP_CFG_OSPI_B_STARTUP_ENABLED && defined( BSP_CFG_OSPI_B_STARTUP_FN )
                R_BSP_OspiBInit( BSP_CFG_OSPI_B_STARTUP_FN, true );
            #endif
            break;
        }

        case BSP_WARM_START_POST_C: {
            err = R_IOPORT_Open( &g_ioport_ctrl, &IOPORT_CFG_NAME );
            assert( err == FSP_SUCCESS );

            err = R_ADC_Open( &g_adc_ctrl, &g_adc_cfg );
            assert( err == FSP_SUCCESS );

            err = R_ADC_ScanCfg( &g_adc_ctrl, &g_adc_channel_cfg );
            assert( err == FSP_SUCCESS );

            #if BSP_CFG_SDRAM_ENABLED
                R_BSP_SdramInit( true );
            #endif
            break;
        }
    }

}


void __assert_func( const char * file, int line, const char * func, const char * expr ) {
    FSP_PARAMETER_NOT_USED( file );
    FSP_PARAMETER_NOT_USED( line );
    FSP_PARAMETER_NOT_USED( func );
    FSP_PARAMETER_NOT_USED( expr );

    ( void ) R_BSP_PinAccessEnable();
    ( void ) R_BSP_PinWrite( LED3, BSP_IO_LEVEL_HIGH );
    ( void ) R_BSP_PinWrite( LED2, BSP_IO_LEVEL_LOW );
    ( void ) R_BSP_PinWrite( LED1, BSP_IO_LEVEL_LOW );

    __BKPT( 0 );
    while ( true ) ;
}
