// sync.cpp
#include "sync.h"
#include <iostream>
#include <unistd.h>
#include <pthread.h>
#include <string>

// ============================================
// THREADS DEMO
// ============================================
struct ThreadArgs {
    int id;
    int sleepTime;
};

void* threadWork(void* arg) {
    ThreadArgs* targ = (ThreadArgs*)arg;
    std::cout << "[Thread " << targ->id << "] Start  — TID: "
              << pthread_self() << std::endl;
    sleep(targ->sleepTime);
    std::cout << "[Thread " << targ->id << "] Khatam — "
              << targ->sleepTime << "s kaam kiya" << std::endl;
    return nullptr;
}

void SyncManager::demonstrateThreads() {
    std::cout << "\n=== THREADS DEMO ===" << std::endl;
    std::cout << "3 threads ek saath chalenge\n" << std::endl;

    pthread_t   threads[3];
    ThreadArgs  args[3] = {{1, 3}, {2, 1}, {3, 2}};

    for (int i = 0; i < 3; i++)
        pthread_create(&threads[i], nullptr, threadWork, &args[i]);

    for (int i = 0; i < 3; i++)
        pthread_join(threads[i], nullptr);

    std::cout << "[Done] Sab threads complete!\n" << std::endl;
}

// ============================================
// RACE CONDITION DEMO
// ============================================
static int unsafeCounter = 0;

void* incrementUnsafe(void* /*arg*/) {
    for (int i = 0; i < 100000; i++) {
        unsafeCounter++;   // Not thread-safe!
    }
    return nullptr;
}

void SyncManager::demonstrateRaceCondition() {
    std::cout << "\n=== RACE CONDITION DEMO ===" << std::endl;
    std::cout << "Expected: 200000  —  Actual result galat hoga\n" << std::endl;

    unsafeCounter = 0;
    pthread_t t1, t2;

    pthread_create(&t1, nullptr, incrementUnsafe, nullptr);
    pthread_create(&t2, nullptr, incrementUnsafe, nullptr);

    pthread_join(t1, nullptr);
    pthread_join(t2, nullptr);

    std::cout << "[Result] Counter value: " << unsafeCounter << std::endl;
    std::cout << "[Note]   200000 hona chahiye tha!" << std::endl;
    std::cout << "[Reason] Race condition — threads ne ek dusre ka kaam overwrite kiya\n"
              << std::endl;
}

// ============================================
// MUTEX DEMO — RACE CONDITION FIX
// ============================================
static int             safeCounter   = 0;
static pthread_mutex_t counterMutex  = PTHREAD_MUTEX_INITIALIZER;

void* incrementSafe(void* /*arg*/) {
    for (int i = 0; i < 100000; i++) {
        pthread_mutex_lock(&counterMutex);
        safeCounter++;
        pthread_mutex_unlock(&counterMutex);
    }
    return nullptr;
}

void SyncManager::demonstrateMutex() {
    std::cout << "\n=== MUTEX DEMO ===" << std::endl;
    std::cout << "Ab mutex se race condition fix hogi\n" << std::endl;

    safeCounter = 0;
    pthread_t t1, t2;

    pthread_create(&t1, nullptr, incrementSafe, nullptr);
    pthread_create(&t2, nullptr, incrementSafe, nullptr);

    pthread_join(t1, nullptr);
    pthread_join(t2, nullptr);

    std::cout << "[Result] Counter value: " << safeCounter << std::endl;
    std::cout << "[Note]   Exactly 200000 — mutex ne fix kiya!\n" << std::endl;
}

// ============================================
// DEADLOCK DEMO
// ============================================
static pthread_mutex_t mutex_A = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t mutex_B = PTHREAD_MUTEX_INITIALIZER;

void* thread_one(void* /*arg*/) {
    std::cout << "[Thread 1] mutex_A lock kar raha hoon..." << std::endl;
    pthread_mutex_lock(&mutex_A);
    std::cout << "[Thread 1] mutex_A mila! mutex_B ka wait..." << std::endl;
    sleep(1);
    pthread_mutex_lock(&mutex_B);   // Forever wait karega
    std::cout << "[Thread 1] (kabhi nahi chalega)" << std::endl;
    pthread_mutex_unlock(&mutex_B);
    pthread_mutex_unlock(&mutex_A);
    return nullptr;
}

void* thread_two(void* /*arg*/) {
    std::cout << "[Thread 2] mutex_B lock kar raha hoon..." << std::endl;
    pthread_mutex_lock(&mutex_B);
    std::cout << "[Thread 2] mutex_B mila! mutex_A ka wait..." << std::endl;
    sleep(1);
    pthread_mutex_lock(&mutex_A);   // Forever wait karega
    std::cout << "[Thread 2] (kabhi nahi chalega)" << std::endl;
    pthread_mutex_unlock(&mutex_A);
    pthread_mutex_unlock(&mutex_B);
    return nullptr;
}

