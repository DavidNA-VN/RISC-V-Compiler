.text
.globl main

# COMPARE, frame 0 bytes
main:
  andi sp, sp, -16
  li a0, 1
  li a7, 1
  ecall
  li a0, 2
  li a7, 1
  ecall
  li a0, 3
  li a7, 1
  ecall
  li a0, 4
  li a7, 1
  ecall
  li a0, 5
  li a7, 1
  ecall
  li a0, 6
  li a7, 1
  ecall
  li a7, 10
  ecall
