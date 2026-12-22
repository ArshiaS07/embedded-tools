/** @file outcome_hang.c @brief A test program that never ends: the runner must stop it. */
int main(void)
{
    volatile int forever = 1;

    while (forever) {
    }
    return 0;
}
