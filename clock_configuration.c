/* STM32F103C8T6
   Custom Clock Configuration
   HSI 8 MHz → PLL x6 → SYSCLK 48 MHz
*/
#define RCC_BASE        0x40021000
#define FLASH_BASE      0x40022000
#define GPIOC_BASE      0x40011000
/* RCC Registers */
#define RCC_CR          (*(volatile unsigned int *)(RCC_BASE + 0x00))
#define RCC_CFGR        (*(volatile unsigned int *)(RCC_BASE + 0x04))
#define RCC_APB2ENR     (*(volatile unsigned int *)(RCC_BASE + 0x18))

/* FLASH Register */
#define FLASH_ACR       (*(volatile unsigned int *)(FLASH_BASE + 0x00))

/* GPIOC Registers */
#define GPIOC_CRH       (*(volatile unsigned int *)(GPIOC_BASE + 0x04))
#define GPIOC_ODR       (*(volatile unsigned int *)(GPIOC_BASE + 0x0C))


void delay(void) {
    volatile unsigned int i;
    for(i = 0; i < 500000; i++);
}
void clock_config(void) {
    /*--------------------------------
      1. Enable HSI
    --------------------------------*/
    RCC_CR |= (1 << 0);

    /* Wait until HSI is ready */
    while((RCC_CR & (1 << 1)) == 0);

    /*--------------------------------
      2. Flash Latency
         48 MHz → 2 wait states
    --------------------------------*/
    FLASH_ACR &= ~(7 << 0);
    FLASH_ACR |=  (2 << 0);

    /*--------------------------------
      3. AHB = SYSCLK / 1
         APB1 = HCLK / 2
         APB2 = HCLK / 1
         ADC = PCLK2 / 6
    --------------------------------*/

    RCC_CFGR &= ~(0xF << 4);      // AHB /1

    RCC_CFGR &= ~(0x7 << 8);      // APB1 /1 first
    RCC_CFGR |=  (0x4 << 8);      // APB1 /2

    RCC_CFGR &= ~(0x7 << 11);     // APB2 /1

    RCC_CFGR &= ~(0x3 << 14);     // ADC prescaler
    RCC_CFGR |=  (0x2 << 14);      // ADC /6

    /*--------------------------------
      4. PLL Source = HSI/2
         PLL = x6
    --------------------------------*/

    RCC_CFGR &= ~(1 << 16);        // PLL source = HSI/2

    RCC_CFGR &= ~(0xF << 18);      // Clear PLL multiplier
    RCC_CFGR |=  (0x4 << 18);      // PLL ×6

    /*--------------------------------
      5. Enable PLL
    --------------------------------*/

    RCC_CR |= (1 << 24);

    /* Wait until PLL is ready */
    while((RCC_CR & (1 << 25)) == 0);

    /*--------------------------------
      6. SYSCLK = PLL
    --------------------------------*/

    RCC_CFGR &= ~(0x3 << 0);       // Clear SW
    RCC_CFGR |=  (0x2 << 0);       // Select PLL

    /*--------------------------------
      7. Wait until PLL becomes SYSCLK
    --------------------------------*/

    while(((RCC_CFGR >> 2) & 0x3) != 0x2);
}

int main(void) {
    /* Configure clock */
    clock_config();

    /* Enable GPIOC clock */
    RCC_APB2ENR |= (1 << 4);

    /* PC13 output push-pull, 2 MHz */

    GPIOC_CRH &= ~(0xF << 20);
    GPIOC_CRH |=  (0x2 << 20);

    while(1) {
        /* LED ON */
        GPIOC_ODR &= ~(1 << 13);
        delay();

        /* LED OFF */
        GPIOC_ODR |= (1 << 13);
        delay();
    }
}