#include <float.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>

/* Round to the nearest even integer; exact halfway cases round away from zero. */
static long long round_to_nearest_even(double value);

int main(void)
{
    int count;

    printf("How many values would you like to round? ");
    if (scanf("%d", &count) != 1 || count <= 0 || count > 1000) {
        fprintf(stderr, "Enter an integer from 1 to 1000.\n");
        return 1;
    }

    for (int i = 0; i < count; ++i) {
        double value;

        printf("Value %d: ", i + 1);
        if (scanf("%lf", &value) != 1 || !isfinite(value) ||
            value < (double)LLONG_MIN / 2.0 ||
            value > (double)(LLONG_MAX - 1LL) / 2.0) {
            fprintf(stderr, "Enter a finite number in the supported range.\n");
            return 1;
        }

        printf("Rounded to the nearest even integer: %lld\n",
               round_to_nearest_even(value));
    }

    return 0;
}

static long long round_to_nearest_even(double value)
{
    static double accumulated_error = 0.0;
    static unsigned long calls = 0;
    const double half_value = value / 2.0;
    long long nearest_half;

    /* C conversion truncates toward zero; handle both signs explicitly. */
    if (half_value >= 0.0) {
        nearest_half = (long long)half_value;
        if (half_value - (double)nearest_half >= 0.5) {
            ++nearest_half;
        }
    } else {
        nearest_half = (long long)half_value;
        if ((double)nearest_half - half_value >= 0.5) {
            --nearest_half;
        }
    }

    const long long rounded = nearest_half * 2LL;
    accumulated_error += (double)rounded - value;
    ++calls;

    printf("Accumulated rounding error after %lu call(s): %.6f\n",
           calls, accumulated_error);
    return rounded;
}
