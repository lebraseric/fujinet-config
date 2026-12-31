#ifndef PRESENT_H
#define PRESENT_H

#include <stdbool.h>

/**
 * Look for a FujiNet, and tell the user when there is none
 * The screen must be initialized
 * @return true if there is a FujiNet
 */
bool fujinet_present(void);

#endif /* PRESENT_H */
