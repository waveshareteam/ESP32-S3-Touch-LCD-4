/* SD card and FAT filesystem example.
   This example uses the SDMMC peripheral to communicate with the SD card.

   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/

#include <string.h>
#include <sys/unistd.h>
#include <sys/stat.h>
#include "esp_vfs_fat.h"
#include "dev_fs_fat.h"
#include "lcd4_expander.h"

#define EXAMPLE_MAX_CHAR_SIZE    64

static esp_err_t s_example_write_file(const char *path, char *data)
{
    printf("Opening file %s\r\n", path);
    FILE *f = fopen(path, "w");
    if (f == NULL) {
        printf("Failed to open file for writing\r\n");
        return ESP_FAIL;
    }
    fputs(data, f);
    fclose(f);
    printf("File written\r\n");

    return ESP_OK;
}

static esp_err_t s_example_read_file(const char *path)
{
    printf("Reading file %s\r\n", path);
    FILE *f = fopen(path, "r");
    if (f == NULL) {
        printf("Failed to open file for reading\r\n");
        return ESP_FAIL;
    }
    char line[EXAMPLE_MAX_CHAR_SIZE];
    fgets(line, sizeof(line), f);
    fclose(f);

    // strip newline
    char *pos = strchr(line, '\n');
    if (pos) {
        *pos = '\0';
    }
    printf("Read from file: '%s'\r\n", line);

    return ESP_OK;
}

void app_main(void)
{
    ESP_ERROR_CHECK(lcd4_expander_start());

    // fs_sdcard depends on display_lcd. ST7701 must release its command
    // pins before SDMMC can drive CLK/CMD. No GT911 input is needed here.
#ifdef CONFIG_EXAMPLE_FORMAT_IF_MOUNT_FAILED
    dev_fs_fat_config_t *defaults;
    ESP_ERROR_CHECK(esp_board_device_get_config("fs_sdcard", (void **)&defaults));
    dev_fs_fat_config_t mount = *defaults;
    mount.vfs_config.format_if_mount_failed = true;
    ESP_ERROR_CHECK(esp_board_device_override_config("fs_sdcard", &mount, sizeof(mount)));
#endif
    printf("Initializing SD card\r\n");
    printf("Using SDMMC peripheral\r\n");
    printf("Mounting filesystem\r\n");
    esp_err_t ret = esp_board_device_init("fs_sdcard");
    if (ret != ESP_OK) {
        printf("Failed to mount filesystem (%s). Check the card and pull-ups.\r\n", esp_err_to_name(ret));
        return;
    }

    dev_fs_fat_handle_t *fs;
    ESP_ERROR_CHECK(esp_board_device_get_handle("fs_sdcard", (void **)&fs));
    sdmmc_card_t *card = fs->card;
    const char *mount_point = fs->mount_point;
    printf("Filesystem mounted\r\n");

    char file_hello[EXAMPLE_MAX_CHAR_SIZE];
    char file_foo[EXAMPLE_MAX_CHAR_SIZE];
    char file_nihao[EXAMPLE_MAX_CHAR_SIZE];
    snprintf(file_hello, sizeof(file_hello), "%s/hello.txt", mount_point);
    snprintf(file_foo, sizeof(file_foo), "%s/foo.txt", mount_point);
    snprintf(file_nihao, sizeof(file_nihao), "%s/nihao.txt", mount_point);
    char data[EXAMPLE_MAX_CHAR_SIZE];
    snprintf(data, EXAMPLE_MAX_CHAR_SIZE, "%s %s!\n", "Hello", card->cid.name);
    ret = s_example_write_file(file_hello, data);
    if (ret != ESP_OK) {
        goto unmount;
    }

    // Check if destination file exists before renaming
    struct stat st;
    if (stat(file_foo, &st) == 0) {
        // Delete it if it exists
        unlink(file_foo);
    }

    // Rename original file
    printf("Renaming file %s to %s\r\n", file_hello, file_foo);
    if (rename(file_hello, file_foo) != 0) {
        printf("Rename failed\r\n");
        goto unmount;
    }

    ret = s_example_read_file(file_foo);
    if (ret != ESP_OK) {
        goto unmount;
    }

    // Destructive by design, even when format-on-mount-failure is disabled.
    ret = esp_vfs_fat_sdcard_format(mount_point, card);
    if (ret != ESP_OK) {
        printf("Failed to format FATFS (%s)", esp_err_to_name(ret));
        goto unmount;
    }

    if (stat(file_foo, &st) == 0) {
        printf("file still exists\r\n");
        goto unmount;
    } else {
        printf("file doesnt exist, format done\r\n");
    }

    memset(data, 0, EXAMPLE_MAX_CHAR_SIZE);
    snprintf(data, EXAMPLE_MAX_CHAR_SIZE, "%s %s!\n", "Nihao", card->cid.name);
    ret = s_example_write_file(file_nihao, data);
    if (ret != ESP_OK) {
        goto unmount;
    }

    //Open file for reading
    ret = s_example_read_file(file_nihao);
    if (ret != ESP_OK) {
        goto unmount;
    }

unmount:
    ESP_ERROR_CHECK(esp_board_device_deinit("fs_sdcard"));
    printf("Card unmounted\r\n");
}
