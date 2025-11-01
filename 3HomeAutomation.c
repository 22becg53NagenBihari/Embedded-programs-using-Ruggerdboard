#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h> 
#include <stdio.h>
#include <string.h> 
#include <stdlib.h>

#define GPIO_EN "/sys/class/gpio/export"

#define GPIO77_DIR "/sys/class/gpio/PC13/direction"
#define GPIO77_VAL "/sys/class/gpio/PC13/value"

#define GPIO81_DIR "/sys/class/gpio/PC17/direction"
#define GPIO81_VAL "/sys/class/gpio/PC17/value"

#define GPIO83_DIR "/sys/class/gpio/PC19/direction"
#define GPIO83_VAL "/sys/class/gpio/PC19/value"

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

    printf("Toggling GPIO %d (%s)\n", gpio_num, val_path);
    while (count--) {
        write(gpio_fd, "0", 1);
        sleep(1);
        write(gpio_fd, "1", 1);
        sleep(1);
    }

    close(gpio_fd);
}

int main() {
    int choice = 1;

    if (choice == 1) {
        toggle_gpio_symbolic(GPIO77_DIR, GPIO77_VAL, 77, 5);
        choice = 2;
    }

    if (choice == 2) {
        toggle_gpio_symbolic(GPIO81_DIR, GPIO81_VAL, 81, 5);
        choice = 3;
    }

    if (choice == 3) {
        toggle_gpio_symbolic(GPIO83_DIR, GPIO83_VAL, 83, 5);
    }

    return 0;
}

