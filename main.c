#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>

typedef struct notify_request {
  char useless1[45];
  char message[3075];
} notify_request_t;

int sceKernelSendNotificationRequest(int, notify_request_t*, size_t, int);

static void notify(const char *msg) {
  notify_request_t req;
  bzero(&req, sizeof req);
  strncpy(req.message, msg, sizeof req.message - 1);
  sceKernelSendNotificationRequest(0, &req, sizeof req, 0);
}

int main(void) {
  mkdir("/data/anno_ar_test", 0777);
  FILE *f = fopen("/data/anno_ar_test/log.txt", "w");
  if (!f) { notify("Anno AR test: cannot write log"); return 1; }
  fprintf(f, "pid=%d ppid=%d uid=%d\n", getpid(), getppid(), getuid());
  DIR *d = opendir("/data");
  if (d) {
    struct dirent *e;
    while ((e = readdir(d))) fprintf(f, "/data/%s\n", e->d_name);
    closedir(d);
  }
  fclose(f);
  notify("Anno AR test: log written");
  return 0;
}
