#ifndef MATH_LOGIC_H
#define MATH_LOGIC_H

#include <cstdint>

bool is_prime(uint64_t n);
uint64_t mod_exp_fermat(uint64_t a, uint64_t x, uint64_t p);
uint64_t mod_exp_binary(uint64_t a, uint64_t x, uint64_t p);

#endif 