.text
.globl main

# EXAMPLE6, frame 416 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  addi sp, sp, -416
  li a1, 10
  mv a0, s0
  jal ra, L8
  li a7, 10
  ecall

# P, frame 64 bytes
L8:
  mv t0, s0
  mv s0, sp
  addi sp, sp, -64
  sw t0, -8(s0)
  li t0, 97
  sw t0, -60(s0)
  mv sp, s0
  lw s0, -8(s0)
  ret
