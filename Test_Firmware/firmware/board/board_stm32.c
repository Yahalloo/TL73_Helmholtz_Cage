/* NUCLEO-G474RE side of board.h. Pins are taken from the net list of the ordered V2.0 board. */
#include "board_stm32.h"

#include "board.h"
#include "config.h"
#include "stm32g4xx_ll_adc.h"

typedef struct { GPIO_TypeDef *port; uint16_t pin; } pin_t;

/*                                         X                     Y                     Z            */
static const pin_t DRV_EN[AXIS_COUNT] = {{ GPIOC, GPIO_PIN_10 }, { GPIOC, GPIO_PIN_11 }, { GPIOC, GPIO_PIN_12 }};
static const pin_t NFAULT[AXIS_COUNT] = {{ GPIOB, GPIO_PIN_12 }, { GPIOB, GPIO_PIN_15 }, { GPIOB, GPIO_PIN_10 }};
static const pin_t LED[LED_COUNT]     = {{ GPIOC, GPIO_PIN_9 },  { GPIOC, GPIO_PIN_8 },  { GPIOB, GPIO_PIN_9 }};
static const pin_t RUN_SENSE = { GPIOB, GPIO_PIN_5 };
static const pin_t FAN       = { GPIOB, GPIO_PIN_6 };
static const pin_t BUZZER    = { GPIOA, GPIO_PIN_12 };
static const pin_t SPARE     = { GPIOB, GPIO_PIN_4 };
static const pin_t MAG_CS    = { GPIOD, GPIO_PIN_2 };
static const pin_t MAG_DRDY  = { GPIOC, GPIO_PIN_2 };

/* PWM_A (IN2, coil +) and PWM_B (IN1, coil -) compare registers. */
static volatile uint32_t *const PWM_A[AXIS_COUNT] = { &TIM1->CCR2, &TIM1->CCR3, &TIM3->CCR1 };  /* PA9  PA10 PC6 */
static volatile uint32_t *const PWM_B[AXIS_COUNT] = { &TIM1->CCR4, &TIM1->CCR1, &TIM3->CCR2 };  /* PA11 PA8  PC7 */

/* ADC scan order. Each ADC loops over its list and DMA keeps the last ~1 ms in a ring. */
enum { A1_ISENSE_X, A1_NTC_COIL_X, A1_NTC_COIL_Z, A1_IPROPI_X, A1_MCU_TEMP, A1_VREFINT, A1_COUNT };
enum { A2_ISENSE_Y, A2_NTC_COIL_Y, A2_NTC_DRV_X, A2_IPROPI_Y, A2_IPROPI_Z, A2_COUNT };
enum { A3_ISENSE_Z, A3_NTC_DRV_Y, A3_NTC_DRV_Z, A3_COUNT };
#define A1_SCANS 56
#define A2_SCANS 142
#define A3_SCANS 236
static volatile uint16_t buf1[A1_SCANS][A1_COUNT], buf2[A2_SCANS][A2_COUNT], buf3[A3_SCANS][A3_COUNT];

static ADC_HandleTypeDef  hadc1, hadc2, hadc3;
static DMA_HandleTypeDef  hdma1, hdma2, hdma3;
static TIM_HandleTypeDef  htim1, htim3;
static UART_HandleTypeDef huart;
static I2C_HandleTypeDef  hi2c;
static SPI_HandleTypeDef  hspi;
static IWDG_HandleTypeDef hiwdg;

#define RX_SIZE 256u
#define TX_SIZE 2048u
static volatile uint8_t  rx_ring[RX_SIZE], tx_ring[TX_SIZE];
static volatile uint32_t rx_head, rx_tail, tx_head, tx_tail;

static uint32_t pwm_period = 170000000u / PWM_FREQ_DEFAULT_HZ;
static int      pwm_duty_a[AXIS_COUNT], pwm_duty_b[AXIS_COUNT];
static uint32_t reset_flags;

