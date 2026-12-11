#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

#define SET_BIT_POSITION 9U
#define CLEAR_BIT_POSITION 12U
#define TOGGLE_BIT_POSITION 2U
#define STATUS_BIT_POSITION 27U

static void configure_register(uint32_t *reg)
{
    if (reg == NULL) {
        return;
    }

    *reg |= (UINT32_C(1) << SET_BIT_POSITION);
    *reg &= ~(UINT32_C(1) << CLEAR_BIT_POSITION);
    *reg ^= (UINT32_C(1) << TOGGLE_BIT_POSITION);
}

/* Returns the flag value, or -1 for a null pointer or invalid bit position. */
static int check_status_flag(const uint32_t *reg, uint8_t bit_pos)
{
    if (reg == NULL || bit_pos >= 32U) {
        return -1;
    }

    return (int)((*reg >> bit_pos) & UINT32_C(1));
}

int main(void)
{
    uint32_t peripheral_register = UINT32_C(0x08001204);
    int status;

    printf("Register before: 0x%08" PRIX32 "\n", peripheral_register);
    configure_register(&peripheral_register);
    printf("Register after:  0x%08" PRIX32 "\n", peripheral_register);

    status = check_status_flag(&peripheral_register, STATUS_BIT_POSITION);
    if (status < 0) {
        fputs("Could not read the status flag.\n", stderr);
        return 1;
    }
    printf("Status flag at bit %u: %d\n", STATUS_BIT_POSITION, status);
    return 0;
}
