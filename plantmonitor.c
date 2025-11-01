#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <string.h>
#include <mraa.h>
#include <mraa/uart.h>

// === Pin Definitions ===
#define ADC_SOIL_PIN        6
#define RELAY_PIN           14
#define SERVO_GPIO_PIN      37

// === AHT25 I2C Definitions ===
#define AHT25_I2C_BUS       1
#define AHT25_ADDR          0x38

// === UART Definition ===
#define UART_DEVICE         "/dev/ttyS3"

// === Calibration Constants ===
#define SOIL_MIN            300  // Fully wet
#define SOIL_MAX            900  // Fully dry

// === Global Contexts ===
mraa_gpio_context relay_gpio;
mraa_gpio_context servo_gpio;
mraa_aio_context adc_soil;
mraa_i2c_context i2c;
mraa_uart_context uart;

// === Function Prototypes ===
void init_peripherals();
void aht25_init();
int aht25_read(float* temperature, float* humidity);
void move_servo_soft_pwm(float angle);
void read_soil_moisture(uint16_t* raw_value, float* percent_value);
void control_pump_by_soil(float soil_percent);
void WE10_Init();
void MQTT_Init();
void MQTT_Publish(const char* topic, const char* message);
void cleanup();

void init_peripherals() {
    mraa_init();

    relay_gpio = mraa_gpio_init(RELAY_PIN);
    mraa_gpio_dir(relay_gpio, MRAA_GPIO_OUT);

    servo_gpio = mraa_gpio_init(SERVO_GPIO_PIN);
    mraa_gpio_dir(servo_gpio, MRAA_GPIO_OUT);

    adc_soil = mraa_aio_init(ADC_SOIL_PIN);

    i2c = mraa_i2c_init(AHT25_I2C_BUS);
    mraa_i2c_address(i2c, AHT25_ADDR);
    aht25_init();

    uart = mraa_uart_init_raw(UART_DEVICE);
    mraa_uart_set_baudrate(uart, 38400);
    mraa_uart_set_mode(uart, 8, MRAA_UART_PARITY_NONE, 1);

    if (!relay_gpio || !servo_gpio || !adc_soil || !i2c || !uart) {
        fprintf(stderr, "Peripheral initialization failed\n");
        exit(1);
    }
}

void aht25_init() {
    uint8_t init_cmd[3] = {0xBE, 0x08, 0x00};
    mraa_i2c_write(i2c, (char*)init_cmd, 3);
    usleep(10000);
}

int aht25_read(float* temperature, float* humidity) {
    uint8_t cmd[3] = {0xAC, 0x33, 0x00};
    mraa_i2c_write(i2c, (char*)cmd, 3);
    usleep(80000);

    uint8_t data[6];
    if (mraa_i2c_read(i2c, (char*)data, 6) != 6) return -1;
    if ((data[0] & 0x80) != 0) return -2;

    uint32_t raw_h = ((uint32_t)data[1] << 12) | ((uint32_t)data[2] << 4) | ((data[3] & 0xF0) >> 4);
    uint32_t raw_t = ((uint32_t)(data[3] & 0x0F) << 16) | ((uint32_t)data[4] << 8) | data[5];

    *humidity = ((float)raw_h * 100) / 1048576.0;
    *temperature = ((float)raw_t * 200 / 1048576.0) - 50;

    return 0;
}

void move_servo_soft_pwm(float angle) {
    if (angle < 0) angle = 0;
    if (angle > 270) angle = 270;

    float pulse_ms = 1.0 + (angle / 270.0);
    int pulse_high_us = (int)(pulse_ms * 1000);
    int period_us = 20000;

    for (int i = 0; i < 5; ++i) {
        mraa_gpio_write(servo_gpio, 1);
        usleep(pulse_high_us);
        mraa_gpio_write(servo_gpio, 0);
        usleep(period_us - pulse_high_us);
    }
}

