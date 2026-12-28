.text
.globl main

# MANY, frame 16 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  addi sp, sp, -16
  li t0, 9
  addi sp, sp, -16
  li a1, 1
  li a2, 2
  li a3, 3
  li a4, 4
  li a5, 5
  li a6, 6
  li a7, 7
  li t1, 8
  sw t1, 0(sp)
  sw t0, 4(sp)
  mv a0, s0
  jal ra, L7
  li a7, 1
  ecall
  li a7, 10
  ecall

# F, frame 64 bytes
L7:
  mv t0, s0
  mv s0, sp
  addi sp, sp, -64
  sw t0, -8(s0)
  sw a5, -36(s0)
  sw a6, -40(s0)
  sw a7, -44(s0)
  lw t0, 0(s0)
  sw t0, -48(s0)
  lw t0, 4(s0)
  sw t0, -52(s0)
  add t0, a1, a2
  add t0, t0, a3
  add t0, t0, a4
  lw t1, -36(s0)
  add t0, t0, t1
  lw t1, -40(s0)
  add t0, t0, t1
  lw t1, -44(s0)
  add t0, t0, t1
  lw t1, -48(s0)
  add t0, t0, t1
  lw t1, -52(s0)
  add a0, t0, t1
  mv sp, s0
  lw s0, -8(s0)
  ret
