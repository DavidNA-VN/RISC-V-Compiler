.text
.globl main
  j main

# INPUT, frame 32 bytes
L7:
  mv t0, s0
  mv s0, sp
  addi sp, sp, -32
  sw ra, -4(s0)
  sw t0, -8(s0)
  sw a0, -12(s0)
  lw t0, -12(s0)
  jal ra, read_int
  mv t1, a0
  sw t1, -44(t0)
  li t0, 1
  sw t0, -16(s0)
L8:
  lw t0, -16(s0)
  lw t1, -12(s0)
  lw t1, -44(t1)
  blt t1, t0, L9
  lw t0, -12(s0)
  lw t1, -16(s0)
  slli t1, t1, 2
  add t0, t0, t1
  jal ra, read_int
  mv t1, a0
  sw t1, -40(t0)
  lw t0, -16(s0)
  addi t0, t0, 1
  sw t0, -16(s0)
  j L8
L9:
  lw ra, -4(s0)
  mv sp, s0
  lw s0, -8(s0)
  ret

# OUTPUT, frame 16 bytes
L10:
  mv t0, s0
  mv s0, sp
  addi sp, sp, -16
  sw ra, -4(s0)
  sw t0, -8(s0)
  sw a0, -12(s0)
  li t0, 1
  sw t0, -16(s0)
L11:
  lw t0, -16(s0)
  lw t1, -12(s0)
  lw t1, -44(t1)
  blt t1, t0, L12
  lw t0, -12(s0)
  lw t1, -16(s0)
  slli t1, t1, 2
  add t0, t0, t1
  lw t0, -40(t0)
  mv a0, t0
  li a7, 1
  ecall
  li a0, 10
  li a7, 11
  ecall
  lw t0, -16(s0)
  addi t0, t0, 1
  sw t0, -16(s0)
  j L11
L12:
  lw ra, -4(s0)
  mv sp, s0
  lw s0, -8(s0)
  ret

# SUM, frame 32 bytes
L13:
  mv t0, s0
  mv s0, sp
  addi sp, sp, -32
  sw ra, -4(s0)
  sw t0, -8(s0)
  sw a0, -12(s0)
  sw zero, -16(s0)
  sw zero, -24(s0)
  li t0, 1
  sw t0, -20(s0)
L14:
  lw t0, -20(s0)
  lw t1, -12(s0)
  lw t1, -44(t1)
  blt t1, t0, L15
  lw t0, -24(s0)
  lw t1, -12(s0)
  lw t2, -20(s0)
  slli t2, t2, 2
  add t1, t1, t2
  lw t1, -40(t1)
  add t0, t0, t1
  sw t0, -24(s0)
  lw t0, -20(s0)
  addi t0, t0, 1
  sw t0, -20(s0)
  j L14
L15:
  lw t0, -24(s0)
  sw t0, -16(s0)
  lw a0, -16(s0)
  lw ra, -4(s0)
  mv sp, s0
  lw s0, -8(s0)
  ret

# EXAMPLE4, frame 48 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  addi sp, sp, -48
  li t0, 121
  sw t0, -48(s0)
L16:
  lw t0, -48(s0)
  li t1, 121
  bne t0, t1, L17
  mv a0, s0
  jal ra, L7
  mv a0, s0
  jal ra, L10
  mv a0, s0
  jal ra, L13
  mv t0, a0
  mv a0, t0
  li a7, 1
  ecall
  jal ra, read_char
  mv t0, a0
  sw t0, -48(s0)
  j L16
L17:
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
read_int:
  mv a6, ra
  li a3, 0
  li a4, 1
skip_space:
  jal ra, read_char
  li a5, 32
  beq a0, a5, skip_space
  addi a5, a0, -9
  sltiu a5, a5, 5
  bne a5, zero, skip_space
  li a5, 43
  beq a0, a5, after_sign
  li a5, 45
  bne a0, a5, digits
  li a4, -1
after_sign:
  jal ra, read_char
digits:
  addi a1, a0, -48
  li a5, 10
  bgeu a1, a5, int_done
  mul a3, a3, a5
  add a3, a3, a1
  jal ra, read_char
  j digits
int_done:
  la a1, look
  sw a0, 0(a1)
  mul a0, a3, a4
  jr a6
