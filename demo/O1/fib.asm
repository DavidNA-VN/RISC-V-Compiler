.text
.globl main

# RECUR, frame 0 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  li a1, 10
  mv a0, s0
  jal ra, L7
  li a7, 1
  ecall
  li a7, 10
  ecall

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
  li t1, 2
  bge t0, t1, L8
  lw t0, -20(s0)
  sw t0, -16(s0)
  j L9
L8:
  lw t0, -20(s0)
  addi a1, t0, -1
  lw a0, -12(s0)
  jal ra, L7
  lw t1, -20(s0)
  addi a1, t1, -2
  sw a0, -24(s0)
  lw a0, -12(s0)
  jal ra, L7
  lw t1, -24(s0)
  add t1, t1, a0
  sw t1, -16(s0)
L9:
  lw a0, -16(s0)
  lw ra, -4(s0)
  mv sp, s0
  lw s0, -8(s0)
  ret