void SyncManager::demonstrateDeadlock() {
    std::cout << "\n=== DEADLOCK DEMO ===" << std::endl;
    std::cout << "Thread 1: A lega phir B maange ga" << std::endl;
    std::cout << "Thread 2: B lega phir A maange ga" << std::endl;
    std::cout << "Result:   DEADLOCK — dono stuck!" << std::endl;
    std::cout << ">>> Ctrl+C se band karo <<<\n" << std::endl;

    pthread_t t1, t2;
    pthread_create(&t1, nullptr, thread_one, nullptr);
    pthread_create(&t2, nullptr, thread_two, nullptr);
    pthread_join(t1, nullptr);
    pthread_join(t2, nullptr);
}

// ============================================
// DEADLOCK PREVENTION
// ============================================
void* safe_thread_one(void* /*arg*/) {
    pthread_mutex_lock(&mutex_A);
    std::cout << "[Thread 1] mutex_A mila" << std::endl;
    sleep(1);
    pthread_mutex_lock(&mutex_B);
    std::cout << "[Thread 1] mutex_B bhi mila — kaam kar raha hoon" << std::endl;
    sleep(1);
    pthread_mutex_unlock(&mutex_B);
    pthread_mutex_unlock(&mutex_A);
    std::cout << "[Thread 1] Done — locks release kiye" << std::endl;
    return nullptr;
}

void* safe_thread_two(void* /*arg*/) {
    pthread_mutex_lock(&mutex_A);
    std::cout << "[Thread 2] mutex_A mila" << std::endl;
    sleep(1);
    pthread_mutex_lock(&mutex_B);
    std::cout << "[Thread 2] mutex_B bhi mila — kaam kar raha hoon" << std::endl;
    sleep(1);
    pthread_mutex_unlock(&mutex_B);
    pthread_mutex_unlock(&mutex_A);
    std::cout << "[Thread 2] Done — locks release kiye" << std::endl;
    return nullptr;
}

void SyncManager::demonstrateDeadlockPrevention() {
    std::cout << "\n=== DEADLOCK PREVENTION DEMO ===" << std::endl;
    std::cout << "Dono threads same order mein locks lenge\n" << std::endl;

    pthread_mutex_init(&mutex_A, nullptr);
    pthread_mutex_init(&mutex_B, nullptr);

    pthread_t t1, t2;
    pthread_create(&t1, nullptr, safe_thread_one, nullptr);
    pthread_create(&t2, nullptr, safe_thread_two, nullptr);
    pthread_join(t1, nullptr);
    pthread_join(t2, nullptr);

    std::cout << "\n[Done] No deadlock — same order se prevent kiya!\n" << std::endl;
}

// ============================================
// READER-WRITER SYNCHRONIZATION
// ============================================
static int             readerCount  = 0;
static pthread_mutex_t readerMutex  = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t writerMutex  = PTHREAD_MUTEX_INITIALIZER;
static std::string     sharedData   = "Initial history data";

void* readerFunc(void* arg) {
    int id = *(int*)arg;

    pthread_mutex_lock(&readerMutex);
    readerCount++;
    if (readerCount == 1)
        pthread_mutex_lock(&writerMutex);
    pthread_mutex_unlock(&readerMutex);

    std::cout << "[Reader " << id << "] Padh raha hoon: \""
              << sharedData << "\"" << std::endl;
    sleep(1);

    pthread_mutex_lock(&readerMutex);
    readerCount--;
    if (readerCount == 0)
        pthread_mutex_unlock(&writerMutex);
    pthread_mutex_unlock(&readerMutex);

    return nullptr;
}

void* writerFunc(void* arg) {
    int id = *(int*)arg;

    pthread_mutex_lock(&writerMutex);

    std::cout << "[Writer " << id << "] Likh raha hoon..." << std::endl;
    sleep(2);
    sharedData = "Updated history — Writer " + std::to_string(id);
    std::cout << "[Writer " << id << "] Likha: \""
              << sharedData << "\"" << std::endl;

    pthread_mutex_unlock(&writerMutex);
    return nullptr;
}

void SyncManager::demonstrateReaderWriter() {
    std::cout << "\n=== READER-WRITER SYNC DEMO ===" << std::endl;
    std::cout << "3 readers + 1 writer — shared command history\n" << std::endl;

    pthread_t readers[3], writer;
    int rids[3] = {1, 2, 3};
    int wid     = 1;

    for (int i = 0; i < 3; i++)
        pthread_create(&readers[i], nullptr, readerFunc, &rids[i]);

    sleep(1);
    pthread_create(&writer, nullptr, writerFunc, &wid);

    for (int i = 0; i < 3; i++) pthread_join(readers[i], nullptr);
    pthread_join(writer, nullptr);

    std::cout << "\n[Done] Reader-Writer demo complete!\n" << std::endl;
}
