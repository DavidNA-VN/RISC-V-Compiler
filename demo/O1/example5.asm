.text
.globl main

# EXAMPLE5, frame 0 bytes
main:
  andi sp, sp, -16
  li a7, 10
  ecall
