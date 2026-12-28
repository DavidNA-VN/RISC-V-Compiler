.text
.globl main

# EFFECTS, frame 16 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  addi sp, sp, -16
  li t0, 4
  sw t0, -4(s0)
  lw s1, -4(s0)
  mv a0, s0
  jal ra, L7
  add a0, s1, a0
  li a7, 1
  ecall
  li a0, 10
  li a7, 11
  ecall
  li t0, 3
  sw t0, -4(s0)
  lw s1, -4(s0)
  mv a0, s0
  jal ra, L7
  mv a1, s1
  mv a2, a0
  mv a0, s0
  jal ra, L8
  li a0, 10
  li a7, 11
  ecall
  lw a0, -4(s0)
  li a7, 1
  ecall
  li a7, 10
  ecall

# P, frame 0 bytes
L8:
  mv a0, a1
  li a7, 1
  ecall
  mv a0, a2
  li a7, 1
  ecall
  ret

# CHANGE, frame 16 bytes
L7:
  mv t0, s0
  mv s0, sp
  addi sp, sp, -16
  sw t0, -8(s0)
  sw a0, -12(s0)
  lw t0, -12(s0)
  li t1, 50
  sw t1, -4(t0)
  li a0, 2
  mv sp, s0
  lw s0, -8(s0)
  ret
