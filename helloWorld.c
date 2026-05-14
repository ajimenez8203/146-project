#include "ti_msp_dl_config.h"
#include <stdio.h>
#include <stdint.h>

static void adc_setup_manual(void)
{
    DL_ADC12_ClockConfig adcClockConfig =
    {
        .clockSel = DL_ADC12_CLOCK_SYSOSC,
        .divideRatio = DL_ADC12_CLOCK_DIVIDE_4,
        .freqRange = DL_ADC12_CLOCK_FREQ_RANGE_24_TO_32,
    };

    // Force clean ADC1 setup
    DL_ADC12_reset(ADC1);
    DL_ADC12_enablePower(ADC1);
    delay_cycles(POWER_STARTUP_DELAY);

    DL_ADC12_setClockConfig(ADC1, &adcClockConfig);

    DL_ADC12_initSingleSample(ADC1,
        DL_ADC12_REPEAT_MODE_ENABLED,
        DL_ADC12_SAMPLING_SOURCE_MANUAL,
        DL_ADC12_TRIG_SRC_SOFTWARE,
        DL_ADC12_SAMP_CONV_RES_12_BIT,
        DL_ADC12_SAMP_CONV_DATA_FORMAT_UNSIGNED);

    // ADC1 channel 0 = PA15 / A1_0
    DL_ADC12_configConversionMem(ADC1,
        DL_ADC12_MEM_IDX_0,
        DL_ADC12_INPUT_CHAN_0,
        DL_ADC12_REFERENCE_VOLTAGE_VDDA,
        DL_ADC12_SAMPLE_TIMER_SOURCE_SCOMP0,
        DL_ADC12_AVERAGING_MODE_DISABLED,
        DL_ADC12_BURN_OUT_SOURCE_DISABLED,
        DL_ADC12_TRIGGER_MODE_TRIGGER_NEXT,
        DL_ADC12_WINDOWS_COMP_MODE_DISABLED);

    DL_ADC12_setPowerDownMode(ADC1, DL_ADC12_POWER_DOWN_MODE_MANUAL);

    DL_ADC12_enableConversions(ADC1);
}

int main(void)
{
    SYSCFG_DL_init();

    adc_setup_manual();

    printf("\nMANUAL ADC1 PA15 TEST\n");

    while (1)
    {
        DL_ADC12_startConversion(ADC1);

        // Same read pattern as your Lab 7 ADC code
        delay_cycles(600);

        DL_ADC12_stopConversion(ADC1);

        while (DL_ADC12_isConversionStarted(ADC1))
        {
        }

        uint16_t adc = DL_ADC12_getMemResult(ADC1, DL_ADC12_MEM_IDX_0);
        uint32_t percent = ((uint32_t) adc * 100U) / 4095U;

        printf("ADC = %u | Percent = %u%%\n", adc, percent);

        delay_cycles(3200000);
    }
}
