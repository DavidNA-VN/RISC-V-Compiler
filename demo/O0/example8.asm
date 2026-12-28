.text
.globl main

# EXAMPLE2, frame 4032 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  li t6, -4032
  add sp, sp, t6
  jal ra, read_int
  mv t0, a0
  sw t0, -8(s0)
  jal ra, read_int
  mv t0, a0
  sw t0, -4(s0)
  jal ra, read_int
  mv t0, a0
  sw t0, -12(s0)
  li t6, -4016
  add t6, s0, t6
  sw zero, 0(t6)
L7:
  li t6, -4016
  add t6, s0, t6
  lw t0, 0(t6)
  lw t1, -8(s0)
  addi t1, t1, -1
  blt t1, t0, L8
  li t6, -4020
  add t6, s0, t6
  sw zero, 0(t6)
L9:
  li t6, -4020
  add t6, s0, t6
  lw t0, 0(t6)
  lw t1, -4(s0)
  addi t1, t1, -1
  blt t1, t0, L10
  li t6, -4024
  add t6, s0, t6
  sw zero, 0(t6)
L11:
  li t6, -4024
  add t6, s0, t6
  lw t0, 0(t6)
  lw t1, -12(s0)
  addi t1, t1, -1
  blt t1, t0, L12
  li t6, -4016
  add t6, s0, t6
  lw t0, 0(t6)
  li t1, 400
  mul t0, t0, t1
  add t0, s0, t0
  li t6, -4020
  add t6, s0, t6
  lw t1, 0(t6)
  li t2, 40
  mul t1, t1, t2
  add t0, t0, t1
  li t6, -4024
  add t6, s0, t6
  lw t1, 0(t6)
  slli t1, t1, 2
  add t0, t0, t1
  jal ra, read_int
  mv t1, a0
  li t6, -4012
  add t6, t0, t6
  sw t1, 0(t6)
  li t6, -4024
  add t6, s0, t6
  lw t0, 0(t6)
  addi t0, t0, 1
  li t6, -4024
  add t6, s0, t6
  sw t0, 0(t6)
  j L11
L12:
  li t6, -4020
  add t6, s0, t6
  lw t0, 0(t6)
  addi t0, t0, 1
  li t6, -4020
  add t6, s0, t6
  sw t0, 0(t6)
  j L9
L10:
  li t6, -4016
  add t6, s0, t6
  lw t0, 0(t6)
  addi t0, t0, 1
  li t6, -4016
  add t6, s0, t6
  sw t0, 0(t6)
  j L7
L8:
  li t6, -4028
  add t6, s0, t6
  sw zero, 0(t6)
  li t6, -4016
  add t6, s0, t6
  sw zero, 0(t6)
L13:
  li t6, -4016
  add t6, s0, t6
  lw t0, 0(t6)
  lw t1, -8(s0)
  addi t1, t1, -1
  blt t1, t0, L14
  li t6, -4020
  add t6, s0, t6
  sw zero, 0(t6)
L15:
  li t6, -4020
  add t6, s0, t6
  lw t0, 0(t6)
  lw t1, -4(s0)
  addi t1, t1, -1
  blt t1, t0, L16
  li t6, -4024
  add t6, s0, t6
  sw zero, 0(t6)
L17:
  li t6, -4024
  add t6, s0, t6
  lw t0, 0(t6)
  lw t1, -12(s0)
  addi t1, t1, -1
  blt t1, t0, L18
  li t6, -4028
  add t6, s0, t6
  lw t0, 0(t6)
  li t6, -4016
  add t6, s0, t6
  lw t1, 0(t6)
  li t2, 400
  mul t1, t1, t2
  add t1, s0, t1
  li t6, -4020
  add t6, s0, t6
  lw t2, 0(t6)
  li t3, 40
  mul t2, t2, t3
  add t1, t1, t2
  li t6, -4024
  add t6, s0, t6
  lw t2, 0(t6)
  slli t2, t2, 2
  add t1, t1, t2
  li t6, -4012
  add t6, t1, t6
  lw t1, 0(t6)
  add t0, t0, t1
  li t6, -4028
  add t6, s0, t6
  sw t0, 0(t6)
  li t6, -4024
  add t6, s0, t6
  lw t0, 0(t6)
  addi t0, t0, 1
  li t6, -4024
  add t6, s0, t6
  sw t0, 0(t6)
  j L17
L18:
  li t6, -4020
  add t6, s0, t6
  lw t0, 0(t6)
  addi t0, t0, 1
  li t6, -4020
  add t6, s0, t6
  sw t0, 0(t6)
  j L15
L16:
  li t6, -4016
  add t6, s0, t6
  lw t0, 0(t6)
  addi t0, t0, 1
  li t6, -4016
  add t6, s0, t6
  sw t0, 0(t6)
  j L13
L14:
  li t6, -4028
  add t6, s0, t6
  lw t0, 0(t6)
  mv a0, t0
  li a7, 1
  ecall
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