static void check(HAL_StatusTypeDef status)
{
    if (status != HAL_OK)
        board_panic();
}

/* All outputs to their safe state, then wait for the watchdog (or for a debugger). */
void board_panic(void)
{
    __disable_irq();
    GPIOC->BSRR = (uint32_t)(GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_12) << 16;
    for (;;) { }
}

static void write_pin(pin_t p, bool high)
{
    HAL_GPIO_WritePin(p.port, p.pin, high ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

static bool read_pin(pin_t p)
{
    return HAL_GPIO_ReadPin(p.port, p.pin) == GPIO_PIN_SET;
}

static void config_pin(GPIO_TypeDef *port, uint32_t pins, uint32_t mode, uint32_t pull, uint32_t af)
{
    GPIO_InitTypeDef g = { .Pin = pins, .Mode = mode, .Pull = pull, .Speed = GPIO_SPEED_FREQ_LOW, .Alternate = af };
    HAL_GPIO_Init(port, &g);
}

/* ---------------------------------------------------------------- setup */

static void init_clock(void)
{
    __HAL_RCC_SYSCFG_CLK_ENABLE();
    __HAL_RCC_PWR_CLK_ENABLE();
    HAL_PWREx_DisableUCPDDeadBattery();   /* removes the 5.1 k pull-downs on PB4 and PB6 */
    check(HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1_BOOST));

    RCC_OscInitTypeDef osc = {
        .OscillatorType = RCC_OSCILLATORTYPE_HSI | RCC_OSCILLATORTYPE_LSI,
        .HSIState = RCC_HSI_ON,
        .HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT,
        .LSIState = RCC_LSI_ON,
        .PLL = { .PLLState = RCC_PLL_ON, .PLLSource = RCC_PLLSOURCE_HSI, .PLLM = RCC_PLLM_DIV4,
                 .PLLN = 85, .PLLP = RCC_PLLP_DIV2, .PLLQ = RCC_PLLQ_DIV2, .PLLR = RCC_PLLR_DIV2 },
    };
    check(HAL_RCC_OscConfig(&osc));       /* 16 MHz / 4 x 85 / 2 = 170 MHz */

    RCC_ClkInitTypeDef clk = {
        .ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2,
        .SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK,
        .AHBCLKDivider = RCC_SYSCLK_DIV1,
        .APB1CLKDivider = RCC_HCLK_DIV1,
        .APB2CLKDivider = RCC_HCLK_DIV1,
    };
    check(HAL_RCC_ClockConfig(&clk, FLASH_LATENCY_4));

    RCC_PeriphCLKInitTypeDef per = {
        .PeriphClockSelection = RCC_PERIPHCLK_LPUART1 | RCC_PERIPHCLK_I2C1 | RCC_PERIPHCLK_ADC12 | RCC_PERIPHCLK_ADC345,
        .Lpuart1ClockSelection = RCC_LPUART1CLKSOURCE_PCLK1,
        .I2c1ClockSelection = RCC_I2C1CLKSOURCE_HSI,
        .Adc12ClockSelection = RCC_ADC12CLKSOURCE_SYSCLK,
        .Adc345ClockSelection = RCC_ADC345CLKSOURCE_SYSCLK,
    };
    check(HAL_RCCEx_PeriphCLKConfig(&per));
}

static void init_pins(void)
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOD_CLK_ENABLE();

    for (int i = 0; i < AXIS_COUNT; i++)
        write_pin(DRV_EN[i], false);
    write_pin(FAN, false);
    write_pin(BUZZER, false);
    write_pin(MAG_CS, true);

    config_pin(GPIOC, GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_8 | GPIO_PIN_9, GPIO_MODE_OUTPUT_PP, GPIO_NOPULL, 0);
    config_pin(GPIOB, GPIO_PIN_6 | GPIO_PIN_9, GPIO_MODE_OUTPUT_PP, GPIO_NOPULL, 0);
    config_pin(GPIOA, GPIO_PIN_12, GPIO_MODE_OUTPUT_PP, GPIO_NOPULL, 0);
    config_pin(GPIOD, GPIO_PIN_2, GPIO_MODE_OUTPUT_PP, GPIO_NOPULL, 0);

    config_pin(GPIOB, GPIO_PIN_10 | GPIO_PIN_12 | GPIO_PIN_15, GPIO_MODE_INPUT, GPIO_NOPULL, 0);
    /* RUN_SENSE is driven through 100 k: an internal pull-up would read "closed" with the switch open. */
    config_pin(GPIOB, GPIO_PIN_5, GPIO_MODE_INPUT, GPIO_NOPULL, 0);
    config_pin(GPIOC, GPIO_PIN_2, GPIO_MODE_INPUT, GPIO_PULLDOWN, 0);

    config_pin(GPIOA, GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_4, GPIO_MODE_ANALOG, GPIO_NOPULL, 0);
    config_pin(GPIOB, GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_13, GPIO_MODE_ANALOG, GPIO_NOPULL, 0);
    config_pin(GPIOC, GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5, GPIO_MODE_ANALOG, GPIO_NOPULL, 0);

    config_pin(GPIOA, GPIO_PIN_2, GPIO_MODE_AF_PP, GPIO_NOPULL, GPIO_AF12_LPUART1);
    config_pin(GPIOA, GPIO_PIN_3, GPIO_MODE_AF_PP, GPIO_PULLUP, GPIO_AF12_LPUART1);
    config_pin(GPIOA, GPIO_PIN_5 | GPIO_PIN_7, GPIO_MODE_AF_PP, GPIO_NOPULL, GPIO_AF5_SPI1);
    config_pin(GPIOA, GPIO_PIN_6, GPIO_MODE_AF_PP, GPIO_PULLDOWN, GPIO_AF5_SPI1);
    config_pin(GPIOA, GPIO_PIN_15, GPIO_MODE_AF_OD, GPIO_NOPULL, GPIO_AF4_I2C1);
    config_pin(GPIOB, GPIO_PIN_7, GPIO_MODE_AF_OD, GPIO_NOPULL, GPIO_AF4_I2C1);
}

