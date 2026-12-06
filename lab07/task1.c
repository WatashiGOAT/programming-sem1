C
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

int main(void) {
    printf("Physical size of ECU_Block struct: %zu bytes\n\n", sizeof(ECU_Block));

    ECU_Block blocks[] = {
        {1001, 15420, 62.5f, 0, "CAN-HS"},
        {1002, 8930,  91.2f, 1, "CAN-FD"},
        {1003, 42100, 74.0f, 0, "CAN-LS"},
        {1004, 3105,  88.7f, 0, "CAN-HS"},
        {1005, 67890, 95.4f, 1, "CAN-FD"},
        {1006, 12400, 58.1f, 1, "LIN-Sub"}
    };

    size_t count = sizeof(blocks) / sizeof(blocks[0]);

    FILE *file = fopen(FILENAME, "wb");
    if (file == NULL) {
        perror("Error opening file for writing");
        return 1;
    }

    size_t written = fwrite(blocks, sizeof(ECU_Block), count, file);
    if (written != count) {
        fprintf(stderr, "Error: Written %zu of %zu records.\n", written, count);
        fclose(file);
        return 1;
    }

    fclose(file);
    printf("Successfully serialized %zu ECU records to '%s'.\n", written, FILENAME);
    return 0;
}