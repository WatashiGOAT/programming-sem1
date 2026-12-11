#include <stdint.h>
#include <stdio.h>

static uint32_t set_bit(uint32_t value, unsigned int bit);
static uint32_t clear_bit(uint32_t value, unsigned int bit);
static uint32_t toggle_bit(uint32_t value, unsigned int bit);
static int check_bit(uint32_t value, unsigned int bit);
static void print_binary(uint32_t value);

int main(void)
{
    /* Start with bits 6 and 4 set so clearing and toggling are visible. */
    uint32_t reg = UINT32_C(0x01000050);

    printf("Initial register:       ");
    print_binary(reg);

    reg = set_bit(reg, 11);
    printf("Set bit 11:             ");
    print_binary(reg);

    reg = clear_bit(reg, 6);
    printf("Clear bit 6:            ");
    print_binary(reg);

    reg = toggle_bit(reg, 4);
    printf("Toggle bit 4:           ");
    print_binary(reg);

    printf("Check bit 25: %d\n", check_bit(reg, 25));
    return 0;
}

static uint32_t set_bit(uint32_t value, unsigned int bit)
{
    return value | (UINT32_C(1) << bit);
}

static uint32_t clear_bit(uint32_t value, unsigned int bit)
{
    return value & ~(UINT32_C(1) << bit);
}

static uint32_t toggle_bit(uint32_t value, unsigned int bit)
{
    return value ^ (UINT32_C(1) << bit);
}

static int check_bit(uint32_t value, unsigned int bit)
{
    return (value & (UINT32_C(1) << bit)) != 0U;
}

static void print_binary(uint32_t value)
{
    for (int bit = 31; bit >= 0; --bit) {
        putchar((value & (UINT32_C(1) << (unsigned int)bit)) != 0U ? '1' : '0');
        if (bit % 8 == 0 && bit != 0) {
            putchar(' ');
        }
    }
    putchar('\n');
}
