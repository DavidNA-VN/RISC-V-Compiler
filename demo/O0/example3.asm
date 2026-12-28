.text
.globl main
  j main

# HANOI, frame 32 bytes
L7:
  mv t0, s0
  mv s0, sp
  addi sp, sp, -32
  sw ra, -4(s0)
  sw t0, -8(s0)
  sw a0, -12(s0)
  sw a1, -16(s0)
  sw a2, -20(s0)
  sw a3, -24(s0)
  lw t0, -16(s0)
  beq t0, zero, L8
  lw t0, -16(s0)
  addi t0, t0, -1
  lw t1, -20(s0)
  lw t2, -20(s0)
  li t3, 6
  sub t3, t3, t2
  lw t2, -24(s0)
  sub t3, t3, t2
  mv a1, t0
  mv a2, t1
  mv a3, t3
  lw t0, -12(s0)
  mv a0, t0
  jal ra, L7
  lw t0, -12(s0)
  lw t1, -12(s0)
  lw t1, -4(t1)
  addi t1, t1, 1
  sw t1, -4(t0)
  li a0, 10
  li a7, 11
  ecall
  lw t0, -12(s0)
  lw t0, -4(t0)
  mv a0, t0
  li a7, 1
  ecall
  lw t0, -16(s0)
  mv a0, t0
  li a7, 1
  ecall
  lw t0, -20(s0)
  mv a0, t0
  li a7, 1
  ecall
  lw t0, -24(s0)
  mv a0, t0
  li a7, 1
  ecall
  lw t0, -16(s0)
  addi t0, t0, -1
  lw t1, -20(s0)
  li t2, 6
  sub t2, t2, t1
  lw t1, -24(s0)
  sub t2, t2, t1
  lw t1, -24(s0)
  mv a1, t0
  mv a2, t2
  mv a3, t1
  lw t0, -12(s0)
  mv a0, t0
  jal ra, L7
L8:
  lw ra, -4(s0)
  mv sp, s0
  lw s0, -8(s0)
  ret

# EXAMPLE3, frame 32 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  addi sp, sp, -32
  li t0, 1
  sw t0, -8(s0)
L9:
  lw t0, -8(s0)
  li t1, 4
  blt t1, t0, L10
  li t0, 1
  sw t0, -4(s0)
L11:
  lw t0, -4(s0)
  li t1, 4
  blt t1, t0, L12
  li a0, 32
  li a7, 11
  ecall
  lw t0, -4(s0)
  addi t0, t0, 1
  sw t0, -4(s0)
  j L11
L12:
  jal ra, read_char
  mv t0, a0
  sw t0, -20(s0)
  lw t0, -20(s0)
  mv a0, t0
  li a7, 11
  ecall
  lw t0, -8(s0)
  addi t0, t0, 1
  sw t0, -8(s0)
  j L9
L10:
  li t0, 1
  sw t0, -12(s0)
  li t0, 2
  sw t0, -16(s0)
  li t0, 2
  sw t0, -8(s0)
L13:
  lw t0, -8(s0)
  li t1, 4
  blt t1, t0, L14
  sw zero, -4(s0)
  lw t0, -8(s0)
  lw t1, -12(s0)
  lw t2, -16(s0)
  mv a1, t0
  mv a2, t1
  mv a3, t2
  mv a0, s0
  jal ra, L7
  li a0, 10
  li a7, 11
  ecall
  lw t0, -8(s0)
  addi t0, t0, 1
  sw t0, -8(s0)
  j L13
L14:
  li a7, 10
  ecall
.data
.align 2
look: .word -1
input_byte: .space 1
.text
read_char:
  la a1, look
  lw a0, 0(a1)
  blt a0, zero, fresh
  li a2, -1
  sw a2, 0(a1)
  ret
fresh:
  li a0, 0
  la a1, input_byte
  li a2, 1
  li a7, 63
  ecall
  bge zero, a0, eof_char
  lbu a0, 0(a1)
  ret
eof_char:
  li a0, -1
  ret
