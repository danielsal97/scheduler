
#include <stdio.h>  /* perror */
#include <stdlib.h> /* exit */
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include "utils.hpp"
void ExitIfBad(int isgood, int status, const char* msg)
{
  if (!isgood)
  {
    perror(msg);
    exit(status);
  }
}


static void LogRaw(const char* file, const char* prefix, const char* msg)
{
    int fd;
    fd = open(file, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd == -1) return;

    write(fd, prefix, strlen(prefix));
    write(fd, msg, strlen(msg));
    write(fd, "\n", 1);

    close(fd);
}
void LogError(const char* file, char* msg)
{
    LogRaw(file, "Error: ", msg);
}

void LogWarning(const char* file, char* msg)
{
    LogRaw(file, "Warning: ", msg);
}

void LogInfo(const char* file, char* msg)
{
    LogRaw(file, "Info: ", msg);
}

