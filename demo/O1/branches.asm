.text
.globl main

# SIBLINGS, frame 16 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  addi sp, sp, -16
  li t0, 7
  sw t0, -4(s0)
  li a1, 3
  mv a0, s0
  jal ra, L7
  li a7, 1
  ecall
  li a7, 10
  ecall

# RUN, frame 32 bytes
L7:
  mv t0, s0
  mv s0, sp
  addi sp, sp, -32
  sw ra, -4(s0)
  sw t0, -8(s0)
  sw a0, -12(s0)
  sw zero, -16(s0)
  sw a1, -20(s0)
  li t0, 5
  sw t0, -24(s0)
  mv a0, s0
  jal ra, L9
  lw a0, -16(s0)
  lw ra, -4(s0)
  mv sp, s0
  lw s0, -8(s0)
  ret

# B, frame 16 bytes
L9:
  mv t0, s0
  mv s0, sp
  addi sp, sp, -16
  sw ra, -4(s0)
  sw t0, -8(s0)
  sw a0, -12(s0)
  lw t0, -12(s0)
  addi a1, t0, -24
  lw a0, -12(s0)
  jal ra, L8
  lw ra, -4(s0)
  mv sp, s0
  lw s0, -8(s0)
  ret

# W, frame 16 bytes
L8:
  mv t0, s0
  mv s0, sp
  addi sp, sp, -16
  sw t0, -8(s0)
  sw a0, -12(s0)
  lw t1, 0(a1)
  lw t2, -12(s0)
  lw t2, -20(t2)
  add t1, t1, t2
  sw t1, 0(a1)
  lw t0, -12(s0)
  lw t1, 0(a1)
  lw t2, -12(s0)
  lw t2, -12(t2)
  lw t2, -4(t2)
  add t1, t1, t2
  sw t1, -16(t0)
  mv sp, s0
  lw s0, -8(s0)
  ret
