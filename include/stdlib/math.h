//
// Created by imagifight on 4/1/24.
//

#ifndef MATH_H
#define MATH_H

/**
 * Return the most significant bit of n. Unconditionally returns 0 for n = 0 to avoid undefined behavior.
 * @param n 32-bit unsigned integer
 * @return 0-indexed position of the most significant bit of n
 */
inline u8 msb(const u32 n) {
    return 31 - __builtin_clz(n | 1);
}

#endif //MATH_H
