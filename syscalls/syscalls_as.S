#ifndef CROSS
#include "syscall_codes.h"
#include "asm.inc"

.macro syscall_def name:req, id:req
    func \name
    svc #\id
    ret
    endfunc \name
.endm

#ifndef KERNEL
syscall_def page_alloc, PALLOC_CODE
syscall_def page_free, PFREE_CODE

syscall_def printl, PRINTL_CODE
syscall_def serial_transmit, SERIAL_TRANS_CODE

syscall_def read_key, READ_KEY_CODE
syscall_def read_event, READ_EVENT_CODE
syscall_def register_shortcut, REGISTER_SHORTCUT_CODE
syscall_def read_shortcut, READ_SHORTCUT_CODE
syscall_def get_mouse_status, GET_MOUSE_STATUS_CODE

syscall_def request_draw_ctx, REQUEST_DRAW_CTX_CODE
syscall_def commit_draw_ctx, GPU_FLUSH_DATA_CODE
syscall_def resize_draw_ctx, RESIZE_DRAW_CTX_CODE

syscall_def gpu_char_size, GPU_CHAR_SIZE_CODE

syscall_def exec, EXEC_CODE
syscall_def kill_process, KILL_PROCESS_CODE

syscall_def get_time, GET_TIME_CODE

syscall_def socket_create, SOCKET_CREATE_CODE
syscall_def socket_bind, SOCKET_BIND_CODE
syscall_def socket_connect, SOCKET_CONNECT_CODE
syscall_def socket_listen, SOCKET_LISTEN_CODE
syscall_def socket_accept, SOCKET_ACCEPT_CODE
syscall_def socket_send, SOCKET_SEND_CODE
syscall_def socket_send_to, SOCKET_SENDTO_CODE
syscall_def socket_receive, SOCKET_RECEIVE_CODE
syscall_def socket_close, SOCKET_CLOSE_CODE
syscall_def socket_set_option, SOCKET_SETOPT_CODE
syscall_def socket_get_option, SOCKET_GETOPT_CODE

syscall_def openf,      FILE_OPEN_CODE
syscall_def pipef,      PIPE_OPEN_CODE
syscall_def readf,      FILE_READ_CODE
syscall_def writef,     FILE_WRITE_CODE
syscall_def closef,     FILE_CLOSE_CODE
syscall_def dir_list,   DIR_LIST_CODE
syscall_def sreadf,     FILE_SIMPLE_READ_CODE
syscall_def swritef,    FILE_SIMPLE_WRITE_CODE
syscall_def statf,      FILE_STAT_CODE
syscall_def truncatef,  FILE_TRNC_CODE
syscall_def transformf, FILE_TRANS_CODE
syscall_def syncf,      FILE_SYNC_CODE

syscall_def create_fs_entry, CREATE_ENTRY_CODE

syscall_def send_signal, SIGNAL_SEND_CODE
syscall_def handle_signal, SIGNAL_HANDLER_CODE

syscall_def load_fsmodule, LOAD_FSMODULE_CODE
syscall_def unload_fsmodule, UNLOAD_FSMODULE_CODE 

syscall_def in_case_of_js_break_glass, IN_CASE_OF_JS_CODE

syscall_def msleep, SLEEP_CODE
syscall_def halt, HALT_CODE
syscall_def halt_thread, HALT_THREAD_CODE

syscall_def thread_inspect, THREAD_INSPECT_CODE

#endif
#endif
