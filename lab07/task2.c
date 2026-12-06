#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#define FILENAME "database.bin"

typedef struct {
    uint32_t ecu_code;
    uint32_t msg_count;
    float chip_temp;
    uint8_t check_engine;
    char can_bus[16];
} ECU_Block;

void print_header(void) {
    printf("+----------+------------+--------------+--------------+--------------+\n");
    printf("| ECU Code | CAN Bus    | Messages     | Temp (C)     | Check Engine |\n");
    printf("+----------+------------+--------------+--------------+--------------+\n");
}

void print_row(const ECU_Block *b) {
    printf("| %-8u | %-10s | %-12u | %10.2f C | %-12s |\n",
           b->ecu_code,
           b->can_bus,
           b->msg_count,
           b->chip_temp,
           b->check_engine ? "ACTIVE (1)" : "OK (0)");
}

int main(void) {
    FILE *file = fopen(FILENAME, "rb");
    if (file == NULL) {
        perror("Error opening file for reading");
        return 1;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        perror("fseek error");
        fclose(file);
        return 1;
    }
    long file_size = ftell(file);
    if (file_size <= 0) {
        fprintf(stderr, "File is empty or error reading size.\n");
        fclose(file);
        return 1;
    }

    size_t count = (size_t)file_size / sizeof(ECU_Block);
    ECU_Block *data = (ECU_Block *)malloc(count * sizeof(ECU_Block));
    if (data == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        fclose(file);
        return 1;
    }

    rewind(file);
    size_t read_count = fread(data, sizeof(ECU_Block), count, file);
    if (read_count != count) {
        fprintf(stderr, "Error reading all records from file.\n");
        free(data);
        fclose(file);
        return 1;
    }
    fclose(file);

    printf("=== FULL ECU DATABASE (%zu records, %ld bytes) ===\n", count, file_size);
    print_header();
    for (size_t i = 0; i < count; i++) {
        print_row(&data[i]);
    }
    printf("+----------+------------+--------------+--------------+--------------+\n\n");

    printf("=== FILTER 1: BLOCKS WITH ACTIVE 'CHECK ENGINE' ===\n");
    print_header();
    int ce_found = 0;
    for (size_t i = 0; i < count; i++) {
        if (data[i].check_engine == 1) {
            print_row(&data[i]);
            ce_found++;
        }
    }
    if (!ce_found) printf("| No records found.                                                    |\n");
    printf("+----------+------------+--------------+--------------+--------------+\n\n");

    printf("=== FILTER 2: OVERHEATING BLOCKS (TEMP > 85.0 C) ===\n");
    print_header();
    int hot_found = 0;
    for (size_t i = 0; i < count; i++) {
        if (data[i].chip_temp > 85.0f) {
            print_row(&data[i]);
            hot_found++;
        }
    }
    if (!hot_found) printf("| No overheating blocks detected.                                      |\n");
    printf("+----------+------------+--------------+--------------+--------------+\n");

    free(data);
    data = NULL;
    return 0;
}