static void init_pwm_timer(TIM_HandleTypeDef *h, TIM_TypeDef *tim, const uint32_t *channels, int count)
{
    h->Instance = tim;
    h->Init.Prescaler = 0;
    h->Init.CounterMode = TIM_COUNTERMODE_UP;
    h->Init.Period = pwm_period - 1;
    h->Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    h->Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    check(HAL_TIM_PWM_Init(h));
    TIM_OC_InitTypeDef oc = {
        .OCMode = TIM_OCMODE_PWM1, .Pulse = 0, .OCPolarity = TIM_OCPOLARITY_HIGH, .OCFastMode = TIM_OCFAST_DISABLE,
        .OCIdleState = TIM_OCIDLESTATE_RESET, .OCNIdleState = TIM_OCNIDLESTATE_RESET, .OCNPolarity = TIM_OCNPOLARITY_HIGH,
    };
    for (int i = 0; i < count; i++) {
        check(HAL_TIM_PWM_ConfigChannel(h, &oc, channels[i]));
        check(HAL_TIM_PWM_Start(h, channels[i]));
    }
}

static void init_pwm(void)
{
    static const uint32_t ch1[] = { TIM_CHANNEL_1, TIM_CHANNEL_2, TIM_CHANNEL_3, TIM_CHANNEL_4 };
    static const uint32_t ch3[] = { TIM_CHANNEL_1, TIM_CHANNEL_2 };
    __HAL_RCC_TIM1_CLK_ENABLE();
    __HAL_RCC_TIM3_CLK_ENABLE();
    init_pwm_timer(&htim1, TIM1, ch1, 4);
    init_pwm_timer(&htim3, TIM3, ch3, 2);
    /* The pins change over only now that the timers are driving them low. */
    config_pin(GPIOA, GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10, GPIO_MODE_AF_PP, GPIO_NOPULL, GPIO_AF6_TIM1);
    config_pin(GPIOA, GPIO_PIN_11, GPIO_MODE_AF_PP, GPIO_NOPULL, GPIO_AF11_TIM1);
    config_pin(GPIOC, GPIO_PIN_6 | GPIO_PIN_7, GPIO_MODE_AF_PP, GPIO_NOPULL, GPIO_AF2_TIM3);
}