void read_soil_moisture(uint16_t* raw_value, float* percent_value) {
    *raw_value = mraa_aio_read(adc_soil);
    float percent = 100.0 * (SOIL_MAX - *raw_value) / (SOIL_MAX - SOIL_MIN);
    if (percent < 0) percent = 0;
    if (percent > 100) percent = 100;
    *percent_value = percent;

    printf("Soil Moisture Raw: %u, Percent: %.2f%%\n", *raw_value, percent);
}

void control_pump_by_soil(float soil_percent) {
    if (soil_percent < 30.0) {
        mraa_gpio_write(relay_gpio, 1);
        printf("Pump ON (Dry Soil)\n");
    } else {
        mraa_gpio_write(relay_gpio, 0);
        printf("Pump OFF (Wet Soil)\n");
    }
}

void WE10_Init() {
    const char* cmd;

    cmd = "CMD+RESET\r\n";
    mraa_uart_write(uart, cmd, strlen(cmd));
    sleep(1);

    cmd = "CMD+WIFIMODE=1\r\n";
    mraa_uart_write(uart, cmd, strlen(cmd));
    sleep(1);

    cmd = "CMD+CONTOAP=\"Aayu\",\"byee1234\"\r\n";  // Replace with your WiFi credentials
    mraa_uart_write(uart, cmd, strlen(cmd));
    sleep(5);

    cmd = "CMD?WIFI\r\n";
    mraa_uart_write(uart, cmd, strlen(cmd));
    sleep(1);
}

void MQTT_Init() {
    const char* cmd;

    cmd = "CMD+MQTTNETCFG=dev.rightech.io,1883\r\n";
    mraa_uart_write(uart, cmd, strlen(cmd));
    sleep(1);

    cmd = "CMD+MQTTCONCFG=3,mqtt-aayushisamantsinghar21-jg90p8,,,,,,,,,\r\n";
    mraa_uart_write(uart, cmd, strlen(cmd));
    sleep(1);

    cmd = "CMD+MQTTSTART=1\r\n";
    mraa_uart_write(uart, cmd, strlen(cmd));
    sleep(1);
}

void MQTT_Publish(const char* topic, const char* message) {
    char cmd[256];
    snprintf(cmd, sizeof(cmd), "CMD+MQTTPUB=%s,%s\r\n", topic, message);
    mraa_uart_write(uart, cmd, strlen(cmd));
    usleep(200000);
}

void cleanup() {
    mraa_gpio_close(relay_gpio);
    mraa_gpio_close(servo_gpio);
    mraa_aio_close(adc_soil);
    mraa_i2c_stop(i2c);
    mraa_uart_stop(uart);
    mraa_deinit();
}

int main() {
    init_peripherals();
    WE10_Init();
    MQTT_Init();

    while (1) {
        float temp = 0.0, hum = 0.0;
        uint16_t soil_raw = 0;
        float soil_percent = 0.0;

        // Read temperature and humidity
        if (aht25_read(&temp, &hum) == 0) {
            printf("Temp: %.2f°C | Hum: %.2f%%\n", temp, hum);

            // Servo control
            move_servo_soft_pwm(temp >= 30.0 ? 180.0 : 0.0);

            // Publish temperature and humidity
            char temp_str[64], hum_str[64];
            snprintf(temp_str, sizeof(temp_str), "{\"value\": %.2f, \"unit\": \"°C\"}", temp);
            snprintf(hum_str, sizeof(hum_str), "{\"value\": %.2f, \"unit\": \"%%\"}", hum);

            MQTT_Publish("base/sensor/temp", temp_str);
            MQTT_Publish("base/sensor/hum", hum_str);
        }

        // Read soil moisture
        read_soil_moisture(&soil_raw, &soil_percent);
        control_pump_by_soil(soil_percent);

        // Publish soil moisture as %
        char soil_str[64];
        snprintf(soil_str, sizeof(soil_str), "{\"value\": %.2f, \"unit\": \"%%\"}", soil_percent);
        MQTT_Publish("base/sensor/soil", soil_str);

        sleep(1);
    }

    cleanup();
    return 0;
}
