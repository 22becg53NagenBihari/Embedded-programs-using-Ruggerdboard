#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h> 
#include <stdio.h>
#include <string.h> 
#include <stdlib.h>

#define GPIO_EN "/sys/class/gpio/export"

// Define PD6 GPIO paths (symbolic)
#define GPIO_PD6_NUM 102
#define GPIO_PD6_DIR "/sys/class/gpio/PD06/direction"
#define GPIO_PD6_VAL "/sys/class/gpio/PD06/value"

void toggle_gpio_symbolic(const char *dir_path, const char *val_path, int gpio_num, int count) {
    int gpio_fd;
    char gpio_buf[10];

    // Export GPIO
    gpio_fd = open(GPIO_EN, O_WRONLY);
    if (gpio_fd < 0) {
        printf("Unable to open the file %s\n", GPIO_EN);
        exit(1);
    }

    sprintf(gpio_buf, "%d", gpio_num);
    write(gpio_fd, gpio_buf, strlen(gpio_buf));
    close(gpio_fd);

    sleep(1); // Wait for sysfs entry to appear

    // Set direction
    gpio_fd = open(dir_path, O_WRONLY);
    if (gpio_fd < 0) {
        printf("Unable to open the direction file %s\n", dir_path);
        exit(1);
    }

    write(gpio_fd, "out", 3);
    close(gpio_fd);

    // Toggle value
    gpio_fd = open(val_path, O_WRONLY);
    if (gpio_fd < 0) {
        printf("Unable to open the value file %s\n", val_path);
        exit(1);
    }

    printf("Toggling GPIO %d (PD6)\n", gpio_num);
    while (count--) {
        write(gpio_fd, "0", 1);
        sleep(1);
        write(gpio_fd, "1", 1);
        sleep(1);
    }

    close(gpio_fd);
}

int main() {
    toggle_gpio_symbolic(GPIO_PD6_DIR, GPIO_PD6_VAL, GPIO_PD6_NUM, 5);
    return 0;
}