typedef struct { uint32_t channel, sampling; } adc_input_t;

static void init_adc(ADC_HandleTypeDef *h, ADC_TypeDef *adc, DMA_HandleTypeDef *hdma, DMA_Channel_TypeDef *dma,
                     uint32_t request, const adc_input_t *in, int count, volatile uint16_t *buffer, uint32_t length)
{
    static const uint32_t RANK[] = { ADC_REGULAR_RANK_1, ADC_REGULAR_RANK_2, ADC_REGULAR_RANK_3,
                                     ADC_REGULAR_RANK_4, ADC_REGULAR_RANK_5, ADC_REGULAR_RANK_6 };
    h->Instance = adc;
    h->Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;     /* 42.5 MHz */
    h->Init.Resolution = ADC_RESOLUTION_12B;
    h->Init.DataAlign = ADC_DATAALIGN_RIGHT;
    h->Init.GainCompensation = 0;
    h->Init.ScanConvMode = ADC_SCAN_ENABLE;
    h->Init.EOCSelection = ADC_EOC_SEQ_CONV;
    h->Init.LowPowerAutoWait = DISABLE;
    h->Init.ContinuousConvMode = ENABLE;
    h->Init.NbrOfConversion = (uint32_t)count;
    h->Init.DiscontinuousConvMode = DISABLE;
    h->Init.ExternalTrigConv = ADC_SOFTWARE_START;
    h->Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
    h->Init.SamplingMode = ADC_SAMPLING_MODE_NORMAL;
    h->Init.DMAContinuousRequests = ENABLE;
    h->Init.Overrun = ADC_OVR_DATA_OVERWRITTEN;
    h->Init.OversamplingMode = DISABLE;
    check(HAL_ADC_Init(h));

    for (int i = 0; i < count; i++) {
        ADC_ChannelConfTypeDef c = {
            .Channel = in[i].channel, .Rank = RANK[i], .SamplingTime = in[i].sampling,
            .SingleDiff = ADC_SINGLE_ENDED, .OffsetNumber = ADC_OFFSET_NONE, .Offset = 0,
        };
        check(HAL_ADC_ConfigChannel(h, &c));
    }

    hdma->Instance = dma;
    hdma->Init.Request = request;
    hdma->Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma->Init.PeriphInc = DMA_PINC_DISABLE;
    hdma->Init.MemInc = DMA_MINC_ENABLE;
    hdma->Init.PeriphDataAlignment = DMA_PDATAALIGN_HALFWORD;
    hdma->Init.MemDataAlignment = DMA_MDATAALIGN_HALFWORD;
    hdma->Init.Mode = DMA_CIRCULAR;
    hdma->Init.Priority = DMA_PRIORITY_HIGH;
    check(HAL_DMA_Init(hdma));
    __HAL_LINKDMA(h, DMA_Handle, *hdma);

    check(HAL_ADCEx_Calibration_Start(h, ADC_SINGLE_ENDED));
    check(HAL_ADC_Start_DMA(h, (uint32_t *)(uintptr_t)buffer, length));
}

