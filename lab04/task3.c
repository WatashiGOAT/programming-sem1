#include <stdint.h>
#include <stdio.h>

typedef struct {
    unsigned int sound_db;       /* bits 0..5: 0..63 dB */
    unsigned int microphone_on;  /* bit 6: 0..1 */
    unsigned int frequency_band; /* bits 7..14: 0..255 */
    unsigned int noise_reduction;/* bit 15: 0..1 */
} Telemetry;

static uint16_t pack_telemetry(Telemetry data);
static Telemetry unpack_telemetry(uint16_t packet);
static int is_valid(Telemetry data);

int main(void)
{
    const Telemetry original = {42U, 1U, 123U, 1U};

    if (!is_valid(original)) {
        fprintf(stderr, "Telemetry values are outside their allowed ranges.\n");
        return 1;
    }

    const uint16_t packet = pack_telemetry(original);
    const Telemetry restored = unpack_telemetry(packet);

    printf("Original values: sound=%u dB, microphone=%u, frequency=%u, noise reduction=%u\n",
           original.sound_db, original.microphone_on,
           original.frequency_band, original.noise_reduction);
    printf("Packed packet:   HEX: 0x%04X\n", (unsigned int)packet);
    printf("Unpacked values: sound=%u dB, microphone=%u, frequency=%u, noise reduction=%u\n",
           restored.sound_db, restored.microphone_on,
           restored.frequency_band, restored.noise_reduction);

    if (original.sound_db != restored.sound_db ||
        original.microphone_on != restored.microphone_on ||
        original.frequency_band != restored.frequency_band ||
        original.noise_reduction != restored.noise_reduction) {
        fprintf(stderr, "Packing round-trip verification failed.\n");
        return 1;
    }

    puts("Round-trip verification: OK");
    return 0;
}

static uint16_t pack_telemetry(Telemetry data)
{
    return (uint16_t)(((uint16_t)data.sound_db & UINT16_C(0x003F)) |
                      (((uint16_t)data.microphone_on & UINT16_C(0x0001)) << 6) |
                      (((uint16_t)data.frequency_band & UINT16_C(0x00FF)) << 7) |
                      (((uint16_t)data.noise_reduction & UINT16_C(0x0001)) << 15));
}

static Telemetry unpack_telemetry(uint16_t packet)
{
    const Telemetry data = {
        (unsigned int)(packet & UINT16_C(0x003F)),
        (unsigned int)((packet >> 6) & UINT16_C(0x0001)),
        (unsigned int)((packet >> 7) & UINT16_C(0x00FF)),
        (unsigned int)((packet >> 15) & UINT16_C(0x0001))
    };
    return data;
}

static int is_valid(Telemetry data)
{
    return data.sound_db <= 63U && data.microphone_on <= 1U &&
           data.frequency_band <= 255U && data.noise_reduction <= 1U;
}
