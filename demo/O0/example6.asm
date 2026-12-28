.text
.globl main
  j main

# F, frame 32 bytes
L7:
  mv t0, s0
  mv s0, sp
  addi sp, sp, -32
  sw ra, -4(s0)
  sw t0, -8(s0)
  sw a0, -12(s0)
  sw zero, -16(s0)
  sw a1, -20(s0)
  sw a2, -24(s0)
  li t0, 10
  sw t0, -16(s0)
  lw a0, -16(s0)
  lw ra, -4(s0)
  mv sp, s0
  lw s0, -8(s0)
  ret

# P, frame 64 bytes
L8:
  mv t0, s0
  mv s0, sp
  addi sp, sp, -64
  sw ra, -4(s0)
  sw t0, -8(s0)
  sw a0, -12(s0)
  sw a1, -16(s0)
  li t0, 97
  sw t0, -60(s0)
  addi t0, s0, -60
  li a1, 10
  mv a2, t0
  lw t0, -12(s0)
  mv a0, t0
  jal ra, L7
  mv t0, a0
  sw t0, -16(s0)
  lw ra, -4(s0)
  mv sp, s0
  lw s0, -8(s0)
  ret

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