static void init_adcs(void)
{
    #define FAST ADC_SAMPLETIME_47CYCLES_5     /* 1.1 us */
    #define SLOW ADC_SAMPLETIME_247CYCLES_5    /* 5.8 us, needed by the internal channels */
    static const adc_input_t in1[A1_COUNT] = {
        [A1_ISENSE_X]   = { ADC_CHANNEL_1, FAST },    /* PA0 */
        [A1_NTC_COIL_X] = { ADC_CHANNEL_2, FAST },    /* PA1 */
        [A1_NTC_COIL_Z] = { ADC_CHANNEL_6, FAST },    /* PC0 */
        [A1_IPROPI_X]   = { ADC_CHANNEL_9, FAST },    /* PC3 */
        [A1_MCU_TEMP]   = { ADC_CHANNEL_TEMPSENSOR_ADC1, SLOW },
        [A1_VREFINT]    = { ADC_CHANNEL_VREFINT, SLOW },
    };
    static const adc_input_t in2[A2_COUNT] = {
        [A2_ISENSE_Y]   = { ADC_CHANNEL_17, FAST },   /* PA4 */
        [A2_NTC_COIL_Y] = { ADC_CHANNEL_7, FAST },    /* PC1 */
        [A2_NTC_DRV_X]  = { ADC_CHANNEL_11, FAST },   /* PC5 */
        [A2_IPROPI_Y]   = { ADC_CHANNEL_12, FAST },   /* PB2 */
        [A2_IPROPI_Z]   = { ADC_CHANNEL_5, FAST },    /* PC4 */
    };
    static const adc_input_t in3[A3_COUNT] = {
        [A3_ISENSE_Z]   = { ADC_CHANNEL_12, FAST },   /* PB0 */
        [A3_NTC_DRV_Y]  = { ADC_CHANNEL_5, FAST },    /* PB13 */
        [A3_NTC_DRV_Z]  = { ADC_CHANNEL_1, FAST },    /* PB1 */
    };
    __HAL_RCC_ADC12_CLK_ENABLE();
    __HAL_RCC_ADC345_CLK_ENABLE();
    __HAL_RCC_DMAMUX1_CLK_ENABLE();
    __HAL_RCC_DMA1_CLK_ENABLE();
    init_adc(&hadc1, ADC1, &hdma1, DMA1_Channel1, DMA_REQUEST_ADC1, in1, A1_COUNT, &buf1[0][0], A1_SCANS * A1_COUNT);
    init_adc(&hadc2, ADC2, &hdma2, DMA1_Channel2, DMA_REQUEST_ADC2, in2, A2_COUNT, &buf2[0][0], A2_SCANS * A2_COUNT);
    init_adc(&hadc3, ADC3, &hdma3, DMA1_Channel3, DMA_REQUEST_ADC3, in3, A3_COUNT, &buf3[0][0], A3_SCANS * A3_COUNT);
    HAL_Delay(3);     /* fill the rings before anything reads them */
}

static void init_serial(void)
{
    __HAL_RCC_LPUART1_CLK_ENABLE();
    huart.Instance = LPUART1;
    huart.Init.BaudRate = 115200;
    huart.Init.WordLength = UART_WORDLENGTH_8B;
    huart.Init.StopBits = UART_STOPBITS_1;
    huart.Init.Parity = UART_PARITY_NONE;
    huart.Init.Mode = UART_MODE_TX_RX;
    huart.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart.Init.ClockPrescaler = UART_PRESCALER_DIV1;
    check(HAL_UART_Init(&huart));
    LPUART1->CR1 |= USART_CR1_RXNEIE_RXFNEIE;
    HAL_NVIC_SetPriority(LPUART1_IRQn, 2, 0);
    HAL_NVIC_EnableIRQ(LPUART1_IRQn);
}

