/** @file outcome_assert.c @brief A test program that ends in a failed assert. */
#include <assert.h>
#include <stdlib.h>

int main(void)
{
    assert(EXIT_SUCCESS != 0);
    return 0;
}
