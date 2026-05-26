// SIM_SCGC5 -> habilita os clocks
#define SIM_SCGC5      (*(volatile unsigned int *)0x40048038)

// PORTB_PCR19 -> controle do pino PTB19
#define PORTB_PCR19    (*(volatile unsigned int *)0x4004A04C)

// GPIOB_PDDR -> direção do pino
#define GPIOB_PDDR     (*(volatile unsigned int *)0x400FF054)

// GPIOB_PTOR -> inverte saída
#define GPIOB_PTOR     (*(volatile unsigned int *)0x400FF04C)

void wait(int n)
{
    volatile int i;
    volatile int j;

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < 7000; j++)
        {
        }
    }
}

int main(void)
{
    // habilita clock PORTB
    SIM_SCGC5 |= (1 << 10);

    // PTB19 como GPIO
    PORTB_PCR19 = (1 << 8);

    // PTB19 como saída
    GPIOB_PDDR |= (1 << 19);

    while(1)
    {
        GPIOB_PTOR = (1 << 19);

        wait(1000);
    }
}