.text
.globl main

# SLICE, frame 16 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  addi sp, sp, -16
  li t0, 7
  sw t0, -4(s0)
  lw t0, -4(s0)
  addi t0, t0, 10
  sw t0, -8(s0)
  lw t0, -8(s0)
  mv a0, t0
  li a7, 1
  ecall
  li a0, 10
  li a7, 11
  ecall
  li a7, 10
  ecall
