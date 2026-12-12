#define RCC_APB2ENR   (*(volatile unsigned int *)0x40021018)
#define GPIOC_CRH     (*(volatile unsigned int *)0x40011004)

// Peripheral bit-band calculation
#define PERIPH_BASE       0x40000000
#define BITBAND_BASE      0x42000000

void bit_band_write(unsigned int address,
                    unsigned int bit,
                    unsigned int value)
{
    unsigned int alias_address;

    alias_address = BITBAND_BASE
                  + (address - PERIPH_BASE) * 32
                  + bit * 4;

    *(volatile unsigned int *)alias_address = value;
}

void delay(volatile unsigned int count)
{
    while (count--);
}

int main(void)
{
    // Enable GPIOC clock
    RCC_APB2ENR |= (1 << 4);

    // Configure PC13 as output push-pull, 2 MHz
    GPIOC_CRH &= ~(0xF << 20);
    GPIOC_CRH |= (0x2 << 20);

    while (1)
    {
        // LED ON (PC13 = 0)
        bit_band_write(0x4001100C, 13, 0);
        delay(1000000);

        // LED OFF (PC13 = 1)
        bit_band_write(0x4001100C, 13, 1);
        delay(1000000);
    }
}
