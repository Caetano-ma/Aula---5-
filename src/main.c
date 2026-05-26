#include "MKL25Z4.h"
#include <zephyr/kernel.h>
#define LED_GREEN  (1 << 19)   // PTB19
#define LED_BLUE   (1 << 1)    // PTD1

#define LOW_THRESHOLD   3200    // próximo de 0V
#define HIGH_THRESHOLD  61000   // próximo de 3.3V (ADC 12 bits)

void ADC0_init(void);
uint16_t ADC0_read(void);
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
    // Habilita clock dos PORTs B e D
    SIM->SCGC5 |= SIM_SCGC5_PORTB_MASK | SIM_SCGC5_PORTD_MASK;

    // Configura LEDs como GPIO
    PORTB->PCR[19] = PORT_PCR_MUX(1);
    PORTD->PCR[1]  = PORT_PCR_MUX(1);

    PTB->PDDR |= LED_GREEN;
    PTD->PDDR |= LED_BLUE;

    // LEDs desligados inicialmente
    PTB->PSOR = LED_GREEN;
    PTD->PSOR = LED_BLUE;

    // Inicializa ADC
    ADC0_init();

  while (1)
{
    uint16_t value = ADC0_read();

    printk("ADC value: %d\n", value);

    // Apaga ambos primeiro
    PTB->PSOR = LED_GREEN;
    PTD->PSOR = LED_BLUE;

    if (value <= LOW_THRESHOLD)
    {
        PTB->PCOR = LED_GREEN;
    }
    else if (value >= HIGH_THRESHOLD)
    {
        PTD->PCOR = LED_BLUE;
    }

    wait(100);
}
}

void ADC0_init(void)
{
    // Clock do ADC0
    SIM->SCGC6 |= SIM_SCGC6_ADC0_MASK;

    // Clock do PORTB (PTB0 é analógico)
    SIM->SCGC5 |= SIM_SCGC5_PORTB_MASK;

    // PTB0 como analógico (desabilita função digital)
    PORTB->PCR[0] = 0;

    // Configuração do ADC
    ADC0->CFG1 =
        ADC_CFG1_MODE(3) |   // 16 bits (usa 12 bits efetivos)
        ADC_CFG1_ADICLK(0) | // clock bus
        ADC_CFG1_ADIV(1);    // divisor

    // Referência padrão VrefH/VrefL
    ADC0->SC2 = 0;

    // Calibração do ADC (recomendado)
    ADC0->SC3 = ADC_SC3_CAL_MASK;
    while (ADC0->SC3 & ADC_SC3_CAL_MASK);
}

uint16_t ADC0_read(void)
{
    // Seleciona canal ADC0_SE8 (PTB0)
    ADC0->SC1[0] = 8;

    // Aguarda conversão terminar
    while (!(ADC0->SC1[0] & ADC_SC1_COCO_MASK));

    return ADC0->R[0];
}
