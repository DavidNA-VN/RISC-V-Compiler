.text
.globl main

# EXAMPLE1, frame 0 bytes
main:
  andi sp, sp, -16
  li a7, 10
  ecall
