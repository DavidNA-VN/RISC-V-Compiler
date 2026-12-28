.text
.globl main
  j main

# F, frame 64 bytes
L7:
  mv t0, s0
  mv s0, sp
  addi sp, sp, -64
  sw ra, -4(s0)
  sw t0, -8(s0)
  sw a0, -12(s0)
  sw zero, -16(s0)
  sw a1, -20(s0)
  sw a2, -24(s0)
  sw a3, -28(s0)
  sw a4, -32(s0)
  sw a5, -36(s0)
  sw a6, -40(s0)
  sw a7, -44(s0)
  lw t0, 0(s0)
  sw t0, -48(s0)
  lw t0, 4(s0)
  sw t0, -52(s0)
  lw t0, -20(s0)
  lw t1, -24(s0)
  add t0, t0, t1
  lw t1, -28(s0)
  add t0, t0, t1
  lw t1, -32(s0)
  add t0, t0, t1
  lw t1, -36(s0)
  add t0, t0, t1
  lw t1, -40(s0)
  add t0, t0, t1
  lw t1, -44(s0)
  add t0, t0, t1
  lw t1, -48(s0)
  add t0, t0, t1
  lw t1, -52(s0)
  add t0, t0, t1
  sw t0, -16(s0)
  lw a0, -16(s0)
  lw ra, -4(s0)
  mv sp, s0
  lw s0, -8(s0)
  ret

# MANY, frame 16 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  addi sp, sp, -16
  li t0, 1
  sw t0, -4(s0)
  lw t0, -4(s0)
  lw t1, -4(s0)
  addi t1, t1, 1
  lw t2, -4(s0)
  addi t2, t2, 2
  lw t3, -4(s0)
  addi t3, t3, 3
  lw t4, -4(s0)
  addi t4, t4, 4
  lw t5, -4(s0)
  addi t5, t5, 5
  sw t0, -8(s0)
  lw t0, -4(s0)
  addi t0, t0, 6
  sw t0, -12(s0)
  lw t0, -4(s0)
  addi t0, t0, 7
  sw t0, -16(s0)
  lw t0, -4(s0)
  addi t0, t0, 8
  addi sp, sp, -16
  lw a1, -8(s0)
  mv a2, t1
  mv a3, t2
  mv a4, t3
  mv a5, t4
  mv a6, t5
  lw a7, -12(s0)
  lw t1, -16(s0)
  sw t1, 0(sp)
  sw t0, 4(sp)
  mv a0, s0
  jal ra, L7
  addi sp, sp, 16
  mv t0, a0
  mv a0, t0
  li a7, 1
  ecall
  li a7, 10
  ecall
