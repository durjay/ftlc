// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

// The scheduling policy and priority of threads. Linux and macOS, C and C++. Exits 0.
// Linux needs CAP_SYS_NICE (or RLIMIT_RTPRIO) for SCHED_FIFO: without it every call must fail with EPERM.
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <errno.h>
#include <pthread.h>
#include <sched.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

static int failed, runs, low;
#define CHECK(x) \
  do { \
    if (!(x)) printf("FAIL line %d: %s\n", __LINE__, #x), failed = 1; \
  } while (0)

struct seen { int policy, priority; };
static struct seen now(void) {
  struct seen s = {-1, -1};
  struct sched_param p = {-1};
  CHECK(pthread_getschedparam(pthread_self(), &s.policy, &p) == 0);
  s.priority = p.sched_priority;
  return s;
}
static void* record(void* out) {
  *(struct seen*)out = now();
  __atomic_fetch_add(&runs, 1, __ATOMIC_SEQ_CST);
  return out;
}
static int start(int inherit, int policy, int priority, struct seen* out) {
  pthread_attr_t a;
  pthread_t t;
  struct sched_param p = {priority};
  void* r = 0;
  pthread_attr_init(&a);
  CHECK(pthread_attr_setinheritsched(&a, inherit) == 0);
  int before = __atomic_load_n(&runs, __ATOMIC_SEQ_CST), e = pthread_attr_setschedpolicy(&a, policy);
  if (e) return e;
  pthread_attr_setschedparam(&a, &p);
  e = pthread_create(&t, &a, record, out);
  if (!e) {
    CHECK(pthread_join(t, &r) == 0);
    CHECK(r == out);
  }
  CHECK(__atomic_load_n(&runs, __ATOMIC_SEQ_CST) == before + !e);  // a thread that cannot get its policy never runs
  pthread_attr_destroy(&a);
  return e;
}

static void* fork_and_set(void* may) {
  int status = -1;
  pid_t child = fork();
  if (!child) {
    struct sched_param p = {low};
    int policy = -1, e = pthread_setschedparam(pthread_self(), SCHED_RR, &p);
    int g = pthread_getschedparam(pthread_self(), &policy, &p);
    _exit(!(e == *(int*)may && g == 0 && policy == (e ? SCHED_OTHER : SCHED_RR)));
  }
  waitpid(child, &status, 0);
  CHECK(status == 0);
  CHECK(now().policy == SCHED_OTHER);
  return may;
}

int main(void) {
  struct seen s = {-1, -1};
  struct sched_param p;
  low = sched_get_priority_min(SCHED_FIFO);
  p.sched_priority = low + 2;
  int may = pthread_setschedparam(pthread_self(), SCHED_FIFO, &p);
  CHECK(may == 0 || may == EPERM);
  if (!may) {
    s = now();
    CHECK(s.policy == SCHED_FIFO && s.priority == low + 2);
    CHECK(start(PTHREAD_EXPLICIT_SCHED, SCHED_OTHER, 0, &s) == 0);
    CHECK(s.policy == SCHED_OTHER && s.priority == 0);
    p.sched_priority = 0;
    CHECK(pthread_setschedparam(pthread_self(), SCHED_OTHER, &p) == 0);
  }
  s = now();
  CHECK(s.policy == SCHED_OTHER && s.priority == 0);

  const int policies[] = {SCHED_FIFO, SCHED_RR};
  for (int i = 0; i < 2; i++) {
    CHECK(start(PTHREAD_EXPLICIT_SCHED, policies[i], low + 4, &s) == may);
    if (!may) CHECK(s.policy == policies[i] && s.priority == low + 4);
  }
  CHECK(start(PTHREAD_INHERIT_SCHED, SCHED_FIFO, low + 4, &s) == 0);
  CHECK(s.policy == SCHED_OTHER && s.priority == 0);
  CHECK(start(PTHREAD_EXPLICIT_SCHED, SCHED_OTHER, 0, &s) == 0);
  CHECK(start(PTHREAD_EXPLICIT_SCHED, 99, low, &s) == EINVAL);
  p.sched_priority = low;
  CHECK(pthread_setschedparam(pthread_self(), 99, &p) == EINVAL);
  CHECK(pthread_setschedparam(pthread_self(), SCHED_OTHER, &p) == EINVAL);

  // A priority without a policy is no error, and a default attribute applies.
  CHECK(start(PTHREAD_EXPLICIT_SCHED, SCHED_OTHER, low + 1, &s) == 0);
  CHECK(s.policy == SCHED_OTHER && s.priority == 0);
  pthread_attr_t a;
  pthread_attr_init(&a);
  CHECK(pthread_attr_setinheritsched(&a, 7) == EINVAL);

  // The child of a fork in a thread sets its own policy, not that of a thread of its parent.
  pthread_t t;
  void* r = 0;
  CHECK(pthread_create(&t, &a, fork_and_set, &may) == 0);
  CHECK(pthread_join(t, &r) == 0);
  CHECK(r == &may);

  // Many threads that start or, on Linux without the permission, fail.
  for (int i = 0; i < 500; i++) CHECK(start(PTHREAD_EXPLICIT_SCHED, i % 2 ? SCHED_OTHER : SCHED_RR, i % 2 ? 0 : low, &s) == (i % 2 ? 0 : may));
  if (may) printf("SCHED_FIFO is not permitted here: only the errors were checked\n");
  return failed;
}
