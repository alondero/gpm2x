/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044c8e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#include "network_state.h"
#include "message_type.h"

typedef int INT_PTR;
#undef sprintf

typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined3;
typedef unsigned int undefined4;
typedef unsigned char byte;
typedef unsigned int uint3;
typedef int int3;
typedef double undefined8;
typedef double longlong;
typedef double ulonglong;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef double float10;
typedef char bool;
typedef int code();
#define true 1
#define false 0
#define CONCAT11(a, b) ((unsigned short)(((unsigned int)(unsigned char)(a) << 8) | (unsigned char)(b)))
#define CONCAT12(a, b) (((unsigned int)(unsigned char)(a) << 16) | (unsigned short)(b))
#define CONCAT13(a, b) (((unsigned int)(unsigned char)(a) << 24) | ((unsigned int)(b) & 0xffffff))
#define CONCAT21(a, b) (((unsigned int)(unsigned short)(a) << 8) | (unsigned char)(b))
#define CONCAT22(a, b) (((unsigned int)(unsigned short)(a) << 16) | (unsigned short)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define ZEXT14(x) ((unsigned int)(unsigned char)(x))
#define ZEXT24(x) ((unsigned int)(unsigned short)(x))
#define ZEXT12(x) ((unsigned short)(unsigned char)(x))
#define SEXT14(x) ((int)(char)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned char players_ready;
extern unsigned char game_folder;
extern unsigned int waiting_for_link_players;
int allow_timer_calls(void);
int show_main_page(void);
undefined4 waiting_players_dialog();
int save_or_load(int mode, char *name);
int send_file(undefined4 target, LPCSTR name, undefined1 kind);
undefined4 send_packet(int type, int send_options, int target, uint flags);
int show_waiting_notice(void);
int no_action(void);
int sprintf();


void wait_for_link_players(void)

{
  INT_PTR data;
  code *dialog_procedure;
  char name [200];
  
  allow_timer_calls();
  dialog_procedure = (void *)waiting_players_dialog;
  data = DialogBoxParamA(network.instance,(LPSTR)0x67,network.window,(void *)dialog_procedure,0);
  if (data == 1) {
  }
  else if (data == 2) {
    save_or_load(8,"");
  }
  if (data != 0) {
    sprintf(name,"%s\\SaveGame.Net",&game_folder);
    save_or_load(1,name);
    players_ready = 0;
    waiting_for_link_players = 1;
    no_action("sending SM_MSG_LOADED_GAME_START");
    send_packet(SM_MSG_LOADED_GAME_START,0,TO_HOST,0,&data,1);
    no_action("sending FILE");
    if (data == 1) {
      show_main_page();
    }
    send_file(TO_OTHERS,name,SM_MSG_LOAD_START_FILE);
    show_waiting_notice();
  }
}
