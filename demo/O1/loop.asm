.text
.globl main

# LOOP, frame 32 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  addi sp, sp, -32
  li s2, 6
  mv s3, s0
  li t1, 1
  sw t1, -16(s0)
L7:
  lw t0, -16(s3)
  blt s2, t0, L8
  lw a0, -16(s0)
  li a7, 1
  ecall
  addi s2, s2, -1
  lw t0, -16(s3)
  addi t0, t0, 1
  sw t0, -16(s3)
  j L7
L8:
  li a0, 10
  li a7, 11
  ecall
  lw a0, -16(s0)
  li a7, 1
  ecall
  li a7, 10
  ecall
