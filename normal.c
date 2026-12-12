#define RCC_BASE 0x40021000
#define RCC_APB2ENR (*(volatile unsigned int*)(RCC_BASE + 24))

// GPIOC Register
#define GPIOC_BASE 0x40011000
#define GPIOC_CRH  (*(volatile unsigned int*)(GPIOC_BASE + 4))
#define GPIOC_BSRR (*(volatile unsigned int*)(GPIOC_BASE + 16))
#define GPIOC_BRR  (*(volatile unsigned int*)(GPIOC_BASE + 20))

void delay(void)
{
    for(volatile int i = 0; i < 500000; i++);
}

int main(void)
{
    // Enable GPIOC Clock
    RCC_APB2ENR |= (1 << 4);

    // Configure PC13 as Output Push-Pull
    GPIOC_CRH &= ~(15 << 20);
    GPIOC_CRH |= (2 << 20);

    while(1)
    {
        // LED ON
        GPIOC_BRR = (1 << 13);
        delay();

        // LED OFF
        GPIOC_BSRR = (1 << 13);
        delay();
    }
}
