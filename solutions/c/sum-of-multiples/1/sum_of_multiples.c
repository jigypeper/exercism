#include "sum_of_multiples.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

static bool gt_limit(const unsigned int limit, const unsigned int num) {
  return num > limit ? true : false;
}
static size_t removeDuplicates(unsigned int arr[], size_t n) {
  if (n == 0 || n == 1) return n;
    
  size_t j = 0;
  for (size_t i = 1; i < n; i++) {
    if (arr[i] != arr[j]) {
      j++;
      arr[j] = arr[i];
    }
  }
  return j + 1;
}
static int cmp_uint(const void *a, const void *b) {
  unsigned int x = *(const unsigned int *)a;
  unsigned int y = *(const unsigned int *)b;
  return (x > y) - (x < y);
}
unsigned int sum(const unsigned int *factors, const size_t number_of_factors,
                 const unsigned int limit) {
  if (number_of_factors < 1 || limit == 0) {
    return 0;
  }
  if (number_of_factors == 1) {
    if (factors[0] == 0 || gt_limit(limit, factors[0])) {
      return 0;
    }
    unsigned int total = 0;
    const unsigned int count = (limit - 1) / factors[0];
    for (unsigned int i = 1; i <= count; i++) {
      total += i * factors[0];
    }
    return total;
  }
  size_t capacity = 0;
  for (size_t f = 0; f < number_of_factors; f++) {
    if (factors[f] == 0 || gt_limit(limit, factors[f])) {
      continue;
    }
    const size_t count = (limit - 1) / factors[f];
    if (count > SIZE_MAX - capacity) {
      return 0;
    }
    capacity += count;
  }
  if (capacity == 0 || capacity > SIZE_MAX / sizeof(unsigned int)) {
    return 0;
  }
  unsigned int *numbers = calloc(capacity, sizeof(unsigned int));
  if (numbers == NULL) {
    return 0;
  }
  size_t k = 0;
  for (size_t f = 0; f < number_of_factors; f++) {
    if (factors[f] == 0 || gt_limit(limit, factors[f])) {
      continue;
    }
    const unsigned int count = (limit - 1) / factors[f];
    for (unsigned int i = 1; i <= count; i++) {
      numbers[k] = i * factors[f];
      k++;
    }
  }
  qsort(numbers, k, sizeof(numbers[0]), cmp_uint);
  const size_t unique_count = removeDuplicates(numbers, k);
  unsigned int total = 0;
  for (k = 0; k < unique_count; k++) {
    total += numbers[k];
  }
  free(numbers);
  return total;
}
