// RUN: %check_clang_tidy %s automotive-avoid-stdarg-header %t -- -- -std=c90
// RUN: %check_clang_tidy %s automotive-avoid-stdarg-header %t -- -- -std=c99
// RUN: %check_clang_tidy %s automotive-avoid-stdarg-header %t -- -- -std=c11

#include <stdarg.h>
// CHECK-MESSAGES: :[[@LINE-1]]:1: warning: Avoid standard header 'stdarg.h'

void f(int n, ...) {
  va_list args;
  va_start(args, n);
  // CHECK-MESSAGES: :[[@LINE-1]]:3: warning: Avoid macro 'va_start'

  int val = va_arg(args, int);
  // CHECK-MESSAGES: :[[@LINE-1]]:13: warning: Avoid macro 'va_arg'

  va_end(args);
  // CHECK-MESSAGES: :[[@LINE-1]]:3: warning: Avoid macro 'va_end'
}
