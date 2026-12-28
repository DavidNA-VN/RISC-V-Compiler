.text
.globl main

# EXAMPLE2, frame 16 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  addi sp, sp, -16
  li t0, 1
  sw t0, -4(s0)
L7:
  lw t0, -4(s0)
  li t1, 7
  blt t1, t0, L8
  li a0, 10
  li a7, 11
  ecall
  lw t0, -4(s0)
  mv a0, t0
  li a7, 1
  ecall
  lw t0, -4(s0)
  addi t0, t0, 1
  sw t0, -4(s0)
  j L7
L8:
  li a7, 10
  ecall