static void init_magnetometer_buses(void)
{
    __HAL_RCC_I2C1_CLK_ENABLE();
    hi2c.Instance = I2C1;
    hi2c.Init.Timing = 0x00303D5B;             /* 100 kHz from the 16 MHz HSI */
    hi2c.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
    hi2c.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
    hi2c.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
    hi2c.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
    check(HAL_I2C_Init(&hi2c));

    __HAL_RCC_SPI1_CLK_ENABLE();
    hspi.Instance = SPI1;
    hspi.Init.Mode = SPI_MODE_MASTER;
    hspi.Init.Direction = SPI_DIRECTION_2LINES;
    hspi.Init.DataSize = SPI_DATASIZE_8BIT;
    hspi.Init.CLKPolarity = SPI_POLARITY_LOW;
    hspi.Init.CLKPhase = SPI_PHASE_1EDGE;
    hspi.Init.NSS = SPI_NSS_SOFT;
    hspi.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_256;   /* 664 kHz, RM3100 limit is 1 MHz */
    hspi.Init.FirstBit = SPI_FIRSTBIT_MSB;
    hspi.Init.TIMode = SPI_TIMODE_DISABLE;
    hspi.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
    hspi.Init.NSSPMode = SPI_NSS_PULSE_DISABLE;
    check(HAL_SPI_Init(&hspi));
}

void board_init(void)
{
    reset_flags = RCC->CSR;
    __HAL_RCC_CLEAR_RESET_FLAGS();
    init_pins();                               /* first, so DRV_EN is driven low as early as possible */
    init_clock();
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
    init_pwm();
    init_serial();
    init_adcs();
    init_magnetometer_buses();
}

void board_start_tick(void)
{
    __HAL_RCC_TIM6_CLK_ENABLE();
    TIM6->PSC = 170 - 1;
    TIM6->ARR = 1000 - 1;
    TIM6->EGR = TIM_EGR_UG;
    TIM6->SR = 0;
    TIM6->DIER = TIM_DIER_UIE;
    HAL_NVIC_SetPriority(TIM6_DAC_IRQn, 1, 0);
    HAL_NVIC_EnableIRQ(TIM6_DAC_IRQn);
    TIM6->CR1 = TIM_CR1_CEN;

    /* A crash with a bridge on is the one case the board cannot stop by itself, so the watchdog must.
     * After a watchdog reset DRV_EN floats and its pull-down puts the drivers to sleep. */
    __HAL_DBGMCU_FREEZE_IWDG();
    hiwdg.Instance = IWDG;
    hiwdg.Init.Prescaler = IWDG_PRESCALER_16;
    hiwdg.Init.Reload = 1000;                  /* 0.5 s at 32 kHz */
    hiwdg.Init.Window = IWDG_WINDOW_DISABLE;
    check(HAL_IWDG_Init(&hiwdg));
}

void board_kick_watchdog(void)
{
    HAL_IWDG_Refresh(&hiwdg);
}

/* ---------------------------------------------------------------- board.h */

uint32_t board_millis(void) { return HAL_GetTick(); }

const char *board_reset_cause(void)
{
    if (reset_flags & RCC_CSR_IWDGRSTF) return "WATCHDOG";
    if (reset_flags & RCC_CSR_SFTRSTF)  return "SOFTWARE";
    if (reset_flags & RCC_CSR_BORRSTF)  return "POWER";
    return "PIN";
}

void board_lock(void)
{
    NVIC_DisableIRQ(TIM6_DAC_IRQn);
    __DSB();
    __ISB();
}

void board_unlock(void) { NVIC_EnableIRQ(TIM6_DAC_IRQn); }

static float mean(const volatile uint16_t *first, int scans, int stride)
{
    uint32_t sum = 0;
    for (int i = 0; i < scans; i++)
        sum += first[i * stride];
    return (float)sum / (float)scans;
}

