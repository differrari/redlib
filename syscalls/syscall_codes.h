#pragma once

#define PALLOC_CODE                 1
#define PFREE_CODE                  2

#define PRINTL_CODE                 3
#define SERIAL_TRANS_CODE           4

#define READ_KEY_CODE               10
#define REGISTER_SHORTCUT_CODE      11
#define READ_SHORTCUT_CODE          12
#define GET_MOUSE_STATUS_CODE       13
#define READ_EVENT_CODE             14

#define REQUEST_DRAW_CTX_CODE       20
#define GPU_FLUSH_DATA_CODE         21
#define GPU_CHAR_SIZE_CODE          23
#define RESIZE_DRAW_CTX_CODE        24

#define SLEEP_CODE                  30
#define HALT_CODE                   31
#define EXEC_CODE                   32
#define KILL_PROCESS_CODE           34

// #define START_THREAD_CODE           35
#define HALT_THREAD_CODE            36

#define GET_TIME_CODE               40

#define SOCKET_SENDTO_CODE          49
#define SOCKET_CREATE_CODE          50
#define SOCKET_BIND_CODE            51
#define SOCKET_CONNECT_CODE         52
#define SOCKET_LISTEN_CODE          53
#define SOCKET_ACCEPT_CODE          54
#define SOCKET_SEND_CODE            55
#define SOCKET_RECEIVE_CODE         56
#define SOCKET_CLOSE_CODE           57
#define SOCKET_SETOPT_CODE          58
#define SOCKET_GETOPT_CODE          59

#define FILE_OPEN_CODE              60
#define FILE_READ_CODE              61
#define FILE_WRITE_CODE             62
#define FILE_CLOSE_CODE             63
#define FILE_SIMPLE_READ_CODE       64
#define FILE_SIMPLE_WRITE_CODE      65
#define FILE_STAT_CODE              66
#define FILE_TRNC_CODE              67
#define FILE_TRANS_CODE             68
#define FILE_SYNC_CODE              69

#define DIR_LIST_CODE               70
#define LOAD_FSMODULE_CODE          71
#define UNLOAD_FSMODULE_CODE        72
#define CREATE_ENTRY_CODE           73
#define DELETE_ENTRY_CODE           74

#define PIPE_OPEN_CODE              75
#define PIPE_CLOSE_CODE             76
#define FILE_DELETE_CODE            77
#define FILE_MOVING_CODE            78


#define SIGNAL_SEND_CODE            80
#define SIGNAL_HANDLER_CODE         81

#define IN_CASE_OF_JS_CODE          99

#define THREAD_INSPECT_CODE         100

//NOTE: MAX 65535