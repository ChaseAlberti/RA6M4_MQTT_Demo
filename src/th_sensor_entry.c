#include "th_sensor.h"

#define ADC_VCC_MICROVOLT                       ( 3300000 )
#define ADC_RESOLUTION                          ( 12U )
#define ADC_REFERENCE_CALIBRATION_TEMPERATURE   ( 127 )

volatile bool adc_callback_flag = false;

void th_sensor_entry( void ) {
    fsp_err_t err = FSP_SUCCESS;
    uint16_t measurement = 0;
    int32_t temperature = 0;
    int32_t v1_uv = 0;
    int32_t vs_uv = 0;
    adc_info_t adc_info;

    err = R_ADC_InfoGet( &g_adc_ctrl, &adc_info );
    assert( err == FSP_SUCCESS );

    while ( true ) {
        adc_callback_flag = false;
        err = R_ADC_ScanStart( &g_adc_ctrl );
        assert( err == FSP_SUCCESS );

        while ( !adc_callback_flag ) {
            tx_thread_sleep( 10 );
        }

        err = R_ADC_Read( &g_adc_ctrl, ADC_CHANNEL_TEMPERATURE, &measurement );
        assert( err == FSP_SUCCESS );

        v1_uv = ( ADC_VCC_MICROVOLT >> ADC_RESOLUTION ) * ( int32_t )( adc_info.calibration_data );
        vs_uv = ( ADC_VCC_MICROVOLT >> ADC_RESOLUTION ) * ( int32_t )( measurement );
        temperature = ( ( vs_uv - v1_uv ) / adc_info.slope_microvolts ) + ADC_REFERENCE_CALIBRATION_TEMPERATURE;

        tx_queue_send( &g_temperature_queue, &temperature, TX_NO_WAIT );

        tx_thread_sleep( 1000 );
    }
}

void adc_callback( adc_callback_args_t * p_args ) {
    FSP_PARAMETER_NOT_USED( p_args );
    adc_callback_flag = true;
}
