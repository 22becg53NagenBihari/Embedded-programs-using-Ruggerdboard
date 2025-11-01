#include <mraa.h>
#include <inttypes.h>
#include <stdio.h>

#define LED_PIN 37
#define BTN_PIN 35

int main(void)
{
    mraa_gpio_context ledPin;
    mraa_gpio_context btnPin;
    int btnState, prevBtnState = 1;
    int ledState = 0;

    mraa_init();

    ledPin = mraa_gpio_init(LED_PIN);
    btnPin = mraa_gpio_init(BTN_PIN);
    mraa_gpio_dir(ledPin, MRAA_GPIO_OUT);
    mraa_gpio_dir(btnPin, MRAA_GPIO_IN);

    mraa_gpio_write(ledPin, ledState);

    while (1)
    {
        btnState = mraa_gpio_read(btnPin);
        if (prevBtnState == 1 && btnState == 0) {
            ledState = !ledState;
            mraa_gpio_write(ledPin, ledState);

            if (ledState)
                printf("LED ON\n");
            else
                printf("LED OFF\n");

            sleep(2);
        }

        prevBtnState = btnState;
        sleep(1);
    }

    return 0;
}
