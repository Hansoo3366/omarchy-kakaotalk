#define _GNU_SOURCE
#include <dlfcn.h>
#include <string.h>
#include <stdint.h>
#include <wayland-client-core.h>
void*real_mf;
__attribute__((constructor)) static void i(void){real_mf=dlsym(RTLD_NEXT,"wl_proxy_marshal_flags");}
__attribute__((used)) int chk(uint32_t op,const struct wl_interface*f){return op==0&&f&&!strcmp(f->name,"xdg_wm_base");}
__asm__(".globl wl_proxy_marshal_flags\n.type wl_proxy_marshal_flags,@function\nwl_proxy_marshal_flags:\n"
"push %rdi\npush %rsi\npush %rdx\npush %rcx\npush %r8\npush %r9\npush %rax\n"
"mov %esi,%edi\nmov %rdx,%rsi\ncall chk@PLT\nmov %eax,%r11d\n"
"pop %rax\npop %r9\npop %r8\npop %rcx\npop %rdx\npop %rsi\npop %rdi\n"
"test %r11d,%r11d\nje 1f\ncmp $5,%ecx\njle 1f\nmov $5,%ecx\nmovl $5,16(%rsp)\n1:\nmov real_mf@GOTPCREL(%rip),%r11\njmp *(%r11)\n");
