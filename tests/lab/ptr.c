// ptr W H  then stdin: "m x y" | "d btn" | "u btn" | "s ms" | "g x y steps" (glide)
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <stdlib.h>
#include <wayland-client.h>
#include "vp.h"
#include "vk.h"
#include <sys/mman.h>
#include <xkbcommon/xkbcommon.h>
static struct zwp_virtual_keyboard_manager_v1*kg;
static struct zwlr_virtual_pointer_manager_v1*g;static struct wl_seat*seat;
static void a(void*d,struct wl_registry*r,uint32_t n,const char*i,uint32_t v){if(!strcmp(i,"wl_seat"))seat=wl_registry_bind(r,n,&wl_seat_interface,1);if(!strcmp(i,"zwp_virtual_keyboard_manager_v1"))kg=wl_registry_bind(r,n,&zwp_virtual_keyboard_manager_v1_interface,1);if(!strcmp(i,"zwlr_virtual_pointer_manager_v1"))g=wl_registry_bind(r,n,&zwlr_virtual_pointer_manager_v1_interface,1);}
static void b(void*d,struct wl_registry*r,uint32_t n){}
static const struct wl_registry_listener l={a,b};
static uint32_t now(){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec*1000+t.tv_nsec/1000000;}
int main(int c,char**v){int W=atoi(v[1]),H=atoi(v[2]);struct wl_display*d=wl_display_connect(0);if(!d)return 1;wl_registry_add_listener(wl_display_get_registry(d),&l,0);wl_display_roundtrip(d);if(!g)return 2;
struct zwlr_virtual_pointer_v1*p=zwlr_virtual_pointer_manager_v1_create_virtual_pointer(g,0);wl_display_roundtrip(d);usleep(100000);struct xkb_context*xc=xkb_context_new(0);struct xkb_rule_names rn={.layout="kr",.variant="kr104"};struct xkb_keymap*km=xkb_keymap_new_from_names(xc,&rn,0);char*ks=xkb_keymap_get_as_string(km,1);int fd=memfd_create("k",0);write(fd,ks,strlen(ks)+1);struct xkb_state*xs=xkb_state_new(km);
struct zwp_virtual_keyboard_v1*kb=zwp_virtual_keyboard_manager_v1_create_virtual_keyboard(kg,seat);zwp_virtual_keyboard_v1_keymap(kb,1,fd,strlen(ks)+1);wl_display_roundtrip(d);int cx=0,cy=0;char q;int x,y,n;
while(scanf(" %c",&q)==1){if(q=='m'){scanf("%d%d",&x,&y);zwlr_virtual_pointer_v1_motion_absolute(p,now(),x,y,W,H);cx=x;cy=y;zwlr_virtual_pointer_v1_frame(p);}
else if(q=='g'){scanf("%d%d%d",&x,&y,&n);for(int i=1;i<=n;i++){zwlr_virtual_pointer_v1_motion_absolute(p,now(),cx+(x-cx)*i/n,cy+(y-cy)*i/n,W,H);zwlr_virtual_pointer_v1_frame(p);wl_display_flush(d);usleep(12000);}cx=x;cy=y;}
else if(q=='d'||q=='u'){scanf("%d",&x);zwlr_virtual_pointer_v1_button(p,now(),x,q=='d');zwlr_virtual_pointer_v1_frame(p);}
else if(q=='k'){scanf("%d%d",&x,&y);xkb_state_update_key(xs,x+8,y?XKB_KEY_DOWN:XKB_KEY_UP);zwp_virtual_keyboard_v1_key(kb,now(),x,y);zwp_virtual_keyboard_v1_modifiers(kb,xkb_state_serialize_mods(xs,XKB_STATE_MODS_DEPRESSED),xkb_state_serialize_mods(xs,XKB_STATE_MODS_LATCHED),xkb_state_serialize_mods(xs,XKB_STATE_MODS_LOCKED),0);}
else if(q=='s'){scanf("%d",&x);wl_display_flush(d);usleep(x*1000);}
wl_display_roundtrip(d);usleep(8000);}
wl_display_roundtrip(d);return 0;}
