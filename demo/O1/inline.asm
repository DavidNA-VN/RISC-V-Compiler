.text
.globl main

# INLINE, frame 0 bytes
main:
  andi sp, sp, -16
  li a0, 53
  li a7, 1
  ecall
  li a7, 10
  ecall
