.text
.globl main

# EXAMPLE1, frame 0 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  li a7, 10
  ecall
