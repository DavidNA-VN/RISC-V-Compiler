.text
.globl main

# SLICE, frame 0 bytes
main:
  andi sp, sp, -16
  li a0, 17
  li a7, 1
  ecall
  li a0, 10
  li a7, 11
  ecall
  li a7, 10
  ecall
