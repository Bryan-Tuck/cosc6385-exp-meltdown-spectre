/* Counts false cache hits in the reload step for different probe orders.
 * Nothing touches the probe array between the flush and the timed reads,
 * so every read at or under the threshold is a false hit.
 * Build: gcc -std=gnu99 -O0 probe_order_check.c -o probe_order_check
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>
#include <x86intrin.h>

#define THRESHOLD 80   /* cycles, as in spectre.c */
#define TRIES 10000

static uint8_t *buf;

static double run(const int *order, size_t stride) {
  unsigned int junk = 0;
  long hits = 0;
  for (int t = 0; t < TRIES; t++) {
    for (int i = 0; i < 256; i++) _mm_clflush(&buf[i * stride]);
    for (volatile int z = 0; z < 100; z++) {}
    for (int i = 0; i < 256; i++) {
      volatile uint8_t *addr = &buf[order[i] * stride];
      uint64_t t1 = __rdtscp(&junk);
      junk = *addr;
      uint64_t t2 = __rdtscp(&junk) - t1;
      if (t2 <= THRESHOLD) hits++;
    }
  }
  return (double)hits / TRIES;
}

int main(void) {
  int formula[256], sequential[256], shuffled[256];
  buf = malloc(256 * 4096);
  memset(buf, 1, 256 * 4096);
  srand(time(NULL));
  for (int i = 0; i < 256; i++) {
    formula[i] = ((i * 167) + 13) & 255;
    sequential[i] = i;
    shuffled[i] = i;
  }
  for (int i = 255; i > 0; i--) {
    int j = rand() % (i + 1), tmp = shuffled[i];
    shuffled[i] = shuffled[j]; shuffled[j] = tmp;
  }
  printf("false hits per pass over 256 flushed slots (threshold %d cycles, %d passes)\n", THRESHOLD, TRIES);
  printf("slot spacing  512 bytes, order (167i+13) mod 256 : %7.2f\n", run(formula, 512));
  printf("slot spacing  512 bytes, shuffled order          : %7.2f\n", run(shuffled, 512));
  printf("slot spacing 4096 bytes, increasing order        : %7.2f\n", run(sequential, 4096));
  printf("slot spacing 4096 bytes, shuffled order          : %7.2f\n", run(shuffled, 4096));
  return 0;
}
