#include "job.h"
#include <stdio.h>
#include <string.h>

static job_t jobs[MAX_JOBS];
static int job_count = 0;
static int next_jid = 1;   

void init_jobs() {
    job_count = 0;
    next_jid = 1;
}

void add_job(pid_t pid, const char *cmd) {
    if (job_count >= MAX_JOBS) return;

    jobs[job_count].jid = next_jid++;   // ⭐ cấp jid
    jobs[job_count].pid = pid;

    strncpy(jobs[job_count].cmd, cmd, 255);
    jobs[job_count].cmd[255] = '\0';

    job_count++;
}

void remove_job(pid_t pid) {
    for (int i = 0; i < job_count; i++) {
        if (jobs[i].pid == pid) {
            for (int j = i; j < job_count - 1; j++) {
                jobs[j] = jobs[j + 1];
            }
            job_count--;
            return;
        }
    }
}
void print_jobs() {
    for (int i = 0; i < job_count; i++) {
        printf("[%d] %d %s\n",
               jobs[i].jid,
               jobs[i].pid,
               jobs[i].cmd);
    }
}
