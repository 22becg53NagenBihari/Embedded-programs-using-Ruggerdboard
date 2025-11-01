#include <mraa.h>
#include <inttypes.h>

#define LED_PIN 61
#define BTN_PIN 35 

int main(void)
{
        mraa_gpio_context ledPin;
        mraa_gpio_context btnPin;
        uint32_t status;
        uint32_t btnState;
        mraa_init();
        ledPin = mraa_gpio_init(LED_PIN);
        btnPin = mraa_gpio_init(BTN_PIN);
        mraa_gpio_dir(ledPin, MRAA_GPIO_OUT);
        mraa_gpio_write(ledPin, 0);
        mraa_gpio_write(ledPin, 1);
        mraa_gpio_dir(btnPin, MRAA_GPIO_IN);
        while(1)
        {
                status = mraa_gpio_read(btnPin);
                printf("STATUS = %d..\n\n",status);
                if(status == 0)
                {
                        printf("LED ON \n");
                        mraa_gpio_write(ledPin, 0);
                }
                else
                {
                        printf("LED OFF \n");
                        mraa_gpio_write(ledPin, 1);
                }
                sleep(1);
        }
        return 0;
}
