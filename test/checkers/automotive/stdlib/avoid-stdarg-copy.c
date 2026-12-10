// RUN: %check_clang_tidy %s automotive-avoid-stdarg-header %t -- -- -std=c99
// RUN: %check_clang_tidy %s automotive-avoid-stdarg-header %t -- -- -std=c11

#include <stdarg.h>
// CHECK-MESSAGES: :[[@LINE-1]]:1: warning: Avoid standard header 'stdarg.h'

void g(int n, ...) {
  va_list args1, args2;
  va_start(args1, n);
  // CHECK-MESSAGES: :[[@LINE-1]]:3: warning: Avoid macro 'va_start'

  va_copy(args2, args1);
  // CHECK-MESSAGES: :[[@LINE-1]]:3: warning: Avoid macro 'va_copy'

  int val = va_arg(args2, int);
  // CHECK-MESSAGES: :[[@LINE-1]]:13: warning: Avoid macro 'va_arg'

  va_end(args1);
  // CHECK-MESSAGES: :[[@LINE-1]]:3: warning: Avoid macro 'va_end'

  va_end(args2);
  // CHECK-MESSAGES: :[[@LINE-1]]:3: warning: Avoid macro 'va_end'
}
