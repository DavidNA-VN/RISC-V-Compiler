.text
.globl main
  j main

# SQUARE, frame 32 bytes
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
  lw t1, -20(s0)
  mul t0, t0, t1
  sw t0, -16(s0)
  lw a0, -16(s0)
  lw ra, -4(s0)
  mv sp, s0
  lw s0, -8(s0)
  ret

# UNUSED, frame 16 bytes
L8:
  mv t0, s0
  mv s0, sp
  addi sp, sp, -16
  sw ra, -4(s0)
  sw t0, -8(s0)
  sw a0, -12(s0)
  li a0, 999
  li a7, 1
  ecall
  lw ra, -4(s0)
  mv sp, s0
  lw s0, -8(s0)
  ret

# INLINE, frame 16 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  addi sp, sp, -16
  li t0, 7
  sw t0, -4(s0)
  lw t0, -4(s0)
  mv a1, t0
  mv a0, s0
  jal ra, L7
  mv t0, a0
  li a1, 2
  sw t0, -8(s0)
  mv a0, s0
  jal ra, L7
  mv t0, a0
  lw t1, -8(s0)
  add t1, t1, t0
  mv a0, t1
  li a7, 1
  ecall
  li a7, 10
  ecall
