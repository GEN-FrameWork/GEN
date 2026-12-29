/**
  ******************************************************************************
  * @file    syscalls.c
  * @brief   Newlib stubs for GEN STM32. Replaces --specs=nosys.specs.
  *
  * FatFs uses diskio, not these POSIX calls. _write keeps stdout/stderr from
  * failing until UART trace is wired in a later phase.
  ******************************************************************************
  */

#include <errno.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>

#undef errno
extern int errno;

extern char _end;
extern char _estack;

static char* heap_end = 0;

void* _sbrk(ptrdiff_t incr)
{
  char* previous_heap_end;

  if(heap_end == 0)
    {
      heap_end = &_end;
    }

  previous_heap_end = heap_end;

  if((heap_end + incr) > &_estack)
    {
      errno = ENOMEM;
      return (void*)-1;
    }

  heap_end += incr;

  return previous_heap_end;
}

int _close(int file)
{
  (void)file;
  return -1;
}

int _fstat(int file, struct stat* st)
{
  (void)file;

  if(st == 0)
    {
      errno = EFAULT;
      return -1;
    }

  st->st_mode = S_IFCHR;
  return 0;
}

int _isatty(int file)
{
  (void)file;
  return 1;
}

off_t _lseek(int file, off_t ptr, int dir)
{
  (void)file;
  (void)ptr;
  (void)dir;
  return 0;
}

int _read(int file, char* ptr, int len)
{
  (void)file;
  (void)ptr;
  (void)len;
  return 0;
}

int _write(int file, char* ptr, int len)
{
  (void)ptr;

  if((file != STDOUT_FILENO) && (file != STDERR_FILENO))
    {
      errno = EBADF;
      return -1;
    }

  return len;
}

int _getpid(void)
{
  return 1;
}

int _kill(int pid, int sig)
{
  (void)pid;
  (void)sig;
  errno = EINVAL;
  return -1;
}

int _gettimeofday(struct timeval* tv, void* tz)
{
  (void)tz;

  if(tv != 0)
    {
      tv->tv_sec = 0;
      tv->tv_usec = 0;
    }

  return 0;
}

void _exit(int status)
{
  (void)status;

  while(1)
    {
    }
}
