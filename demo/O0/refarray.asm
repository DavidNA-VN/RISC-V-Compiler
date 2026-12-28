.text
.globl main
  j main

# INC, frame 32 bytes
L7:
  mv t0, s0
  mv s0, sp
  addi sp, sp, -32
  sw ra, -4(s0)
  sw t0, -8(s0)
  sw a0, -12(s0)
  sw a1, -16(s0)
  sw a2, -20(s0)
  lw t0, -16(s0)
  lw t1, -16(s0)
  lw t1, 0(t1)
  lw t2, -20(s0)
  add t1, t1, t2
  sw t1, 0(t0)
  lw ra, -4(s0)
  mv sp, s0
  lw s0, -8(s0)
  ret

# MORE, frame 16 bytes
L8:
  mv t0, s0
  mv s0, sp
  addi sp, sp, -16
  sw ra, -4(s0)
  sw t0, -8(s0)
  sw a0, -12(s0)
  sw a1, -16(s0)
  lw t0, -16(s0)
  mv a1, t0
  li a2, 7
  lw t0, -12(s0)
  mv a0, t0
  jal ra, L7
  lw ra, -4(s0)
  mv sp, s0
  lw s0, -8(s0)
  ret

# ARRAYREF, frame 32 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  addi sp, sp, -32
  li t0, 2
  sw t0, -20(s0)
  lw t0, -20(s0)
  slli t0, t0, 2
  add t0, s0, t0
  li t1, 8
  sw t1, -16(t0)
  lw t0, -20(s0)
  slli t0, t0, 2
  add t0, s0, t0
  addi t0, t0, -16
  mv a1, t0
  mv a0, s0
  jal ra, L8
  lw t0, -8(s0)
  mv a0, t0
  li a7, 1
  ecall
  li a7, 10
  ecall
