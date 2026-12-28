.text
.globl main

# TESTSWAP, frame 16 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  addi sp, sp, -16
  li t0, 10
  sw t0, -4(s0)
  li t0, 20
  sw t0, -8(s0)
  addi t0, s0, -4
  addi t1, s0, -8
  mv a2, t1
  lw t3, 0(t0)
  lw t1, 0(t1)
  sw t1, 0(t0)
  sw t3, 0(a2)
  lw a0, -4(s0)
  li a7, 1
  ecall
  li a0, 10
  li a7, 11
  ecall
  lw a0, -8(s0)
  li a7, 1
  ecall
  li a0, 10
  li a7, 11
  ecall
  li a7, 10
  ecall
