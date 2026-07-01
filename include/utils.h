#ifndef __UTILS_ILRD_H__
#define __UTILS_ILRD_H__

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define UNUSED(x) ((void)(x))
#define BADMEM(t) ((t)(0xDEADBEEF))

void ExitIfBad(int isgood, int status, const char* msg);

void LogError(const char* file, char* msgv);
void LogWarning(const char* file, char* msgv);
void LogInfo(const char* file, char* msgv);

#define RETURN_IF_BAD(cond, stat, file, msg)                                   \
  do                                                                           \
  {                                                                            \
    if (!(cond))                                                               \
    {                                                                          \
      if ((file) != NULL)                                                      \
      {                                                                        \
        LogError((file), (msg));                                               \
      }                                                                        \
      perror(msg);                                                             \
      return (stat);                                                           \
    }                                                                          \
  } while (0)

#define RETURN_IF_BAD_VOID(cond, log_path, msg)                                \
  do                                                                           \
  {                                                                            \
    if (!(cond))                                                               \
    {                                                                          \
      if ((log_path) != NULL)                                                  \
      {                                                                        \
        LogError((log_path), (msg));                                           \
      }                                                                        \
      perror(msg);                                                             \
                                                                               \
      return;                                                                  \
    }                                                                          \
  } while (0);

enum
{
  SUCCESS = 0,
  FAILURE = 1
};
enum
{
  FALSE = 0,
  TRUE = 1
};
enum
{
  LEFT = 0,
  RIGHT = 1
};

#ifndef NDEBUG
#define DEBUG_ONLY(code)                                                       \
  do                                                                           \
  {                                                                            \
    code;                                                                      \
  } while (0)
#else
#define DEBUG_ONLY(code)                                                       \
  do                                                                           \
  {                                                                            \
  } while (0)
#endif

#ifndef NDEBUG
#define MY_ASSERT(expr)                                                        \
  do                                                                           \
  {                                                                            \
    if (!(expr))                                                               \
    {                                                                          \
      fprintf(stderr, "Assertion failed: %s\nFile: %s\nLine: %d\n", #expr,     \
              __FILE__, __LINE__);                                             \
      abort();                                                                 \
    }                                                                          \
  } while (0)
#else
#define MY_ASSERT(code)                                                        \
  do                                                                           \
  {                                                                            \
  } while (0)
#endif

#endif /* __UTILS_ILRD_H__ */