void board_read_adc(board_adc_t *out)
{
    #define AVG1(ch) mean(&buf1[0][ch], A1_SCANS, A1_COUNT)
    #define AVG2(ch) mean(&buf2[0][ch], A2_SCANS, A2_COUNT)
    #define AVG3(ch) mean(&buf3[0][ch], A3_SCANS, A3_COUNT)
    out->isense[AXIS_X] = AVG1(A1_ISENSE_X);
    out->isense[AXIS_Y] = AVG2(A2_ISENSE_Y);
    out->isense[AXIS_Z] = AVG3(A3_ISENSE_Z);
    out->ipropi[AXIS_X] = AVG1(A1_IPROPI_X);
    out->ipropi[AXIS_Y] = AVG2(A2_IPROPI_Y);
    out->ipropi[AXIS_Z] = AVG2(A2_IPROPI_Z);
    out->ntc_driver[AXIS_X] = AVG2(A2_NTC_DRV_X);
    out->ntc_driver[AXIS_Y] = AVG3(A3_NTC_DRV_Y);
    out->ntc_driver[AXIS_Z] = AVG3(A3_NTC_DRV_Z);
    out->ntc_coil[AXIS_X] = AVG1(A1_NTC_COIL_X);
    out->ntc_coil[AXIS_Y] = AVG2(A2_NTC_COIL_Y);
    out->ntc_coil[AXIS_Z] = AVG1(A1_NTC_COIL_Z);

    /* The factory calibration values were taken with a 3.0 V reference. */
    float vref = AVG1(A1_VREFINT);
    out->vdda_mv = (float)VREFINT_CAL_VREF * (float)*VREFINT_CAL_ADDR / (vref > 1.0f ? vref : 1.0f);
    float ts = AVG1(A1_MCU_TEMP) * out->vdda_mv / (float)TEMPSENSOR_CAL_VREFANALOG;
    float cal1 = (float)*TEMPSENSOR_CAL1_ADDR, cal2 = (float)*TEMPSENSOR_CAL2_ADDR;
    out->mcu_temp_c = (ts - cal1) * (float)(TEMPSENSOR_CAL2_TEMP - TEMPSENSOR_CAL1_TEMP) / (cal2 - cal1)
                    + (float)TEMPSENSOR_CAL1_TEMP;
}

bool board_stop_switch_closed(void) { return read_pin(RUN_SENSE); }
bool board_nfault_high(int axis)    { return read_pin(NFAULT[axis]); }

void board_driver_enable(int axis, bool on) { write_pin(DRV_EN[axis], on); }

void board_driver_clear_pulse(int axis)
{
    /* The DRV8262 needs 20 to 40 us. Longer than 120 us would put it to sleep, so no interrupts here. */
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    write_pin(DRV_EN[axis], false);
    uint32_t start = DWT->CYCCNT;
    while (DWT->CYCCNT - start < 30u * 170u) { }
    write_pin(DRV_EN[axis], true);
    __set_PRIMASK(primask);
}

static uint32_t compare_value(int duty)
{
    return (uint32_t)((uint64_t)pwm_period * (uint32_t)duty / DUTY_FULL);
}

void board_pwm_set(int axis, int duty_a, int duty_b)
{
    pwm_duty_a[axis] = duty_a;
    pwm_duty_b[axis] = duty_b;
    *PWM_A[axis] = compare_value(duty_a);
    *PWM_B[axis] = compare_value(duty_b);
}

void board_pwm_frequency(uint32_t hz)
{
    pwm_period = 170000000u / hz;
    TIM1->ARR = pwm_period - 1;
    TIM3->ARR = pwm_period - 1;
    for (int i = 0; i < AXIS_COUNT; i++)
        board_pwm_set(i, pwm_duty_a[i], pwm_duty_b[i]);
}

void board_led(int led, bool on) { write_pin(LED[led], on); }
void board_fan(bool on)          { write_pin(FAN, on); }
void board_buzzer(bool on)       { write_pin(BUZZER, on); }
bool board_spare_level(void)     { return read_pin(SPARE); }

