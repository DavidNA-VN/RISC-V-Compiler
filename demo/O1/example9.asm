.text
.globl main

# EXAMPLE2, frame 16 bytes
main:
  andi sp, sp, -16
  mv s0, sp
  addi sp, sp, -16
  jal ra, read_int
  sw a0, -12(s0)
  jal ra, read_int
  mv a1, a0
  mv a0, s0
  jal ra, L7
  li a7, 1
  ecall
  li a0, 10
  li a7, 11
  ecall
  li a7, 10
  ecall

# FSUM, frame 32 bytes
L7:
  mv t0, s0
  mv s0, sp
  addi sp, sp, -32
  sw ra, -4(s0)
  sw t0, -8(s0)
  sw a0, -12(s0)
  sw zero, -16(s0)
  addi a2, s0, -24
  mv a0, s0
  jal ra, L11
  lw a0, -16(s0)
  lw ra, -4(s0)
  mv sp, s0
  lw s0, -8(s0)
  ret

# PSUM2, frame 32 bytes
L11:
  mv t0, s0
  mv s0, sp
  addi sp, sp, -32
  sw ra, -4(s0)
  sw t0, -8(s0)
  sw a0, -12(s0)
  sw a1, -16(s0)
  sw a2, -20(s0)
  lw a1, -16(s0)
  lw a0, -12(s0)
  jal ra, L8
  lw t0, -20(s0)
  sw zero, 0(t0)
  li t3, 1
L12:
  lw t1, -16(s0)
  blt t1, t3, L13
  lw t0, -20(s0)
  lw t1, -20(s0)
  lw t1, 0(t1)
  add t1, t1, t3
  sw t1, 0(t0)
  addi t3, t3, 1
  j L12
L13:
  lw t0, -20(s0)
  lw t1, -20(s0)
  lw t1, 0(t1)
  lw t2, -12(s0)
  lw t2, -12(t2)
  lw t2, -12(t2)
  add t1, t1, t2
  sw t1, 0(t0)
  lw ra, -4(s0)
  mv sp, s0
  lw s0, -8(s0)
  ret

# PSUM1, frame 32 bytes
L8:
  mv t0, s0
  mv s0, sp
  addi sp, sp, -32
  sw t0, -8(s0)
  sw a0, -12(s0)
  mv t2, a1
  li t3, 0
  li t4, 1
L9:
  blt t2, t4, L10
  add t3, t3, t4
  addi t4, t4, 1
  j L9
L10:
  lw t1, -12(s0)
  lw t1, -12(t1)
  lw t1, -12(t1)
  add a0, t3, t1
  li a7, 1
  ecall
  li a0, 10
  li a7, 11
  ecall
  lw t0, -12(s0)
  lw t2, -12(s0)
  lw t2, -12(t2)
  lw t2, -12(t2)
  add t1, t3, t2
  sw t1, -16(t0)
  mv sp, s0
  lw s0, -8(s0)
  ret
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
