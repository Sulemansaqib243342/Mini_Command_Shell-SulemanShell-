// jobs.cpp
#include "jobs.h"
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <csignal>
#include <algorithm>
#include <pthread.h>

// Static members
std::vector<Job> JobManager::jobList;
int              JobManager::nextJobId = 1;
pthread_mutex_t  JobManager::jobMutex  = PTHREAD_MUTEX_INITIALIZER;

void JobManager::addJob(const std::string& command) {
    pthread_mutex_lock(&jobMutex);

    Job job;
    job.jobId   = nextJobId++;
    job.pid     = -1;
    job.command = command;
    job.status  = RUNNING;
    jobList.push_back(job);

    std::cout << "[Jobs] Added: [" << job.jobId << "] " << command << std::endl;

    pthread_mutex_unlock(&jobMutex);
}

void JobManager::addJobWithPid(pid_t pid, const std::string& command) {
    pthread_mutex_lock(&jobMutex);

    Job job;
    job.jobId   = nextJobId++;
    job.pid     = pid;
    job.command = command;
    job.status  = RUNNING;
    jobList.push_back(job);

    std::cout << "[Jobs] [" << job.jobId << "] "
              << command << "  PID: " << pid << std::endl;

    pthread_mutex_unlock(&jobMutex);
}

void JobManager::listJobs() {
    pthread_mutex_lock(&jobMutex);

    if (jobList.empty()) {
        std::cout << "No background jobs." << std::endl;
        pthread_mutex_unlock(&jobMutex);
        return;
    }

    std::cout << "\n--- Background Jobs ---" << std::endl;
    for (const auto& job : jobList) {
        std::string statusStr;
        if      (job.status == RUNNING) statusStr = "Running";
        else if (job.status == STOPPED) statusStr = "Stopped";
        else                            statusStr = "Done";

        std::cout << "  [" << job.jobId << "]  "
                  << statusStr << "   PID:" << job.pid
                  << "   " << job.command << std::endl;
    }
    std::cout << std::endl;

    pthread_mutex_unlock(&jobMutex);
}

void JobManager::bringToForeground(int jobId) {
    pthread_mutex_lock(&jobMutex);

    Job* target = nullptr;
    for (auto& job : jobList) {
        if (job.jobId == jobId) { target = &job; break; }
    }

    if (!target) {
        std::cout << "Job [" << jobId << "] not found." << std::endl;
        pthread_mutex_unlock(&jobMutex);
        return;
    }

    pid_t pid = target->pid;
    target->status = RUNNING;
    pthread_mutex_unlock(&jobMutex);

    kill(pid, SIGCONT);
    std::cout << "[fg] Bringing PID " << pid << " to foreground..." << std::endl;

    int status;
    waitpid(pid, &status, 0);

    pthread_mutex_lock(&jobMutex);
    jobList.erase(
        std::remove_if(jobList.begin(), jobList.end(),
            [jobId](const Job& j){ return j.jobId == jobId; }),
        jobList.end()
    );
    pthread_mutex_unlock(&jobMutex);
}

void JobManager::sendToBackground(int jobId) {
    pthread_mutex_lock(&jobMutex);

    for (auto& job : jobList) {
        if (job.jobId == jobId) {
            job.status = RUNNING;
            kill(job.pid, SIGCONT);
            std::cout << "[bg] Job [" << jobId << "] "
                      << job.command << " resumed in background." << std::endl;
            pthread_mutex_unlock(&jobMutex);
            return;
        }
    }

    std::cout << "Job [" << jobId << "] not found." << std::endl;
    pthread_mutex_unlock(&jobMutex);
}

void JobManager::markDone(pid_t pid) {
    pthread_mutex_lock(&jobMutex);

    for (auto& job : jobList) {
        if (job.pid == pid) {
            job.status = DONE;
            std::cout << "\n[Jobs] Done: [" << job.jobId
                      << "] " << job.command << std::endl;
            break;
        }
    }

    pthread_mutex_unlock(&jobMutex);
}

// Scheduling demo
struct SchedJob {
    std::string name;
    int priority;
    int burstTime;
};

void* runJob(void* arg) {
    SchedJob* job = (SchedJob*)arg;

    std::string pLabel;
    if      (job->priority == 1) pLabel = "HIGH  ";
    else if (job->priority == 2) pLabel = "MEDIUM";
    else                         pLabel = "LOW   ";

    std::cout << "[Scheduler] Starting : "
              << job->name << "  Priority: " << pLabel
              << "  Burst: " << job->burstTime << "s" << std::endl;

    sleep(job->burstTime);

    std::cout << "[Scheduler] Finished : " << job->name << std::endl;
    return nullptr;
}

void JobManager::demonstrateScheduling() {
    std::cout << "\n=== CPU SCHEDULING DEMO ===" << std::endl;
    std::cout << "Priority Order: HIGH → MEDIUM → LOW\n" << std::endl;

    SchedJob jobs[3] = {
        {"Job-A (Emergency Report)", 1, 2},
        {"Job-B (Data Backup)",      2, 3},
        {"Job-C (Log Cleanup)",      3, 1}
    };

    // Sort by priority
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2 - i; j++)
            if (jobs[j].priority > jobs[j+1].priority)
                std::swap(jobs[j], jobs[j+1]);

    pthread_t threads[3];
    for (int i = 0; i < 3; i++) {
        pthread_create(&threads[i], nullptr, runJob, &jobs[i]);
        sleep(1);
    }

    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], nullptr);
    }

    std::cout << "\n[Scheduler] All jobs completed!\n" << std::endl;
}