void board_spare(int mode)
{
    write_pin(SPARE, mode == SPARE_HIGH);
    if (mode == SPARE_INPUT)
        config_pin(SPARE.port, SPARE.pin, GPIO_MODE_INPUT, GPIO_PULLDOWN, 0);
    else
        config_pin(SPARE.port, SPARE.pin, GPIO_MODE_OUTPUT_PP, GPIO_NOPULL, 0);
}

bool board_mag_drdy(void) { return read_pin(MAG_DRDY); }

#define MAG_TIMEOUT_MS 5

bool board_mag_read(int bus, uint8_t addr, uint8_t reg, uint8_t *data, size_t len)
{
    if (bus == MAG_BUS_I2C)
        return HAL_I2C_Mem_Read(&hi2c, (uint16_t)(addr << 1), reg, I2C_MEMADD_SIZE_8BIT, data, (uint16_t)len, MAG_TIMEOUT_MS) == HAL_OK;
    uint8_t cmd = reg | 0x80;
    write_pin(MAG_CS, false);
    bool ok = HAL_SPI_Transmit(&hspi, &cmd, 1, MAG_TIMEOUT_MS) == HAL_OK
           && HAL_SPI_Receive(&hspi, data, (uint16_t)len, MAG_TIMEOUT_MS) == HAL_OK;
    write_pin(MAG_CS, true);
    return ok;
}

bool board_mag_write(int bus, uint8_t addr, uint8_t reg, const uint8_t *data, size_t len)
{
    if (bus == MAG_BUS_I2C)
        return HAL_I2C_Mem_Write(&hi2c, (uint16_t)(addr << 1), reg, I2C_MEMADD_SIZE_8BIT, (uint8_t *)(uintptr_t)data, (uint16_t)len, MAG_TIMEOUT_MS) == HAL_OK;
    write_pin(MAG_CS, false);
    bool ok = HAL_SPI_Transmit(&hspi, &reg, 1, MAG_TIMEOUT_MS) == HAL_OK
           && HAL_SPI_Transmit(&hspi, (uint8_t *)(uintptr_t)data, (uint16_t)len, MAG_TIMEOUT_MS) == HAL_OK;
    write_pin(MAG_CS, true);
    return ok;
}

int board_getc(void)
{
    if (rx_tail == rx_head)
        return -1;
    int c = rx_ring[rx_tail % RX_SIZE];
    rx_tail++;
    return c;
}

void board_write(const char *data, size_t len)
{
    if (len > TX_SIZE - (tx_head - tx_tail))
        return;                                /* drop whole lines, never part of one */
    for (size_t i = 0; i < len; i++)
        tx_ring[(tx_head + i) % TX_SIZE] = (uint8_t)data[i];
    tx_head += len;
    HAL_NVIC_DisableIRQ(LPUART1_IRQn);
    LPUART1->CR1 |= USART_CR1_TXEIE_TXFNFIE;
    HAL_NVIC_EnableIRQ(LPUART1_IRQn);
}

void LPUART1_IRQHandler(void)
{
    uint32_t isr = LPUART1->ISR;
    if (isr & USART_ISR_RXNE_RXFNE) {
        uint8_t c = (uint8_t)LPUART1->RDR;
        if (rx_head - rx_tail < RX_SIZE)
            rx_ring[rx_head++ % RX_SIZE] = c;
    }
    if (isr & (USART_ISR_ORE | USART_ISR_FE | USART_ISR_NE))
        LPUART1->ICR = USART_ICR_ORECF | USART_ICR_FECF | USART_ICR_NECF;
    if ((LPUART1->CR1 & USART_CR1_TXEIE_TXFNFIE) && (isr & USART_ISR_TXE_TXFNF)) {
        if (tx_tail != tx_head)
            LPUART1->TDR = tx_ring[tx_tail++ % TX_SIZE];
        if (tx_tail == tx_head)
            LPUART1->CR1 &= ~USART_CR1_TXEIE_TXFNFIE;
    }
}
