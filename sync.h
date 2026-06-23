// sync.h
#ifndef SYNC_H
#define SYNC_H

#include <pthread.h>

class SyncManager {
public:
    static void demonstrateThreads();
    static void demonstrateRaceCondition();
    static void demonstrateMutex();
    static void demonstrateDeadlock();
    static void demonstrateDeadlockPrevention();
    static void demonstrateReaderWriter();
};

#endif
