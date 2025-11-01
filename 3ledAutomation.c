#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h> 
#include <stdio.h>
#include <string.h> 
#include <stdlib.h>

#define GPIO_EN "/sys/class/gpio/export"

void toggle_gpio(int gpio_num, int count) {
    int gpio_fd;
    char gpio_buf[30];
    char gpio_path[50];

    // Export GPIO
    gpio_fd = open(GPIO_EN, O_WRONLY);
    if (gpio_fd < 0) {
        printf("Unable to open the file %s\n", GPIO_EN);
        exit(1);
    }

    sprintf(gpio_buf, "%d", gpio_num);
    write(gpio_fd, gpio_buf, strlen(gpio_buf));
    close(gpio_fd);

    // Set direction
    sprintf(gpio_path, "/sys/class/gpio/gpio%d/direction", gpio_num);
    gpio_fd = open(gpio_path, O_WRONLY);
    if (gpio_fd < 0) {
        printf("Unable to open the file %s\n", gpio_path);
        exit(1);
    }

    write(gpio_fd, "out", 3);
    close(gpio_fd);

    // Toggle value
    sprintf(gpio_path, "/sys/class/gpio/gpio%d/value", gpio_num);
    gpio_fd = open(gpio_path, O_WRONLY);
    if (gpio_fd < 0) {
        printf("Unable to open the file %s\n", gpio_path);
        exit(1);
    }

    printf("Toggling GPIO %d\n", gpio_num);
    while (count--) {
        write(gpio_fd, "0", 1);
        sleep(2);
        write(gpio_fd, "1", 1);
        sleep(2);
    }

    close(gpio_fd);
}

int main() {
    int choice = 1;

    if (choice == 1) {
        toggle_gpio(77, 5);
        choice = 2;
    }

    if (choice == 2) {
        toggle_gpio(81, 5);
        choice = 3;
    }

    if (choice == 3) {
        toggle_gpio(83, 5);
    }

    return 0;
}

