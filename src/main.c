#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/sys/printk.h>
#include <pwm_z42.h>
#include <stdio.h>
#define PERC_VERMELHO 70
#define PERC_VERDE    30

#define TPM_MODULE 1000

static const struct device *uart =
    DEVICE_DT_GET(DT_CHOSEN(zephyr_console));

static int ler_intensidade(void) // função para ler o input do usuário corretamente
{
    char buf[4];
    int i = 0;
    unsigned char c;

    printk("Digite intensidade (0-100) e ENTER:\n");

    while (1) {

        /* espera byte chegar */
        while (uart_poll_in(uart, &c) != 0) {
            k_msleep(10);
        }

        /* ENTER */
        if (c == '\r' || c == '\n') {
            if (i == 0) continue; // ignora ENTER vazio
            buf[i] = '\0';
            break;
        }

        /* aceita só números */
        if (c >= '0' && c <= '9' && i < (int)sizeof(buf) - 1) {
            buf[i++] = c;
            printk("%c", c); // eco no terminal (IMPORTANTE p/ debug)
        }
    }

    printk("\n");

    return atoi(buf);
}

int main(void)
{
    uint16_t duty_vermelho;
    uint16_t duty_verde;

    if (!device_is_ready(uart)) {
        printk("UART nao inicializada!\n");
        return 0;
    }

    pwm_tpm_Init(TPM2, TPM_PLLFLL, TPM_MODULE, TPM_CLK, PS_128, EDGE_PWM);

    pwm_tpm_Ch_Init(TPM2, 0, TPM_PWM_H, GPIOB, 18); // vermelho
    pwm_tpm_Ch_Init(TPM2, 1, TPM_PWM_H, GPIOB, 19); // verde

    //primeira inicialização
    int intensidade = 50; // brilho inicial 50%
    duty_vermelho = (TPM_MODULE * (100 - (intensidade * PERC_VERMELHO / 100))) / 100; // lógica inversa do LED
    duty_verde    = (TPM_MODULE * (100 - (intensidade * PERC_VERDE / 100))) / 100;

    pwm_tpm_CnV(TPM2, 0, duty_vermelho);
    pwm_tpm_CnV(TPM2, 1, duty_verde);
    while (1) {

        intensidade = ler_intensidade(); // joga para a função ler intensidade e retorna o valor da intensidade

        if (intensidade < 0) intensidade = 0;
        if (intensidade > 100) intensidade = 100;

        // intensidade = 0 (LED apagado) ... 100 (LED máximo)
        duty_vermelho = (TPM_MODULE * (100 - (intensidade * PERC_VERMELHO / 100))) / 100;
        duty_verde    = (TPM_MODULE * (100 - (intensidade * PERC_VERDE / 100))) / 100;

        pwm_tpm_CnV(TPM2, 0, duty_vermelho);
        pwm_tpm_CnV(TPM2, 1, duty_verde);

        printk(" -> OK: %d%%\n\n", intensidade);
    }
}