#ifndef DRIVES_H
#define DRIVES_H

/**
 * Have GS/OS look at every drive, so that it notices the ones that were
 * emptied or filled since it last looked
 */
void drives_check(void);

#endif /* DRIVES_H */
