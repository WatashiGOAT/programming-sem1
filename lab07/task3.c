#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME "database.bin"

typedef struct {
    uint32_t ecu_code;
    uint32_t msg_count;
    float chip_temp;
    uint8_t check_engine;
    char can_bus[16];
} ECU_Block;

int main(void) {
    FILE *file = fopen(FILENAME, "rb+");
    if (file == NULL) {
        perror("Error opening file in rb+ mode");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    size_t count = (size_t)file_size / sizeof(ECU_Block);

    if (count == 0) {
        fprintf(stderr, "Database is empty.\n");
        fclose(file);
        return 1;
    }

    size_t index;
    printf("Total records in database: %zu (valid indices: 0 to %zu)\n", count, count - 1);
    printf("Enter record index to modify: ");
    if (scanf("%zu", &index) != 1 || index >= count) {
        fprintf(stderr, "Invalid index! Out of bounds.\n");
        fclose(file);
        return 1;
    }

    long offset = (long)(index * sizeof(ECU_Block));

    if (fseek(file, offset, SEEK_SET) != 0) {
        perror("fseek failed");
        fclose(file);
        return 1;
    }

    ECU_Block record;
    if (fread(&record, sizeof(ECU_Block), 1, file) != 1) {
        fprintf(stderr, "Failed to read target record.\n");
        fclose(file);
        return 1;
    }

    printf("\n--- Current Record [%zu] (Offset: %ld bytes) ---\n", index, offset);
    printf("ECU Code:     %u\n", record.ecu_code);
    printf("CAN Bus:      %s\n", record.can_bus);
    printf("Messages:     %u\n", record.msg_count);
    printf("Chip Temp:    %.2f C\n", record.chip_temp);
    printf("Check Engine: %u\n\n", record.check_engine);

    printf("--- Enter New Values ---\n");
    printf("New ECU Code (uint32): ");
    scanf("%u", &record.ecu_code);

    printf("New CAN Bus type (max 15 chars, no spaces): ");
    scanf("%15s", record.can_bus);

    printf("New Message Count (uint32): ");
    scanf("%u", &record.msg_count);

    printf("New Chip Temp (float): ");
    scanf("%f", &record.chip_temp);

    unsigned int temp_ce;
    printf("New Check Engine status (0 or 1): ");
    scanf("%u", &temp_ce);
    record.check_engine = (uint8_t)(temp_ce ? 1 : 0);

    if (fseek(file, offset, SEEK_SET) != 0) {
        perror("fseek before write failed");
        fclose(file);
        return 1;
    }

    if (fwrite(&record, sizeof(ECU_Block), 1, file) != 1) {
        fprintf(stderr, "Failed to write updated record.\n");
        fclose(file);
        return 1;
    }

    fclose(file);
    printf("\nRecord [%zu] updated directly on disk successfully!\n", index);
    return 0;
}