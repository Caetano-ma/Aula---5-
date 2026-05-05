#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>

// Tempos dos estados (ms)
#define TEMPO_VERMELHO 3000
#define TEMPO_VERDE    3000
#define TEMPO_AMARELO  1000

// Device Tree aliases
#define LED_VERMELHO_NODE DT_ALIAS(led2)
#define LED_VERDE_NODE    DT_ALIAS(led0)

// Verificações
#if !DT_NODE_HAS_STATUS(LED_VERMELHO_NODE, okay)
#error "Alias led_vermelho não definido"
#endif


#if !DT_NODE_HAS_STATUS(LED_VERDE_NODE, okay)
#error "Alias led_verde não definido"
#endif

// Estruturas GPIO
static const struct gpio_dt_spec led_vermelho = GPIO_DT_SPEC_GET(LED_VERMELHO_NODE, gpios);
static const struct gpio_dt_spec led_verde    = GPIO_DT_SPEC_GET(LED_VERDE_NODE, gpios);

// Estados do semáforo
typedef enum {
    VERMELHO,
    VERDE,
    AMARELO
} estado_t;

// Função para desligar todos LEDs
void desligar_todos(void)
{
    gpio_pin_set_dt(&led_vermelho, 0);
    gpio_pin_set_dt(&led_verde, 0);
}

void main(void)
{

    // Configuração dos LEDs
    if (!gpio_is_ready_dt(&led_vermelho) || !gpio_is_ready_dt(&led_verde)) {
        printk("Erro: algum LED não está pronto\n");
        return;
    }

    gpio_pin_configure_dt(&led_vermelho, GPIO_OUTPUT_INACTIVE); // estado inicial inativo (desligado) e saída
    gpio_pin_configure_dt(&led_verde,    GPIO_OUTPUT_INACTIVE);

    estado_t estado = VERMELHO;

    while (1) {

        desligar_todos();

        switch (estado) {

        case VERMELHO:
            gpio_pin_set_dt(&led_vermelho, 1);
            k_msleep(TEMPO_VERMELHO);
            estado = VERDE;
            break;

        case VERDE:
            gpio_pin_set_dt(&led_verde, 1);
            k_msleep(TEMPO_VERDE);
            estado = AMARELO;
            break;

        case AMARELO:
            gpio_pin_set_dt(&led_vermelho, 1);
			gpio_pin_set_dt(&led_verde, 1);
            k_msleep(TEMPO_AMARELO);
            estado = VERMELHO;
            break;
        }
    }
}