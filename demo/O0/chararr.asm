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
  lw t0, -20(s0)
  sw t0, -16(s0)
  lw a0, -16(s0)
  lw ra, -4(s0)
  mv sp, s0
  lw s0, -8(s0)
  ret

# LETTERS, frame 32 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  addi sp, sp, -32
  li t0, 1
  sw t0, -16(s0)
  lw t0, -16(s0)
  slli t0, t0, 2
  add t0, s0, t0
  li a1, 75
  sw t0, -20(s0)
  mv a0, s0
  jal ra, L7
  mv t0, a0
  lw t1, -20(s0)
  sw t0, -12(t1)
  lw t0, -16(s0)
  slli t0, t0, 2
  add t0, s0, t0
  lw t0, -12(t0)
  mv a0, t0
  li a7, 11
  ecall
  li a7, 10
  ecall
