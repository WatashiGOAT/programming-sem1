#include <math.h>
#include <stddef.h>
#include <stdio.h>

/* Returns 0 on success and 1 for invalid inputs or output pointers. */
static int calculate_resistances(const double *resistors,
                                 size_t count,
                                 double *series_resistance,
                                 double *parallel_resistance)
{
    const double *current;
    const double *end;
    double series = 0.0;
    double reciprocal_sum = 0.0;

    if (resistors == NULL || count == 0U ||
        series_resistance == NULL || parallel_resistance == NULL ||
        series_resistance == parallel_resistance) {
        return 1;
    }

    current = resistors;
    end = resistors + count;
    while (current < end) {
        const double resistance = *current;

        if (!isfinite(resistance) || resistance <= 0.0) {
            return 1;
        }
        series += resistance;
        reciprocal_sum += 1.0 / resistance;
        ++current;
    }

    if (!isfinite(series) || !isfinite(reciprocal_sum) || reciprocal_sum <= 0.0) {
        return 1;
    }

    *series_resistance = series;
    *parallel_resistance = 1.0 / reciprocal_sum;
    return 0;
}

int main(void)
{
    const double resistors[] = {100.0, 220.0, 330.0};
    const size_t count = sizeof resistors / sizeof *resistors;
    double series = 0.0;
    double parallel = 0.0;

    if (calculate_resistances(resistors, count, &series, &parallel) != 0) {
        fputs("Invalid resistor data.\n", stderr);
        return 1;
    }

    printf("Series equivalent resistance: %.6f ohm\n", series);
    printf("Parallel equivalent resistance: %.6f ohm\n", parallel);
    return 0;
}
