.text
.global pop_rax_ret
.type pop_rax_ret,@function
pop_rax_ret: pop %rax; ret
.global pop_rdi_ret
.type pop_rdi_ret,@function
pop_rdi_ret: pop %rdi; ret
.global pop_rsi_ret
.type pop_rsi_ret,@function
pop_rsi_ret: pop %rsi; ret
.global pop_rdx_ret
.type pop_rdx_ret,@function
pop_rdx_ret: pop %rdx; ret
.global syscall_ret
.type syscall_ret,@function
syscall_ret: syscall; ret
.global ret_gadget
.type ret_gadget,@function
ret_gadget: ret
.section .note.GNU-stack,"",@progbits
