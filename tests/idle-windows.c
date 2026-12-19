// Build with a MinGW compiler, linking -lpsapi. Run monitor.exe [seconds].
// Measurements are taken from outside tiny-avro. No keyboard events are read.
#include <windows.h>
#include <psapi.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

struct sample {
  ULONGLONG ms, cpu, cycles;
  PROCESS_MEMORY_COUNTERS_EX mem;
  IO_COUNTERS io;
};

static struct sample read_process(HANDLE p) {
  struct sample s = {0};
  FILETIME created, exited, kernel, user;
  s.ms = GetTickCount64();
  if (!GetProcessTimes(p, &created, &exited, &kernel, &user) ||
      !QueryProcessCycleTime(p, &s.cycles) ||
      !GetProcessMemoryInfo(p, (PROCESS_MEMORY_COUNTERS *)&s.mem, sizeof s.mem) ||
      !GetProcessIoCounters(p, &s.io)) {
    fprintf(stderr, "Sampling failed (%lu)\n", GetLastError());
    exit(1);
  }
  s.cpu = (((ULONGLONG)kernel.dwHighDateTime << 32) | kernel.dwLowDateTime) +
          (((ULONGLONG)user.dwHighDateTime << 32) | user.dwLowDateTime);
  printf("Working set %llu KiB, private commit %llu KiB\n",
         (unsigned long long)s.mem.WorkingSetSize / 1024,
         (unsigned long long)s.mem.PrivateUsage / 1024);
  fflush(stdout);
  return s;
}

int main(int argc, char **argv) {
  int seconds = argc == 2 ? atoi(argv[1]) : 60;
  if (seconds < 1 || seconds > 3600) return 2;
  DWORD pid = 0;
  HWND window = FindWindowW(L"TinyAvro", L"tiny-avro");
  if (!window || !GetWindowThreadProcessId(window, &pid)) {
    fprintf(stderr, "Start tiny-avro first.\n");
    return 1;
  }
  HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | SYNCHRONIZE,
                         FALSE, pid);
  if (!p) { fprintf(stderr, "Cannot open process (%lu)\n", GetLastError()); return 1; }
  printf("tiny-avro PID %lu, sampling for %d seconds\n", pid, seconds);
  struct sample a = read_process(p);
  if (WaitForSingleObject(p, seconds * 1000) != WAIT_TIMEOUT) return 1;
  struct sample b = read_process(p);
  CloseHandle(p);
  double ms = (b.cpu - a.cpu) / 10000.0;
  printf("%llu ms elapsed, %.4f ms CPU, %.6f%% of one core, %llu cycles\n",
         b.ms-a.ms, ms, ms*100/(b.ms-a.ms), b.cycles-a.cycles);
  printf("Process I/O: %llu bytes read, %llu bytes written\n",
         b.io.ReadTransferCount-a.io.ReadTransferCount,
         b.io.WriteTransferCount-a.io.WriteTransferCount);
  return 0;
}
