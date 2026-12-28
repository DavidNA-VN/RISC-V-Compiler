.text
.globl main

# LETTERS, frame 32 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  addi sp, sp, -32
  addi s2, s0, 4
  li t0, 75
  sw t0, -12(s2)
  lw a0, -12(s2)
  li a7, 11
  ecall
  li a7, 10
  ecall
